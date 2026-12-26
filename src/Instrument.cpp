#include "Instrument.h"

Instrument::Instrument(const std::string& chapter):chapter_(chapter){}
const std::string& Instrument::chapter() const {
    return chapter_;
}