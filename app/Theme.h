#ifndef THEME_H
#define THEME_H

#include <SFML/Graphics.hpp>
#include <map>
#include <string>

class Theme{
    private:
        std::map<std::string, sf::Color> colors_;
        sf::Font titleFont_;
        sf::Font textFont_;
        sf::Font musicFont_;

    public:
        explicit Theme(const std::string& path);
        sf::Color color(const std::string& name) const;
        const sf::Font& titleFont() const;
        const sf::Font& textFont() const;
        const sf::Font& musicFont() const;





};

#endif