#include <game/game.hpp>

bool TestScene::Init(Engine* engine){
    if(!engine){
        return false;
    }
    m_engine = engine;
    m_engine->console.InfoLog("Succesfuly Loaded " + id + " Scene!");

    playerId = m_engine->entityManager.create("player", m_engine);
    if (!playerId.valid()) {
        m_engine->console.ErrorLog("TestScene failed to spawn player");
        return false;
    }
    m_engine->console.InfoLog("TestScene spawned player!");
    return true;
}

void TestScene::Update(){
    m_engine->console.InfoLog("TestScene Update!");
}

void TestScene::Shutdown(){
    if (m_engine && playerId.valid()) {
        m_engine->entityManager.destroy(playerId);
        playerId = EntityId{};
    }
}
