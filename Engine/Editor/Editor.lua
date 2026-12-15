project "Editor"
	kind "ConsoleApp"
	language "C++"
	cppdialect "C++17"
	staticruntime "off"

	targetname ("Stulu Editor");
	targetdir ("bin/" .. outputdir .. "")
	objdir ("bin-int/" .. outputdir .. "")

	debugdir (EngineOutputDir)
	debugargs { "%{ProjectDir.DebugProject}" }

	defines
	{
		"ST_EDITOR",
		"_CRT_SECURE_NO_WARNINGS"
	}

	files
	{
		"src/Shader/**",
		"src/**.h",
		"src/**.cpp",
	}

	includedirs
	{
		"src",
		"%{Dependencies}",
		"%{IncludeDir.Stulu}",
		"%{IncludeDir.spdlog}",
		"%{IncludeDir.glm}",
		"%{IncludeDir.entt}",
		"%{IncludeDir.yaml_cpp}",
		"%{IncludeDir.ImGui}",
		"%{IncludeDir.premake}"
	}
	links
	{
		"Stulu", 
		"Premake5",
		"yaml-cpp"
	}
	-- the commands below also publish files Visual Studio does not track, like shaders
	fastuptodate "Off"

	postbuildcommands {
		sync_folder("%{ProjectDir.Editor}/Content", EngineOutputDir),
		sync_folder("%{ProjectDir.Editor}/src/Shader/Stulu/Editor", EngineOutputDir .. "/Data/Stulu/Shader/Stulu/Editor", nil, { mirror = true }),
		sync_folder("%{cfg.targetdir}", EngineOutputDir, { "Stulu Editor.exe" }, { recursive = false }),
	}

	if(staticBuild == false) then
		defines
		{
			"ST_DYNAMIC_LINK",
		}
	end

	filter "system:windows"
		systemversion "latest"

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
		kind "WindowedApp"
		runtime "Release"
		optimize "on"
		symbols "off"
