#include "FluteFactory.h"
#include "FluteView.h"
#include "DataLoader.h"

std::unique_ptr<Instrument> FluteFactory::createInstrument(const std::string& layoutPath) const {
    return std::make_unique<Flute>(loadFlute(layoutPath));
}

std::unique_ptr<InstrumentView> FluteFactory::createView(const std::string& layoutPath) const {
    return std::make_unique<FluteView>(240.f, 420.f, 800.f, 220.f, loadFlute(layoutPath));
}