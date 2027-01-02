#include "Flute.h"

Flute::Flute(const std::string& chapter, const std::vector<Fingering>& fingerings): Instrument(chapter), fingerings_(fingerings) {}

Flute::Flute(const Flute& other): Instrument(other), fingerings_(other.fingerings_) {}

int Flute::keyFor(char key) const {
    for (const auto& fingering : fingerings_) {
        if (fingering.usesKey(key)) return fingering.note().getKeyNumber();
    }
    return -1;
}


int Flute::shiftOffset() const {
    return 12;
}

Flute* Flute::clone() const {
    return new Flute(*this);
}