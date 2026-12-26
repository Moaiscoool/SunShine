#include <game/entities/player.hpp>
#include <engine/engine.hpp>
#include <cmath>

void Player::Update(float dt){
    float dx = 0.0f, dy = 0.0f;
    if (m_engine->keystate[SDL_SCANCODE_W]) dy -= 1.0f;
    if (m_engine->keystate[SDL_SCANCODE_S]) dy += 1.0f;
    if (m_engine->keystate[SDL_SCANCODE_A]) dx -= 1.0f;
    if (m_engine->keystate[SDL_SCANCODE_D]) dx += 1.0f;

    float len = std::sqrt(dx * dx + dy * dy);
    if (len > 0.0f) { dx /= len; dy /= len; }

    const float speed = 200.0f;
    x += dx * speed * deltaTime;
    y += dy * speed * deltaTime;
}