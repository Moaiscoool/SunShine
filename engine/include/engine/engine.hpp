#pragma once

// Public API for games and other programs using SunShine.
// Engine source files should not include this.

#include <engine/core/engine.hpp>
#include <engine/core/logger.hpp>
#include <engine/core/time.hpp>
#include <engine/graphics/renderer.hpp>
#include <engine/scene/entity.hpp>
#include <engine/scene/scene.hpp>

#if defined(__EMSCRIPTEN__)
    #define SUNSHINE_WEB
#endif