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

#include "Challenge.h"

int main(){
    Note doNote(Note::NoteName::Do, 4, Note::Accidental::Natural, Note::Duration::Quarter);
    Note reNote(Note::NoteName::Re, 4, Note::Accidental::Natural, Note::Duration::Quarter);
    Melody melody("Pas de deux", 60, {doNote, reNote});
    Keyboard keyboard(doNote, "AWS");

    assert(doNote.getKeyNumber() == 48);

    assert(keyboard.findKey('S') == 50);
    assert(keyboard.findKey('Z') == -1);

    bool threw = false;
    try{
        Note bad(Note::NoteName::Do, 9, Note::Accidental::Natural, Note::Duration::Quarter);
        (void) bad;
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);

    Challenge challenge(melody, keyboard);
    Challenge copy = challenge;

    assert(challenge.press('Z') == PressResult::Ignored);
    assert(challenge.press('W') == PressResult::Wrong);
    assert(challenge.press('A') == PressResult::Correct);
    assert(challenge.press('S') == PressResult::Correct);

    assert(challenge.isFinished());

    assert(challenge.press('A') == PressResult::Ignored);

    assert(challenge.stars() == 1);

    assert(!copy.isFinished());

    return 0;

}