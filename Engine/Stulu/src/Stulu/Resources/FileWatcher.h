#pragma once
#include "Stulu/Core/Core.h"
#include "Stulu/Types/Pointers.h"

#include <chrono>
#include <filesystem>
#include <mutex>
#include <vector>

namespace Stulu {
	struct FileEvent {
		enum class Type {
			Added,
			Removed,
			Modified,
			Renamed,
		};
		Type type;
		std::filesystem::path path;
		// The previous path of a renamed file or directory
		std::filesystem::path oldPath;
	};

	// Watches a directory and its subdirectories on a background thread
	class STULU_API FileWatcher {
	public:
		virtual ~FileWatcher() = default;

		// Returns the events since the last call once nothing changed for a moment,
		// because programs often write a file several times while saving it.
		std::vector<FileEvent> Poll();

		inline const std::filesystem::path& GetDirectory() const { return m_directory; }

		// Returns nullptr when the directory can not be watched on this platform
		static Scope<FileWatcher> Create(const std::filesystem::path& directory);
	protected:
		FileWatcher(const std::filesystem::path& directory)
			: m_directory(directory) {}

		// Called from the watching thread
		void Push(FileEvent event);
	private:
		std::filesystem::path m_directory;
		std::mutex m_mutex;
		std::vector<FileEvent> m_events;
		std::chrono::steady_clock::time_point m_lastEvent;
	};
}
