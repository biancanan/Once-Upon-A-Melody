#ifndef DATA_LOADER_H
#define DATA_LOADER_H

#include <string>
#include "Melody.h"
#include "Keyboard.h"

Melody loadMelody(const std::string& path);
Keyboard loadKeyboard(const std::string& path);
#endif