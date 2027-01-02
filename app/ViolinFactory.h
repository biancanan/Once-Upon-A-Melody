#ifndef VIOLINFACTORY_H
#define VIOLINFACTORY_H

#include <vector>
#include "InstrumentFactory.h"

class ViolinFactory: public InstrumentFactory {
    private:
        std::vector<std::string> fingers_;
    public:
    explicit ViolinFactory(const std::vector<std::string>& fingers);
        std::unique_ptr<Instrument> createInstrument(const std::string& layoutPath) const override;
        std::unique_ptr<InstrumentView> createView(const std::string& layoutPath) const override;
};

#endif