#ifndef VIOLINSTRING_H
#define VIOLINSTRING_H

#include <string>
#include <vector>
#include <cstddef>
#include "Note.h"

class ViolinString{
    private:
        std::string keys_;
        std::vector<Note> notes_;
    
    public:
        ViolinString(const std::string& keys,const std::vector<Note>& notes);
        int keyFor(char key) const;
        std::size_t positionCount() const;
        const Note& noteAt(std::size_t position) const;
        char computerKeyAt(std::size_t position) const;
};

#endif