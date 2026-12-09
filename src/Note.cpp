#include "Note.h"
#include <array>
#include <stdexcept>
#include <string>


Note::Note(Note::NoteName name, int octave, Note::Accidental accidental, Note::Duration duration)
    : name_(name), octave_(octave), accidental_(accidental), duration_(duration) {
        checkOctave();
    }

Note::NoteName Note::getName() const {
    return name_;
}

int Note::getOctave() const {
    return octave_;
}

Note::Accidental Note::getAccidental() const {
    return accidental_;
}

Note::Duration Note::getDuration() const {
    return duration_;
}

double Note::getDurationInBeats() const {
    static const std::array<double, 5 > beats = {4.0, 2.0, 1.0, 0.5, 0.25}; // look-up table folosit in loc de switch
    return beats[static_cast<int>(duration_)];                              // look-up table: indicele din enum alege durata in batai
}

int Note::getKeyNumber() const {
    static const std::array<int, 7> distanceFromDo = {0, 2, 4, 5, 7, 9, 11};
    static const std::array<int, 3> accidentalShift = {0, 1, -1};

    return octave_ * 12 + distanceFromDo[static_cast<int>(name_)] + accidentalShift[static_cast<int>(accidental_)];
}

std::string Note::toString() const {
    std::string output = "";

    static const std::array<std::string, 7> notes = {"Do", "Re", "Mi", "Fa", "Sol", "La", "Si"};
    output+= notes[static_cast<int>(name_)];

    static const std::array<std::string, 3> accidentals = {"", "#", "b"};
    output+=accidentals[static_cast<int>(accidental_)];

    output+=std::to_string(octave_);
    output+= " - ";

    static const std::array<std::string, 5> durationNames = {"Whole", "Half", "Quarter", "Eighth", "Sixteenth"};
    output+= durationNames[static_cast<int>(duration_)];

    return output;
}

void Note::checkOctave() const {
    const int minOctave = 3;
    const int maxOctave = 7;
    if(octave_ < minOctave || octave_ > maxOctave){
            throw std::invalid_argument(
        "Invalid octave: " + std::to_string(octave_)
        + " (allowed range: " + std::to_string(minOctave)
        + "-" + std::to_string(maxOctave) + ")"
    );
    }

}