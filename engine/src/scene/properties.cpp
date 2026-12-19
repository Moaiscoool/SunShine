#include "engine/scene/properties.hpp"
#include <utility>

void Properties::Add(const std::string& name, PropertyValue value) {
    values[name] = std::move(value);
    pullers.erase(name);
    pushers.erase(name);
}

PropertyValue* Properties::Find(const std::string& name) {
    auto it = values.find(name);
    if (it == values.end())
        return nullptr;

    auto pull = pullers.find(name);
    if (pull != pullers.end())
        pull->second(it->second);

    return &it->second;
}

void Properties::Commit(const std::string& name) {
    auto it = values.find(name);
    auto push = pushers.find(name);
    if (it != values.end() && push != pushers.end())
        push->second(it->second);
}
