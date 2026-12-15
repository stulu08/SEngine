#include <Stulu.h>
#include <Stulu/Core/EntryPoint.h>
#include <Stulu/Runtime/RuntimeLayer.h>
#include <Stulu/Serialization/INI.h>

namespace Stulu {
	class RuntimeApp : public Application {
	public:
		RuntimeApp(const ApplicationInfo& info, const std::string& startScene)
			: Application(info) {

			AssetsManager::GlobalInstance().LoadDirectoryRecursive(info.AppAssetPath);

			pushLayer(new RuntimeLayer(startScene.empty() ? "" : info.AppAssetPath + "/" + startScene));

			getWindow().setVSync(false);
			getWindow().show();
		}
	};

	Application* CreateApplication(int argc, char** argv) {
		Log::AddFileSink("Logs/" + Log::generateTimeString() + ".log", Log::Level::warn);

		ApplicationInfo info;
		info.DataPath = "Data";

		// written by the editor when it builds the game
		INI settings(info.DataPath + "/Project.ini", true);
		settings.select("Project");

		info.Name = settings.get("Name", "Game");
		info.Publisher = settings.get("Publisher", "");
		info.WindowProps.title = info.Name;
		info.WindowProps.width = 1280;
		info.WindowProps.height = 720;
		info.AppPath = "";
		info.AppAssetPath = info.DataPath + "/Assets";
		info.AppCachePath = "Cache/";
		info.AppManagedAssembly = info.DataPath + "/Stulu/Managed/ManagedAssembly.dll";
		info.EnableImgui = false;
		info.LoadDefaultAssets = true;

		const std::string nativeAssembly = info.DataPath + "/Stulu/Native/NativeAssembly.dll";
		if (std::filesystem::exists(nativeAssembly))
			info.AppNativeAssembly = nativeAssembly;

		return new RuntimeApp(info, settings.get("StartScene", ""));
	}
}
