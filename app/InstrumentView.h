#ifndef INSTRUMENTVIEW_H
#define INSTRUMENTVIEW_H

#include <SFML/Graphics.hpp>
#include "Theme.h"
#include "Challenge.h"

class InstrumentView {
    public:
        virtual ~InstrumentView() {};
        virtual void draw(sf::RenderWindow& window, const Theme& theme, int flashKey, PressResult flashResult, int targetKey) const = 0;

    protected:
        static sf::Color flashColor(const sf::Color& normal, bool flashing, bool target, PressResult result, const Theme& theme);
        static void drawCentered(sf::RenderWindow& window, sf::Text& text, sf::Vector2f center);

};

#endif