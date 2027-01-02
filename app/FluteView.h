#ifndef FLUTEVIEW_H
#define FLUTEVIEW_H

#include <SFML/Graphics.hpp>
#include <cstddef>
#include "Flute.h"
#include "InstrumentView.h"

class FluteView: public InstrumentView {
    private:
        float left_;
        float top_;
        float width_;
        float height_;
        Flute flute_;
        sf::Vector2f holeCenter(std::size_t hole) const;
        bool isTarget(std::size_t index, int targetNoteNumber) const;
        std::size_t shownFingering(int flashNoteNumber, int targetNoteNumber) const;
        static void drawHole(sf::RenderWindow& window, sf::Vector2f center, float radius, double coverage, const sf::Color& open, const sf::Color& closed);
        void drawTube(sf::RenderWindow& window, const Theme& theme, std::size_t shown) const;
        void drawCard(sf::RenderWindow& window, const Theme& theme, std::size_t index, int flashNoteNumber, PressResult flashResult, int targetNoteNumber) const;

    public:
        FluteView(float left, float top, float width, float height, const Flute& flute);
        void draw(sf::RenderWindow& window, const Theme& theme, int flashNoteNumber, PressResult flashResult, int targetNoteNumber) const override;
};
#endif