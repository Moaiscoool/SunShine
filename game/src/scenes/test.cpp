#include <game/game.hpp>

bool TestScene::Init(Engine* engine) {
    if (!Scene::Init(engine)) {
        return false;
    }

    playerId = m_engine->entityManager.create("player", m_engine);
    if (!playerId.valid()) {
        m_engine->console.ErrorLog("TestScene failed to spawn player");
        return false;
    }

    if (Entity* player = m_engine->entityManager.get(playerId)) {
        player->render = true;
        player->x = 100;
        player->y = 100;
    }

    return true;
}

void TestScene::Update(){
    
}

void TestScene::Shutdown(){
    if (m_engine && playerId.valid()) {
        m_engine->entityManager.destroy(playerId);
        playerId = EntityId{};
    }
}
