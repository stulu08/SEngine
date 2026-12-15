#pragma once
#include <string>

namespace Editor {
	// Stored in Config/Project.ini, a built game reads the same file
	struct ProjectSettings {
		std::string Name;
		std::string Publisher;
		// relative to the asset folder
		std::string StartScene;

		void Load(const std::string& file);
		bool Save(const std::string& file) const;
	};
}
