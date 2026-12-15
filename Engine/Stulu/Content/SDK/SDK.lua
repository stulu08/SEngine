SdkLibraryDir = {}
SdkLibraryDir["StuluNative"] = "%{SdkDir}/Native/"
SdkLibraryDir["StuluManaged"] = "%{SdkDir}/Managed/"
SdkLibraryDir["yaml_cpp"] = "%{SdkDir}/Lib"

SdkLibrary = {}
SdkLibrary["Stulu"] = "Stulu.lib"
SdkLibrary["yaml_cpp"] = "yaml-cpp.lib"
SdkLibrary["StuluDynamic"] = "Stulu.dll"

SdkIncludeDir = {}
SdkIncludeDir["Stulu"] = "%{SdkDir}/Stulu"
SdkIncludeDir["spdlog"] = "%{SdkDir}/spdlog"
SdkIncludeDir["ImGui"] = "%{SdkDir}/imgui"
SdkIncludeDir["glm"] = "%{SdkDir}/glm"
SdkIncludeDir["yaml_cpp"] = "%{SdkDir}/yaml-cpp"
SdkIncludeDir["entt"] = "%{SdkDir}/entt"
