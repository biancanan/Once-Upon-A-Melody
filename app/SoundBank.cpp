#include "SoundBank.h"
#include <cmath>
#include <cstdint>
#include <vector>
#include <stdexcept>
#include <string>

namespace{
    constexpr unsigned SAMPLE_RATE = 44100; //esantionarea pe secunda
    constexpr double NOTE_SECONDS = 1.2; // cat dureaza o nota
    constexpr double VOLUME = 0.3; //30% din volumul maxim
    constexpr int La4_KEY = 57;
    constexpr double La4_FREQUENCY = 440.0; // La4 = 440 Hz
    constexpr double PI = 3.14159265358979;

    double frequencyOf(int keyNumber){
        return  La4_FREQUENCY * std::pow(2.0, (keyNumber - La4_KEY) / 12.0);
    }

    std::vector<std::int16_t> musicBoxSamples(double frequency){
        std::size_t sampleCount = static_cast<std::size_t>(SAMPLE_RATE * NOTE_SECONDS); // numarul de esantioane
        std::vector<std::int16_t> samples(sampleCount);

        for(std::size_t i = 0; i < sampleCount; i++){
            double t = static_cast<double>(i) / SAMPLE_RATE;
            double wave = std::sin(2 * PI * frequency * t) + 0.5 * std::sin(2 * PI * 2 * frequency * t) + 0.25 * std::sin(2 * PI * 3 * frequency * t);
            double value = wave / 1.75 * std::exp( -3 * t) * VOLUME * 32767;
            samples[i] = static_cast<std::int16_t>(value);
        }

        return samples;
    }
}

SoundBank::SoundBank(const Keyboard& keyboard){
    for(std::size_t i = 0; i < keyboard.keyCount(); i++){
        int keyNumber = keyboard.keyAt(i).getKeyNumber();
        std::vector<std::int16_t> samples = musicBoxSamples(frequencyOf(keyNumber));

        sf::SoundBuffer& buffer = buffers_[keyNumber];

        bool loaded = buffer.loadFromSamples(samples.data(), samples.size(), 1, SAMPLE_RATE, {sf::SoundChannel::Mono});
        if (!loaded) {
            throw std::runtime_error("Cannot create sound for key " + std::to_string(keyNumber));
        }

        sounds_.emplace(keyNumber, buffer);
    }
}

void SoundBank::play(int keyNumber){
    auto it = sounds_.find(keyNumber);
    if(it != sounds_.end()) it->second.play();
}
