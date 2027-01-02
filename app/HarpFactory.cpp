#include "HarpFactory.h"
#include "HarpView.h"
#include "DataLoader.h"

std::unique_ptr<Instrument> HarpFactory::createInstrument(const std::string& layoutPath) const {
    return std::make_unique<Harp>(loadHarp(layoutPath));
}

std::unique_ptr<InstrumentView> HarpFactory::createView(const std::string& layoutPath) const {
    return std::make_unique<HarpView>(240.f, 420.f, 800.f, 220.f, loadHarp(layoutPath));
}