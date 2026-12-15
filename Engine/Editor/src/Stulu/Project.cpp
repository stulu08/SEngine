#include "Project.h"

namespace Editor {
	Project::Project(const std::string& folder)
		: m_path(folder), m_compiler(m_path, GetCachePath()) {

		size_t lastS = m_path.find_last_of("/\\");
		lastS = lastS == std::string::npos ? 0 : lastS + 1;
		m_name = m_path.substr(lastS, m_path.size() - lastS);
	}
	bool Project::Compile(bool includeRuntime) {
		return m_compiler.Compile(StandartBuildConfig, includeRuntime);
	}

	std::string Project::PrepareNativeAssembly() const {
		const std::string source = GetBinariesPath() + "/Native/NativeAssembly.dll";
		if (!HasNativeAssembly() || !std::filesystem::exists(source))
			return "";

		const std::string target = GetCachePath() + "/Loaded/NativeAssembly.dll";
		std::error_code error;
		std::filesystem::create_directories(GetCachePath() + "/Loaded", error);
		std::filesystem::copy_file(source, target, std::filesystem::copy_options::overwrite_existing, error);
		if (error) {
			ST_ERROR("Could not copy the native assembly: {0}", error.message());
			return "";
		}
		return target;
	}

	std::string Project::GetBinariesPath(BuildConfiguration config) const {
		std::string assemblyFolder = m_path + "/Data/";
		switch (config)
		{
		case BuildConfiguration::Debug:
			assemblyFolder += "Debug";
			break;
		case BuildConfiguration::Release:
			assemblyFolder += "Release";
			break;
		case BuildConfiguration::Dist:
			assemblyFolder += "Dist";
			break;
		}
#ifdef ST_PLATFORM_WINDOWS
		assemblyFolder += "-windows-x86_64";
#endif
		return assemblyFolder;
	}
}