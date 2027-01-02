#include "Challenge.h"
#include <algorithm>
#include <utility>

Challenge::Challenge(const Melody& melody, const Instrument& instrument, const Level& level): melody_(melody), instrument_(instrument.clone()), position_(0), noteCorrect_(melody.noteCount(), true), correct_(0), mistakes_(0), level_(level), listensUsed_(0), lastCorrectTime_(0), inRhythm_(true){}
Challenge::Challenge(const Challenge& other):melody_(other.melody_), instrument_(other.instrument_->clone()), position_(other.position_), noteCorrect_(other.noteCorrect_), correct_(other.correct_), mistakes_(other.mistakes_), level_(other.level_), listensUsed_(other.listensUsed_), lastCorrectTime_(other.lastCorrectTime_), inRhythm_(other.inRhythm_){}
void Challenge::swap(Challenge& other) noexcept {
    std::swap(melody_, other.melody_);
    std::swap(instrument_, other.instrument_);
    std::swap(position_, other.position_);
    std::swap(noteCorrect_, other.noteCorrect_);
    std::swap(correct_, other.correct_);
    std::swap(mistakes_, other.mistakes_);
    std::swap(level_, other.level_);
    std::swap(listensUsed_, other.listensUsed_);
    std::swap(lastCorrectTime_, other.lastCorrectTime_);
    std::swap(inRhythm_, other.inRhythm_);
}

Challenge& Challenge::operator=(Challenge other) {
    swap(other);
    return *this;
}

Challenge::~Challenge(){}

bool Challenge::isFinished() const{
    return position_ >= melody_.noteCount();
}

bool Challenge::hasNextLevel() const {
    return level_.hasNext();
}

void Challenge::useInstrument(const Instrument& instrument){
    instrument_.reset(instrument.clone());
}

PressResult Challenge::press(char key, double seconds, bool flat){
    if(this->isFinished()) return PressResult::Ignored;
    int currentKeyNumber = instrument_->noteFor(key,flat);
    if(currentKeyNumber == -1) return PressResult::Ignored;
    if(currentKeyNumber == melody_.noteAt(position_).getKeyNumber()){
        if(position_ > 0) {
            double gap = seconds - lastCorrectTime_;
            if(level_.isLate(gap, melody_.noteSeconds(position_ - 1))) inRhythm_ = false;
        }
        lastCorrectTime_ = seconds;
        correct_++;
        position_++;
        return PressResult::Correct;
    }
    else {
        mistakes_++;
        noteCorrect_.at(position_) = false;
        return PressResult::Wrong;
        
    }
}

bool Challenge::wasCorrect(std::size_t i) const {
    return noteCorrect_.at(i);
}

bool Challenge::startListening() {
    if (position_ > 0) return false;
    if (level_.canListen(listensUsed_)) {
        listensUsed_++;
        return true;
    }
    return false;
}

double Challenge::accuracy()const {
    int totalPressCount = correct_ + mistakes_;
    if(totalPressCount == 0) return 0.0;
    return (100.0 * correct_) /totalPressCount; 
}

int Challenge::stars()const {
    if(!this->isFinished()) return 0;
    int earned = 0;
    double accuracyPercentage = this->accuracy();
    if(mistakes_ == 0) earned = 3;
    else if(accuracyPercentage > 80) earned = 2;
    else if(accuracyPercentage > 50) earned = 1;
    return std::min(earned, level_.maxStars(inRhythm_));
}

bool Challenge::missedRhythm() const {
    return level_.maxStars(inRhythm_) < 3;
}

const std::string& Challenge::levelName() const {
    return level_.name();
}

bool Challenge::showNote(std::size_t i, bool listening) const {
    return level_.showNote(i, position_, listening);
}

std::size_t Challenge::position() const {
    return position_;
}

int Challenge::listensLeft() const {
    return level_.listensLeft(listensUsed_);
}

std::ostream& operator<<(std::ostream& os, const Challenge& challenge){
    os<< challenge.melody_;
    os<< challenge.level_;
    os<< *challenge.instrument_;
    os<< "Challenge: " << challenge.position_ << "/" << challenge.melody_.noteCount() << " notes | correct " << challenge.correct_ << " | mistakes " << challenge.mistakes_ << " | accuracy " <<challenge.accuracy()<< "% | stars " << challenge.stars() << "\n";
    return os;
}