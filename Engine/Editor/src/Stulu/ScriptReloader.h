#pragma once
#include "Project.h"

#include <future>

namespace Editor {
	// Compiles the scripts of a project in the background after they changed
	class ScriptReloader {
	public:
		inline void Request() { m_requested = true; }
		// Has to be called from the main thread. Returns true once new scripts were compiled and can be loaded.
		bool Update(const Project& project, bool canCompile);

		inline bool IsCompiling() const { return m_result.valid(); }
	private:
		std::future<bool> m_result;
		bool m_requested = false;
	};
}
