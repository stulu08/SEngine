#include "st_pch.h"
#include "RuntimeSettings.h"

#include "Stulu/Serialization/INI.h"

namespace Stulu {
	RuntimeSettings RuntimeSettings::Load() {
		RuntimeSettings settings;
		ApplicationInfo& info = settings.Info;

		info.DataPath = "Data";
		info.AppPath = "";
		info.AppAssetPath = info.DataPath + "/Assets";
		info.AppCachePath = "Cache/";
		info.AppManagedAssembly = info.DataPath + "/Stulu/Managed/ManagedAssembly.dll";
		info.EnableImgui = false;

		const std::string nativeAssembly = info.DataPath + "/Stulu/Native/NativeAssembly.dll";
		if (std::filesystem::exists(nativeAssembly))
			info.AppNativeAssembly = nativeAssembly;

		INI project(info.DataPath + "/Project.ini", true);
		project.select("Project");
		info.Name = project.get("Name", "Game");
		info.Publisher = project.get("Publisher", "");
		info.WindowProps.title = info.Name;

		const std::string scene = project.get("StartScene", "");
		if (!scene.empty())
			settings.StartScene = info.AppAssetPath + "/" + scene;

		return settings;
	}
}
