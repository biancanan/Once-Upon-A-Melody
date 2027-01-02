#include "ViolinFactory.h"
#include "ViolinView.h"
#include "DataLoader.h"

ViolinFactory::ViolinFactory(const std::vector<std::string>& fingers): fingers_(fingers) {}

std::unique_ptr<Instrument> ViolinFactory::createInstrument(const std::string& layoutPath) const {
    return std::make_unique<Violin>(loadViolin(layoutPath));
}

std::unique_ptr<InstrumentView> ViolinFactory::createView(const std::string& layoutPath) const {
    return std::make_unique<ViolinView>(240.f, 420.f, 800.f, 220.f, loadViolin(layoutPath), fingers_);
}