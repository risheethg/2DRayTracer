workspace "2DRayTracer"
    architecture "x64"
    startproject "Sandbox"
    kind "StaticLib"

    configurations 
    {
        "Debug", 
        "Release"
    }

    filter "system:macosx"
        architecture "arm64"
    filter {}

    outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

    IncludeDir = {}
    IncludeDir["GLFW"] = "2DRayTracer/vendor/GLFW/include"
    IncludeDir["Glad"] = "2DRayTracer/vendor/Glad/include"
    IncludeDir["glm"]  = "2DRayTracer/vendor/glm"
    IncludeDir["ImGui"]  = "2DRayTracer/vendor/imgui"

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
        objdir("bin-int" ..outputdir.. "%{prj.name}")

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

        includedirs
        {
            "%{prj.name}/src",
            "%{prj.name}/src/Game",
            "%{prj.name}/vendor/spdlog/include",
            "%{IncludeDir.GLFW}",
            "%{IncludeDir.Glad}",
            "%{IncludeDir.glm}",
            "%{IncludeDir.ImGui}"
        }
        
        links 
        {
            "Glad",
            "GLFW",
        }
        
        defines 
        {
            "ENABLE_ASSERTS",
            "GLFW_INCLUDE_NONE"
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

           -- include "2DRayTracer/vendor/imgui"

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
                USER_HEADER_SEARCH_PATHS = "$(inherited) src src/Game vendor/GLFW/include vendor/glm vendor/Glad/include vendor/imgui",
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

        project "Sandbox"
            architecture "x64"
            kind "ConsoleApp"
            language "C++"
            cppdialect "C++20"
            staticruntime "Off"

            targetdir("bin/" ..outputdir.. "/%{prj.name}")
            objdir("bin-int" ..outputdir.. "%{prj.name}")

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

            links 
            {
                "2DRayTracer"
            }
            
            includedirs 
            {
                "C:/Dev/2DRayTracer/2DRayTracer/src/Application"
            }

            defines 
            {
                "ENABLE_ASSERTS",
                "GLFW_INCLUDE_NONE"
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

                libdirs { "/opt/homebrew/lib" }

                links {
                    "2DRayTracer" 
                }

                xcodebuildsettings { 
                    GENERATE_INFOPLIST_FILE = "YES",
                    HEADER_SEARCH_PATHS    = "$(inherited) /opt/homebrew/include",
                    USER_HEADER_SEARCH_PATHS = "$(inherited) src src/Game vendor/GLFW/include vendor/glm vendor/Glad/include vendor/imgui",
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

