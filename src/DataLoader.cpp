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

Keyboard loadKeyboard(const std::string& path){
    nlohmann::json data = readJsonFile(path);
    const auto& lowestNoteObject = data.at("lowestNote");
    std::string lowestNoteName = lowestNoteObject.at("name").get<std::string>();
    int lowestNoteOctave = lowestNoteObject.at("octave").get<int>();
    std::string lowestNoteAccidental = lowestNoteObject.at("accidental").get<std::string>();

    Note::NoteName name = noteNameFrom(lowestNoteName);
    Note::Accidental accidental = noteAccidentalFrom(lowestNoteAccidental);

    Note lowestNote = Note(name, lowestNoteOctave, accidental, Note::Duration::Quarter);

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
    nlohmann::json data =readJsonFile(path);
    std::string chapter = data.at("chapter").get<std::string>();
    std::vector<ViolinString> strings;
    for(const auto& string: data.at("strings")){
        std::vector<Note> notes;
        std::string keys = string.at("keys").get<std::string>();
        for(const auto& note: string.at("notes")){
            std::string nameString = note.at("name").get<std::string>();
            int octave = note.at("octave").get<int>();
            std::string accidentalString = note.at("accidental").get<std::string>();
            Note::NoteName name = noteNameFrom(nameString);
            Note::Accidental accidental = noteAccidentalFrom(accidentalString);
            Note noteObject = Note(name, octave, accidental, Note::Duration::Quarter);
            notes.push_back(noteObject);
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
        Note::NoteName name = noteNameFrom(string.at("name").get<std::string>());
        int octave = string.at("octave").get<int>();
        Note::Accidental accidental = noteAccidentalFrom(string.at("accidental").get<std::string>());

        strings.push_back(Note(name, octave, accidental, Note::Duration::Quarter));
    }
    return Harp(chapter, keys, strings);
}

Piano loadPiano(const std::string& path){
    const nlohmann::json data = readJsonFile(path);
    const std::string chapter = data.at("chapter").get<std::string>();
    const Keyboard keyboard = loadKeyboard(path);
    
    return Piano(chapter, keyboard);
}
