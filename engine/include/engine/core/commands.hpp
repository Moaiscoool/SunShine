#pragma once
#include <engine/core/engine.hpp>
#include <vector>
#include <string>

class Engine;

void registerCommands(Engine* engine);

void ShutdownCommand(Engine* engine);
void EchoCommand(Engine* engine, const std::vector<std::string>& args);