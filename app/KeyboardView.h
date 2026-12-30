#ifndef KEYBOARDVIEW_H
#define KEYBOARDVIEW_H

#include "Keyboard.h"
#include "Theme.h"
#include "InstrumentView.h"
#include "Challenge.h"
#include <SFML/Graphics.hpp>

class KeyboardView: public InstrumentView {
    private:
        float left_;
        float top_;
        float whiteWidth_;
        float whiteHeight_;
        Keyboard keyboard_;

    public:
        KeyboardView(float left, float top, float whiteWidth, float whiteHeight, const Keyboard& keyboard);
        void draw(sf::RenderWindow& window, const Theme& theme, int flashKey, PressResult flashResult, int targetKey) const override;


};

#endif