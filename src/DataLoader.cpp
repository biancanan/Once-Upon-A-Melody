#include "DataLoader.h"
#include "MelodyError.h"
#include <map>
#include <fstream>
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
            throw UnknownNameError("note name", text);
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
            throw UnknownNameError("accidental", text);
        }

        return iterator->second;
    }

    Note::Duration noteDurationFrom(const std::string& text){
        static const std::map<std::string, Note::Duration> byDuration = {
            {"Whole", Note::Duration::Whole},
            {"DottedHalf", Note::Duration::DottedHalf},
            {"Half", Note::Duration::Half},
            {"Quarter", Note::Duration::Quarter},
            {"Eighth", Note::Duration::Eighth},
            {"Sixteenth", Note::Duration::Sixteenth}
        };

        auto iterator = byDuration.find(text);
        if(iterator == byDuration.end()){
            throw UnknownNameError("duration", text);
        }

        return iterator->second;
    }

    Note noteFrom(const nlohmann::json& data, Note::Duration duration) {
        const Note::NoteName name = noteNameFrom(data.at("name").get<std::string>());
        const int octave = data.at("octave").get<int>();
        const Note::Accidental accidental = noteAccidentalFrom(data.at("accidental").get<std::string>());

        return Note(name, octave, accidental, duration);
    }
}

nlohmann::json readJsonFile(const std::string& path){
    std::ifstream file(path);
    if(!file){
        throw DataFileError(path);
    }

    return nlohmann::json::parse(file);
}

Melody loadMelody(const std::string& path){
    
    nlohmann::json data = readJsonFile(path);
    std::vector<Note> notes;

    for(const auto& item: data.at("notes")){
        const Note::Duration duration = noteDurationFrom(item.at("duration").get<std::string>());
        notes.push_back(noteFrom(item, duration));
    }
    std::string title = data.at("title").get<std::string>();
    int tempo = data.at("tempo").get<int>();
    return Melody(title, tempo, notes);
}

Keyboard loadKeyboard(const std::string& path){
    nlohmann::json data = readJsonFile(path);
    const Note lowestNote = noteFrom(data.at("lowestNote"), Note::Duration::Quarter);
    std::string computerKeys = data.at("computerKeys").get<std::string>();

    return Keyboard(lowestNote, computerKeys);
}

Level loadLevel(const std::string& path, const std::string& levelName){
    nlohmann::json data = readJsonFile(path);
    if (!data.contains(levelName)) throw UnknownNameError("level", levelName);
    const nlohmann::json& level = data.at(levelName);
    double tempoTolerance = data.at("tempoTolerance").get<double>();
    return Level(levelName, level.at("melody").get<std::string>(), level.at("layout").get<std::string>(), 
                level.at("listens").get<int>(), level.at("hideNotes").get<bool>(), level.at("rhythmStar").get<bool>(), 
                tempoTolerance, level.at("next").get<std::string>());
}

Violin loadViolin(const std::string& path){
    nlohmann::json data = readJsonFile(path);
    std::string chapter = data.at("chapter").get<std::string>();
    std::vector<ViolinString> strings;

    for(const auto& string: data.at("strings")){
        std::vector<Note> notes;
        std::string keys = string.at("keys").get<std::string>();

        for(const auto& note: string.at("notes")){
            notes.push_back(noteFrom(note, Note::Duration::Quarter));
        }

        ViolinString stringObject = ViolinString(keys, notes);
        strings.push_back(stringObject);
    }

    return Violin(chapter, strings);
}

Harp loadHarp(const std::string& path){
    nlohmann::json data = readJsonFile(path);
    std::string chapter = data.at("chapter").get<std::string>();
    std::string keys = data.at("keys").get<std::string>();
    std::vector<Note> strings;

    for(const auto& string: data.at("strings")){
        strings.push_back(noteFrom(string, Note::Duration::Quarter));
    }

    return Harp(chapter, keys, strings);
}

Piano loadPiano(const std::string& path){
    const nlohmann::json data = readJsonFile(path);
    const std::string chapter = data.at("chapter").get<std::string>();
    const Keyboard keyboard = loadKeyboard(path);
    
    return Piano(chapter, keyboard);
}

Flute loadFlute(const std::string& path){
    const nlohmann::json data = readJsonFile(path);
    const std::string chapter = data.at("chapter").get<std::string>();
    std::vector<Fingering> fingerings;

    for(const auto& fingering: data.at("fingerings")){
        const char key = fingering.at("key").get<std::string>().at(0);
        const double closedHoles = fingering.at("closedHoles").get<double>();
        const Note note = noteFrom(fingering, Note::Duration::Quarter);

        fingerings.push_back(Fingering(key, closedHoles, note));
    }

    return Flute(chapter, fingerings);
}
