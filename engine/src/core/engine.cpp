#include <engine/core/engine.hpp>
#include <engine/core/commands.hpp>
#include <engine/core/time.hpp>
#include <cmath>

bool Engine::Init(){

    console.Init(this);
    sceneManager.Init(this);
    registerCommands(this);
    registerScenes(this);
    registerEntities(this);

    if (!renderEngine.Init(this)) {
        return false;
    }

    active = true;

    return true;
}

void Engine::Update(){
    #if defined(__EMSCRIPTEN__)
        emscripten_set_main_loop_arg(
            [](void* arg){ static_cast<Engine*>(arg)->Frame(); },
            this, 0, true);
    #else
        while(active){
            Frame();
            SDL_Delay(1000 / targetframerate);
        }
        Shutdown();
    #endif
}

void Engine::Frame(){
    while(SDL_PollEvent(&event)){
        if (event.type == SDL_EVENT_QUIT) active = false;
    }

    #if defined(__EMSCRIPTEN__)
        static bool vsyncSet = false;
        if (!vsyncSet){
            renderEngine.enableVSync();
            vsyncSet = true;
        }
    #endif

    updateDeltaTime();
    
    if (sceneManager.CurrentScene) {
        sceneManager.CurrentScene->Update();
    }

    console.UpdateConsoleInput();
    entityManager.update(deltaTime);
        
    renderEngine.drawBackground(Silver);
    renderEngine.render();

    if (keystate[SDL_SCANCODE_ESCAPE]) {
        active = false;
    }


    #if defined(__EMSCRIPTEN__)
        if (!active) {
            emscripten_cancel_main_loop();
            Shutdown();
        }
    #endif
}

void Engine::Shutdown(){
    shutdown = true;
    active = false;
    console.Shutdown();
    renderEngine.Shutdown();
    SDL_Quit();
}

void Engine::Quit(){
    active = false;
}