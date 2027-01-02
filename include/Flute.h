#ifndef FLUTE_H
#define FLUTE_H

#include <string>
#include <vector>
#include <cstddef>
#include "Fingering.h"
#include "Instrument.h"

class Flute: public Instrument {
    private:
        std::vector<Fingering> fingerings_;
        void printDetails(std::ostream& os) const override;

    public:
        Flute(const std::string& chapter, const std::vector<Fingering>& fingerings);
        Flute(const Flute& other);
        std::size_t fingeringCount() const;
        const Fingering& fingeringAt(std::size_t index) const;
        int keyFor(char key) const override;
        int shiftOffset() const override;
        Flute* clone() const override;
};

#endif