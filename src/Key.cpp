#include "Key.h"

Key::Key(int keyNumber, char computerKey): keyNumber_(keyNumber), computerKey_(computerKey) {}

int Key::getKeyNumber() const { return keyNumber_;}

char Key::getComputerKey() const {return computerKey_;}

bool Key::isBlack() const{
    int position = keyNumber_ % 12;
    return position == 1 || position == 3 || position == 6 || position == 8 || position == 10;
}

std::ostream& operator<<(std::ostream& os, const Key& key) {
    os << "[" << key.computerKey_ << "] key " << key.keyNumber_
       << (key.isBlack() ? " (black)" : " (white)");
    return os;
}
