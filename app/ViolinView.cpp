#include <string>
#include "ViolinView.h"
namespace {
    constexpr float SPOT_RADIUS = 22.f;
    constexpr unsigned NOTE_SIZE = 16;
    constexpr unsigned KEY_SIZE = 16;
    constexpr unsigned LABEL_SIZE = 16;

    void drawCentered(sf::RenderWindow& window, sf::Text& text, sf::Vector2f center) {
        const sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin(bounds.position + bounds.size / 2.f);
        text.setPosition(center);
        window.draw(text);
    }
}

ViolinView::ViolinView(float left, float top, float width, float height, const Violin& violin, const std::vector<std::string>& fingers): left_(left), top_(top), width_(width), height_(height), violin_(violin), fingers_(fingers){}

sf::Vector2f ViolinView::spotCenter(std::size_t string, std::size_t position) const {
    const float bandHeight = height_ / static_cast<float>(violin_.stringCount());
    const float columnWidth = width_ / static_cast<float>(violin_.stringAt(string).positionCount());
    
    const float x = left_ + (static_cast<float>(position) + 0.5f) * columnWidth;
    const float y = top_ + (static_cast<float>(string) + 0.5f) * bandHeight;

    return {x,y};
}

void ViolinView::draw(sf::RenderWindow& window, const Theme& theme, int flashKey, PressResult flashResult, int targetKey) const {
    sf::RectangleShape wood({width_, height_});
    wood.setPosition({left_, top_});
    wood.setFillColor(theme.color("ebony"));
    wood.setOutlineThickness(2.f);
    wood.setOutlineColor(theme.color("violin"));
    window.draw(wood);

    for(std::size_t p = 0; p < fingers_.size(); p++){
        sf::Text finger(theme.textFont(),fingers_.at(p),LABEL_SIZE);
        finger.setFillColor(theme.color("forgotten"));
        drawCentered(window, finger, {spotCenter(0, p).x, top_ - 14.f});
    }

    for (std::size_t s = 0; s < violin_.stringCount(); s++) {
        const float thickness = 1.f + static_cast<float>(s);

        sf::RectangleShape line({width_, thickness});
        line.setPosition({left_, spotCenter(s, 0).y - thickness / 2.f});
        line.setFillColor(theme.color("parchment"));
        window.draw(line);

        const ViolinString& violinString = violin_.stringAt(s);
        for(std::size_t p = 0; p < violinString.positionCount(); p++){
            const Note& note = violinString.noteAt(p);
            const sf::Vector2f center = spotCenter(s, p);
            const bool flashing = note.getKeyNumber() == flashKey;
            const bool target = note.getKeyNumber() == targetKey;

            sf::CircleShape spot(SPOT_RADIUS);

            spot.setOrigin({SPOT_RADIUS, SPOT_RADIUS});
            spot.setPosition(center);
            spot.setFillColor(flashColor(theme.color("panel"), flashing, target, flashResult, theme));
            spot.setOutlineThickness(2.f);
            spot.setOutlineColor(theme.color("forgotten"));
            window.draw(spot);

            sf::Text name(theme.textFont(), note.displayName(), NOTE_SIZE);

            name.setFillColor(theme.color(target ? "ink" : "parchment"));
            drawCentered(window, name, center);

            sf::Text key(theme.textFont(), std::string(1, violinString.computerKeyAt(p)), KEY_SIZE);
            
            key.setFillColor(theme.color("gold"));
            drawCentered(window, key, center + sf::Vector2f(32.f, -14.f));
        }

    }
}
