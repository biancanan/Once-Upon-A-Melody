#include "Instrument.h"

Instrument::Instrument(const std::string& chapter):chapter_(chapter){}
const std::string& Instrument::chapter() const {
    return chapter_;
}

int Instrument::noteFor(char key, bool flat) const {
    int keyNumber = keyFor(key);
    if(keyNumber == -1) return -1;
    if(flat) return keyNumber + shiftOffset();
    return keyNumber;
}

int Instrument::shiftOffset() const {
    return 0;
}

void Instrument::print(std::ostream& os) const {
    os << chapter_ << ": ";
    printDetails(os);
    os << "\n";
}

std::ostream& operator<<(std::ostream& os, const Instrument& instrument) {
    instrument.print(os);
    return os;
}