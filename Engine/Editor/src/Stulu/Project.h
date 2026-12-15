#pragma once
#include <Stulu.h>

#include "Compiler.h"
#include "ProjectSettings.h"

namespace Editor {
	class Project {
	public:
		Project(const std::string& folder);

		bool Compile(bool includeRuntime = false) const;
		bool HasNativeAssembly() const { return m_compiler.HasNativeAssembly(); }
		// Returns the path of a copy to load, so the original can be rebuilt while the editor is running.
		// Empty when the project has no native assembly.
		std::string PrepareNativeAssembly() const;
		std::string GetBinariesPath(BuildConfiguration settings = StandartBuildConfig) const;

		inline const std::string GetPath() const { return m_path; }
		inline ProjectSettings& GetSettings() { return m_settings; }
		inline const ProjectSettings& GetSettings() const { return m_settings; }
		inline void SaveSettings() const { m_settings.Save(GetConfigPath() + "/Project.ini"); }
		inline const std::string GetAssetPath() const { return m_path + "/Assets"; }
		inline const std::string GetConfigPath() const { return m_path + "/Config"; }
		inline const std::string GetWindowINI() const { return GetConfigPath() + "/WindowLayout.ini"; }
		inline const std::string GetCachePath() const { return m_path + "/Compiler"; }
		// the finished game
		inline const std::string GetBuildPath() const { return m_path + "/Build"; }
	private:
		std::string m_path;
		ProjectSettings m_settings;

		ProjectCompiler m_compiler;
	};
}