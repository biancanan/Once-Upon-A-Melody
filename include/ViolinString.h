#ifndef VIOLINSTRING_H
#define VIOLINSTRING_H

#include <string>
#include <vector>
#include "Note.h"

class ViolinString{
    private:
        std::string keys_;
        std::vector<Note> notes_;
    
    public:
        ViolinString(const std::string& keys,const std::vector<Note>& notes);
        int keyFor(char key) const;
};

#endif