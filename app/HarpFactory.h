#ifndef HARPFACTORY_H
#define HARPFACTORY_H

#include "InstrumentFactory.h"

class HarpFactory: public InstrumentFactory {
    public:
        std::unique_ptr<Instrument> createInstrument(const std::string& layoutPath) const override;
        std::unique_ptr<InstrumentView> createView(const std::string& layoutPath) const override;
};

#endif