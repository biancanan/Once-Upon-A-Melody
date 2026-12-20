#include "Theme.h"
#include "DataLoader.h"
#include <cstdint>
#include <stdexcept>

Theme::Theme(const std::string& path){
    nlohmann::json data = readJsonFile(path);
    const nlohmann::json colorsObject = data.at("colors");
    for(const auto& item: colorsObject.items()){
        const nlohmann::json& rgb = item.value();
        std::uint8_t r = rgb.at(0).get<std::uint8_t>();
        std::uint8_t g = rgb.at(1).get<std::uint8_t>();
        std::uint8_t b = rgb.at(2).get<std::uint8_t>();

        sf::Color rgbColor(r, g, b);

        colors_[item.key()] = rgbColor;
    }
    
    const nlohmann::json fontObject = data.at("fonts");
    std::string titlePath = fontObject.at("title").get<std::string>();
    bool titleOpened = titleFont_.openFromFile(titlePath);
    if (!titleOpened) {
        throw std::runtime_error("Cannot open font: " + titlePath);
    }

    std::string textPath = fontObject.at("text").get<std::string>();
    bool textOpened = textFont_.openFromFile(textPath);
    if (!textOpened) {
        throw std::runtime_error("Cannot open font: " + textPath);
    }   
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