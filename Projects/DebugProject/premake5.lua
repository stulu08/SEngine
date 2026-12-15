newoption {
   trigger     = "InstallDir",
   value       = "path",
   description = "Engine installation directory"
}

workspace "Assembly"
	startproject "Runtime"
	configurations
	{
		"Debug",
		"Release",
		"Dist"
	}
	flags
	{
		"MultiProcessorCompile"
	}
	architecture "x64"
	filter "configurations:Debug"
		defines     "_DEBUG"

	filter "configurations:Release or Dist"
		defines     "NDEBUG"
	
	filter { "system:windows", "configurations:Dist", "toolset:not mingw" }
		flags		{ "LinkTimeOptimization" }
	
	filter "action:vs*"
		linkoptions {
			"/ignore:4006",
			"/ignore:4099",
			"/ignore:4251"
		}
		disablewarnings {
			"4006",
			"4099",
			"4251",
		}
		
		
outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

InstallDir = _OPTIONS["InstallDir"]
SdkDir = InstallDir  .. "/SDK"
dofile (SdkDir .. "/SDK.lua")


TargetDir = "%{wks.location}/Data"
ObjectDir = "%{wks.location}/Compiler"
AssetDir = "%{wks.location}/Assets"
RuntimeDir = "%{wks.location}/Runtime"
RuntimeBuildDir = "%{wks.location}/Build"

include "Config/Runtime.lua"
include "Config/Native.lua"
include "Config/Managed.lua"