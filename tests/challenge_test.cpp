// Main ships no test framework on purpose: plain assert / static_assert only.
// Full framework examples live on tests/gtest and tests/Boost-ext-ut branches.

// assert() disappears when NDEBUG is defined (Release, RelWithDebInfo): the
// binary would exit 0 having checked nothing, and CI would call that a pass.
// Keep the checks on in every build type.
#undef NDEBUG
#include <cassert>
#include <stdexcept>
#include <string>
#include <vector>
#include <memory>
#include <sstream>
#include "Challenge.h"
#include "Piano.h"
#include "Violin.h"
#include "MelodyError.h"
#include "DataLoader.h"

int main(){
    Note doNote(Note::NoteName::Do, 4, Note::Accidental::Natural, Note::Duration::Quarter);
    Note reNote(Note::NoteName::Re, 4, Note::Accidental::Natural, Note::Duration::Quarter);
    Melody melody("Pas de deux", 60, {doNote, reNote});
    Keyboard keyboard(doNote, "AWS");
    Piano piano("Echo of the Notes", keyboard);
    Level level("easy", "", "", 0, false, false, 2.0, "medium");

    assert(doNote.getKeyNumber() == 48);

    assert(keyboard.findKey('S') == 50);
    assert(keyboard.findKey('Z') == -1);

    bool threw = false;
    try{
        Note bad(Note::NoteName::Do, 9, Note::Accidental::Natural, Note::Duration::Quarter);
        (void) bad;
    } catch (const NoteRangeError&) {
        threw = true;
    }
    assert(threw);

    Challenge challenge(melody, piano, level);
    Challenge copy = challenge;

    PressResult result = challenge.press('Z', 0.0);
    assert(result == PressResult::Ignored);

    result = challenge.press('W', 0.5);
    assert(result == PressResult::Wrong);

    result = challenge.press('A', 1.0);
    assert(result == PressResult::Correct);

    result = challenge.press('S', 1.5);
    assert(result == PressResult::Correct);

    assert(challenge.isFinished());

    result = challenge.press('A', 2.0);
    assert(result == PressResult::Ignored);

    assert(challenge.stars() == 1);

    assert(!copy.isFinished());

    Challenge verdicts(melody, piano, level);

    result = verdicts.press('W', 0.0);
    assert(result == PressResult::Wrong);

    result = verdicts.press('A', 0.5);
    assert(result == PressResult::Correct);
    assert(!verdicts.wasCorrect(0));

    result = verdicts.press('S', 1.0);
    assert(result == PressResult::Correct);
    assert(verdicts.wasCorrect(1));

    // Level: listens, hidden notes, rhythm, star cap
    Level hard("hard", "", "", 5, true, true, 2.0, "");
    assert(hard.canListen(4));
    assert(!hard.canListen(5));
    assert(hard.listensLeft(2) == 3);
    assert(!hard.showNote(3, 2, false));
    assert(hard.showNote(1, 2, false));
    assert(hard.showNote(3, 2, true));
    assert(!hard.isLate(1.5, 0.75));
    assert(hard.isLate(2.0, 0.75));
    assert(hard.maxStars(false) == 2);
    assert(hard.maxStars(true) == 3);

    assert(level.canListen(100));
    assert(level.listensLeft(100) == -1);
    assert(level.showNote(3, 0, false));

    Challenge late(melody, piano, hard);
    late.press('A', 0.0);
    late.press('S', 5.0);
    assert(late.isFinished());
    assert(late.stars() == 2);
    assert(late.missedRhythm());
    assert(late.levelName() == "hard");

    Challenge steady(melody, piano, hard);
    steady.press('A', 10.0);
    steady.press('S', 11.0);
    assert(steady.stars() == 3);
    assert(!steady.missedRhythm());

    Challenge slow(melody, piano, level);
    slow.press('A', 0.0);
    slow.press('S', 5.0);
    assert(slow.stars() == 3);
    assert(!slow.missedRhythm());

    Challenge listener(melody, piano, hard);
    for (int i = 0; i < 5; i++) {
        bool allowed = listener.startListening();
        assert(allowed);
    }
    bool extra = listener.startListening();
    assert(!extra);
    assert(listener.listensLeft() == 0);
    assert(slow.listensLeft() == -1);

    Challenge playing(melody, piano, hard);
    playing.press('W', 0.0);
    bool beforeStart = playing.startListening();
    assert(beforeStart);
    playing.press('A', 0.5);
    bool afterStart = playing.startListening();
    assert(!afterStart);

    Note eFlat(Note::NoteName::Mi, 4, Note::Accidental::Flat, Note::Duration::Eighth);
    Note fSharp(Note::NoteName::Fa, 4, Note::Accidental::Sharp, Note::Duration::Eighth);
    assert(doNote.displayName() == "Do");
    assert(eFlat.displayName() == "Mib");
    assert(fSharp.displayName() == "Fa#");

    assert(Note::keyLabel(48) == "Do");
    assert(Note::keyLabel(49) == "Do#\nReb");
    assert(Note::keyLabel(60) == "Do");
    assert(Note::keyLabel(43) == "Sol");
    assert(Note::keyLabel(44) == "Sol#\nLab");
    
    
    assert(piano.chapter() == "Echo of the Notes");
    assert(piano.keyFor('S') == 50);
    assert(piano.keyFor('Z') == -1);

    const Instrument& instrument = piano;
    assert(instrument.chapter() == "Echo of the Notes");

    bool missingFile = false;
    try {
        Melody missing = loadMelody("assets/melodies/does_not_exist.json");
        (void) missing;
    } catch (const DataFileError&) {
        missingFile = true;
    }
    assert(missingFile);

    bool caughtAsBase = false;
    try {
        Note bad(Note::NoteName::Do, 9, Note::Accidental::Natural, Note::Duration::Quarter);
        (void) bad;
    } catch (const MelodyError&) {
        caughtAsBase = true;
    }
    assert(caughtAsBase);

    std::vector<Note> laNotes = {
        Note(Note::NoteName::La, 4, Note::Accidental::Natural, Note::Duration::Quarter),
        Note(Note::NoteName::Si, 4, Note::Accidental::Natural, Note::Duration::Quarter),
        Note(Note::NoteName::Do, 5, Note::Accidental::Natural, Note::Duration::Quarter),
        Note(Note::NoteName::Re, 5, Note::Accidental::Natural, Note::Duration::Quarter)
    };
    ViolinString laString("QWER", laNotes);
    assert(laString.keyFor('E') == laNotes[2].getKeyNumber());
    assert(laString.keyFor('Z') == -1);

    Violin violin = loadViolin("assets/instruments/violin.json");
    assert(violin.chapter() == "Strings of Memory");
    Note mi5(Note::NoteName::Mi, 5, Note::Accidental::Natural, Note::Duration::Quarter);
    Note do4(Note::NoteName::Do, 4, Note::Accidental::Natural, Note::Duration::Quarter);
    assert(violin.keyFor('1') == mi5.getKeyNumber());   // Mi string, open
    assert(violin.keyFor('V') == do4.getKeyNumber());   // Sol string, finger 3
    assert(violin.keyFor('B') == -1);                   // not a violin key

    const Instrument& violinAsInstrument = violin;
    assert(violinAsInstrument.chapter() == "Strings of Memory");

    std::vector<std::unique_ptr<Instrument>> instruments;
    instruments.push_back(std::make_unique<Piano>(piano));
    instruments.push_back(std::make_unique<Violin>(violin));

    assert(instruments[0]->keyFor('S') == 50);
    assert(instruments[1]->keyFor('1') == mi5.getKeyNumber());
    assert(instruments[0]->keyFor('1') == -1);

    assert(violin.noteFor('Q', false) == laNotes[0].getKeyNumber());
    assert(violin.noteFor('Q', true) == laNotes[0].getKeyNumber() - 1);
    assert(violin.noteFor('B', true) == -1);

    std::unique_ptr<Instrument> violinClone(violin.clone());

    assert(violinClone.get() != &violin);
    assert(violinClone->chapter() == "Strings of Memory");
    assert(violinClone->keyFor('1') == violin.keyFor('1'));

    Note laFlat(Note::NoteName::La, 4, Note::Accidental::Flat, Note::Duration::Quarter);
    Melody flatMelody("Flat test", 60, {laFlat});
    Challenge violinChallenge(flatMelody, violin, level);

    result = violinChallenge.press('Q', 0.0);
    assert(result == PressResult::Wrong);

    result = violinChallenge.press('Q', 0.5, true);
    assert(result == PressResult::Correct);
    assert(violinChallenge.isFinished());

    assert(level.hasNext());
    assert(level.nextName() == "medium");
    assert(!hard.hasNext());

        // DottedHalf: three beats, hollow head, stem and dot
    Note dottedHalf(Note::NoteName::Mi, 5, Note::Accidental::Natural, Note::Duration::DottedHalf);
    assert(dottedHalf.getDurationInBeats() == 3.0);
    assert(dottedHalf.isDotted());
    assert(dottedHalf.hasStem());
    assert(!dottedHalf.hasFilledHead());

    Note whole(Note::NoteName::Do, 5, Note::Accidental::Natural, Note::Duration::Whole);
    assert(whole.getDurationInBeats() == 4.0);
    assert(!whole.hasStem());
    assert(doNote.getDurationInBeats() == 1.0);
    assert(doNote.hasFilledHead());

    // Violin layout, as drawn on the screen
    assert(violin.stringCount() == 4);
    assert(violin.stringAt(1).positionCount() == 4);
    assert(violin.stringAt(1).computerKeyAt(0) == 'Q');
    assert(violin.stringAt(1).noteAt(0).getKeyNumber() == laNotes[0].getKeyNumber());

    // Violin levels: the whole Medium melody, flats included
    Level violinMedium = loadLevel("assets/levels/violin.json", "medium");
    assert(violinMedium.nextName() == "hard");
    Challenge mediumChallenge(loadMelody(violinMedium.melodyPath()), violin, violinMedium);
    const std::string mediumKeys = "EDDDFQEWQS";
    const std::string mediumShift = "0000010111";
    for (std::size_t i = 0; i < mediumKeys.size(); i++) {
        result = mediumChallenge.press(mediumKeys[i], 0.0, mediumShift[i] == '1');
        assert(result == PressResult::Correct);
    }
    assert(mediumChallenge.isFinished());

    Harp harp = loadHarp("assets/instruments/harp.json");
    const std::size_t miPedal = 2;
    const std::size_t laPedal = 5;
    const std::size_t siPedal = 6;

    assert(harp.chapter() == "Threads of Harmony");
    assert(harp.keyFor('N') == 52);
    assert(harp.keyFor('H') == 64);
    assert(harp.keyFor('P') == -1);
    assert(harp.pedalAt(miPedal) == 0);

    harp.movePedal(miPedal);
    assert(harp.pedalAt(miPedal) == 1);
    assert(harp.keyFor('N') == 53);

    harp.movePedal(miPedal);
    assert(harp.pedalAt(miPedal) == -1);
    assert(harp.keyFor('N') == 51);
    assert(harp.keyFor('H') == 63);
    assert(harp.keyFor('V') == 48);

     Harp harpCopy(harp);
    assert(harpCopy.chapter() == "Threads of Harmony");
    assert(harpCopy.pedalAt(miPedal) == -1);

    harpCopy.movePedal(miPedal);
    assert(harpCopy.pedalAt(miPedal) == 0);
    assert(harp.pedalAt(miPedal) == -1);

    Harp otherHarp("Another chapter", "", {});
    otherHarp = harp;
    assert(otherHarp.chapter() == "Threads of Harmony");
    assert(otherHarp.keyFor('N') == 51);

    std::unique_ptr<Harp> harpClone(harp.clone());
    harpClone->movePedal(miPedal);
    assert(harpClone->keyFor('N') == 52);
    assert(harp.keyFor('N') == 51);

    Harp mediumHarp = loadHarp("assets/instruments/harp.json");
    mediumHarp.movePedal(siPedal);
    mediumHarp.movePedal(siPedal);
    assert(mediumHarp.pedalAt(siPedal) == -1);
    assert(mediumHarp.pedalAt(laPedal) == 0);

    Challenge harpChallenge(loadMelody("assets/melodies/harp_medium.json"), mediumHarp, level);
    for (char key : std::string("NDFDNNDFDN")) {
        result = harpChallenge.press(key, 0.0);
        assert(result == PressResult::Correct);
    }
    assert(harpChallenge.isFinished());

    Harp hardHarp = loadHarp("assets/instruments/harp.json");
    Challenge pedalChallenge(loadMelody("assets/melodies/harp_medium.json"), hardHarp, level);
    result = pedalChallenge.press('N', 0.0);
    assert(result == PressResult::Correct);
    result = pedalChallenge.press('D', 0.0);
    assert(result == PressResult::Wrong);

    hardHarp.movePedal(siPedal);
    hardHarp.movePedal(siPedal);
    pedalChallenge.useInstrument(hardHarp);
    result = pedalChallenge.press('D', 0.0);
    assert(result == PressResult::Correct);

    const Flute flute = loadFlute("assets/instruments/flute.json");
    assert(flute.chapter() == "A Breath of Dreams");
    assert(flute.keyFor('D') == 57);
    assert(flute.keyFor('E') == 56);
    assert(flute.keyFor('P') == -1);
    assert(flute.noteFor('D', true) == 69);
    assert(flute.noteFor('P', true) == -1);

    const std::unique_ptr<Instrument> fluteClone(flute.clone());
    assert(fluteClone->chapter() == "A Breath of Dreams");
    assert(fluteClone->noteFor('D', true) == 69);

    const Fingering halfClosed('E', 2.5, laFlat);
    assert(halfClosed.coverage(1) == 1.0);
    assert(halfClosed.coverage(2) == 0.5);
    assert(halfClosed.coverage(3) == 0.0);

    const auto playOnFlute = [&](const std::string& path, const std::string& keys, const std::string& shift) {
        Challenge fluteChallenge(loadMelody(path), flute, level);
        for (std::size_t i = 0; i < keys.size(); i++) {
            const PressResult pressed = fluteChallenge.press(keys[i], 0.0, shift[i] == '1');
            assert(pressed == PressResult::Correct);
        }
        assert(fluteChallenge.isFinished());
    };
    
    playOnFlute("assets/melodies/flute_easy.json",   "DDDSAKLA", "10000110");
    playOnFlute("assets/melodies/flute_medium.json", "JJJFEAWE", "10000000");
    playOnFlute("assets/melodies/flute_hard.json",   "JJJFEAWE", "10000000");

    std::ostringstream printed;
    printed << *fluteClone << hardHarp;
    assert(printed.str() == "A Breath of Dreams: flute with 9 fingerings\n" "Threads of Harmony: harp with 14 strings, pedals 0 0 0 0 0 0 -1\n");
    return 0;
}