#include "SoundBank.h"
#include <cmath>
#include <cstdint>
#include <vector>
#include <stdexcept>
#include <string>
#include <algorithm>

namespace{
    constexpr unsigned SAMPLE_RATE = 44100; //esantionarea pe secunda
    constexpr double VOLUME = 0.3; //30% din volumul maxim
    constexpr int La4_KEY = 57;
    constexpr double La4_FREQUENCY = 440.0; // La4 = 440 Hz
    constexpr double PI = 3.14159265358979;
    constexpr double FADE_SECONDS = 0.03;

    double frequencyOf(int keyNumber){
        return  La4_FREQUENCY * std::pow(2.0, (keyNumber - La4_KEY) / 12.0);
    }

    std::vector<std::int16_t> samplesFor(double frequency, const std::vector<double>& harmonics, double decay, double seconds){
        std::size_t sampleCount = static_cast<std::size_t>(SAMPLE_RATE * seconds);
        std::vector<std::int16_t> samples(sampleCount);

        double total = 0.0;
        for(double strength : harmonics) total += strength;

        for(std::size_t i = 0; i < sampleCount; i++){
            double t = static_cast<double>(i) / SAMPLE_RATE;

            double wave = 0.0;
            for(std::size_t h = 0; h < harmonics.size(); h++){
                wave += harmonics[h] * std::sin(2 * PI * frequency * static_cast<double>(h + 1) * t);
            }

            double fade = std::min(1.0, (seconds - t) / FADE_SECONDS);
            double value = wave / total * std::exp(-decay * t) * fade * VOLUME * 32767;
            samples[i] = static_cast<std::int16_t>(value);
        }

        return samples;
    }
}

SoundBank::SoundBank(int lowestKey, int highestKey, const std::vector<double>& harmonics, double decay, double seconds){
    for(int keyNumber = lowestKey; keyNumber <= highestKey; keyNumber++){
        std::vector<std::int16_t> samples = samplesFor(frequencyOf(keyNumber), harmonics, decay, seconds);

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
