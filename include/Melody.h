#ifndef MELODY_H
#define MELODY_H

#include <ostream>
#include <string>
#include <vector>
#include "Note.h"

class Melody {
    public:
        Melody(const std::string& title, int tempo, const std::vector<Note>& notes);

        double durationInSeconds() const;

        friend std::ostream& operator<<(std::ostream& os, const Melody& melody);
    
    private:
        std::string title_;
        int tempo_;
        std::vector<Note> notes_;

        void validate() const;

};

#endif
