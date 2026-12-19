#pragma once
#include "Stulu/Resources/FileWatcher.h"

#include <thread>

namespace Stulu {
	class WindowsFileWatcher : public FileWatcher {
	public:
		WindowsFileWatcher(const std::filesystem::path& directory);
		virtual ~WindowsFileWatcher();

		inline bool IsWatching() const { return m_thread.joinable(); }
	private:
		void Run();

		// HANDLE, without including Windows.h here
		void* m_directoryHandle = nullptr;
		void* m_stopEvent = nullptr;
		std::thread m_thread;
	};
}
