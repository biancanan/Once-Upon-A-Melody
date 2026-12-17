#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <ostream>
#include <string>
#include <vector>
#include "Key.h"
#include "Note.h"

class Keyboard{
    public:
        Keyboard(const Note& lowestNote, const std::string& computerKeys);
        int findKey(char  computerKey) const;
        const Key& keyAt(std::size_t pos) const;
        std::size_t keyCount() const;

        friend std::ostream& operator<<(std::ostream& os, const Keyboard& keyboard);

    private:
        std::vector<Key> keys_;

};


#endif

