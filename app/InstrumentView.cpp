#include "InstrumentView.h"

sf::Color InstrumentView::flashColor(const sf::Color& normal, bool flashing, bool target, PressResult result, const Theme& theme) {
    if (flashing && result == PressResult::Correct) return theme.color("correct");
    if (flashing && result == PressResult::Wrong) return theme.color("wrong");
    if(target) return theme.color("gold");
    return normal;
}

void InstrumentView::drawCentered(sf::RenderWindow& window, sf::Text& text, sf::Vector2f center) {
    const sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.position + bounds.size / 2.f);
    text.setPosition(center);
    window.draw(text);
}