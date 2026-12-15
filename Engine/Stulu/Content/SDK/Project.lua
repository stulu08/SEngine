-- Build rules of a project. The premake5.lua of the project only includes this file, so an engine
-- update never leaves outdated copies behind. Project specific settings go after the include.

newoption {
	trigger     = "InstallDir",
	value       = "path",
	description = "Engine installation directory"
}

include "Premake/slnx_csharp_platform.lua"

local sdkDir = _SCRIPT_DIR
local rootDir = _MAIN_SCRIPT_DIR
local assetDir = rootDir .. "/Assets"
local cacheDir = rootDir .. "/Compiler"
local outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

local function project_dirs(folder)
	location (cacheDir)
	targetdir (rootDir .. "/Data/" .. outputdir .. "/" .. folder)
	objdir (cacheDir .. "/" .. outputdir .. "/" .. folder)
end

local function native_settings()
	language "C++"
	cppdialect "C++17"
	staticruntime "off"
	systemversion "latest"

	defines {
		"ST_DYNAMIC_LINK",
		"_CRT_SECURE_NO_WARNINGS"
	}

	includedirs {
		sdkDir,
		sdkDir .. "/Stulu",
		sdkDir .. "/spdlog",
		sdkDir .. "/ImGui",
		sdkDir .. "/glm",
		sdkDir .. "/yaml-cpp",
		sdkDir .. "/entt"
	}
	libdirs { sdkDir .. "/Native" }
	links { "Stulu.lib", "yaml-cpp.lib" }

	filter "configurations:Debug"
		defines "ST_DEBUG"
		runtime "Debug"
		optimize "off"
		symbols "on"

	filter "configurations:Release"
		defines "ST_RELEASE"
		runtime "Release"
		optimize "on"
		symbols "on"

	filter "configurations:Dist"
		defines "ST_DIST"
		runtime "Release"
		optimize "on"
		symbols "off"

	filter {}
end

workspace "Assembly"
	location (rootDir)
	startproject "Runtime"
	configurations { "Debug", "Release", "Dist" }
	architecture "x86_64"
	multiprocessorcompile "On"

	filter "configurations:Debug"
		defines "_DEBUG"

	filter "configurations:Release or Dist"
		defines "NDEBUG"

	filter "configurations:Dist"
		linktimeoptimization "On"

	filter "action:vs*"
		linkoptions { "/ignore:4006", "/ignore:4099" }
		disablewarnings { "4251" }

	filter {}

project "Managed Assembly"
	kind "SharedLib"
	language "C#"
	framework "4.8"
	targetname "ManagedAssembly"
	project_dirs "Managed"

	links {
		"Microsoft.Csharp",
		"System",
		"System.Core",
		"System.Data",
		"System.Data.DataSetExtensions",
		"System.Net.Http",
		"System.Xml",
		"System.Xml.Linq",
		sdkDir .. "/Managed/Stulu.ScriptCore.dll"
	}
	files { assetDir .. "/**.cs" }

	filter "configurations:Debug"
		optimize "off"

	filter "configurations:Release or Dist"
		optimize "on"

	filter {}

if #os.matchfiles(assetDir .. "/**.cpp") > 0 then
	project "Native Assembly"
		kind "SharedLib"
		targetname "NativeAssembly"
		project_dirs "Native"
		native_settings()

		defines {
			"APP_DLL_BUILD",
			"APP_DYNAMIC_LINK",
			"ST_WINDOWS"
		}
		files {
			assetDir .. "/**.c",
			assetDir .. "/**.cpp",
			assetDir .. "/**.h",
			assetDir .. "/**.inl",
			assetDir .. "/**.hpp",
			assetDir .. "/**.glsl",
			assetDir .. "/**.comp"
		}
		includedirs {
			assetDir,
			assetDir .. "/Include"
		}
else
	-- The editor builds and loads the native assembly only when its project file exists
	os.remove(cacheDir .. "/Native Assembly.vcxproj")
end

project "Runtime"
	kind "ConsoleApp"
	targetname "Runtime"
	project_dirs "Runtime"
	native_settings()
	debugdir (rootDir .. "/Build")

	files { sdkDir .. "/Runtime/**.cpp" }

	filter "configurations:Dist"
		kind "WindowedApp"

	filter {}
