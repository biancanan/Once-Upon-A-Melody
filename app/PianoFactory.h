#ifndef PIANOFACTORY_H
#define PIANOFACTORY_H

#include "InstrumentFactory.h"

class PianoFactory: public InstrumentFactory {
    public:
        std::unique_ptr<Instrument> createInstrument(const std::string& layoutPath) const override;
        std::unique_ptr<InstrumentView> createView(const std::string& layoutPath) const override;
};

#endif