#include "PianoFactory.h"
#include "KeyboardView.h"
#include "DataLoader.h"

std::unique_ptr<Instrument> PianoFactory::createInstrument(const std::string& layoutPath) const {
    return std::make_unique<Piano>(loadPiano(layoutPath));
}

std::unique_ptr<InstrumentView> PianoFactory::createView(const std::string& layoutPath) const {
    return std::make_unique<KeyboardView>(240.f, 420.f, 80.f, 220.f, loadKeyboard(layoutPath));
}