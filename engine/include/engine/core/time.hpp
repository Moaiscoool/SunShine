#pragma once
#include <SDL3/SDL.h>

inline double deltaTime = 0.0;
inline Uint64 previousCounter = SDL_GetPerformanceCounter();
inline const Uint64 performanceFrequency = SDL_GetPerformanceFrequency();

void updateDeltaTime();