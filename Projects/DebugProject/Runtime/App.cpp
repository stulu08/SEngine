#include "App.h"

#include <Stulu/Core/EntryPoint.h>
#include <Stulu/Runtime/RuntimeLayer.h>

using namespace Stulu;

Application* Stulu::CreateApplication(int argc, char** argv) {
	Log::AddFileSink("Logs/" + Log::generateTimeString() + ".log", Log::Level::warn);

	RuntimeSettings settings = RuntimeSettings::Load();
	settings.Info.Version = Version(1, 0, 0);
	settings.Info.WindowProps.width = 1280;
	settings.Info.WindowProps.height = 720;

	return new RuntimeApp(settings);
}

RuntimeApp::RuntimeApp(const RuntimeSettings& settings)
	: Application(settings.Info) {

	AssetsManager::GlobalInstance().LoadDirectoryRecursive(settings.Info.AppAssetPath);

	pushLayer(new RuntimeLayer(settings.StartScene));

	getWindow().setVSync(false);
	getWindow().show();
}
