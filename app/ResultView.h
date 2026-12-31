#ifndef RESULTVIEW_H
#define RESULTVIEW_H

#include <SFML/Graphics.hpp>
#include <json/json.hpp>
#include <string>
#include "Theme.h"
#include "Challenge.h"

class ResultView{
    private:
        float centerX_;
        float centerY_;
        std::string finished_;
        std::string accuracy_;
        std::string rhythmHint_;
        std::string restart_;
        std::string nextLevel_;
        static void drawStar(sf::RenderWindow& window, float x, float y, bool filled, const Theme& theme);
        void drawCentered(sf::RenderWindow& window, sf::Text& text, float y) const;

    public:
        ResultView(float centerX, float centerY, const nlohmann::json& texts);
        void draw(sf::RenderWindow& window, const Theme& theme, const Challenge& challenge) const;
};
#endif