#pragma once

#include <functional>
#include <string>
#include <unordered_map>
#include <variant>

using PropertyValue = std::variant<int, float, double, bool, std::string>;

class Properties {
    public:
        void Add(const std::string& name, PropertyValue value);
        PropertyValue* Find(const std::string& name);

        // Links a name to a real variable (e.g. Bind("render", render)).
        // Find() reads the variable's current value, and Commit() writes
        // the (edited) value back into the variable.
        template <typename T>
        void Bind(const std::string& name, T& target) {
            values[name] = target;
            pullers[name] = [&target](PropertyValue& v) { v = target; };
            pushers[name] = [&target](const PropertyValue& v) { target = std::get<T>(v); };
        }

        // Writes a property's value back into the variable it is bound to.
        // Does nothing for plain Add() properties.
        void Commit(const std::string& name);

    private:
        std::unordered_map<std::string, PropertyValue> values;
        std::unordered_map<std::string, std::function<void(PropertyValue&)>> pullers;
        std::unordered_map<std::string, std::function<void(const PropertyValue&)>> pushers;
};
