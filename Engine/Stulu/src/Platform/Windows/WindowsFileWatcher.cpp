#include "st_pch.h"
#ifdef ST_PLATFORM_WINDOWS
#include "WindowsFileWatcher.h"
#include "Stulu/Core/Log.h"

namespace Stulu {
	WindowsFileWatcher::WindowsFileWatcher(const std::filesystem::path& directory)
		: FileWatcher(directory) {
		HANDLE handle = CreateFileW(directory.c_str(), FILE_LIST_DIRECTORY, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
			nullptr, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED, nullptr);
		if (handle == INVALID_HANDLE_VALUE) {
			CORE_ERROR("Could not watch {0}, error {1}", directory.string(), GetLastError());
			return;
		}
		m_directoryHandle = handle;
		m_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
		m_thread = std::thread(&WindowsFileWatcher::Run, this);
	}

	WindowsFileWatcher::~WindowsFileWatcher() {
		if (m_thread.joinable()) {
			SetEvent(m_stopEvent);
			m_thread.join();
		}
		if (m_stopEvent)
			CloseHandle(m_stopEvent);
		if (m_directoryHandle)
			CloseHandle(m_directoryHandle);
	}

	void WindowsFileWatcher::Run() {
		// the notifications have to be DWORD aligned
		std::vector<DWORD> buffer(16 * 1024);
		OVERLAPPED overlapped = {};
		overlapped.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
		const HANDLE waitHandles[2] = { overlapped.hEvent, m_stopEvent };
		const DWORD filter = FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE;

		std::filesystem::path renamedFrom;
		while (true) {
			if (!ReadDirectoryChangesW(m_directoryHandle, buffer.data(), (DWORD)(buffer.size() * sizeof(DWORD)), TRUE, filter, nullptr, &overlapped, nullptr)) {
				CORE_ERROR("Stopped watching {0}, error {1}", GetDirectory().string(), GetLastError());
				break;
			}
			DWORD bytes = 0;
			if (WaitForMultipleObjects(2, waitHandles, FALSE, INFINITE) != WAIT_OBJECT_0) {
				// the buffer has to stay valid until the request is cancelled
				CancelIoEx(m_directoryHandle, &overlapped);
				GetOverlappedResult(m_directoryHandle, &overlapped, &bytes, TRUE);
				break;
			}
			if (!GetOverlappedResult(m_directoryHandle, &overlapped, &bytes, FALSE)) {
				CORE_ERROR("Stopped watching {0}, error {1}", GetDirectory().string(), GetLastError());
				break;
			}
			ResetEvent(overlapped.hEvent);

			// the buffer overflowed, so the whole directory has to be compared again
			if (bytes == 0) {
				Push({ FileEvent::Type::Added, GetDirectory() });
				continue;
			}

			const std::byte* entry = reinterpret_cast<const std::byte*>(buffer.data());
			while (true) {
				const auto* info = reinterpret_cast<const FILE_NOTIFY_INFORMATION*>(entry);
				const std::filesystem::path path = GetDirectory() / std::wstring(info->FileName, info->FileNameLength / sizeof(WCHAR));

				switch (info->Action) {
				case FILE_ACTION_ADDED:
					Push({ FileEvent::Type::Added, path });
					break;
				case FILE_ACTION_REMOVED:
					Push({ FileEvent::Type::Removed, path });
					break;
				case FILE_ACTION_MODIFIED: {
					// a directory is modified with every change of its content
					std::error_code error;
					if (!std::filesystem::is_directory(path, error))
						Push({ FileEvent::Type::Modified, path });
					break;
				}
				case FILE_ACTION_RENAMED_OLD_NAME:
					renamedFrom = path;
					break;
				case FILE_ACTION_RENAMED_NEW_NAME:
					Push({ FileEvent::Type::Renamed, path, renamedFrom });
					break;
				}

				if (info->NextEntryOffset == 0)
					break;
				entry += info->NextEntryOffset;
			}
		}
		CloseHandle(overlapped.hEvent);
	}
}
#endif
