#ifndef KEYBOARDVIEW_H
#define KEYBOARDVIEW_H

#include "Keyboard.h"
#include "Theme.h"
#include "Challenge.h"
#include <SFML/Graphics.hpp>

class KeyboardView{
    private:
        float left_;
        float top_;
        float whiteWidth_;
        float whiteHeight_;

    public:
        KeyboardView(float left, float top, float whiteWidth, float whiteHeight);
        void draw(sf::RenderWindow& window, const Keyboard& keyboard, const Theme& theme, int flashKey, PressResult flashResult) const;


};

#endif