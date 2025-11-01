workspace "2DRayTracer"
    architecture "x86_64" -- Use x86_64 for better cross-platform token
    startproject "Sandbox"

    configurations
    {
        "Debug",
        "Release"
    }

    -- Set architecture for macOS arm64
    filter "system:macosx"
        architecture "arm64"
    filter {}

    outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

    -- Include Directories Table
    IncludeDir = {}
    IncludeDir["GLFW"] = "2DRayTracer/vendor/GLFW/include"
    IncludeDir["Glad"] = "2DRayTracer/vendor/Glad/include"
    IncludeDir["glm"]  = "2DRayTracer/vendor/glm"
    IncludeDir["ImGui"]  = "2DRayTracer/vendor/imgui"
    IncludeDir["spdlog"] = "2DRayTracer/vendor/spdlog/include"

    -- Include vendor projects
    include "2DRayTracer/vendor/Glad"
    -- For Windows, we include the GLFW project to build it from source
    filter "system:windows"
        include "2DRayTracer/vendor/GLFW"
    filter {}

-- Core Engine Project
project "2DRayTracer"
    location "2DRayTracer"
    kind "SharedLib"
    language "C++"
    cppdialect "C++20"
    staticruntime "Off"

    targetdir ("bin/" .. outputdir .. "/%{prj.name}")
    objdir ("bin-int/" .. outputdir .. "/%{prj.name}")

    files
    {
       "%{prj.name}/src/**.h",
            "%{prj.name}/src/**.cpp",
            "%{prj.name}/Application/**.h",
            "%{prj.name}/Application/**.cpp",
            "%{prj.name}/vendor/glm/glm/*.hpp",
            "%{prj.name}/vendor/glm/glm/*.inl",
            "%{prj.name}/vendor/imgui/*.cpp",
            "%{prj.name}/vendor/imgui/backends/imgui_impl_glfw.cpp",
            "%{prj.name}/vendor/imgui/backends/imgui_impl_opengl3.cpp"
}

    removefiles {
        "%{prj.name}/vendor/imgui/examples/**.h",
        "%{prj.name}/vendor/imgui/examples/**.cpp"
    }

    includedirs
    {
        "%{prj.name}/src",
        "%{IncludeDir.spdlog}",
        "%{IncludeDir.GLFW}",
        "%{Include_Glfw}", -- From the included GLFW project if available
        "%{IncludeDir.Glad}",
        "%{IncludeDir.glm}",
        "%{IncludeDir.ImGui}"
    }

    links
    {
        "Glad",
        "GLFW" -- This will link correctly on Windows due to the included project
    }

    defines
    {
        "BUILD_DLL", -- For exporting symbols from the DLL on Windows
        "GLFW_INCLUDE_NONE",
        "ENABLE_ASSERTS"
    }

    -- Windows-specific settings
    filter "system:windows"
        systemversion "latest"
        defines { "_CRT_SECURE_NO_WARNINGS" }
        
        pchheader "pch.h"
        pchsource "2DRayTracer/src/Application/pch.cpp"

        postbuildcommands
        {
            -- Copy the DLL to the Sandbox executable directory
            ("{COPY} \"%{cfg.buildtarget.abspath}\" \"../bin/" .. outputdir .. "/Sandbox/\"")
        }

    filter { "system:windows", "configurations:Debug" }
        defines "RT_DEBUG"
        runtime "Debug"
        symbols "On"

    filter { "system:windows", "configurations:Release" }
        defines "RT_RELEASE"
        runtime "Release"
        optimize "On"

    -- macOS-specific settings
    filter "system:macosx"

        -- PCH (macOS style)
        pchheader "src/Application/pch.h"
        pchsource "src/Application/pch.cpp"
        includedirs {
                "%{prj.name}/vendor/imgui",
                "%{prj.name}/vendor/Glad/include",
                "/opt/homebrew/Cellar/glfw/3.4/include",
                "/opt/homebrew/include"
            }
            sysincludedirs { "/opt/homebrew/include" } 
            buildoptions { "-I/opt/homebrew/include" }
            
            libdirs { "/opt/homebrew/lib" }

            links {
                "Cocoa.framework",
                "IOKit.framework",
                "OpenGL.framework",
                "CoreVideo.framework",
                "spdlog",   -- link spdlog
                "fmt" 
            }


            xcodebuildsettings { 
                GENERATE_INFOPLIST_FILE = "YES",
                HEADER_SEARCH_PATHS    = "$(inherited) /opt/homebrew/include",
                USER_HEADER_SEARCH_PATHS = "$(inherited) src src/Application vendor/GLFW/include vendor/glm vendor/Glad/include vendor/imgui",
                LIBRARY_SEARCH_PATHS   = "$(inherited) /opt/homebrew/lib",
                ALWAYS_SEARCH_USER_PATHS = "NO"
            }

        filter { "system:macosx", "configurations:Debug" }
            defines "RT_DEBUG"
            runtime "Debug"
            symbols "On"

        filter { "system:macosx", "configurations:Release" }
            defines "RT_RELEASE"
            runtime "Release"
            optimize "On"


