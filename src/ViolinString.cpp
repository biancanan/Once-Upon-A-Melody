#include "ViolinString.h"

ViolinString::ViolinString(const std::string& keys, const std::vector<Note>& notes): keys_(keys), notes_(notes){}

int ViolinString::keyFor(char key) const {
    std::size_t keyPosition = keys_.find(key);

    if(keyPosition == std::string::npos || keyPosition >= notes_.size()) return -1;
    
    return notes_[keyPosition].getKeyNumber();
}