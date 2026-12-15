#pragma once
#include "Stulu/Panel.h"

namespace Editor {
	class SettingsPanel : public Panel {
	public:
		SettingsPanel();
		virtual ~SettingsPanel() = default;

		virtual void DrawImGui() override;
	private:

		void DrawProject();
		void DrawPhysics();
		void DrawGraphics();

		void DrawShadowSettings(Stulu::ShadowSettings& settings);
		void DrawFogSettings(Stulu::FogSettings& settings);

		Stulu::Scene* m_scene = nullptr;
		std::vector<std::string> m_scenes;
	};
}


