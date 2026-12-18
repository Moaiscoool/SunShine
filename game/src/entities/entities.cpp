#include <game/entities/entities.hpp>

void registerEntities(Engine* engine) {
    engine->entityManager.registerType(std::make_unique<Player>());
}