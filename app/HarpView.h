#ifndef HARPVIEW_H
#define HARPVIEW_H

#include <SFML/Graphics.hpp>
#include <cstddef>
#include "InstrumentView.h"
#include "Harp.h"

class HarpView: public InstrumentView {
    private:
        float left_;
        float top_;
        float width_;
        float height_;
        Harp harp_;
        float stringX(std::size_t index) const;
        float curveY(float x) const;
        float baseY() const;
        void drawFrame(sf::RenderWindow& window, const Theme& theme) const;
        void drawStrings(sf::RenderWindow& window, const Theme& theme, int flashKey, PressResult flashResult, int targetKey) const;
        sf::FloatRect pedalArea(std::size_t slot) const;
        void drawPedals(sf::RenderWindow& window, const Theme& theme) const;

    public:
        int pedalClicked(sf::Vector2f point) const;
        void update(const Harp& harp);
        HarpView(float left, float top, float width, float height, const Harp& harp);
        void draw(sf::RenderWindow& window, const Theme& theme, int flashKey, PressResult flashResult, int targetKey) const override;

};
#endif