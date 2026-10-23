#pragma once

// Global
#include <SDL3/SDL.h>
#include <iostream>
#include <string>
#include <unordered_map>
#include <functional>
#include <vector>
#include <sstream>
#include <iterator>
#include <memory>
#include <cmath>
#include <cstdint>

// Platform Detection
#if defined(_WIN32) || defined(_WIN64)
    #define SUNSHINE_WINDOWS
    #include <engine/window.hpp>
#elif defined(__EMSCRIPTEN__)
    #define SUNSHINE_WEB
    // Web-specific headers if needed
#else
    #define SUNSHINE_POSIX
    #include <engine/linux.hpp>
#endif

// scene
#include <engine/scene/scene.hpp>
//  #include <engine/scene/entity.hpp>

// graphics
#include <engine/graphics/renderer.hpp>

// platform
#include <engine/platform/window.hpp>

// core
#include <engine/core/time.hpp>
#include <engine/core/logger.hpp>
#include <engine/core/commands.hpp>
#include <engine/core/engine.hpp>