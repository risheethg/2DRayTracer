#pragma once

/// DLL Export Import Macro Definitions
#if defined (_MSC_VER)
	#ifdef BUILD_DLL 
		#define RT_API __declspec(dllexport)
	#else
		#define RT_API __declspec(dllimport)
	#endif
#elif defined (__APPLE__)
	#ifdef BUILD_DLL
		#define RT_API __attribute__((visibility("default")))
	#else
		#define RT_API
	#endif
#endif
