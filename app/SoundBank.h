#ifndef SOUNDBANK_H
#define SOUNDBANK_H

#include <SFML/Audio.hpp>
#include <map>
#include <vector>

class SoundBank{
    private:
        std::map<int, sf::SoundBuffer> buffers_;
        std::map<int, sf::Sound> sounds_;

    public:
        SoundBank(int lowestKey, int highestKey, const std::vector<double>& harmonics, double decay, double seconds);
        SoundBank(const SoundBank&) = delete;
        SoundBank& operator=(const SoundBank&) = delete;
        
        void play(int keyNumber);

};

#endif