#ifndef INSTRUMENT_H
#define INSTRUMENT_H
#include <string>
class Instrument{
    private:
        std::string chapter_;
    public:
        explicit Instrument(const std::string& chapter);
        const std::string& chapter() const;
        virtual ~Instrument() {}
        virtual int keyFor(char key) const = 0;
        virtual int shiftOffset() const;
        int noteFor(char key, bool flat) const;
        virtual Instrument* clone() const = 0;
};
#endif