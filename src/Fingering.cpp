#include <algorithm>
#include "Fingering.h"

Fingering::Fingering(char computerKey, double closedHoles, const Note& note): computerKey_(computerKey), closedHoles_(closedHoles), note_(note) {}

char Fingering::computerKey() const {
    return computerKey_;
}

bool Fingering::usesComputerKey(char computerKey) const {
    return computerKey == computerKey_;
}

const Note& Fingering::note() const {
    return note_;
}

double Fingering::coverage(std::size_t hole) const {
    return std::clamp(closedHoles_ - static_cast<double>(hole), 0.0, 1.0);
}