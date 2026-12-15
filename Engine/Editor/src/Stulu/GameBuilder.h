#pragma once
#include "Project.h"

#include <future>

namespace Editor {
	// Builds a project into a folder that runs without the editor
	class GameBuilder {
	public:
		// Builds in the background from the files on disk, unsaved changes are not included
		void Start(const Project& project);
		// Reports a finished build, has to be called from the main thread
		void Update();

		bool IsBuilding() const { return m_result.valid(); }
	private:
		static bool Build(Project project);

		std::future<bool> m_result;
		std::string m_outputPath;
	};
}
