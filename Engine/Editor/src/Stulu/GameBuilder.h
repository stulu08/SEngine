#pragma once
#include "Project.h"

#include <future>

namespace Editor {
	// Builds the runtime of a project, its build rules assemble a folder that runs without the editor
	class GameBuilder {
	public:
		// Builds in the background from the files on disk, unsaved changes are not included
		void Start(const Project& project);
		// Reports a finished build, has to be called from the main thread
		void Update();

		bool IsBuilding() const { return m_result.valid(); }
	private:
		std::future<bool> m_result;
		std::string m_outputPath;
	};
}
