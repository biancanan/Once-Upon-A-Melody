#ifndef INSTRUMENT_H
#define INSTRUMENT_H
#include <string>
class Instrument{
    private:
        std::string chapter_;
    public:
        explicit Instrument(const std::string& chapter);
        const std::string& chapter() const;
};
#endif