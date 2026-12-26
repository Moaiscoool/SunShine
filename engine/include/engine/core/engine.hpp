#pragma once
#include <SDL3/SDL.h>
#include <engine/scene/scene.hpp>
#include <engine/core/logger.hpp>
#include <engine/graphics/renderer.hpp>
#include <engine/scene/entity.hpp>

#if defined(__EMSCRIPTEN__)
#include <emscripten.h>
#endif

void registerScenes(Engine* engine);
void registerEntities(Engine* engine);

class Engine {
    private:
        bool active = false;
        bool shutdown = false;
        int targetframerate = 60;
        int num_keys;
        SDL_Event event;

        float x = 0;
        float y = 0;

    public:
        ConsoleEngine console;
        RenderEngine renderEngine;
        SceneManager sceneManager;
        EntityManager entityManager;

        const bool *keystate = SDL_GetKeyboardState(&num_keys); 

        bool Init();
        void Update();
        void Shutdown();
        void Quit();

        void Frame();
};