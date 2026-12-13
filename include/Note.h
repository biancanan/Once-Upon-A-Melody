#ifndef NOTE_H
#define NOTE_H

#include <string>
#include <ostream>

class Note{
    
    public:
        enum class NoteName {Do, Re, Mi, Fa, Sol, La, Si};
        enum class Duration {Whole, Half, Quarter, Eighth, Sixteenth};
        enum class Accidental {Natural, Sharp, Flat};
        friend std::ostream& operator<<(std::ostream& os, const Note& note);

        Note(NoteName name, int octave,  
            Accidental accidental, Duration duration);

        NoteName getName() const;
        int getOctave() const;
        Accidental getAccidental() const;
        Duration getDuration() const;

        double getDurationInBeats() const;
        int getKeyNumber() const;

    private:
        NoteName name_;
        int octave_;
        Accidental accidental_;
        Duration duration_;

        void checkOctave() const;
        
};
#endif // NOTE_H
