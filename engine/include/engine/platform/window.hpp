#pragma once
#include <SDL3/SDL.h>
#include <engine/core/engine.hpp>

int windowInit(Engine* engine, SDL_Window** window, SDL_Renderer** renderer, const char* windowName, int width, int height);