-- Sandbox Application Project
project "Sandbox"
    location "Sandbox"
    kind "ConsoleApp" -- Will be overridden for macOS
    language "C++"
    cppdialect "C++20"
    staticruntime "Off"

    targetdir ("bin/" .. outputdir .. "/%{prj.name}")
    objdir ("bin-int/" .. outputdir .. "/%{prj.name}")

    files
    {
        "%{prj.name}/src/**.h",
        "%{prj.name}/src/**.cpp"
    }

    includedirs 
        {
            "%{prj.name}/src",
            "%{IncludeDir.spdlog}",
            "%{wks.location}/Core/src", 
            "%{IncludeDir.GLFW}",
            "%{IncludeDir.Glad}",
            "%{IncludeDir.glm}",
            "%{IncludeDir.ImGui}",
            "%{wks.location}/2DRayTracer/src" 
        }

    links
    {
        "2DRayTracer"
    }

    -- Windows-specific settings
    filter "system:windows"
        systemversion "latest"
        defines { "_CRT_SECURE_NO_WARNINGS" }

    filter { "system:windows", "configurations:Debug" }
        defines "RT_DEBUG"
        runtime "Debug"
        symbols "On"

    filter { "system:windows", "configurations:Release" }
        defines "RT_RELEASE"
        runtime "Release"
        optimize "On"

    -- macOS-specific settings
    filter "system:macosx"
        kind "WindowedApp" -- Creates a .app bundle

        libdirs { "/opt/homebrew/lib" }

            links {
                "Cocoa.framework",
                "IOKit.framework",
                "OpenGL.framework",
                "CoreVideo.framework",
                "spdlog",   -- link spdlog
                "fmt" 
            }
        
        -- CRITICAL: Set the RPATH for the executable
        linkoptions { "-rpath @executable_path/../Frameworks" }
        xcodebuildsettings { 
            GENERATE_INFOPLIST_FILE = "YES",
            -- This line now includes ALL necessary vendor paths
            HEADER_SEARCH_PATHS    = "$(inherited) ../2DRayTracer/vendor/spdlog/include ../2DRayTracer/vendor/Glad/include ../2DRayTracer/vendor/GLFW/include ../2DRayTracer/vendor/glm ../2DRayTracer/vendor/imgui ../2DRayTracer/src",
            USER_HEADER_SEARCH_PATHS = "$(inherited) ../2DRayTracer/src src",
            LIBRARY_SEARCH_PATHS   = "$(inherited) /opt/homebrew/lib",
            ALWAYS_SEARCH_USER_PATHS = "NO"
     }

    filter { "system:macosx", "configurations:Debug" }
        defines "RT_DEBUG"
        runtime "Debug"
        symbols "On"

    filter { "system:macosx", "configurations:Release" }
        defines "RT_RELEASE"
        runtime "Release"
        optimize "On"