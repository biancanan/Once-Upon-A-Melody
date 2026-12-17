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
        std::size_t noteCount() const;
        const Note& noteAt(std::size_t poz) const;
        const std::string& getTitle() const;
        double noteSeconds(std::size_t pos) const; 

        friend std::ostream& operator<<(std::ostream& os, const Melody& melody);
    
    private:
        std::string title_;
        int tempo_;
        std::vector<Note> notes_;

        void validate() const;

};

#endif
