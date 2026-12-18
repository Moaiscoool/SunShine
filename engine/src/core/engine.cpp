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
    renderEngine.drawRect(x, y, 50.0f, 50.0f, {0, 50, 50, 255});
    renderEngine.render();

        
    float dx = 0.0f, dy = 0.0f;
    if (keystate[SDL_SCANCODE_W]) dy -= 1.0f;
    if (keystate[SDL_SCANCODE_S]) dy += 1.0f;
    if (keystate[SDL_SCANCODE_A]) dx -= 1.0f;
    if (keystate[SDL_SCANCODE_D]) dx += 1.0f;

    float len = std::sqrt(dx * dx + dy * dy);
    if (len > 0.0f) { dx /= len; dy /= len; }

    const float speed = 200.0f;
    x += dx * speed * deltaTime;
    y += dy * speed * deltaTime;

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