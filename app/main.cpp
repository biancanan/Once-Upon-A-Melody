#include <iostream>
#include <exception>
#include <SFML/Graphics.hpp>
#include <optional>
#include <cctype>
#include <cstddef>
#include <string>
#include <memory>
#include "Challenge.h"
#include "DataLoader.h"
#include "Theme.h"
#include "StaffView.h"
#include "KeyboardView.h"
#include "SoundBank.h"
#include "MelodyPlayer.h"
#include "ResultView.h"
#include "MelodyError.h"
#include "Piano.h"
int main() {
       try {
        Melody melody = loadMelody("assets/melodies/piano_easy.json");
        Keyboard keyboard = loadKeyboard("assets/keyboards/piano_easy.json");
        Piano piano("Echo of the Notes", keyboard);
        Level level = loadLevel("assets/levels/piano.json", "easy");
        std::unique_ptr<SoundBank> sounds = std::make_unique<SoundBank>(keyboard);
        Challenge challenge(melody, piano, level);
        Theme theme("assets/themes/default.json");

        sf::Text title(theme.titleFont(), melody.getTitle(), 48);
        title.setFillColor(theme.color("gold"));
        title.setPosition({60.f, 30.f});

        StaffView staff(100.f, 260.f, 1080.f, 20.f);
        KeyboardView keyboardView(240.f, 420.f, 80.f, 220.f);

       sf::RenderWindow window(sf::VideoMode({1280u, 720u}), "My Window");
        window.setFramerateLimit(60);

        PressResult lastResult = PressResult::Ignored;
        sf::Clock flashClock;
        sf::Clock attemptClock;
        MelodyPlayer player;

        int lastKey = -1;

        nlohmann::json textsObject = readJsonFile("assets/texts/en.json");

        const std::string startText = textsObject.at("start").get<std::string>();
        const std::string listeningText = textsObject.at("listening").get<std::string>();
        const std::string yourTurnText = textsObject.at("yourTurn").get<std::string>();
        const std::string chooseText = textsObject.at("chooseLevel").get<std::string>();
        const std::string listensLeftText = textsObject.at("listensLeft").get<std::string>();
        const std::string noListensText = textsObject.at("noListens").get<std::string>();

        sf::Text guide(theme.textFont(), "", 28);
        bool hasListened = false;

        ResultView result(640.f, 360.f, textsObject);

        bool levelChosen = false;

        auto startLevel = [&](const std::string& name) {
            level = loadLevel("assets/levels/piano.json", name);
            melody = loadMelody(level.melodyPath());
            keyboard = loadKeyboard(level.layoutPath());
            piano = Piano(piano.chapter(), keyboard);
            challenge = Challenge(melody, piano, level);
            sounds = std::make_unique<SoundBank>(keyboard);
            title.setString(melody.getTitle() + " - " + challenge.levelName());
            attemptClock.restart();
            hasListened = false;
            lastKey = -1;
            lastResult = PressResult::Ignored;
            levelChosen = true;
        };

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
                        if(challenge.startListening()){
                           player.start();
                           hasListened = true; 
                        }
                        
                    }
                    else if(keyPressed->code == sf::Keyboard::Key::R){
                        if(challenge.isFinished()) startLevel(level.name());
                    }
                    else if (!levelChosen || challenge.isFinished()) {
                        if (keyPressed->code == sf::Keyboard::Key::Num1) startLevel("easy");
                        else if (keyPressed->code == sf::Keyboard::Key::Num2) startLevel("medium");
                        else if (keyPressed->code == sf::Keyboard::Key::Num3) startLevel("hard");
                    }

                }
                else if (const auto* textEntered = event->getIf<sf::Event::TextEntered>()) {
                    if (textEntered->unicode < 128 && !player.isPlaying()) {
                        char c = static_cast<char>(std::toupper(static_cast<int>(textEntered->unicode)));
                        lastResult = challenge.press(c, attemptClock.getElapsedTime().asSeconds());
                        lastKey = keyboard.findKey(c);
                        sounds->play(lastKey);
                        flashClock.restart();
                    }
                }
            }

            player.update(melody, *sounds);

            window.clear(theme.color("night"));

            if (!levelChosen) {
                guide.setString(chooseText);
                guide.setFillColor(theme.color("parchment"));
                sf::FloatRect chooseBounds = guide.getLocalBounds();
                guide.setOrigin(chooseBounds.position + chooseBounds.size / 2.f);
                guide.setPosition({640.f, 360.f});
                window.draw(guide);
                window.display();
                continue;
            }

            std::size_t current = challenge.position();
            if (player.isPlaying()) {
                current = player.currentNote();
            }
            staff.draw(window, melody, theme, current, player.isPlaying(), challenge);

            int flashKey = -1;
            if (flashClock.getElapsedTime() < sf::seconds(0.25f)) flashKey = lastKey;
            keyboardView.draw(window, keyboard, theme, flashKey, lastResult);

            window.draw(title);
            
            if(challenge.isFinished()) result.draw(window, theme, challenge);
            else {
                if (player.isPlaying()) {
                guide.setString(listeningText);
                guide.setFillColor(theme.color("gold"));
            }
            else if (!hasListened) {
                guide.setString(startText);
                guide.setFillColor(theme.color("parchment"));
            }
            else {
                guide.setString(yourTurnText);
                guide.setFillColor(theme.color("parchment"));
            }

            int listens = challenge.listensLeft();
            if (!player.isPlaying() && challenge.position() == 0 && listens >= 0) {
                std::string info = noListensText;
                if (listens > 0) info = listensLeftText + std::to_string(listens);
                guide.setString(guide.getString() + "     " + info);
            }

            sf::FloatRect bounds = guide.getLocalBounds();
            guide.setOrigin(bounds.position + bounds.size / 2.f);
            guide.setPosition({640.f, 375.f});
            window.draw(guide);
            }

            window.display();
        }
    }
    catch (const MelodyError& e) {
        std::cout << "Game data error: " << e.what() << "\n";
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
    return 0;
}