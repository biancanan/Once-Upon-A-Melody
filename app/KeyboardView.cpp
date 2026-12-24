#include "KeyboardView.h"
#include <vector>
#include <string>
#include "Note.h"

KeyboardView::KeyboardView(float left, float top, float whiteWidth, float whiteHeight): left_(left), top_(top), whiteWidth_(whiteWidth), whiteHeight_(whiteHeight){}

void KeyboardView::draw(sf::RenderWindow& window, const Keyboard& keyboard, const Theme& theme, int flashKey, PressResult flashResult) const {
    float blackWidth = whiteWidth_ * 0.6f;
    float blackHeight = whiteHeight_ * 0.62f;

    int whiteCount = 0;

    std::vector<sf::RectangleShape> blackKeys;
    std::vector<sf::Text> blackLabels;

    for(std::size_t i = 0; i < keyboard.keyCount(); i++){
        const Key& key = keyboard.keyAt(i);
        bool flashing = key.getKeyNumber() == flashKey;
        float x = left_ + static_cast<float>(whiteCount) * whiteWidth_;

        sf::Text label(theme.textFont(), std::string(1, key.getComputerKey()), 22);
        sf::FloatRect bounds = label.getLocalBounds();
        label.setOrigin({bounds.position.x + bounds.size.x / 2.f, 0.f});

        sf::Text noteName(theme.textFont(), Note::keyLabel(key.getKeyNumber()), 16);
        sf::FloatRect nameBounds = noteName.getLocalBounds();
        noteName.setOrigin({nameBounds.position.x + nameBounds.size.x / 2.f, nameBounds.position.y + nameBounds.size.y});

        if(!key.isBlack()){
            sf::RectangleShape whiteKey;
            whiteKey.setSize({whiteWidth_, whiteHeight_});
            whiteKey.setPosition({x, top_});
            whiteKey.setFillColor(theme.color("parchment"));

            if(flashing && flashResult == PressResult::Correct) whiteKey.setFillColor(theme.color("correct"));
            else if(flashing && flashResult == PressResult::Wrong) whiteKey.setFillColor(theme.color("wrong"));

            whiteKey.setOutlineThickness(-1.f);
            whiteKey.setOutlineColor(theme.color("ink"));
            window.draw(whiteKey);

            label.setPosition({x + whiteWidth_ / 2.f, top_ + whiteHeight_ - 40.f});
            label.setFillColor(theme.color("ink"));
            window.draw(label);

            noteName.setPosition({x + whiteWidth_ / 2.f, top_ + whiteHeight_ - 46.f});
            noteName.setFillColor(theme.color("ink"));
            window.draw(noteName);

            whiteCount++;
        } else {
            sf::RectangleShape blackKey;
            blackKey.setSize({blackWidth, blackHeight});
            blackKey.setPosition({x - blackWidth / 2.f, top_});
            blackKey.setFillColor(theme.color("ebony"));

            if(flashing && flashResult == PressResult::Correct) blackKey.setFillColor(theme.color("correct"));
            else if(flashing && flashResult == PressResult::Wrong) blackKey.setFillColor(theme.color("wrong"));

            blackKeys.push_back(blackKey);

            label.setPosition({x, top_ + blackHeight - 36.f});
            label.setFillColor(theme.color("parchment"));
            blackLabels.push_back(label);

            noteName.setPosition({x, top_ + blackHeight - 40.f});
            noteName.setFillColor(theme.color("parchment"));
            blackLabels.push_back(noteName);
        }
    }
    for(const sf::RectangleShape& blackKey : blackKeys){
        window.draw(blackKey);
    }

    for(const sf::Text& label: blackLabels){
        window.draw(label);
    }
}