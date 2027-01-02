#include "Note.h"
#include "MelodyError.h"
#include <array>
#include <string>


Note::Note(Note::NoteName name, int octave, Note::Accidental accidental, Note::Duration duration)
    : name_(name), octave_(octave), accidental_(accidental), duration_(duration) {
        checkOctave();
    }


double Note::getDurationInBeats() const {
    static const std::array<double, 6 > beats = {4.0, 3.0, 2.0, 1.0, 0.5, 0.25}; // look-up table folosit in loc de switch
    return beats[static_cast<int>(duration_)];                              // look-up table: indicele din enum alege durata in batai
}

int Note::getKeyNumber() const {
    static const std::array<int, 7> distanceFromDo = {0, 2, 4, 5, 7, 9, 11};
    static const std::array<int, 3> accidentalShift = {0, 1, -1};

    return octave_ * SEMITONES_IN_OCTAVE + distanceFromDo[static_cast<int>(name_)] + accidentalShift[static_cast<int>(accidental_)];
}

Note::Accidental Note::getAccidental() const {
    return accidental_;
}

int Note::staffStep() const {
    return octave_ * 7 + static_cast<int>(name_);
}

std::string Note::displayName() const {
    static const std::array<std::string, 7> names = {"Do", "Re", "Mi", "Fa", "Sol", "La", "Si"};
    static const std::array<std::string, 3> signs = {"", "#", "b"};

    return names[static_cast<int>(name_)] + signs[static_cast<int>(accidental_)];
}

std::string Note::keyLabel(int keyNumber) {
    static const std::array<std::string, 12> labels = {
        "Do", "Do#\nReb", "Re", "Re#\nMib", "Mi", "Fa",
        "Fa#\nSolb", "Sol", "Sol#\nLab", "La", "La#\nSib", "Si"
    };
    return labels[keyNumber % SEMITONES_IN_OCTAVE];    
}

std::ostream& operator<<(std::ostream& os, const Note& note){
    static const std::array<std::string, 7> notes = {"Do", "Re", "Mi", "Fa", "Sol", "La", "Si"};
    static const std::array<std::string, 3> accidentals = {"", "#", "b"};
    static const std::array<std::string, 6> durationNames = {"Whole", "Dotted Half", "Half", "Quarter", "Eighth", "Sixteenth"};

    os << notes[static_cast<int>(note.name_)] << accidentals[static_cast<int>(note.accidental_)] 
        << note.octave_<< " - "<< durationNames[static_cast<int>(note.duration_)];

    return os;


}

void Note::checkOctave() const {
    const int minOctave = 3;
    const int maxOctave = 7;
    if(octave_ < minOctave || octave_ > maxOctave){
        throw NoteRangeError(octave_);
    }

}

bool Note::hasFilledHead() const {
    return (duration_ != Note::Duration::Whole && duration_ != Note::Duration::Half && duration_ != Note::Duration::DottedHalf);
}

bool Note::hasStem() const {
    return duration_ != Note::Duration::Whole;
}

bool Note::isDotted() const {
    return duration_ == Note::Duration::DottedHalf;
}