#include "HarpView.h"
#include <string>
#include <vector>

namespace {
    constexpr float SPOT_RADIUS = 19.f;
    constexpr float STRING_WIDTH = 3.f;
    constexpr unsigned TEXT_SIZE = 16;
    constexpr float WOOD = 14.f;
    constexpr int CURVE_PARTS = 40;
}

HarpView::HarpView(float left, float top, float width, float height, const Harp& harp): left_(left), top_(top), width_(width), height_(height), harp_(harp) {}

float HarpView::stringX(std::size_t index) const {
    const float columnWidth = width_ / static_cast<float>(harp_.stringCount());
    return left_ + (static_cast<float>(index) + 0.5f) * columnWidth;
}

float HarpView::curveY(float x) const {
    const float progress = (x - left_) / width_;
    const float maxDrop = height_ * 0.3f;
    return top_ + WOOD + maxDrop * progress * progress;
}

float HarpView::baseY() const {
    return top_ + height_ * 0.62f;
}

void HarpView::drawFrame(sf::RenderWindow& window, const Theme& theme) const {
    const sf::Color wood = theme.color("wood");
    sf::VertexArray curve(sf::PrimitiveType::TriangleStrip);

    for(int i = 0; i <= CURVE_PARTS; i++) {
        const float x = left_ + width_ * static_cast<float>(i) / static_cast<float>(CURVE_PARTS);
        const sf::Vector2f topPosition(x, curveY(x) - WOOD);
        const sf::Vertex topPoint{topPosition, wood};
        curve.append(topPoint);

        const sf::Vector2f bottomPosition(x, curveY(x));
        const sf::Vertex bottomPoint{bottomPosition, wood};
        curve.append(bottomPoint);
    }
    
    window.draw(curve);

    sf::RectangleShape pillar({WOOD, baseY() - top_});
    pillar.setPosition({left_ - WOOD, top_});
    pillar.setFillColor(wood);

    window.draw(pillar);

    sf::RectangleShape base({width_ + 2.f * WOOD, 10.f});
    base.setPosition({left_ - WOOD, baseY()});
    base.setFillColor(wood);
    window.draw(base);
}

void HarpView::drawStrings(sf::RenderWindow& window, const Theme& theme, int flashKey, PressResult flashResult, int targetKey) const {
    for (std::size_t i = 0; i < harp_.stringCount(); i++) {
        
        const int noteIndex = harp_.noteAt(i).staffStep() % 7;
        std::string color = "parchment";
        if (noteIndex == 0) color = "stringDo";
        if (noteIndex == 3) color = "stringFa";

        const int keyNumber = harp_.keyFor(harp_.computerKeyAt(i));
        const bool flashing = keyNumber == flashKey;
        const bool target = keyNumber == targetKey;

        // coarda
        const float x = stringX(i);
        const float thickness = (flashing || target) ? 7.f : 3.f;

        sf::RectangleShape line({thickness, baseY() - curveY(x)});
        line.setPosition({x - thickness / 2.f, curveY(x)});
        line.setFillColor(flashColor(theme.color(color), flashing, target, flashResult, theme));
        window.draw(line);

        std::string label = harp_.noteAt(i).displayName();
        const int pedal = harp_.pedalAt(static_cast<std::size_t>(noteIndex));
        if (pedal == -1) label += "b";
        if (pedal == 1) label += "#";

        sf::Text name(theme.textFont(), label, TEXT_SIZE);
        name.setFillColor(theme.color(target ? "gold" : "parchment"));
        drawCentered(window, name, {x, baseY() + 22.f});

        sf::Text key(theme.textFont(), std::string(1, harp_.computerKeyAt(i)), TEXT_SIZE);
        key.setFillColor(theme.color("gold"));
        drawCentered(window, key, {x, baseY() + 40.f});
    }
}

void HarpView::draw(sf::RenderWindow& window, const Theme& theme, int flashKey, PressResult flashResult, int targetKey) const {
    drawFrame(window, theme);
    drawStrings(window, theme, flashKey, flashResult, targetKey);
}