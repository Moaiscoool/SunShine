#pragma once

#include <engine/engine.hpp>

class Player : public Entity {
    public:
        Player() {
            id = "player";
            mWidth = 10;
            mHeight = 10;
        }

        std::unique_ptr<Entity> clone() const override {
            return std::make_unique<Player>(*this);
        }

        bool Init(Engine* engine) override {
            if (!Entity::Init(engine))
                return false;
            return true;
        }

        void Update(float dt) override;
};