#include "FluteView.h"
#include <array>
#include <string>

namespace {
    constexpr unsigned TEXT_SIZE = 16;
    constexpr std::size_t HOLES = 6;
    constexpr float TUBE_HEIGHT = 52.f;
    constexpr float CARD_GAP = 8.f;
    constexpr std::array<float, HOLES> HOLE_PLACES = {0.40f, 0.48f, 0.56f, 0.72f, 0.80f, 0.88f};
}

FluteView::FluteView(float left, float top, float width, float height, const Flute& flute): left_(left), top_(top), width_(width), height_(height), flute_(flute) {}

sf::Vector2f FluteView::holeCenter(std::size_t hole) const {
    const float x = left_ + width_ * HOLE_PLACES.at(hole);
    const float y = top_ + TUBE_HEIGHT / 2.f;
    return {x, y};
}

void FluteView::drawHole(sf::RenderWindow& window, sf::Vector2f center, float radius, double coverage, const sf::Color& open, const sf::Color& closed) {
    sf::CircleShape hole(radius);
    hole.setOrigin({radius, radius});
    hole.setPosition(center);
    hole.setFillColor(open);
    hole.setOutlineThickness(1.5f);
    hole.setOutlineColor(closed);
    window.draw(hole);

    const float fingerRadius = radius * static_cast<float>(coverage);
    sf::CircleShape finger(fingerRadius);
    finger.setOrigin({fingerRadius, fingerRadius});
    finger.setPosition(center);
    finger.setFillColor(closed);
    window.draw(finger);
}

void FluteView::drawTube(sf::RenderWindow& window, const Theme& theme, std::size_t shown) const {
    const float radius = TUBE_HEIGHT / 2.f;
    const sf::Color silver = theme.color("silver");
    const sf::Color ebony = theme.color("ebony");

    sf::RectangleShape tube({width_ - TUBE_HEIGHT, TUBE_HEIGHT});
    tube.setPosition({left_ + radius, top_});
    tube.setFillColor(silver);
    window.draw(tube);

    sf::CircleShape end(radius);
    end.setFillColor(silver);
    end.setPosition({left_, top_});
    window.draw(end);
    end.setPosition({left_ + width_ - TUBE_HEIGHT, top_});
    window.draw(end);

    drawHole(window, {left_ + width_ * 0.1f, top_ + radius}, 13.f, 1.0, silver, ebony);

    for (std::size_t hole = 0; hole < HOLES; hole++) {
        double coverage = 0.0;
        if (shown < flute_.fingeringCount()) coverage = flute_.fingeringAt(shown).coverage(hole);
        drawHole(window, holeCenter(hole), 16.f, coverage, silver, ebony);
    }
}

bool FluteView::isTarget(std::size_t index, int targetNoteNumber) const {
    const int noteNumber = flute_.fingeringAt(index).note().getKeyNumber();
    return targetNoteNumber == noteNumber || targetNoteNumber == noteNumber + flute_.shiftOffset();
}

std::size_t FluteView::shownFingering(int flashNoteNumber, int targetNoteNumber) const {
    std::size_t shown = flute_.fingeringCount();

    for (std::size_t i = 0; i < flute_.fingeringCount(); i++) {
        if (flute_.fingeringAt(i).note().getKeyNumber() == flashNoteNumber) return i;
        if (isTarget(i, targetNoteNumber)) shown = i;
    }

    return shown;
}

void FluteView::drawCard(sf::RenderWindow& window, const Theme& theme, std::size_t index, int flashNoteNumber, PressResult flashResult, int targetNoteNumber) const {
    const Fingering& fingering = flute_.fingeringAt(index);
    const int noteNumber = fingering.note().getKeyNumber();
    const bool flashing = noteNumber == flashNoteNumber;
    const bool target = isTarget(index, targetNoteNumber);
    const bool lit = flashing || target;

    const sf::Color background = flashColor(theme.color("panel"), flashing, target, flashResult, theme);
    const sf::Color writing = theme.color(lit ? "ink" : "parchment");

    const float columnWidth = width_ / static_cast<float>(flute_.fingeringCount());
    const sf::Vector2f size(columnWidth - CARD_GAP, height_ - TUBE_HEIGHT - 30.f);
    const sf::Vector2f corner(left_ + static_cast<float>(index) * columnWidth + CARD_GAP / 2.f, top_ + height_ - size.y);
    const float middle = corner.x + size.x / 2.f;

    sf::RectangleShape card(size);
    card.setPosition(corner);
    card.setFillColor(background);
    card.setOutlineThickness(2.f);
    card.setOutlineColor(theme.color("forgotten"));
    window.draw(card);

    std::string label(1, fingering.computerKey());
    if (target && targetNoteNumber != noteNumber) label = "Shift + " + label;

    sf::Text keyText(theme.textFont(), label, TEXT_SIZE + 4);
    keyText.setFillColor(theme.color(lit ? "ink" : "gold"));
    drawCentered(window, keyText, {middle, corner.y + 24.f});

    for (std::size_t hole = 0; hole < HOLES; hole++) {
        const float x = middle + (static_cast<float>(hole) - 2.5f) * 12.f;
        drawHole(window, {x, corner.y + size.y / 2.f}, 4.f, fingering.coverage(hole), background, writing);
    }

    sf::Text nameText(theme.textFont(), fingering.note().displayName(), TEXT_SIZE);
    nameText.setFillColor(writing);
    drawCentered(window, nameText, {middle, corner.y + size.y - 24.f});
}

void FluteView::draw(sf::RenderWindow& window, const Theme& theme, int flashNoteNumber, PressResult flashResult, int targetNoteNumber) const {
    drawTube(window, theme, shownFingering(flashNoteNumber, targetNoteNumber));

    for (std::size_t i = 0; i < flute_.fingeringCount(); i++) {
        drawCard(window, theme, i, flashNoteNumber, flashResult, targetNoteNumber);
    }
}