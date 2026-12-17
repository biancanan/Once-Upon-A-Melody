#ifndef DATA_LOADER_H
#define DATA_LOADER_H

#include <string>
#include <json/json.hpp>
#include "Melody.h"
#include "Keyboard.h"

Melody loadMelody(const std::string& path);
Keyboard loadKeyboard(const std::string& path);
nlohmann::json readJsonFile(const std::string& path);
#endif