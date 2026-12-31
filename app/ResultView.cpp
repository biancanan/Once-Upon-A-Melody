#include "ResultView.h"
#include <cmath>

namespace {
    constexpr float PI = 3.14159265f;

    constexpr float PANEL_WIDTH = 640.f;
    constexpr float PANEL_HEIGHT = 360.f;
    constexpr std::uint8_t SHADE_ALPHA = 200;

    constexpr float STAR_OUTER = 40.f;
    constexpr float STAR_INNER = 16.f;
    constexpr float STAR_GAP = 110.f;

    constexpr unsigned TITLE_SIZE = 56;
    constexpr unsigned ACCURACY_SIZE = 32;
    constexpr unsigned RESTART_SIZE = 26;

    constexpr float TITLE_OFFSET = -110.f;
    constexpr float STARS_OFFSET = -20.f;
    constexpr float ACCURACY_OFFSET = 70.f;
    constexpr float RESTART_OFFSET = 150.f;

    constexpr unsigned HINT_SIZE = 22;
    constexpr float HINT_OFFSET = 105.f;
}

ResultView::ResultView(float centerX, float centerY, const nlohmann::json& texts):centerX_(centerX), centerY_(centerY), finished_(texts.at("finished").get<std::string>()), accuracy_(texts.at("accuracy").get<std::string>()),rhythmHint_(texts.at("rhythmHint").get<std::string>()), restart_(texts.at("restart").get<std::string>()), nextLevel_(texts.at("nextLevel").get<std::string>()){}

void ResultView::drawStar(sf::RenderWindow& window, float x, float y, bool filled, const Theme& theme) {
    sf::ConvexShape star(10);
    for (std::size_t i = 0; i < 10; i++) {
        float angle = (-90.f + 36.f * static_cast<float>(i)) * PI / 180.f;
        float radius = (i % 2 == 0) ? STAR_OUTER : STAR_INNER;
        float px = std::cos(angle) * radius;
        float py = std::sin(angle) * radius;
        star.setPoint(i, {px, py});
    }
    star.setPosition({x,y});
    if(filled) star.setFillColor(theme.color("gold"));
    else star.setFillColor(sf::Color::Transparent);
    star.setOutlineThickness(2.f);
    star.setOutlineColor(theme.color("gold"));

    window.draw(star);
}

void ResultView::drawCentered(sf::RenderWindow& window, sf::Text& text, float y) const{
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.position + bounds.size / 2.f);
    text.setPosition({centerX_, y});
    window.draw(text);    
}

void ResultView::draw(sf::RenderWindow& window, const Theme& theme, const Challenge& challenge) const {
    sf::RectangleShape shade(sf::Vector2f(window.getSize()));
    sf::Color shadeColor = theme.color("night");
    shadeColor.a = SHADE_ALPHA;
    shade.setFillColor(shadeColor);
    window.draw(shade);

    sf::RectangleShape panel({PANEL_WIDTH, PANEL_HEIGHT});
    panel.setPosition({centerX_ - PANEL_WIDTH / 2.f, centerY_ - PANEL_HEIGHT / 2.f});
    panel.setFillColor(theme.color("parchment"));
    panel.setOutlineThickness(2.f);
    panel.setOutlineColor(theme.color("gold"));
    window.draw(panel);

    sf::Text title(theme.titleFont(), finished_, TITLE_SIZE);
    title.setFillColor(theme.color("gold"));
    drawCentered(window, title, centerY_ + TITLE_OFFSET);

    for (int s = 0; s < 3; s++) {
        float x = centerX_ + static_cast<float>(s - 1) * STAR_GAP;
        drawStar(window, x, centerY_ + STARS_OFFSET, s < challenge.stars(), theme);
    }

    std::string percent = std::to_string(static_cast<int>(std::lround(challenge.accuracy())));
    sf::Text accuracy(theme.textFont(), accuracy_ + percent + "%", ACCURACY_SIZE);
    accuracy.setFillColor(theme.color("ink"));
    drawCentered(window, accuracy, centerY_ + ACCURACY_OFFSET);

    if (challenge.missedRhythm()) {
        sf::Text hint(theme.textFont(), rhythmHint_, HINT_SIZE);
        hint.setFillColor(theme.color("wrong"));
        drawCentered(window, hint, centerY_ + HINT_OFFSET);
    }

    std::string options = restart_;

    if (challenge.hasNextLevel()) {
    options = nextLevel_ + "     " + restart_;
    }

    sf::Text restart(theme.textFont(), options, RESTART_SIZE);
    restart.setFillColor(theme.color("ink"));
    drawCentered(window, restart, centerY_ + RESTART_OFFSET);
}