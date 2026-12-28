#include "Piano.h"

Piano::Piano(const std::string& chapter, const Keyboard& keyboard): Instrument(chapter), keyboard_(keyboard){}
int Piano::keyFor(char key) const {
    return keyboard_.findKey(key);
}

Instrument* Piano::clone() const {
    return new Piano(*this);
}