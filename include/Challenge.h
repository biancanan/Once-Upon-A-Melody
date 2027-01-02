#ifndef CHALLENGE_H
#define CHALLENGE_H
#include <cstddef>
#include <vector>
#include <ostream>
#include <memory>
#include "Melody.h"
#include "Instrument.h"
#include "Level.h"

enum class PressResult {Correct, Wrong, Ignored};

class Challenge {
    private:
        Melody melody_;
        std::unique_ptr<Instrument> instrument_;
        std::size_t position_;
        std::vector<bool> noteCorrect_;
        int correct_;
        int mistakes_;
        Level level_;
        int listensUsed_;
        double lastCorrectTime_;
        bool inRhythm_;
        void swap(Challenge& other) noexcept;

    public:
        Challenge(const Melody& melody, const Instrument& instrument, const Level& level);
        Challenge(const Challenge& other);
        Challenge& operator=(const Challenge other);
        ~Challenge();
        PressResult press(char key, double seconds, bool flat = false);
        bool wasCorrect(std::size_t i) const;
        bool showNote(std::size_t i, bool listening) const;
        bool missedRhythm() const;
        const std::string& levelName() const;
        bool startListening();
        int listensLeft() const;
        bool isFinished() const;
        double accuracy() const;
        int stars()const;
        std::size_t position() const;
        bool hasNextLevel() const;
        void useInstrument(const Instrument& instrument);

        friend std::ostream& operator<<(std::ostream& os, const Challenge& challenge);

};
#endif