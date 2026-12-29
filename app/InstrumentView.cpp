#include "InstrumentView.h"

sf::Color InstrumentView::flashColor(const sf::Color& normal, bool flashing, PressResult result, const Theme& theme) {
    if (flashing && result == PressResult::Correct) return theme.color("correct");
    if (flashing && result == PressResult::Wrong) return theme.color("wrong");
    return normal;
}