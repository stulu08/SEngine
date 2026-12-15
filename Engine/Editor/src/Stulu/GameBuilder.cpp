#include "GameBuilder.h"
#include "Notification.h"

#include <array>
#include <filesystem>

namespace fs = std::filesystem;

namespace Editor {
	static bool IsSourceFile(const fs::path& file) {
		static const std::array<const char*, 7> extensions = { ".cs", ".c", ".cpp", ".h", ".hpp", ".inl", ".user" };

		const fs::path extension = (file.extension() == ".meta" ? file.stem() : file).extension();
		return std::find(extensions.begin(), extensions.end(), extension) != extensions.end();
	}

	template<class Filter>
	static void CopyFolder(const fs::path& from, const fs::path& to, Filter&& include) {
		for (const auto& entry : fs::directory_iterator(from)) {
			if (!include(entry.path()))
				continue;

			const fs::path target = to / entry.path().filename();
			if (entry.is_directory()) {
				CopyFolder(entry.path(), target, include);
			}
			else {
				fs::create_directories(to);
				fs::copy_file(entry.path(), target, fs::copy_options::overwrite_existing);
			}
		}
	}

	static std::string GetExecutableName(std::string name) {
		for (char& c : name) {
			if (std::string("<>:\"/\\|?*").find(c) != std::string::npos)
				c = '_';
		}
		return (name.empty() ? "Game" : name) + ".exe";
	}

	void GameBuilder::Start(const Project& project) {
		if (IsBuilding())
			return;

		const std::string& startScene = project.GetSettings().StartScene;
		if (startScene.empty() || !fs::exists(project.GetAssetPath() + "/" + startScene)) {
			ST_ERROR("Building the game requires a start scene, select one in Settings > Project");
			return;
		}

		ST_INFO("Building game: {0}", project.GetBuildPath());
		m_outputPath = project.GetBuildPath();
		m_result = std::async(std::launch::async, &GameBuilder::Build, project);
	}

	void GameBuilder::Update() {
		if (!IsBuilding() || m_result.wait_for(std::chrono::seconds(0)) != std::future_status::ready)
			return;

		if (m_result.get()) {
			ST_INFO("Game built: {0}", m_outputPath);
			ImGui::InsertNotification({ ImGuiToastType::Success, "Game built: %s", m_outputPath.c_str() });
		}
	}

	bool GameBuilder::Build(Project project) {
		if (!project.Compile(true))
			return false;

		const fs::path engine = fs::current_path();
		const fs::path binaries = project.GetBinariesPath();
		const fs::path output = project.GetBuildPath();
		const fs::path data = output / "Data";

		try {
			// removes assets that no longer exist in the project
			fs::remove_all(data);

			const fs::path editorOnly[] = {
				engine / "Data/vswhere",
				engine / "Data/Stulu/Editor",
				engine / "Data/Stulu/Shader/Stulu/Editor",
			};
			CopyFolder(engine / "Data", data, [&](const fs::path& path) {
				return std::none_of(std::begin(editorOnly), std::end(editorOnly),
					[&](const fs::path& excluded) { return fs::equivalent(path, excluded); });
			});
			CopyFolder(engine / "Licenses", output / "Licenses", [](const fs::path&) { return true; });
			CopyFolder(project.GetAssetPath(), data / "Assets", [](const fs::path& path) { return !IsSourceFile(path); });

			const auto copy = [](const fs::path& from, const fs::path& to) {
				fs::create_directories(to.parent_path());
				fs::copy_file(from, to, fs::copy_options::overwrite_existing);
			};
			copy(engine / "Stulu.dll", output / "Stulu.dll");
			copy(engine / "yaml-cpp.dll", output / "yaml-cpp.dll");
			copy(binaries / "Runtime/Runtime.exe", output / GetExecutableName(project.GetSettings().Name));
			copy(binaries / "Managed/ManagedAssembly.dll", data / "Stulu/Managed/ManagedAssembly.dll");
			if (project.HasNativeAssembly())
				copy(binaries / "Native/NativeAssembly.dll", data / "Stulu/Native/NativeAssembly.dll");

			if (!project.GetSettings().Save((data / "Project.ini").string())) {
				ST_ERROR("Building the game failed: could not write Project.ini");
				return false;
			}
		}
		catch (const fs::filesystem_error& error) {
			ST_ERROR("Building the game failed, is it still running? {0}", error.what());
			return false;
		}
		return true;
	}
}
