workspace "2DRayTracer"
    architecture "x64"

    configurations
    {
        "Debug",
        "Release"
    }

    outputdir = "%{cfg.buildcfg}-%{cfg.architecture}"

    IncludeDir = {}
    IncludeDir["GLFW"] = "2DRayTracer/vendor/GLFW/include"
    IncludeDir["Glad"] = "2DRayTracer/vendor/Glad/include"
    IncludeDir["glm"] = "2DRayTracer/vendor/glm"
    
    include "2DRayTracer/vendor/Glad"
    include "2DRayTracer/vendor/GLFW"

    project "2DRayTracer"
        location "2DRayTracer"
        kind "ConsoleApp"
        language "C++"
        cppdialect "C++20"

        targetdir("bin/" ..outputdir.. "%{prj.name}")
        objdir("bin-int/" ..outputdir.. "%{prj.name}")

        pchheader "pch.h"
        pchsource  "2DRayTracer/src/Application/pch.cpp"

        links 
        {
            "GLFW",
            "Glad"
        }

        files 
        {
            "%{prj.name}/src/**.h",
            "%{prj.name}/src/**.cpp",
            "%{prj.name}/vendor/glm/glm/*.hpp",
            "%{prj.name}/vendor/glm/glm/*.inl"
        }
        
        defines 
        {
            "GLFW_INCLUDE_NONE",
            "_CRT_SECURE_NO_WARNINGS",
            "ENGINE_ENABLE_ASSERTS"
        }

        includedirs
        {
            "%{prj.name}/src",
            "%{prj.name}/src/Game",
            "%{prj.name}/vendor/spdlog/include",
            "%{IncludeDir.GLFW}",
            "%{IncludeDir.Glad}",
            "%{IncludeDir.glm}",
        }

        filter "configurations:Debug"
            defines "RT_DEBUG"
            buildoptions "/MDd"
            symbols "On"
        
        filter "configurations:Release"
            defines "RT_RELEASE"
            buildoptions "/MD"
            optimize "On"