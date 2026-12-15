project "Editor"
	kind "ConsoleApp"
	language "C++"
	cppdialect "C++17"
	staticruntime "off"

	targetname ("Stulu Editor");
	targetdir ("bin/" .. outputdir .. "")
	objdir ("bin-int/" .. outputdir .. "")

	debugdir ("" .. BuildDir .. "/Editor")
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
	prebuildcommands {
		"{RMDIR} \"" .. BuildDir .. "/Editor/\"",
		"{RMDIR} \"%{ProjectDir.Editor}/Result\"",
		-- copy shaders
		"{MKDIR} \"%{ProjectDir.Editor}/Result/Data/Stulu/Shader/Stulu/Editor\"",
		"{COPYDIR} \"%{ProjectDir.Editor}/src/Shader/Stulu/Editor\" \"%{ProjectDir.Editor}/Result/Data/Stulu/Shader/Stulu/Editor\"",
	}

	postbuildcommands {
		"{MKDIR} \"" .. BuildDir .. "/Editor/Data/Stulu/Editor\"",
		-- merge content
		"{COPYDIR} \"%{ProjectDir.Editor}/Content\" \"%{ProjectDir.Editor}/Result\"",
		-- copy editor and engine files
		"{COPYDIR} \"%{ProjectDir.Editor}/Result\" \"" .. BuildDir .. "/Editor\"",
		"{COPYDIR} \"%{ProjectDir.Stulu}/Result\" \"" .. BuildDir .. "/Editor\"",
	}

	if(staticBuild == false) then
		defines
		{
			"ST_DYNAMIC_LINK",
		}
		-- copy Stulu.dll to Editor.exe
		postbuildcommands {
			"{COPYFILE} \"%{ProjectDir.Stulu}/Result/SDK/Native/Stulu.dll\" \"" .. BuildDir .. "/Editor/Stulu.dll\"",
			"{COPYFILE} \"%{ProjectDir.Stulu}/Result/SDK/Native/yaml-cpp.dll\" \"" .. BuildDir .. "/Editor/yaml-cpp.dll\"",
		}
	end

	filter "system:windows"
		systemversion "latest"
		postbuildcommands ("{COPY} \"%{cfg.targetdir}/Stulu Editor.exe\" \"" .. BuildDir .. "/Editor\"")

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
