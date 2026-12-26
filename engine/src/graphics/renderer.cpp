#include <engine/graphics/renderer.hpp>
#include <engine/platform/window.hpp>

int RenderEngine::drawBackground(SDL_Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    SDL_RenderClear(renderer);
    return 0;
}

int RenderEngine::drawRect(float x, float y, float width, float height, SDL_Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    SDL_FRect rect = {x, y, width, height};
    SDL_RenderFillRect(renderer, &rect);
    return 0;
}

void RenderEngine::render() {
    m_engine->entityManager.forEach([&](Entity& entity) {
        if (entity.render && entity.active){
            if (entity.mWidth && entity.mHeight){
                drawRect(
                    static_cast<float>(entity.x),
                    static_cast<float>(entity.y),
                    entity.mWidth, entity.mHeight,
                    entity.color
                );
            }
        }
    });

    SDL_RenderPresent(renderer);
}


bool RenderEngine::Init(Engine* engine) {
    window = nullptr;
    renderer = nullptr;
    m_engine = engine;

    if (windowInit(engine, &window, &renderer, "SunShine", 1280, 720) != 0) {
        return false;
    }

    return true;
}

void RenderEngine::Shutdown() {
    SDL_DestroyWindow(window);
}
