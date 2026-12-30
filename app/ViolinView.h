#ifndef VIOLINVIEW_H
#define VIOLINVIEW_H

#include <cstddef>
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "InstrumentView.h"
#include "Violin.h"

class ViolinView: public InstrumentView {
    private:
        float left_;
        float top_;
        float width_;
        float height_;
        Violin violin_;
        std::vector<std::string> fingers_;
        sf::Vector2f spotCenter(std::size_t string, std::size_t position) const;

    public:
    ViolinView(float left, float top, float width, float height, const Violin& violin,const std::vector<std::string>& fingers);
    void draw(sf::RenderWindow& window, const Theme& theme, int flashKey, PressResult flashResult, int targetKey) const override;


};

#endif