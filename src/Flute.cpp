#include "Flute.h"

Flute::Flute(const std::string& chapter, const std::vector<Fingering>& fingerings): Instrument(chapter), fingerings_(fingerings) {}

Flute::Flute(const Flute& other): Instrument(other), fingerings_(other.fingerings_) {}

std::size_t Flute::fingeringCount() const {
    return fingerings_.size();
}
const Fingering& Flute::fingeringAt(std::size_t index) const {
    return fingerings_.at(index);
}

int Flute::keyFor(char key) const {
    for (const auto& fingering : fingerings_) {
        if (fingering.usesComputerKey(key)) return fingering.note().getKeyNumber();    }
    return -1;
}

int Flute::shiftOffset() const {
    return Note::SEMITONES_IN_OCTAVE;
}

Flute* Flute::clone() const {
    return new Flute(*this);
}

void Flute::printDetails(std::ostream& os) const {
    os << "flute with " << fingerings_.size() << " fingerings";
}