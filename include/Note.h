#ifndef NOTE_H
#define NOTE_H

#include <string>
#include <ostream>
#include "MelodyError.h"

class Note{
    
    public:
        static constexpr int SEMITONES_IN_OCTAVE = 12;
        enum class NoteName {Do, Re, Mi, Fa, Sol, La, Si};
        enum class Duration {Whole,DottedHalf, Half, Quarter, Eighth, Sixteenth};
        enum class Accidental {Natural, Sharp, Flat};
        friend std::ostream& operator<<(std::ostream& os, const Note& note);

        Note(NoteName name, int octave,  
            Accidental accidental, Duration duration);

        double getDurationInBeats() const;
        int getKeyNumber() const;
        int staffStep() const;
        Accidental getAccidental() const;
        std::string displayName() const;
        static std::string keyLabel(int keyNumber);
        bool hasFilledHead() const;
        bool hasStem() const;
        bool isDotted() const;

    private:
        NoteName name_;
        int octave_;
        Accidental accidental_;
        Duration duration_;

        void checkOctave() const;
        
};
#endif // NOTE_H
