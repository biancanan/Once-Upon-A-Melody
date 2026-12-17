#include "StaffView.h"

namespace{
    constexpr int BOTTOM_LINE_STEP = 30; // Mi4, the bottom line of the treble staff
}

StaffView::StaffView(float left, float bottom, float width, float spacing): left_(left), bottom_(bottom), width_(width), spacing_(spacing){}

float StaffView::noteY(const Note& note) const {
    return bottom_ - (note.staffStep() - BOTTOM_LINE_STEP) * spacing_ / 2.f;
}

void StaffView::draw(sf::RenderWindow& window, const Melody& melody, const Theme& theme) const {
    float yCoordinateTopLine = bottom_ - 4 * spacing_;
    sf::RectangleShape parchment;
    parchment.setSize({width_ + 80, 4 * spacing_ + 140});
    parchment.setPosition({left_ - 40.f, yCoordinateTopLine - 70.f});
    parchment.setFillColor(theme.color("parchment"));
    window.draw(parchment);

    for(int i=0; i<5; i++){
        sf::RectangleShape line;
        line.setSize({width_, 2.f});
        line.setPosition({left_, bottom_ - static_cast<float>(i) * spacing_ - 1.f});
        line.setFillColor(theme.color("ink"));
        window.draw(line);
    }
}