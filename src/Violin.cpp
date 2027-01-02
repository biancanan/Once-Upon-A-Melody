#include "Violin.h"

Violin::Violin(const std::string& chapter, const std::vector<ViolinString>& strings): Instrument(chapter), strings_(strings){}

int Violin::keyFor(char key) const {
    for(const auto& string: strings_){
        int keyNumber = string.keyFor(key);
        if(keyNumber != -1) return keyNumber;
    }
    return -1;
}

std::size_t Violin::stringCount() const {
    return strings_.size();
}
const ViolinString& Violin::stringAt(std::size_t index) const {
    return strings_.at(index);
}

int Violin::shiftOffset() const {
    return -1;
}

Violin::Violin(const Violin& other): Instrument(other), strings_(other.strings_) {}


Violin* Violin::clone() const {
    return new Violin(*this);
}

void Violin::printDetails(std::ostream& os) const {
    os << "violin with " << strings_.size() << " strings";
}