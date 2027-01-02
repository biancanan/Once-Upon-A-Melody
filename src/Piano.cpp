#include "Piano.h"

Piano::Piano(const std::string& chapter, const Keyboard& keyboard): Instrument(chapter), keyboard_(keyboard){}
int Piano::keyFor(char key) const {
    return keyboard_.findKey(key);
}

Piano::Piano(const Piano& other): Instrument(other), keyboard_(other.keyboard_) {}

Piano* Piano::clone() const {
    return new Piano(*this);
}

void Piano::printDetails(std::ostream& os) const {
    os << "piano with " << keyboard_.keyCount() << " keys";
}