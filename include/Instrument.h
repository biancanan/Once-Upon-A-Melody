#ifndef INSTRUMENT_H
#define INSTRUMENT_H
#include <string>
#include <ostream>
class Instrument{
    private:
        std::string chapter_;
        virtual void printDetails(std::ostream& os) const = 0;
    public:
        explicit Instrument(const std::string& chapter);
        const std::string& chapter() const;
        virtual ~Instrument() {}
        virtual int keyFor(char key) const = 0;
        virtual int shiftOffset() const;
        int noteFor(char key, bool flat) const;
        virtual Instrument* clone() const = 0;
        void print(std::ostream& os) const;
};

std::ostream& operator<<(std::ostream& os, const Instrument& instrument);

#endif