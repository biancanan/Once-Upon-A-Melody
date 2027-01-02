#ifndef FINGERING_H
#define FINGERING_H

#include <cstddef>
#include "Note.h"

class Fingering {
    private:
        char computerKey_;
        double closedHoles_;
        Note note_;

    public:
        Fingering(char computerKey, double closedHoles, const Note& note);
        char computerKey() const;
        bool usesComputerKey(char pressedKey) const;
        double coverage(std::size_t hole) const;
        const Note& note() const;
};

#endif