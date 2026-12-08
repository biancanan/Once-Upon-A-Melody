#include "Note.h"

Note::Note(Note::NoteName name, int octave, Note::Accidental accidental, Note::Duration duration)
    : name_(name), octave_(octave), accidental_(accidental), duration_(duration) {}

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

    switch(duration_){
        case Note::Duration::Whole:     return 4.0;
        case Note::Duration::Half:      return 2.0;
        case Note::Duration::Quarter:   return 1.0;
        case Note::Duration::Eighth:    return 0.5;
        case Note::Duration::Sixteenth: return 0.25;
        default :                       return -1.0;
    }
}

std::string Note::toString() const {
    std::string output = "";

    switch(name_){
        case Note::NoteName::Do: {
            output+= "Do";
            break;
        }
        case Note::NoteName::Re: {
            output+= "Re";
            break;
        }
        case Note::NoteName::Mi: {
            output+= "Mi";
            break;
        }
        case Note::NoteName::Fa: {
            output+= "Fa";
            break;
        }
        case Note::NoteName::Sol: {
            output+= "Sol";
            break;
        }
        case Note::NoteName::La: {
            output+= "La";
            break;
        }
        case Note::NoteName::Si: {
            output+= "Si";
            break;
        }
    }

    switch(accidental_){
        case Note::Accidental::Natural: {
            break;
        }
        case Note::Accidental::Sharp: {
            output+="#";
            break;
        }
        case Note::Accidental::Flat: {
            output+="b";
            break;
        }
    }

    output+=std::to_string(octave_);
    output+= " - ";

    switch(duration_){
        case Note::Duration::Whole: {
            output+= "Whole";
            break;
        }
        case Note::Duration::Half: {
            output+= "Half";
            break;
        }
        case Note::Duration::Quarter: {
            output+= "Quarter";
            break;
        }
        case Note::Duration::Eighth: {
            output+= "Eighth";
            break;
        }
        case Note::Duration::Sixteenth: {
            output+= "Sixteenth";
            break;
        }
    }
    return output;
}