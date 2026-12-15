#include "GameBuilder.h"
#include "Notification.h"

#include <filesystem>

namespace Editor {
	void GameBuilder::Start(const Project& project) {
		if (IsBuilding())
			return;

		const std::string& startScene = project.GetSettings().StartScene;
		if (startScene.empty() || !std::filesystem::exists(project.GetAssetPath() + "/" + startScene)) {
			ST_ERROR("Building the game requires a start scene, select one in Settings > Project");
			return;
		}

		ST_INFO("Building game: {0}", project.GetBuildPath());
		m_outputPath = project.GetBuildPath();
		m_result = std::async(std::launch::async, [project]() { return project.Compile(true); });
	}

	void GameBuilder::Update() {
		if (!IsBuilding() || m_result.wait_for(std::chrono::seconds(0)) != std::future_status::ready)
			return;

		if (m_result.get()) {
			ST_INFO("Game built: {0}", m_outputPath);
			ImGui::InsertNotification({ ImGuiToastType::Success, "Game built: %s", m_outputPath.c_str() });
		}
		else {
			ST_ERROR("Building the game failed, the game must not be running while it is built");
		}
	}
}
