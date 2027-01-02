#ifndef HARP_H
#define HARP_H

#include <string>
#include <vector>
#include <array>
#include <cstddef>
#include "Note.h"
#include "Instrument.h"

class Harp: public Instrument {

    private:
        std::string keys_;
        std::vector<Note> strings_;
        std::array<int, 7> pedals_;
        void printDetails(std::ostream& os) const override;

    public:
        Harp(const std::string& chapter, const std::string& keys, const std::vector<Note>& strings);
        Harp(const Harp& other);
        Harp& operator=(const Harp& other);
        void movePedal(std::size_t pedal);
        int pedalAt(std::size_t pedal) const;
        int keyFor(char key) const override;
        std::size_t stringCount() const;
        const Note& noteAt(std::size_t index) const;
        char computerKeyAt(std::size_t index) const;
        Harp* clone() const override;



};

#endif