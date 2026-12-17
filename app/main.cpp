#include <iostream>
#include <exception>
#include <SFML/Graphics.hpp>
#include <optional>
#include "Challenge.h"
#include "DataLoader.h"
#include "Theme.h"
#include "StaffView.h"
#include "KeyboardView.h"


int main() {
       try {
        Melody melody = loadMelody("assets/melodies/piano_easy.json");
        Keyboard keyboard = loadKeyboard("assets/keyboards/piano_easy.json");

        Theme theme("assets/themes/default.json");

        sf::Text title(theme.titleFont(), melody.getTitle(), 48);
        title.setFillColor(theme.color("gold"));
        title.setPosition({60.f, 30.f});

        StaffView staff(100.f, 260.f, 1080.f, 20.f);
        KeyboardView piano(240.f, 420.f, 80.f, 220.f);

       sf::RenderWindow window(sf::VideoMode({1280u, 720u}), "My Window");
        window.setFramerateLimit(60);

        while(window.isOpen()) {
            while(const std::optional event = window.pollEvent()){
                if(event->is<sf::Event::Closed>()){
                    window.close();
                } else if(const auto* key = event->getIf<sf::Event::KeyPressed>()){
                    if(key->code == sf::Keyboard::Key::Escape) window.close();
                }
            }
            window.clear(theme.color("night"));
            staff.draw(window, melody, theme);
            piano.draw(window, keyboard, theme);
            window.draw(title);
            window.display();
        }
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
   return 0; 
}
