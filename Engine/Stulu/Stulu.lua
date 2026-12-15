project "Stulu"
	if(staticBuild) then
		kind "StaticLib"
	else
		kind "SharedLib"
	end
	language "C++"
	cppdialect "C++17"
	staticruntime "off"

	targetdir ("bin/" .. outputdir .. "")
	objdir ("bin-int/" .. outputdir .. "")
	
	dependson { "ScriptCore" }
	
	pchheader "st_pch.h"
	pchsource "src/st_pch.cpp"

	files
	{
		"src/**.h",
		"src/**.cpp",
		"src/Shader/**",

		"%{dependencies}/stb_image/**.cpp",
		"%{dependencies}/stb_image/**.h",
		"%{dependencies}/glm/glm/**.hpp",
		"%{dependencies}/glm/glm/**.inl",
		"%{dependencies}/ReputelessPerlinNoise/**.h"
	}

	defines
	{
		"_CRT_SECURE_NO_WARNINGS",
	}
	if(staticBuild == false) then
		defines
		{
			"ST_DYNAMIC_LINK",
			"ST_DLL_BUILD"
		}
	end

	includedirs
	{
		"src",
		"%{Dependencies}",
		"%{IncludeDir.spdlog}",
		"%{IncludeDir.GLFW}",
		"%{IncludeDir.Vulkan}",
		"%{IncludeDir.Glad}",
		"%{IncludeDir.ImGui}",
		"%{IncludeDir.ImGuizmo}",
		"%{IncludeDir.assimp}",
		"%{IncludeDir.glm}",
		"%{IncludeDir.yaml_cpp}",
		"%{IncludeDir.stb_image}",
		"%{IncludeDir.noise}",
		"%{IncludeDir.entt}",
		"%{IncludeDir.PhysX}",
		"%{IncludeDir.mono}",
		"%{IncludeDir.glslang}",
		
	}

	links 
	{ 
		"GLFW",
		"Glad",
		"assimp",
		"yaml-cpp",
		"ImGuizmo",
		"glslang",
		"SPIRV-Tools-opt",
		"SPIRV-Tools-static",

		"PhysX",
		"PhysXCommon",
		"PhysXFoundation",
		"PhysXPvdSDK",
		"PhysXExtensions",
		"PhysXCooking",
		"PhysXCharacterKinematic",
		
		"%{Library.OpenGL}",
		"%{Library.Vulkan}",
		--"%{Library.VulkanLayerUtils}",
		"%{Library.mono}",
		"Ws2_32.lib", -- mono dependencies
		"Winmm.lib", -- mono dependencies
		"Version.lib", -- mono dependencies
		"Bcrypt.lib", -- mono dependencies
	}
	libdirs 
	{ 
		"%{LibraryDir.Vulkan}",
		"%{LibraryDir.mono}"
	}
	
	-- the commands below also publish files Visual Studio does not track, like shaders
	fastuptodate "Off"

	local headers = { "*.h", "*.hpp", "*.inl" }
	local mirror = { mirror = true }

	postbuildcommands {
		sync_folder("%{ProjectDir.Stulu}/Content", EngineOutputDir),
		sync_folder("%{cfg.targetdir}", EngineOutputDir, { "Stulu.dll" }, { recursive = false }),
		sync_folder("%{ProjectDir.yaml_cpp}/bin/" .. outputdir .. "/yaml-cpp", EngineOutputDir, { "yaml-cpp.dll" }),

		-- runtime data
		sync_folder("%{ProjectDir.Stulu}/src/Shader", EngineOutputDir .. "/Data/Stulu/Shader", nil, {
			mirror = true,
			exclude_folders = { EngineOutputDir .. "/Data/Stulu/Shader/Stulu/Editor" }
		}),
		sync_folder("%{ProjectDir.ScriptCore}/bin/" .. outputdir, EngineOutputDir .. "/Data/Stulu/Managed", nil, mirror),
		sync_folder("%{physxDir}/loader/" .. outputdir, EngineOutputDir .. "/Data/PhysX", nil, mirror),
		-- only the class libraries, the rest of the installation are development tools
		sync_folder("%{ProjectDir.mono}/etc", EngineOutputDir .. "/Data/mono/etc", nil, mirror),
		sync_folder("%{ProjectDir.mono}/lib/mono/4.5", EngineOutputDir .. "/Data/mono/lib/mono/4.5", { "*.dll" }, {
			mirror = true,
			exclude_files = { "Microsoft.CodeAnalysis*.dll" }
		}),

		-- sdk
		sync_folder("%{Dependencies}/premake", EngineOutputDir .. "/SDK/Premake", { "premake5.exe" }, { recursive = false }),
		sync_folder("%{Dependencies}/premake/premake_customization", EngineOutputDir .. "/SDK/Premake", { "slnx_csharp_platform.lua" }),
		sync_folder("%{cfg.targetdir}", EngineOutputDir .. "/SDK/Native", { "Stulu.lib", "Stulu.pdb" }, { recursive = false }),
		sync_folder("%{ProjectDir.yaml_cpp}/bin/" .. outputdir .. "/yaml-cpp", EngineOutputDir .. "/SDK/Native", { "yaml-cpp.lib", "yaml-cpp.pdb" }),
		sync_folder("%{ProjectDir.ScriptCore}/bin/" .. outputdir, EngineOutputDir .. "/SDK/Managed", nil, mirror),
		sync_folder("%{IncludeDir.Stulu}", EngineOutputDir .. "/SDK/Stulu", headers, mirror),
		sync_folder("%{IncludeDir.spdlog}", EngineOutputDir .. "/SDK/spdlog", headers, mirror),
		sync_folder("%{IncludeDir.ImGui}", EngineOutputDir .. "/SDK/ImGui", headers, mirror),
		sync_folder("%{IncludeDir.glm}/glm", EngineOutputDir .. "/SDK/glm/glm", headers, mirror),
		sync_folder("%{IncludeDir.yaml_cpp}", EngineOutputDir .. "/SDK/yaml-cpp", headers, mirror),
		sync_folder("%{IncludeDir.entt}", EngineOutputDir .. "/SDK/entt", headers, mirror),
		sync_folder("%{IncludeDir.magic_enum}", EngineOutputDir .. "/SDK/magic_enum", headers, mirror),
	}
	
	
	filter "system:windows"
		systemversion "latest"
		defines
		{
			"GLFW_INCLUDE_NONE"
		}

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
