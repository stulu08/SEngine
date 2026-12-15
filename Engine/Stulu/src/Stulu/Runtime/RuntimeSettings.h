#pragma once
#include "Stulu/Core/ApplicationInfo.h"

namespace Stulu {
	// Start values of a built game: the layout of its data folder and the project settings of the editor.
	// The game can change all of them before it creates its application.
	struct STULU_API RuntimeSettings {
		ApplicationInfo Info;
		std::string StartScene;

		static RuntimeSettings Load();
	};
}
