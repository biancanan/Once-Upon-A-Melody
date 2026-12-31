#include <array>
#include "ButtonColumn.h"

namespace {
    constexpr float BUTTON_RADIUS = 26.f;
    constexpr float BUTTON_STEP = 64.f;
    constexpr float OUTLINE = 2.F;
    constexpr unsigned SYMBOL_SIZE = 26;
    constexpr std::array<ButtonAction,4> ACTIONS = {ButtonAction::Listen, ButtonAction::Restart, ButtonAction::Back, ButtonAction::Help};
    
    char32_t symbolOf(ButtonAction action){
        switch(action) {
            case ButtonAction::Listen:
                return U'\u266C';

            case ButtonAction::Restart:
                return U'R';

            case ButtonAction::Back:
                return U'\u2039';

            case ButtonAction::Help:
                return U'?';

            default:
                return U' ';
        }
    }
}

ButtonColumn::ButtonColumn(float centerX, float topY):centerX_(centerX), topY_(topY){}

float ButtonColumn::buttonY(std::size_t index) const {
    return topY_ + static_cast<float>(index) * BUTTON_STEP;
}

void ButtonColumn::draw(sf::RenderWindow& window, const Theme& theme) const {
    for(std::size_t i=0; i< ACTIONS.size(); i++){
        const bool isListen = ACTIONS[i] == ButtonAction::Listen;
        sf::CircleShape circle(BUTTON_RADIUS);
        circle.setOrigin({BUTTON_RADIUS, BUTTON_RADIUS});
        circle.setPosition({centerX_, buttonY(i)});
        circle.setFillColor(theme.color("panel"));
        circle.setOutlineThickness(OUTLINE);
        circle.setOutlineColor(theme.color((isListen)?"gold":"forgotten"));
        window.draw(circle);

        const sf::Font& font = isListen? theme.musicFont() : theme.textFont();
        sf::Text symbol(font, sf::String(symbolOf(ACTIONS[i])), SYMBOL_SIZE);

        const sf::FloatRect  bounds = symbol.getLocalBounds();
        symbol.setOrigin(bounds.position + bounds.size / 2.f);
        symbol.setPosition({centerX_, buttonY(i)});
        symbol.setFillColor(theme.color(isListen?"gold": "parchment"));
        window.draw(symbol);
    }
}

ButtonAction ButtonColumn::actionAt(sf::Vector2f point) const {
    for(std::size_t i = 0; i< ACTIONS.size(); i++){
        const sf::Vector2f center({centerX_, buttonY(i)});
        const sf::Vector2f difference = point - center;
        if(difference.lengthSquared() <= BUTTON_RADIUS * BUTTON_RADIUS) return ACTIONS[i];
    }
    return ButtonAction::None;
}

