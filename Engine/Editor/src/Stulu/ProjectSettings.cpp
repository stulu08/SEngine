#include "ProjectSettings.h"

#include <Stulu.h>
#include <Stulu/Serialization/INI.h>

namespace Editor {
	void ProjectSettings::Load(const std::string& file) {
		Stulu::INI ini(file, true);
		ini.select("Project");
		Name = ini.get("Name", Name);
		Publisher = ini.get("Publisher", Publisher);
		StartScene = ini.get("StartScene", StartScene);
	}

	bool ProjectSettings::Save(const std::string& file) const {
		Stulu::INI ini(file, false);
		ini.set("Project", "Name", Name);
		ini.set("Project", "Publisher", Publisher);
		ini.set("Project", "StartScene", StartScene);
		return ini.save(file, Stulu::INI::SAVE_PRUNE);
	}
}
