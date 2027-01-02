#ifndef FINGERING_H
#define FINGERING_H

#include <cstddef>
#include "Note.h"

class Fingering {
    private:
        char key_;
        double closedHoles_;
        Note note_;

    public:
        Fingering(char key, double closedHoles, const Note& note);
        bool usesKey(char key) const;
        double coverage(std::size_t hole) const;
        const Note& note() const;
};

#endif