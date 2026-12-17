#ifndef MELODYPLAYER_H
#define MELODYPLAYER_H

#include <SFML/System.hpp>
#include <cstddef>
#include "Melody.h"
#include "SoundBank.h"

class MelodyPlayer{
    private:
        bool playing_;
        std::size_t index_;
        double nextTime_;
        sf::Clock clock_;

    public:
        MelodyPlayer();
        void start();
        void update(const Melody& melody, SoundBank& soundbank);
        bool isPlaying() const;
        std::size_t currentNote() const;
};

#endif