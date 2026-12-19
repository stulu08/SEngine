#include "ScriptReloader.h"

namespace Editor {
	bool ScriptReloader::Update(const Project& project, bool canCompile) {
		if (IsCompiling()) {
			if (m_result.wait_for(std::chrono::seconds(0)) != std::future_status::ready)
				return false;
			// the old scripts stay loaded when compiling fails
			return m_result.get();
		}

		if (m_requested && canCompile) {
			m_requested = false;
			ST_INFO("Scripts changed, compiling");
			m_result = std::async(std::launch::async, [project]() { return project.Compile(); });
		}
		return false;
	}
}
