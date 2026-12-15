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
	
	prebuildcommands {
		"{RMDIR} \"%{ProjectDir.Stulu}/Result\"",
		
		"{MKDIR} \"%{ProjectDir.Stulu}/Result/Data\"",
		"{MKDIR} \"%{ProjectDir.Stulu}/Result/SDK\"",
		"{MKDIR} \"%{ProjectDir.Stulu}/Result/Data/mono\"",
		"{MKDIR} \"%{ProjectDir.Stulu}/Result/Data/PhysX\"",
		"{MKDIR} \"%{ProjectDir.Stulu}/Result/Data/Stulu/Shader\"",
		"{MKDIR} \"%{ProjectDir.Stulu}/Result/Data/Stulu/Managed/\"",
	}

	postbuildcommands {
		-- merge content
		"{COPYDIR} \"%{ProjectDir.Stulu}/Content\" \"%{ProjectDir.Stulu}/Result\"",
		-- copy mono
		"{COPYDIR} \"%{ProjectDir.mono}/etc\" \"%{ProjectDir.Stulu}/Result/Data/mono/etc\"",
		"{COPYDIR} \"%{ProjectDir.mono}/lib/\" \"%{ProjectDir.Stulu}/Result/Data/mono/lib/\"",
		-- copy shaders
		"{COPYDIR} \"%{ProjectDir.Stulu}/src/Shader\" \"%{ProjectDir.Stulu}/Result/Data/Stulu/Shader\"",
		-- copy managed binaries
		"{COPYDIR} \"%{ProjectDir.ScriptCore}/bin/".. outputdir .."\" \"%{ProjectDir.Stulu}/Result/Data/Stulu/Managed/\"",
		-- copy Physx binaries
		"{COPYDIR} \"%{physxDir}/loader/" .. outputdir .. "\" \"%{ProjectDir.Stulu}/Result/Data/PhysX\"",
		-- copy shared libraries
		"{COPYDIR} \"%{ProjectDir.yaml_cpp}/bin/".. outputdir .."/yaml-cpp\" \"%{cfg.targetdir}\"",
		
		-- create sdk
		-- copy native binaries
		"{COPYDIR} \"%{cfg.targetdir}\" \"%{ProjectDir.Stulu}/Result/SDK/Native/\"",
		-- copy managed binaries
		"{COPYDIR} \"%{ProjectDir.ScriptCore}/bin/".. outputdir .."\" \"%{ProjectDir.Stulu}/Result/SDK/Managed/\"",
		-- copy sdk file
		"{COPYFILE} \"%{ProjectDir.Stulu}/SDK.lua\" \"%{ProjectDir.Stulu}/Result/SDK/SDK.lua\"",
		-- copy include
		"{COPYDIR} \"%{IncludeDir.Stulu}\" \"%{ProjectDir.Stulu}/Result/SDK/Stulu\"",
		"{COPYDIR} \"%{IncludeDir.spdlog}\" \"%{ProjectDir.Stulu}/Result/SDK/spdlog\"",
		"{COPYDIR} \"%{IncludeDir.ImGui}\" \"%{ProjectDir.Stulu}/Result/SDK/ImGui\"",
		"{COPYDIR} \"%{IncludeDir.glm}\" \"%{ProjectDir.Stulu}/Result/SDK/glm\"",
		"{COPYDIR} \"%{IncludeDir.yaml_cpp}\" \"%{ProjectDir.Stulu}/Result/SDK/yaml-cpp\"",
		"{COPYDIR} \"%{IncludeDir.entt}\" \"%{ProjectDir.Stulu}/Result/SDK/entt\"",
		"{COPYDIR} \"%{IncludeDir.magic_enum}\" \"%{ProjectDir.Stulu}/Result/SDK/magic_enum\"",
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
