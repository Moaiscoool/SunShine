#include <engine/core/commands.hpp>

#include <cstdint>
#include <limits>
#include <string>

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

void SetEntityCommand(Engine* engine, const std::vector<std::string>& args) {
    if (args.size() != 4) {
        engine->console.ErrorLog("Usage: set <index> <generation> <property> <value>");
        return;
    }

    try {
        const auto indexValue = std::stoull(args[0]);
        const auto generationValue = std::stoull(args[1]);

        if (indexValue > std::numeric_limits<std::uint32_t>::max() ||
            generationValue > std::numeric_limits<std::uint32_t>::max()) {
            engine->console.ErrorLog("Entity ID values are out of range.");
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

        if (args[2] == "x") {
            entity->x = std::stof(args[3]);
        } else if (args[2] == "y") {
            entity->y = std::stof(args[3]);
        } else if (args[2] == "render") {
            if (args[3] == "true" || args[3] == "1") {
                entity->render = true;
            } else if (args[3] == "false" || args[3] == "0") {
                entity->render = false;
            } else {
                engine->console.ErrorLog("render must be true or false.");
                return;
            }
        } else {
            engine->console.ErrorLog("Unknown property. Supported: x, y, render.");
            return;
        }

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