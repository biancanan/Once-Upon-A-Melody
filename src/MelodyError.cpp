#include "MelodyError.h"

MelodyError::MelodyError(const std::string& message) : std::runtime_error(message) {}

DataFileError::DataFileError(const std::string& path): MelodyError("Cannot open data file: " + path){}

NoteRangeError::NoteRangeError(int octave):MelodyError("Octave out of range: " + std::to_string(octave)){}

UnknownNameError::UnknownNameError(const std::string& kind, const std::string& name): MelodyError("Unknown " + kind + ": " + name){}