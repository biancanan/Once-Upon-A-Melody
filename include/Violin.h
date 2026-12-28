#ifndef VIOLIN_H
#define VIOLIN_H

#include <string>
#include <vector>
#include "Instrument.h"
#include "ViolinString.h"

class Violin: public Instrument {
    private:
        std::vector<ViolinString> strings_;

    public:
        Violin(const std::string& chapter, const std::vector<ViolinString>& strings);
        int keyFor(char key) const;
        Instrument* clone() const;
};

#endif