#ifndef BUTTONCOLUMN_H
#define BUTTONCOLUMN_H

#include <SFML/Graphics.hpp>
#include <cstddef>
#include "Theme.h"


enum class ButtonAction {Listen, Restart, Back, Help, None};

class ButtonColumn {
    private:
        float centerX_;
        float topY_;
        float buttonY(std::size_t index) const;

    public:
        ButtonColumn(float centerX, float topY);
        void draw(sf::RenderWindow& window, const Theme& theme) const;
        ButtonAction actionAt(sf::Vector2f point) const;
};
#endif