#ifndef MELODYERROR_H
#define MELODYERROR_H
#include <stdexcept>
#include <string>

class MelodyError: public std::runtime_error {
    public:
        explicit MelodyError(const std::string& message);
};

class DataFileError: public MelodyError {
    public:
        explicit DataFileError(const std::string& path);
};

class NoteRangeError: public MelodyError {
    public:
        explicit NoteRangeError(int octave);
};

class UnknownNameError: public MelodyError {
    public:
        UnknownNameError(const std::string& kind, const std::string& name);
};
#endif