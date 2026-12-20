#ifndef SOUNDBANK_H
#define SOUNDBANK_H

#include <SFML/Audio.hpp>
#include "Keyboard.h"
#include <map>

class SoundBank{
    private:
        std::map<int, sf::SoundBuffer> buffers_;
        std::map<int, sf::Sound> sounds_;

    public:
        explicit SoundBank(const Keyboard& keyboard);
        SoundBank(const SoundBank&) = delete;
        SoundBank& operator=(const SoundBank&) = delete;
        
        void play(int keyNumber);

};

#endif