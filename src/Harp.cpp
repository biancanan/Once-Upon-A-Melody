#include "Harp.h"

#include <string>

Harp::Harp(const std::string& chapter, const std::string& keys, const std::vector<Note>& strings): Instrument(chapter), keys_(keys), strings_(strings), pedals_{} {}

Harp::Harp(const Harp& other): Instrument(other), keys_(other.keys_), strings_(other.strings_), pedals_(other.pedals_){} 

Harp& Harp::operator=(const Harp& other){
    if(this != &other) {
        Instrument::operator=(other);
        keys_ = other.keys_;
        strings_ = other.strings_;
        pedals_ = other.pedals_;    
    }
    return *this;
}

int Harp::pedalAt(std::size_t pedal) const {
    return pedals_.at(pedal);
}

void Harp::movePedal(std::size_t pedal) {
    int& position = pedals_.at(pedal);
    position++;
    if(position == 2) position = -1;
}

int Harp::keyFor(char key) const {
    const std::size_t position = keys_.find(key);
    if(position == std::string::npos || position >= strings_.size()) return -1;

    const Note& note = strings_.at(position);
    const std::size_t pedal = static_cast<std::size_t>(note.staffStep() % 7);

    return note.getKeyNumber() + pedals_.at(pedal);
}

Harp* Harp::clone() const {
    return new Harp(*this);
}