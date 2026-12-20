#ifndef STAFFVIEW_H
#define STAFFVIEW_H

#include "Note.h"
#include "Melody.h"
#include "Theme.h"
#include "Challenge.h"
#include <SFML/Graphics.hpp>

class StaffView {
    private:
        float left_;
        float bottom_;
        float width_;
        float spacing_;

        float noteY(const Note& note) const;

    public:
        StaffView(float left, float bottom, float width, float spacing);
        void draw(sf::RenderWindow& window, const Melody& melody, const Theme& theme, std::size_t current, bool listening, const Challenge& challenge) const;

};
#endif