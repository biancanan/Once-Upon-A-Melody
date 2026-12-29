#include "Theme.h"
#include "DataLoader.h"
#include <cstdint>
#include <stdexcept>

namespace {
    void openFont(sf::Font& font, const std::string& path) {
        if (!font.openFromFile(path)) {
            throw std::runtime_error("Cannot open font: " + path);
        }
    }
}

Theme::Theme(const std::string& path){
    nlohmann::json data = readJsonFile(path);
    const nlohmann::json& colorsObject = data.at("colors");
    for(const auto& item: colorsObject.items()){
        const nlohmann::json& rgb = item.value();
        std::uint8_t r = rgb.at(0).get<std::uint8_t>();
        std::uint8_t g = rgb.at(1).get<std::uint8_t>();
        std::uint8_t b = rgb.at(2).get<std::uint8_t>();

        sf::Color rgbColor(r, g, b);

        colors_[item.key()] = rgbColor;
    }
    
    const nlohmann::json& fontObject = data.at("fonts");
    openFont(titleFont_, fontObject.at("title").get<std::string>());
    openFont(textFont_, fontObject.at("text").get<std::string>());
    openFont(musicFont_, fontObject.at("music"). get<std::string>());
}

sf::Color Theme::color(const std::string& name) const {
    auto it = colors_.find(name);
    if(it == colors_.end()){
        throw std::invalid_argument("Unknown color: " + name);
    } 
    return it->second;   
}

const sf::Font& Theme::titleFont() const {
    return titleFont_;
}

const sf::Font& Theme::textFont() const {
    return textFont_;
}

const sf::Font& Theme::musicFont() const {
    return musicFont_;
}