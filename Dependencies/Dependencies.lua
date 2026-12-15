if InstallDir == nil or InstallDir == '' then
	InstallDir = "%{wks.location}";
end

outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"
BuildDir = "%{InstallDir}/Engine/Build/%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"
EngineOutputDir = BuildDir .. "/Editor"
Dependencies = "%{InstallDir}/Dependencies"

ProjectDir = {}
ProjectDir["Stulu"] = "%{InstallDir}/Engine/Stulu"
ProjectDir["Editor"] = "%{InstallDir}/Engine/Editor"
ProjectDir["Vulkan"] = "%{InstallDir}/Engine/Legacy/Vulkan"
ProjectDir["Launcher"] = "%{InstallDir}/Engine/Legacy/Launcher"
ProjectDir["ScriptCore"] = "%{InstallDir}/Engine/ScriptCore"
ProjectDir["DebugProject"] = "%{InstallDir}/Projects/DebugProject"
ProjectDir["PhysX"] = "%{Dependencies}/PhysX/"
ProjectDir["mono"] = os.getenv("MONO_PATH")
ProjectDir["VulkanSDK"] = os.getenv("VULKAN_SDK")
ProjectDir["glslang"] = "%{Dependencies}/glslang-xs/"
ProjectDir["yaml_cpp"] = "%{Dependencies}/yaml-cpp/"

LibraryDir = {}
LibraryDir["mono"] = "%{ProjectDir.mono}/lib"
LibraryDir["Vulkan"] = "%{ProjectDir.VulkanSDK}/Lib"

Library = {}
Library["OpenGL"] = "opengl32.lib"
Library["Vulkan"] = "vulkan-1.lib"
Library["VulkanLayerUtils"] = "VkLayer_utils.lib"
Library["mono"] = "libmono-static-sgen.lib"
Library["yaml_cpp"] = "yaml-cpp.lib"

IncludeDir = {}
IncludeDir["Stulu"] = "%{ProjectDir.Stulu}/src"
IncludeDir["spdlog"] = "%{Dependencies}/spdlog/include"
IncludeDir["GLFW"] = "%{Dependencies}/GLFW/include"
IncludeDir["Glad"] = "%{Dependencies}/Glad/include"
IncludeDir["ImGui"] = "%{Dependencies}/imgui/Source"
IncludeDir["ImGuizmo"] = "%{Dependencies}/ImGuizmo"
IncludeDir["assimp"] = "%{Dependencies}/assimp/include"
IncludeDir["magic_enum"] = "%{Dependencies}/magic_enum"
IncludeDir["glm"] = "%{Dependencies}/glm"
IncludeDir["yaml_cpp"] = "%{Dependencies}/yaml-cpp/include"
IncludeDir["stb_image"] = "%{Dependencies}/stb_image"
IncludeDir["noise"] = "%{Dependencies}/ReputelessPerlinNoise"
IncludeDir["entt"] = "%{Dependencies}/entt"
IncludeDir["premake"] = "%{Dependencies}/premake-core-static-lib/include"
IncludeDir["Vulkan"] = "%{ProjectDir.VulkanSDK}/Include"
IncludeDir["PhysX"] = "%{ProjectDir.PhysX}/include"
IncludeDir["mono"] = "%{ProjectDir.mono}/include/mono-2.0"
IncludeDir["glslang"] = "%{ProjectDir.glslang}"
