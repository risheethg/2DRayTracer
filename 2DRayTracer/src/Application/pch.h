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

#include <iostream>
#include <memory>
#include <utility>
#include <algorithm>
#include <functional>


#include <string>
#include <sstream>
#include <fstream>
#include <math.h>
#include <vector>
#include <unordered_map>
#include <unordered_set>

#include <chrono>
#include <thread>
#include <random>
#include <ctime>
#include <cstdint>

#include "glad/glad.h"
#include "GLFW/glfw3.h"

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"

#include "Core/Log.h"

//using point3 = glm::dvec3;
//using vec3 = glm::dvec3;

using point2 = glm::dvec2;
using vec2 = glm::dvec2;

