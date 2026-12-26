#pragma once

#include <SDL3/SDL.h>

#include <functional>
#include <string>
#include <unordered_map>
#include <variant>

using PropertyValue = std::variant<int, float, double, bool, std::string, SDL_Color>;

class Properties {
    public:
        void Add(const std::string& name, PropertyValue value);
        PropertyValue* Find(const std::string& name);

        template <typename T>
        void Bind(const std::string& name, T& target) {
            values[name] = target;
            pullers[name] = [&target](PropertyValue& v) { v = target; };
            pushers[name] = [&target](const PropertyValue& v) { target = std::get<T>(v); };
        }

        void Commit(const std::string& name);

    private:
        std::unordered_map<std::string, PropertyValue> values;
        std::unordered_map<std::string, std::function<void(PropertyValue&)>> pullers;
        std::unordered_map<std::string, std::function<void(const PropertyValue&)>> pushers;
};
