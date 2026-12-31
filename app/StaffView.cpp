#include "StaffView.h"

namespace{
    constexpr int BOTTOM_LINE_STEP = 30; // Mi4, the bottom line of the treble staff
    constexpr int MIDDLE_LINE_STEP = 34; // Si4, the middle line of the treble staff
    constexpr char32_t TREBLE_CLEF = U'\U0001D11E';
    constexpr float CLEF_OFFSET = 8.f;
    constexpr float NOTES_START = 110.f;   // room for the clef before the first note
    constexpr float NOTES_END = 40.f;
    constexpr float HOLLOW_OUTLINE = -3.f;
    constexpr float DOT_RADIUS = 3.f;
    constexpr float DOT_OFFSET = 22.f; 
}

StaffView::StaffView(float left, float bottom, float width, float spacing): left_(left), bottom_(bottom), width_(width), spacing_(spacing){}

float StaffView::noteY(const Note& note) const {
    return bottom_ - (note.staffStep() - BOTTOM_LINE_STEP) * spacing_ / 2.f;
}

void StaffView::draw(sf::RenderWindow& window, const Melody& melody, const Theme& theme,std::size_t current, bool listening, const Challenge& challenge) const {
    float yCoordinateTopLine = bottom_ - 4.f * spacing_;
    sf::RectangleShape parchment;
    parchment.setSize({width_ + 80.f, 4.f * spacing_ + 160});
    parchment.setPosition({left_ - 40.f, yCoordinateTopLine - 70.f});
    parchment.setFillColor(theme.color("parchment"));
    window.draw(parchment);

    for(int i=0; i<5; i++){
        sf::RectangleShape line;
        line.setSize({width_, 2.f});
        line.setPosition({left_, bottom_ - static_cast<float>(i) * spacing_ - 1.f});
        line.setFillColor(theme.color("ink"));
        window.draw(line);
    }
    const float staffHeight = 4.f * spacing_;
    sf::Text clef(theme.musicFont(), sf::String(TREBLE_CLEF), static_cast<unsigned>(staffHeight));
    clef.setPosition({left_ + CLEF_OFFSET, yCoordinateTopLine});
    clef.setFillColor(theme.color("ink"));
    window.draw(clef);

    float noteGap = (width_ - NOTES_START - NOTES_END) / static_cast<float>(melody.noteCount());
    float radius = spacing_ * 0.5f;

    for(std::size_t i = 0; i<melody.noteCount(); i++){
        if(!challenge.showNote(i, listening)) continue;

        const Note& note = melody.noteAt(i);

        sf::Color noteColor = theme.color("ink");

        if(i < current && !listening) {
            if(challenge.wasCorrect(i)) noteColor = theme.color("correct");
            else noteColor = theme.color("wrong");
        }
        else if (i == current) noteColor = theme.color("gold");

        float x = left_ + NOTES_START + static_cast<float>(i) * noteGap;
        float y = noteY(note);

        sf::CircleShape head(radius);
        head.setOrigin({radius, radius});
        head.setScale({1.3f, 1.f});
        head.setPosition({x,y});
        if(note.hasFilledHead()){
            head.setFillColor(noteColor);
        }
        else {
            head.setFillColor(sf::Color::Transparent);
            head.setOutlineThickness(HOLLOW_OUTLINE);
            head.setOutlineColor(noteColor);
        }
        window.draw(head);

        if(note.hasStem()){
          sf::RectangleShape stem;
            stem.setSize({1.5f, 3.5f * spacing_});
            stem.setFillColor(noteColor);

            if(note.staffStep() < MIDDLE_LINE_STEP) stem.setPosition({x + radius * 1.3f - 1.5f, y - 3.5f * spacing_});
            else stem.setPosition({x - radius * 1.3f, y});

            window.draw(stem);  
        }

        if(note.isDotted()){
            float dotY = y;
            if(note.staffStep() % 2 == 0) dotY -= spacing_ / 2.f;

            sf::CircleShape dot(DOT_RADIUS);
            dot.setOrigin({DOT_RADIUS, DOT_RADIUS});
            dot.setPosition({x + DOT_OFFSET, dotY});
            dot.setFillColor(noteColor);
            window.draw(dot);
        }

        std::string sign;
        if (note.getAccidental() == Note::Accidental::Sharp) sign = "#";
        else if (note.getAccidental() == Note::Accidental::Flat) sign = "b";

        if (!sign.empty()) {
            sf::Text accidental(theme.textFont(), sign, 28);
            accidental.setPosition({x - 32.f, y - 20.f});
            accidental.setFillColor(noteColor);
            window.draw(accidental);
        }

        sf::Text label(theme.textFont(), note.displayName(), 16);
        sf::FloatRect labelBounds = label.getLocalBounds();
        label.setOrigin(labelBounds.position + labelBounds.size / 2.f);
        label.setPosition({x, bottom_ + 3.5f * spacing_});
        label.setFillColor(noteColor);
        window.draw(label);
    }
}