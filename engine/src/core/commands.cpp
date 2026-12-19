#include <engine/core/commands.hpp>

#include <cstdint>
#include <limits>
#include <stdexcept>
#include <string>
#include <variant>

void ShutdownCommand(Engine* engine){
    engine->Quit();
}

void EchoCommand(Engine* engine, const std::vector<std::string>& args) {
    std::string result;
    for (const auto& arg : args) {
        result += arg + " ";
    }

    engine->console.InfoLog("Echo output: " + result);
}

void LoadSceneCommand(Engine* engine, const std::vector<std::string>& args) {
    if (args.empty()) { engine->console.ErrorLog("Usage: loadScene <id>"); return; }
    engine->sceneManager.LoadScene(args[0]);
}

void spawnEntityCommand(Engine* engine, const std::vector<std::string>& args) {
    if (args.size() != 3) {
        engine->console.ErrorLog("Usage: spawn <type> <x> <y>");
        return;
    }

    try {
        const float x = std::stof(args[1]);
        const float y = std::stof(args[2]);

        EntityId id = engine->entityManager.create(args[0], engine);
        if (!id.valid()) {
            engine->console.ErrorLog("Could not create entity type: " + args[0]);
            return;
        }

        Entity* entity = engine->entityManager.get(id);
        if (!entity) {
            engine->console.ErrorLog("Created entity could not be found.");
            return;
        }

        entity->x = x;
        entity->y = y;
        entity->render = true;

        engine->console.InfoLog("Spawned " + args[0]);
    } catch (const std::exception&) {
        engine->console.ErrorLog("Coordinates must be valid numbers.");
    }
}

#include <cmath>
#include <cstdint>
#include <limits>
#include <string>
#include <type_traits>
#include <vector>

void SetEntityCommand(Engine* engine, const std::vector<std::string>& args) {
    if (args.size() != 4) {
        engine->console.ErrorLog(
            "Usage: set <index> <generation> <property> <value>");
        return;
    }

    try {
        std::size_t indexParsed = 0;
        std::size_t generationParsed = 0;

        const auto indexValue = std::stoull(args[0], &indexParsed);
        const auto generationValue = std::stoull(args[1], &generationParsed);

        if (indexParsed != args[0].size() ||
            generationParsed != args[1].size() ||
            args[0].front() == '-' ||
            args[1].front() == '-' ||
            indexValue > std::numeric_limits<std::uint32_t>::max() ||
            generationValue > std::numeric_limits<std::uint32_t>::max()) {
            engine->console.ErrorLog("Invalid or out-of-range entity ID.");
            return;
        }

        EntityId id{
            static_cast<std::uint32_t>(indexValue),
            static_cast<std::uint32_t>(generationValue)
        };

        Entity* entity = engine->entityManager.get(id);
        if (!entity) {
            engine->console.ErrorLog("Entity not found.");
            return;
        }

        PropertyValue* property = entity->properties.Find(args[2]);
        if (!property) {
            engine->console.ErrorLog("Property not found.");
            return;
        }

        const std::string& text = args[3];

        std::visit([&](auto& value) {
            using T = std::decay_t<decltype(value)>;

            if constexpr (std::is_same_v<T, int>) {
                std::size_t parsed = 0;
                const long long parsedValue = std::stoll(text, &parsed);

                if (parsed != text.size() ||
                    parsedValue < std::numeric_limits<int>::min() ||
                    parsedValue > std::numeric_limits<int>::max()) {
                    throw std::invalid_argument("invalid int");
                }

                value = static_cast<int>(parsedValue);
            } else if constexpr (std::is_same_v<T, float>) {
                std::size_t parsed = 0;
                const float parsedValue = std::stof(text, &parsed);

                if (parsed != text.size() || !std::isfinite(parsedValue)) {
                    throw std::invalid_argument("invalid float");
                }

                value = parsedValue;
            } else if constexpr (std::is_same_v<T, double>) {
                std::size_t parsed = 0;
                const double parsedValue = std::stod(text, &parsed);

                if (parsed != text.size() || !std::isfinite(parsedValue)) {
                    throw std::invalid_argument("invalid double");
                }

                value = parsedValue;
            } else if constexpr (std::is_same_v<T, bool>) {
                if (text == "true" || text == "1") {
                    value = true;
                } else if (text == "false" || text == "0") {
                    value = false;
                } else {
                    throw std::invalid_argument("invalid bool");
                }
            } else if constexpr (std::is_same_v<T, std::string>) {
                value = text;
            }
        }, *property);

        entity->properties.Commit(args[2]);

        engine->console.InfoLog("Entity property updated.");
    } catch (const std::exception&) {
        engine->console.ErrorLog("Invalid entity ID or property value.");
    }
}


void PrintFPS(Engine* engine){
    
}

void registerCommands(Engine* engine){
    engine->console.RegisterCommand("exit", [engine](const std::vector<std::string>& args) {
        ShutdownCommand(engine);
    });
    engine->console.RegisterCommand("stop", [engine](const std::vector<std::string>& args) {
        ShutdownCommand(engine);
    });
    engine->console.RegisterCommand("shutdown", [engine](const std::vector<std::string>& args) {
        ShutdownCommand(engine);
    });

    engine->console.RegisterCommand("echo", [engine](const std::vector<std::string>& args) {
        EchoCommand(engine, args);
    });

    engine->console.RegisterCommand("loadScene", [engine](const std::vector<std::string>& args) {
        LoadSceneCommand(engine, args);
    });

    engine->console.RegisterCommand("spawn", [engine](const std::vector<std::string>& args) {
        spawnEntityCommand(engine, args);
    });

    engine->console.RegisterCommand("set", [engine](const std::vector<std::string>& args) {
        SetEntityCommand(engine, args);
    });
}