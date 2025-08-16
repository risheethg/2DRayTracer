workspace "2DRayTracer"
    architecture "x64"
    startproject "2DRayTracer"

    configurations 
    {
        "Debug", 
        "Release"
    }

    filter "system:macosx"
        architecture "arm64"
    filter {}

    outputdir = "%{cfg.buildcgf}-%{cfg.system}-%{cfg.architecture}"

    IncludeDir = {}
    IncludeDir["GLFW"] = "2DRayTracer/vendor/GLFW/include"
    IncludeDir["Glad"] = "2DRayTracer/vendor/Glad/include"
    IncludeDir["glm"]  = "2DRayTracer/vendor/glm"

    include "2DRayTracer/vendor/Glad"

    filter "system:windows"
        include "2DRayTracer/vendor/GLFW"
    filter {}

    -- Main Project
    project "2DRayTracer"
        location "2DRayTracer"
        kind "ConsoleApp"
        language "C++"
        cppdialect "C++20"
        staticruntime "Off"

        targetdir("bin/" ..outputdir.. "/%{prj.name}")
        objdir("/bin-int" ..outputdir.. "%{prj.name}")

        files 
        {
            "%{prj.name}/src/**.h",
            "%{prj.name}/src/**.cpp",
            "%{prj.name}/vendor/glm/glm/*.hpp",
            "%{prj.name}/vendor/glm/glm/*.inl"
        }

        includedirs
        {
            "%{prj.name}/src",
            "%{prj.name}/src/Game",
            "%{prj.name}/vendor/spdlog/include",
            "%{IncludeDir.GLFW}",
            "%{IncludeDir.Glad}",
            "%{IncludeDir.glm}"
        }
        
        links 
        {
            "Glad",
            "GLFW"
        }
        
        defines 
        {
            "GLFW_INCLUDE_NONE",
            "ENGINE_ENABLE_ASSERTS"
        }
        
        ------------------------------------------------------------
        --Windows Specific 
        filter "system:windows"
            systemversion "latest"
            defines { "_CRT_SECURE_NO_WARNINGS" }
            includedirs { "%{IncludeDir.GLFW}" }

            -- PCH (Windows style)
            pchheader "pch.h"
            pchsource "2DRayTracer/src/Application/pch.cpp"

        filter { "system:windows", "configurations:Debug" }
            defines "RT_DEBUG"
            buildoptions "/MDd"
            symbols "On"

         filter { "system:windows", "configurations:Release" }
            defines "RT_RELEASE"
            buildoptions "/MD"
            optimize "On"
        
        ------------------------------------------------------------
        --MacOS Specific
        filter "system:macosx"
            kind "WindowedApp"

            -- PCH (macOS style)
            pchheader "src/Application/pch.h"
            pchsource "src/Application/pch.cpp"

            includedirs {
                "%{prj.name}/vendor/Glad/include",
                "/opt/homebrew/Cellar/glfw/3.4/include"
            }
            libdirs { "/opt/homebrew/Cellar/glfw/3.4/lib" }

            links {
                "Cocoa.framework",
                "IOKit.framework",
                "OpenGL.framework",
                "CoreVideo.framework"
            }

            xcodebuildsettings { 
                GENERATE_INFOPLIST_FILE = "YES" 
            }

        filter { "system:macosx", "configurations:Debug" }
            defines "RT_DEBUG"
            runtime "Debug"
            symbols "On"

        filter { "system:macosx", "configurations:Release" }
            defines "RT_RELEASE"
            runtime "Release"
workspace "2DRayTracer"
    architecture "x64"
    startproject "2DRayTracer"

    configurations 
    {
        "Debug", 
        "Release"
    }

    filter "system:macosx"
        architecture "arm64"
    filter {}

    outputdir = "%{cfg.buildcgf}-%{cfg.system}-%{cfg.architecture}"

    IncludeDir = {}
    IncludeDir["GLFW"] = "2DRayTracer/vendor/GLFW/include"
    IncludeDir["Glad"] = "2DRayTracer/vendor/Glad/include"
    IncludeDir["glm"]  = "2DRayTracer/vendor/glm"

    include "2DRayTracer/vendor/Glad"

    filter "system:windows"
        include "2DRayTracer/vendor/GLFW"
    filter {}

    -- Main Project
    project "2DRayTracer"
        location "2DRayTracer"
        kind "ConsoleApp"
        language "C++"
        cppdialect "C++20"
        staticruntime "Off"

        targetdir("bin/" ..outputdir.. "/%{prj.name}")
        objdir("/bin-int" ..outputdir.. "%{prj.name}")

        files 
        {
            "%{prj.name}/src/**.h",
            "%{prj.name}/src/**.cpp",
            "%{prj.name}/vendor/glm/glm/*.hpp",
            "%{prj.name}/vendor/glm/glm/*.inl"
        }

        includedirs
        {
            "%{prj.name}/src",
            "%{prj.name}/src/Game",
            "%{prj.name}/vendor/spdlog/include",
            "%{IncludeDir.GLFW}",
            "%{IncludeDir.Glad}",
            "%{IncludeDir.glm}"
        }
        
        links 
        {
            "Glad",
            "GLFW"
        }
        
        defines 
        {
            "GLFW_INCLUDE_NONE",
            "ENGINE_ENABLE_ASSERTS"
        }
        
        ------------------------------------------------------------
        --Windows Specific 
        filter "system:windows"
            systemversion "latest"
            defines { "_CRT_SECURE_NO_WARNINGS" }
            includedirs { "%{IncludeDir.GLFW}" }

            -- PCH (Windows style)
            pchheader "pch.h"
            pchsource "2DRayTracer/src/Application/pch.cpp"

        filter { "system:windows", "configurations:Debug" }
            defines "RT_DEBUG"
            buildoptions "/MDd"
            symbols "On"

         filter { "system:windows", "configurations:Release" }
            defines "RT_RELEASE"
            buildoptions "/MD"
            optimize "On"
        
        ------------------------------------------------------------
        --MacOS Specific
        filter "system:macosx"
            kind "WindowedApp"

            -- PCH (macOS style)
            pchheader "src/Application/pch.h"
            pchsource "src/Application/pch.cpp"

            includedirs {
                "%{prj.name}/vendor/Glad/include",
                "/opt/homebrew/Cellar/glfw/3.4/include"
            }
            libdirs { "/opt/homebrew/Cellar/glfw/3.4/lib" }

            links {
                "Cocoa.framework",
                "IOKit.framework",
                "OpenGL.framework",
                "CoreVideo.framework"
            }

            xcodebuildsettings { 
                GENERATE_INFOPLIST_FILE = "YES" 
            }

        filter { "system:macosx", "configurations:Debug" }
            defines "RT_DEBUG"
            runtime "Debug"
            symbols "On"

        filter { "system:macosx", "configurations:Release" }
            defines "RT_RELEASE"
            runtime "Release"
            optimize "On"