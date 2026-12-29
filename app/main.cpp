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
#include "ButtonColumn.h"
#include "ViolinView.h"

int main() {
       try {
        Melody melody = loadMelody("assets/melodies/piano_easy.json");
        Keyboard keyboard = loadKeyboard("assets/keyboards/piano_easy.json");
        Piano piano("Echo of the Notes", keyboard);
        Level level = loadLevel("assets/levels/piano.json", "easy");
        std::unique_ptr<SoundBank> sounds = std::make_unique<SoundBank>(keyboard);
        Challenge challenge(melody, piano, level);
        Theme theme("assets/themes/default.json");

        sf::Text title(theme.titleFont(), piano.chapter(), 40);
        title.setFillColor(theme.color("parchment"));
        title.setPosition({80.f, 36.f});

        nlohmann::json textsObject = readJsonFile("assets/texts/en.json");
        const std::string pianoLabel = textsObject.at("pianoLabel").get<std::string>();

        sf::Text eyebrow(theme.textFont(), "", 18);
        eyebrow.setFillColor(theme.color("gold"));
        eyebrow.setLetterSpacing(2.f);
        eyebrow.setPosition({80.f, 12.f});

        StaffView staff(100.f, 260.f, 980.f, 20.f);
        std::unique_ptr<InstrumentView> instrumentView;
        ButtonColumn buttons(1200.f, 52.f);

       sf::RenderWindow window(sf::VideoMode({1280u, 720u}), "My Window");
        window.setFramerateLimit(60);

        PressResult lastResult = PressResult::Ignored;
        sf::Clock flashClock;
        sf::Clock attemptClock;
        MelodyPlayer player;

        int lastKey = -1;

        const std::string startText = textsObject.at("start").get<std::string>();
        const std::string listeningText = textsObject.at("listening").get<std::string>();
        const std::string yourTurnText = textsObject.at("yourTurn").get<std::string>();
        const std::string listensLeftText = textsObject.at("listensLeft").get<std::string>();
        const std::string noListensText = textsObject.at("noListens").get<std::string>();

        sf::Text guide(theme.textFont(), "", 28);
        const std::string hintText = textsObject.at("hints").at("piano").get<std::string>();
        sf::Text hint(theme.textFont(), hintText, 18);
        hint.setFillColor(theme.color("forgotten"));
        const sf::FloatRect hintBounds = hint.getLocalBounds();
        hint.setOrigin(hintBounds.position + hintBounds.size / 2.f);
        hint.setPosition({640.f, 680.f});
        bool showHint = true;
        bool hasListened = false;

        ResultView result(640.f, 360.f, textsObject);

        auto startLevel = [&](const std::string& name) {
            level = loadLevel("assets/levels/piano.json", name);
            melody = loadMelody(level.melodyPath());
            keyboard = loadKeyboard(level.layoutPath());
            piano = Piano(piano.chapter(), keyboard);
            instrumentView = std::make_unique<KeyboardView>(240.f, 420.f, 80.f, 220.f, keyboard);
            challenge = Challenge(melody, piano, level);
            sounds = std::make_unique<SoundBank>(keyboard);
            std::string levelUpper = challenge.levelName();

            for(char& c : levelUpper) {
                 c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
            }

            std::string label = pianoLabel + levelUpper;
            eyebrow.setString(sf::String::fromUtf8(label.begin(), label.end()));
            attemptClock.restart();
            hasListened = false;
            player = MelodyPlayer();
            lastKey = -1;
            lastResult = PressResult::Ignored;
        };
        auto doAction = [&](ButtonAction action){
            if(action == ButtonAction::Listen) {
                if(!player.isPlaying() && challenge.startListening()){
                    player.start();
                    hasListened = true;
                }
            }
            else if (action == ButtonAction::Restart){
                startLevel(level.name());
            }
            else if (action == ButtonAction::Back){
                window.close();
            }
            else if (action == ButtonAction::Help){
                showHint = !showHint;
            }
        };

        startLevel("easy");

        while (window.isOpen()) {
            while (const std::optional event = window.pollEvent()) {
                if (event->is<sf::Event::Closed>()) {
                    window.close();
                }
                else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                    if (keyPressed->code == sf::Keyboard::Key::Escape) {
                        doAction(ButtonAction::Back);
                    }
                    else if (keyPressed->code == sf::Keyboard::Key::Space) {
                        doAction(ButtonAction::Listen);
                    }
                    else if(keyPressed->code == sf::Keyboard::Key::R){
                        if(challenge.isFinished()) doAction(ButtonAction::Restart);
                    }
                   else if(keyPressed->code == sf::Keyboard::Key::N){
                    if(challenge.isFinished() && level.hasNext()){
                        startLevel(level.nextName());
                    }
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
                else if(const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                    if (mousePressed->button == sf::Mouse::Button::Left) {
                        const sf::Vector2f point = window.mapPixelToCoords(mousePressed->position);
                        doAction(buttons.actionAt(point));
                    }
                }
            }

            player.update(melody, *sounds);

            window.clear(theme.color("night"));


            std::size_t current = challenge.position();
            if (player.isPlaying()) {
                current = player.currentNote();
            }
            staff.draw(window, melody, theme, current, player.isPlaying(), challenge);

            int flashKey = -1;
            if (flashClock.getElapsedTime() < sf::seconds(0.25f)) flashKey = lastKey;
            instrumentView->draw(window, theme, flashKey, lastResult);

            window.draw(eyebrow);
            window.draw(title);
            if(showHint) window.draw(hint);
            buttons.draw(window, theme);
            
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