#pragma once
#include <string>

namespace Editor {
	enum class BuildConfiguration {
		Debug = 1,
		Release = 2,
		Dist = 3,
	};
	
#ifdef ST_DEBUG
	constexpr BuildConfiguration StandartBuildConfig = BuildConfiguration::Debug;
#elif defined(ST_RELEASE)
	constexpr BuildConfiguration StandartBuildConfig = BuildConfiguration::Release;
#else
	constexpr BuildConfiguration StandartBuildConfig = BuildConfiguration::Dist;
#endif

	// Generates and builds the solution of a project with the newest installed Visual Studio
	class ProjectCompiler {
	public:
		ProjectCompiler(const std::string& projectPath, const std::string& cachePath)
			: m_project(projectPath), m_cache(cachePath) {}

		bool Compile(BuildConfiguration config, bool includeRuntime) const;
		// projects without C++ code have no native assembly
		bool HasNativeAssembly() const;
	private:
		struct Toolchain {
			std::string premakeAction;
			std::string solutionExtension;
			std::string msbuild;
		};

		bool FindToolchain(Toolchain& toolchain) const;
		bool GenerateSolution(const Toolchain& toolchain) const;

		std::string m_project;
		std::string m_cache;
	};
}
