#include "KeyboardView.h"
#include <vector>
#include <string>

KeyboardView::KeyboardView(float left, float top, float whiteWidth, float whiteHeight): left_(left), top_(top), whiteWidth_(whiteWidth), whiteHeight_(whiteHeight){}

void KeyboardView::draw(sf::RenderWindow& window, const Keyboard& keyboard, const Theme& theme) const {
    float blackWidth = whiteWidth_ * 0.6f;
    float blackHeight = whiteHeight_ * 0.62f;

    int whiteCount = 0;

    std::vector<sf::RectangleShape> blackKeys;
    std::vector<sf::Text> blackLabels;

    for(std::size_t i = 0; i < keyboard.keyCount(); i++){
        const Key& key = keyboard.keyAt(i);
        float x = left_ + static_cast<float>(whiteCount) * whiteWidth_;

        sf::Text label(theme.textFont(), std::string(1, key.getComputerKey()), 22);
        sf::FloatRect bounds = label.getLocalBounds();
        label.setOrigin({bounds.position.x + bounds.size.x / 2.f, 0.f});

        if(!key.isBlack()){
            sf::RectangleShape whiteKey;
            whiteKey.setSize({whiteWidth_, whiteHeight_});
            whiteKey.setPosition({x, top_});
            whiteKey.setFillColor(theme.color("parchment"));
            whiteKey.setOutlineThickness(-1.f);
            whiteKey.setOutlineColor(theme.color("ink"));
            window.draw(whiteKey);

            label.setPosition({x + whiteWidth_ / 2.f, top_ + whiteHeight_ - 40.f});
            label.setFillColor(theme.color("ink"));
            window.draw(label);

            whiteCount++;
        } else {
            sf::RectangleShape blackKey;
            blackKey.setSize({blackWidth, blackHeight});
            blackKey.setPosition({x - blackWidth / 2.f, top_});
            blackKey.setFillColor(theme.color("ebony"));
            blackKeys.push_back(blackKey);

            label.setPosition({x, top_ + blackHeight - 36.f});
            label.setFillColor(theme.color("parchment"));
            blackLabels.push_back(label);
        }
    }
    for(const sf::RectangleShape& blackKey : blackKeys){
        window.draw(blackKey);
    }

    for(const sf::Text& label: blackLabels){
        window.draw(label);
    }
}