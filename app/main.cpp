#include <iostream>
#include <exception>
#include <SFML/Graphics.hpp>
#include <optional>
#include <cctype>
#include <cstddef>
#include <string>
#include <memory>
#include <vector>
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
#include "HarpView.h"

namespace {
    constexpr int LOWEST_KEY = 42;
    constexpr int HIGHEST_KEY = 72;
    char digitOf(sf::Keyboard::Key code) {
        if (code < sf::Keyboard::Key::Num1 || code > sf::Keyboard::Key::Num4) return '\0';
        return static_cast<char>('1' + static_cast<int>(code) - static_cast<int>(sf::Keyboard::Key::Num1));
    }
}

int main() {
       try {
        nlohmann::json textsObject = readJsonFile("assets/texts/en.json");
        nlohmann::json soundsObject = readJsonFile("assets/instruments/sounds.json");
        const std::string pianoChapter = textsObject.at("pianoChapter").get<std::string>();

        std::string instrumentName = "piano";
        Level level = loadLevel("assets/levels/piano.json", "easy");
        Melody melody = loadMelody(level.melodyPath());
        std::unique_ptr<Instrument> instrument = std::make_unique<Piano>(pianoChapter, loadKeyboard(level.layoutPath()));
        std::unique_ptr<SoundBank> sounds;
        Challenge challenge(melody, *instrument, level);
        Theme theme("assets/themes/default.json");

        sf::Text title(theme.titleFont(), instrument->chapter(), 40);
        title.setFillColor(theme.color("parchment"));
        title.setPosition({80.f, 36.f});

        sf::Text eyebrow(theme.textFont(), "", 18);
        eyebrow.setFillColor(theme.color("gold"));
        eyebrow.setLetterSpacing(2.f);
        eyebrow.setPosition({80.f, 12.f});

        StaffView staff(100.f, 260.f, 980.f, 20.f);
        std::unique_ptr<InstrumentView> instrumentView;
        ButtonColumn buttons(1200.f, 52.f);

       sf::RenderWindow window(sf::VideoMode({1280u, 720u}), "My Window");
        window.setFramerateLimit(60);
        window.setKeyRepeatEnabled(false);

        PressResult lastResult = PressResult::Ignored;
        sf::Clock flashClock;
        sf::Clock attemptClock;
        MelodyPlayer player;

        int lastKey = -1;
        bool skipText = false;
        bool shiftHeld = false;
        char typedDigit = '\0';

        const std::string startText = textsObject.at("start").get<std::string>();
        const std::string listeningText = textsObject.at("listening").get<std::string>();
        const std::string yourTurnText = textsObject.at("yourTurn").get<std::string>();
        const std::string listensLeftText = textsObject.at("listensLeft").get<std::string>();
        const std::string noListensText = textsObject.at("noListens").get<std::string>();

        sf::Text guide(theme.textFont(), "", 28);

        sf::Text hint(theme.textFont(), "", 18);
        hint.setFillColor(theme.color("forgotten"));
        bool showHint = true;
        bool hasListened = false;

        ResultView result(640.f, 360.f, textsObject);

        auto startLevel = [&](const std::string& name) {
            level = loadLevel("assets/levels/" + instrumentName + ".json", name);
            melody = loadMelody(level.melodyPath());

            if (instrumentName == "violin") {
                const Violin violin = loadViolin(level.layoutPath());
                instrumentView = std::make_unique<ViolinView>(240.f, 420.f, 800.f, 220.f, violin, textsObject.at("fingers").get<std::vector<std::string>>());
                instrument = std::make_unique<Violin>(violin);
            }
            else if(instrumentName == "harp") {
                const Harp harp = loadHarp(level.layoutPath());
                instrumentView = std::make_unique<HarpView>(240.f, 420.f, 800.f, 220.f, harp);
                instrument = std::make_unique<Harp>(harp);
            }
            else {
                const Keyboard keyboard = loadKeyboard(level.layoutPath());
                instrumentView = std::make_unique<KeyboardView>(240.f, 420.f, 80.f, 220.f, keyboard);
                instrument = std::make_unique<Piano>(pianoChapter, keyboard);
            }

            challenge = Challenge(melody, *instrument, level);
            title.setString(instrument->chapter());

            std::string levelUpper = challenge.levelName();

            for(char& c : levelUpper) {
                 c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
            }

            std::string label = textsObject.at("labels").at(instrumentName).get<std::string>() + levelUpper;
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

        auto startInstrument = [&](const std::string& name) {
            instrumentName = name;

            const nlohmann::json& sound = soundsObject.at(name);
            sounds = std::make_unique<SoundBank>(LOWEST_KEY, HIGHEST_KEY,
                sound.at("harmonics").get<std::vector<double>>(),
                sound.at("decay").get<double>(),
                sound.at("seconds").get<double>());

            hint.setString(textsObject.at("hints").at(name).get<std::string>());
            const sf::FloatRect hintBounds = hint.getLocalBounds();
            hint.setOrigin(hintBounds.position + hintBounds.size / 2.f);
            hint.setPosition({640.f, 680.f});

            startLevel("easy");
        };

        startInstrument("piano");

        while (window.isOpen()) {
            while (const std::optional event = window.pollEvent()) {
                if (event->is<sf::Event::Closed>()) {
                    window.close();
                }
                else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                    shiftHeld = keyPressed->shift;
                    typedDigit = digitOf(keyPressed->code);
                    if (keyPressed->code == sf::Keyboard::Key::Escape) {
                        doAction(ButtonAction::Back);
                    }
                    else if (keyPressed->code == sf::Keyboard::Key::Space) {
                        doAction(ButtonAction::Listen);
                    }
                    else if(keyPressed->code == sf::Keyboard::Key::R){
                        if(challenge.isFinished()) {
                            doAction(ButtonAction::Restart);
                            skipText = true;
                        }
                    }
                    else if (keyPressed->code == sf::Keyboard::Key::Tab) {
                        if (instrumentName == "piano") startInstrument("violin");
                        else if (instrumentName == "violin") startInstrument("harp");
                        else startInstrument("piano");
                    }
                    else if(keyPressed->code == sf::Keyboard::Key::N){
                    if(challenge.isFinished() && level.hasNext()){
                        startLevel(level.nextName());
                        skipText = true;
                    }
                   }

                }
                else if (const auto* textEntered = event->getIf<sf::Event::TextEntered>()) {
                    if (skipText) skipText = false;
                    else if (textEntered->unicode < 128 && !player.isPlaying()) {
                        char c = static_cast<char>(std::toupper(static_cast<int>(textEntered->unicode)));
                        if (typedDigit != '\0') c = typedDigit;
                        lastResult = challenge.press(c, attemptClock.getElapsedTime().asSeconds(), shiftHeld);
                        lastKey = instrument->keyFor(c);
                        sounds->play(instrument->noteFor(c, shiftHeld));
                        flashClock.restart();
                        }
                    }
                else if(const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                    if (mousePressed->button == sf::Mouse::Button::Left) {
                        const sf::Vector2f point = window.mapPixelToCoords(mousePressed->position);
                        doAction(buttons.actionAt(point));
                        auto* harp = dynamic_cast<Harp*>(instrument.get());
                        auto* harpView = dynamic_cast<HarpView*>(instrumentView.get());

                        if(harp != nullptr && harpView != nullptr) {
                            const int pedal = harpView->pedalClicked(point);

                            if(pedal != -1) {
                                harp->movePedal(static_cast<std::size_t>(pedal));
                                harpView->update(*harp);
                                challenge.useInstrument(*harp);
                            }
                        }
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
            
            int targetKey = -1;
            if(level.name() == "easy" && current < melody.noteCount()) targetKey = melody.noteAt(current).getKeyNumber();

            instrumentView->draw(window, theme, flashKey, lastResult, targetKey);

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