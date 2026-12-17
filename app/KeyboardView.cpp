#include "KeyboardView.h"
#include <vector>

KeyboardView::KeyboardView(float left, float top, float whiteWidth, float whiteHeight): left_(left), top_(top), whiteWidth_(whiteWidth), whiteHeight_(whiteHeight){}

void KeyboardView::draw(sf::RenderWindow& window, const Keyboard& keyboard, const Theme& theme) const {
    float blackWidth = whiteWidth_ * 0.6f;
    float blackHeight = whiteHeight_ * 0.62f;

    int whiteCount = 0;

    std::vector<sf::RectangleShape> blackKeys;

    for(std::size_t i = 0; i < keyboard.keyCount(); i++){
        const Key& key = keyboard.keyAt(i);
        float x = left_ + static_cast<float>(whiteCount) * whiteWidth_;

        if(!key.isBlack()){
            sf::RectangleShape whiteKey;
            whiteKey.setSize({whiteWidth_, whiteHeight_});
            whiteKey.setPosition({x, top_});
            whiteKey.setFillColor(theme.color("parchment"));
            whiteKey.setOutlineThickness(-1.f);
            whiteKey.setOutlineColor(theme.color("ink"));
            window.draw(whiteKey);
            whiteCount++;
        } else {
            sf::RectangleShape blackKey;
            blackKey.setSize({blackWidth, blackHeight});
            blackKey.setPosition({x - blackWidth / 2.f, top_});
            blackKey.setFillColor(theme.color("ebony"));
            blackKeys.push_back(blackKey);
        }
    }
    for(const sf::RectangleShape& blackKey : blackKeys){
        window.draw(blackKey);
    }
}