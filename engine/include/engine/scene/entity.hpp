#pragma once
#include <engine/engine.hpp>

struct EntityId {
    std::uint32_t index;
    std::uint32_t generation;
};

class Entity {
    public:
        EntityId id;
};

class EntityManager {
    public:
        Entity& create(const std::string& id);
        void destroy(EntityId id);
        Entity* get(EntityId id);

        void update(float dt);
        void forEach(const std::function<void(Entity&)>& fn);

    private:
        std::vector<Entity> entities;
        EntityId currentId = {0, 0};
};