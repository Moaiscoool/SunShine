#include <engine/scene/entity.hpp>

#include <utility>

bool Entity::Init(Engine* engine) {
    m_engine = engine;

    properties.Bind("active", active);
    properties.Bind("render", render);
    properties.Bind("x", x);
    properties.Bind("y", y);
    properties.Bind("mWidth", mWidth);
    properties.Bind("mHeight", mHeight);
    properties.Bind("color", color);

    return true;
}

void Entity::Update(float dt) {
    (void)dt;
}

void Entity::Shutdown() {
}

bool EntityManager::registerType(std::unique_ptr<Entity> prototype) {
    if (!prototype)
        return false;
    for (const auto& type : entityTypes) {
        if (type->id == prototype->id)
            return false;
    }

    entityTypes.push_back(std::move(prototype));
    return true;
}

EntityId EntityManager::create(const std::string& type, Engine* engine) {
    for (const auto& prototype : entityTypes) {
        if (prototype->id != type)
            continue;

        std::unique_ptr<Entity> instance = prototype->clone();
        if (!instance)
            return {};

        instance->m_engine = engine;

        if (!instance->Init(engine))
            return {};

        if (!freeSlots.empty()) {
            const std::uint32_t index = freeSlots.back();
            freeSlots.pop_back();
            entities[index].entity = std::move(instance);
            return {index, entities[index].generation};
        }

        Slot slot;
        slot.entity = std::move(instance);
        entities.push_back(std::move(slot));

        const auto index = static_cast<std::uint32_t>(entities.size() - 1);
        return {index, entities[index].generation};
    }

    return {};
}

void EntityManager::destroy(EntityId id) {
    if (updating) {
        pendingDestroy.push_back(id);
        return;
    }
    destroyNow(id);
}

void EntityManager::destroyNow(EntityId id) {
    if (!id.valid() || id.index >= entities.size())
        return;

    Slot& slot = entities[id.index];

    if (!slot.entity || slot.generation != id.generation)
        return;

    slot.entity->Shutdown();
    slot.entity.reset();
    ++slot.generation;
    freeSlots.push_back(id.index);
}

Entity* EntityManager::get(EntityId id) {
    if (!id.valid() || id.index >= entities.size())
        return nullptr;

    Slot& slot = entities[id.index];

    if (!slot.entity || slot.generation != id.generation)
        return nullptr;

    return slot.entity.get();
}

void EntityManager::update(float dt) {
    updating = true;
    
    const std::size_t count = entities.size();
    for (std::size_t i = 0; i < count; ++i) {
        if (entities[i].entity)
            entities[i].entity->Update(dt);
    }

    updating = false;

    for (const EntityId& id : pendingDestroy)
        destroyNow(id);
    pendingDestroy.clear();
}

void EntityManager::forEach(const std::function<void(Entity&)>& fn) {
    const std::size_t count = entities.size();
    for (std::size_t i = 0; i < count; ++i) {
        if (entities[i].entity)
            fn(*entities[i].entity);
    }
}
