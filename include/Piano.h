#ifndef PIANO_H
#define PIANO_H
#include "Instrument.h"
#include "Keyboard.h"

class Piano: public Instrument{
    private:
        Keyboard keyboard_;
        void printDetails(std::ostream& os) const override;
    public:
        Piano(const std::string& chapter, const Keyboard& keyboard);
        int keyFor(char key) const override;
        Piano(const Piano& other);
        Piano* clone() const override;

};
#endif