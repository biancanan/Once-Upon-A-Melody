#include "Keyboard.h"
#include <stdexcept>

Keyboard::Keyboard(const Note& lowestNote, const std::string& computerKeys){
    if(computerKeys.empty()){
        throw std::invalid_argument("The keyboard has no keys.");
    }
    const int firstKeyNumber =lowestNote.getKeyNumber();
    for(std::size_t i=0; i<computerKeys.size(); i++){
        keys_.push_back(Key(firstKeyNumber + static_cast<int>(i), computerKeys[i]));
    }
}

int Keyboard::findKey(char computerKey) const {
    for(const auto& key: keys_){
        if (key.getComputerKey() == computerKey)
        {
            return key.getKeyNumber();
        }
    }
    return -1;
}

const Key& Keyboard::keyAt(std::size_t pos) const {
    return keys_.at(pos);
}

std::size_t Keyboard::keyCount() const {
    return keys_.size();
}

std::ostream& operator<<(std::ostream& os, const Keyboard& keyboard){
    os<< "Keyboard (" << keyboard.keys_.size() << " keys)\n";
    for (const auto& key: keyboard.keys_){
        os << " " << key << "\n";
    }
    return os;
}