#ifndef INSTRUMENTFACTORY_H
#define INSTRUMENTFACTORY_H

#include <memory>
#include <string>
#include "Instrument.h"
#include "InstrumentView.h"

class InstrumentFactory{
    public:
        virtual ~InstrumentFactory() {};
        virtual std::unique_ptr<Instrument> createInstrument(const std::string& layoutPath) const = 0;
        virtual std::unique_ptr<InstrumentView> createView(const std::string& layoutPath) const = 0;

};

#endif