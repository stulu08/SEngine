#include "Compiler.h"

#include <Stulu/Core/Log.h>

#include <filesystem>
#include <fstream>
#include <set>
#include <thread>

namespace Editor {
	static const char* ToString(BuildConfiguration config) {
		switch (config)
		{
		case BuildConfiguration::Debug: return "Debug";
		case BuildConfiguration::Release: return "Release";
		default: return "Dist";
		}
	}

	// cmd.exe removes the outer quotes, without them it would strip those of the executable path
	static bool Execute(const std::string& command) {
		return system(("\"" + command + "\"").c_str()) == 0;
	}

	static std::string ReadFirstLine(const std::string& command) {
		std::string result;
		if (FILE* pipe = _popen(("\"" + command + "\"").c_str(), "r")) {
			char buffer[1024];
			if (fgets(buffer, sizeof(buffer), pipe))
				result = buffer;
			_pclose(pipe);
		}
		while (!result.empty() && (result.back() == '\n' || result.back() == '\r'))
			result.pop_back();
		return result;
	}

	// MSBuild writes to the console, which neither the log nor the Dist editor has
	static void LogErrors(const std::string& file) {
		std::ifstream stream(file);
		std::set<std::string> reported;
		for (std::string line; std::getline(stream, line);) {
			// byte order mark and project number
			line.erase(0, line.find_first_not_of("\xEF\xBB\xBF 0123456789>"));
			if (line.find("error") != std::string::npos && reported.insert(line).second)
				ST_ERROR("{0}", line);
		}
	}

	bool ProjectCompiler::FindToolchain(Toolchain& toolchain) const {
		const std::string vswhere = "\"Data\\vswhere\\vswhere.exe\" -latest -products * -requires Microsoft.Component.MSBuild";

		// previews are only used when there is no stable release
		for (const std::string& query : { vswhere, vswhere + " -prerelease" }) {
			const std::string path = ReadFirstLine(query + " -property installationPath");
			const std::string version = ReadFirstLine(query + " -property installationVersion");
			if (path.empty() || version.empty())
				continue;

			const int major = std::atoi(version.c_str());
			if (major >= 18) {
				toolchain.premakeAction = "vs2026";
				toolchain.solutionExtension = ".slnx";
			}
			else if (major == 17) {
				toolchain.premakeAction = "vs2022";
				toolchain.solutionExtension = ".sln";
			}
			else {
				continue;
			}
			toolchain.msbuild = path + "\\MSBuild\\Current\\Bin\\MSBuild.exe";
			return true;
		}
		ST_ERROR("Visual Studio 2022 or newer is required to compile projects");
		return false;
	}

	bool ProjectCompiler::GenerateSolution(const Toolchain& toolchain) const {
		const std::string installDir = std::filesystem::current_path().string();
		return Execute("\"SDK\\Premake\\premake5.exe\" " + toolchain.premakeAction
			+ " \"--file=" + m_project + "/premake5.lua\""
			+ " \"--InstallDir=" + installDir + "\"");
	}

	bool ProjectCompiler::HasNativeAssembly() const {
		return std::filesystem::exists(m_cache + "/Native Assembly.vcxproj");
	}

	bool ProjectCompiler::Compile(BuildConfiguration config, bool includeRuntime) const {
		Toolchain toolchain;
		if (!FindToolchain(toolchain))
			return false;

		if (!GenerateSolution(toolchain)) {
			ST_ERROR("Generating the project solution failed");
			return false;
		}

		std::string targets = "Managed Assembly";
		if (HasNativeAssembly())
			targets += ";Native Assembly";
		if (includeRuntime)
			targets += ";Runtime";

		ST_INFO("Compiling project");
		const std::string errorLog = m_cache + "/CompileErrors.log";
		const bool success = Execute("\"" + toolchain.msbuild + "\""
			+ " \"" + m_project + "/Assembly" + toolchain.solutionExtension + "\""
			+ " \"-target:" + targets + "\""
			+ " -property:Configuration=" + ToString(config)
			+ " -verbosity:minimal -nologo"
			+ " \"-fileLoggerParameters1:LogFile=" + errorLog + ";ErrorsOnly;Encoding=UTF-8\""
			+ " -maxcpucount:" + std::to_string(std::max(std::thread::hardware_concurrency() / 2u, 1u)));

		if (success) {
			ST_INFO("Compiling finished");
		}
		else {
			LogErrors(errorLog);
			ST_ERROR("Compiling failed");
		}
		return success;
	}
}
