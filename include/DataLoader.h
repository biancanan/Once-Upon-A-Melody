#ifndef DATA_LOADER_H
#define DATA_LOADER_H

#include <string>
#include <json/json.hpp>
#include "Melody.h"
#include "Keyboard.h"
#include "Level.h"
#include "MelodyError.h"
#include "Violin.h"
#include "Harp.h"
#include "Piano.h"
#include "FLute.h"

Melody loadMelody(const std::string& path);
Keyboard loadKeyboard(const std::string& path);
nlohmann::json readJsonFile(const std::string& path);
Level loadLevel(const std::string& path, const std::string& levelName);
Violin loadViolin(const std::string& path);
Harp loadHarp(const std::string& path);
Piano loadPiano(const std::string& path);
Flute loadFlute(const std::string& path);

#endif