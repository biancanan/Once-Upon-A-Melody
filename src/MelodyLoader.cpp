#include "MelodyLoader.h"
#include <map>
#include <fstream>
#include <stdexcept>
#include <json/json.hpp>

namespace {
    Note::NoteName noteNameFrom (const std::string& text){
        static const std::map<std::string, Note::NoteName> byName = {
            {"Do", Note::NoteName::Do},
            {"Re", Note::NoteName::Re},
            {"Mi", Note::NoteName::Mi},
            {"Fa", Note::NoteName::Fa},
            {"Sol", Note::NoteName::Sol},
            {"La", Note::NoteName::La},
            {"Si", Note::NoteName::Si}
        };

        auto iterator = byName.find(text);
        if(iterator == byName.end()){
            throw std::invalid_argument("Unknown note name: " + text);
        }

        return iterator->second;
    }

    Note::Accidental noteAccidentalFrom(const std::string& text){
        static const std::map<std::string, Note::Accidental> byAccidental = {
            {"Natural", Note::Accidental::Natural},
            {"Sharp", Note::Accidental::Sharp},
            {"Flat", Note::Accidental::Flat}
        };

        auto iterator = byAccidental.find(text);
        if(iterator == byAccidental.end()){
            throw std::invalid_argument("Unknown accidental type: " + text);
        }

        return iterator->second;
    }

    Note::Duration noteDurationFrom(const std::string& text){
        static const std::map<std::string, Note::Duration> byDuration = {
            {"Whole", Note::Duration::Whole},
            {"Half", Note::Duration::Half},
            {"Quarter", Note::Duration::Quarter},
            {"Eighth", Note::Duration::Eighth},
            {"Sixteenth", Note::Duration::Sixteenth}
        };

        auto iterator = byDuration.find(text);
        if(iterator == byDuration.end()){
            throw std::invalid_argument("Unknown duration type: " + text);
        }

        return iterator->second;
    }
}

Melody loadMelody(const std::string& path){
    std::ifstream file(path);
    if(!file){
        throw std::runtime_error("Cannot open melody file: " + path);
    }

    nlohmann::json data = nlohmann::json::parse(file);

    std::vector<Note> notes;
    for(const auto& item: data.at("notes")){
        std::string nameText = item.at("name").get<std::string>();
        int octave = item.at("octave").get<int>();
        std::string accidentalText = item.at("accidental").get<std::string>();
        std::string durationText = item.at("duration").get<std::string>();

        Note::NoteName name = noteNameFrom(nameText);
        Note::Accidental accidental = noteAccidentalFrom(accidentalText);
        Note::Duration duration = noteDurationFrom(durationText);

        Note note(name, octave, accidental, duration);
        notes.push_back(note);
    }
    std::string title = data.at("title").get<std::string>();
    int tempo = data.at("tempo").get<int>();
    return Melody(title, tempo, notes);
}
