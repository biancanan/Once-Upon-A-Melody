#include <iostream>
#include <exception>
#include <SFML/Graphics.hpp>
#include <optional>
#include <cctype>
#include <cstddef>
#include "Challenge.h"
#include "DataLoader.h"
#include "Theme.h"
#include "StaffView.h"
#include "KeyboardView.h"
#include "SoundBank.h"
#include "MelodyPlayer.h"



int main() {
       try {
        Melody melody = loadMelody("assets/melodies/piano_easy.json");
        Keyboard keyboard = loadKeyboard("assets/keyboards/piano_easy.json");
        SoundBank sounds(keyboard);
        Challenge challenge(melody, keyboard);
        Theme theme("assets/themes/default.json");

        sf::Text title(theme.titleFont(), melody.getTitle(), 48);
        title.setFillColor(theme.color("gold"));
        title.setPosition({60.f, 30.f});

        StaffView staff(100.f, 260.f, 1080.f, 20.f);
        KeyboardView piano(240.f, 420.f, 80.f, 220.f);

       sf::RenderWindow window(sf::VideoMode({1280u, 720u}), "My Window");
        window.setFramerateLimit(60);

        PressResult lastResult = PressResult::Ignored;
        sf::Clock flashClock;
        MelodyPlayer player;

        int lastKey = -1;

        while (window.isOpen()) {
            while (const std::optional event = window.pollEvent()) {
                if (event->is<sf::Event::Closed>()) {
                    window.close();
                }
                else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                    if (keyPressed->code == sf::Keyboard::Key::Escape) {
                        window.close();
                    }
                    else if (keyPressed->code == sf::Keyboard::Key::Space) {
                        player.start();
                    }
                }
                else if (const auto* textEntered = event->getIf<sf::Event::TextEntered>()) {
                    if (textEntered->unicode < 128 && !player.isPlaying()) {
                        char c = static_cast<char>(std::toupper(static_cast<int>(textEntered->unicode)));
                        lastResult = challenge.press(c);
                        lastKey = keyboard.findKey(c);
                        sounds.play(lastKey);
                        flashClock.restart();
                    }
                }
            }

            player.update(melody, sounds);

            window.clear(theme.color("night"));

            std::size_t current = challenge.position();
            if (player.isPlaying()) {
                current = player.currentNote();
            }
            staff.draw(window, melody, theme, current, player.isPlaying());

            int flashKey = -1;
            if (flashClock.getElapsedTime() < sf::seconds(0.25f)) flashKey = lastKey;
            piano.draw(window, keyboard, theme, flashKey, lastResult);

            window.draw(title);
            window.display();
        }
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
    return 0;
}