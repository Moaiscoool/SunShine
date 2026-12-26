#pragma once
#include <engine/graphics/renderer.hpp>
#include <engine/scene/properties.hpp>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

class Engine;

struct EntityId {
    static constexpr std::uint32_t kInvalidIndex = 0xFFFFFFFFu;

    std::uint32_t index = kInvalidIndex;
    std::uint32_t generation = 0;

    bool valid() const { return index != kInvalidIndex; }
};

class Entity {
    public:
        virtual ~Entity() = default;

        virtual std::unique_ptr<Entity> clone() const = 0;

        virtual bool Init(Engine* engine);
        virtual void Update(float dt);
        virtual void Shutdown();

        bool active = true;
        bool render = false;
        double x = 0;
        double y = 0;

        // model def shit and stuff
        SDL_Color color = Red;
        float mWidth = 1;
        float mHeight = 1;

        Engine* m_engine = nullptr;
        std::string id = "base";

        Properties properties;
};

class EntityManager {
    public:
        bool registerType(std::unique_ptr<Entity> prototype);

        Properties entitiesProperties;

        EntityId create(const std::string& type, Engine* engine);

        void destroy(EntityId id);
        Entity* get(EntityId id);

        void update(float dt);
        void forEach(const std::function<void(Entity&)>& fn);

    private:
        struct Slot {
            std::unique_ptr<Entity> entity;
            std::uint32_t generation = 0;
        };

        void destroyNow(EntityId id);

        std::vector<std::unique_ptr<Entity>> entityTypes;
        std::vector<Slot> entities;
        std::vector<std::uint32_t> freeSlots;
        std::vector<EntityId> pendingDestroy;
        bool updating = false;
};
