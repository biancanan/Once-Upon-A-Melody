#include <algorithm>
#include "Fingering.h"

Fingering::Fingering(char key, double closedHoles, const Note& note): key_(key), closedHoles_(closedHoles), note_(note) {}

bool Fingering::usesKey(char key) const {
    return key == key_;
}

const Note& Fingering::note() const {
    return note_;
}

double Fingering::coverage(std::size_t hole) const {
    return std::clamp(closedHoles_ - static_cast<double>(hole), 0.0, 1.0);
}