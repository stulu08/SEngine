#include "st_pch.h"
#include "FileWatcher.h"
#include "Stulu/Core/Log.h"

#ifdef ST_PLATFORM_WINDOWS
#include "Platform/Windows/WindowsFileWatcher.h"
#endif

namespace Stulu {
	static constexpr auto SettleTime = std::chrono::milliseconds(300);

	std::vector<FileEvent> FileWatcher::Poll() {
		std::lock_guard lock(m_mutex);
		if (m_events.empty() || std::chrono::steady_clock::now() - m_lastEvent < SettleTime)
			return {};

		std::vector<FileEvent> events;
		std::set<std::filesystem::path> modified;
		for (FileEvent& event : m_events) {
			if (event.type == FileEvent::Type::Modified && !modified.insert(event.path).second)
				continue;
			events.push_back(std::move(event));
		}
		m_events.clear();
		return events;
	}

	void FileWatcher::Push(FileEvent event) {
		std::lock_guard lock(m_mutex);
		m_events.push_back(std::move(event));
		m_lastEvent = std::chrono::steady_clock::now();
	}

	Scope<FileWatcher> FileWatcher::Create(const std::filesystem::path& directory) {
#ifdef ST_PLATFORM_WINDOWS
		auto watcher = createScope<WindowsFileWatcher>(directory);
		if (watcher->IsWatching())
			return watcher;
		return nullptr;
#else
		CORE_WARN("Watching files is not supported on this platform, changes are loaded on the next start");
		return nullptr;
#endif
	}
}
