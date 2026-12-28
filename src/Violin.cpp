#include "Violin.h"

Violin::Violin(const std::string& chapter, const std::vector<ViolinString>& strings): Instrument(chapter), strings_(strings){}

int Violin::keyFor(char key) const {
    for(const auto& string: strings_){
        int keyNumber = string.keyFor(key);
        if(keyNumber != -1) return keyNumber;
    }
    return -1;
}

Instrument* Violin::clone() const {
    return new Violin(*this);
}