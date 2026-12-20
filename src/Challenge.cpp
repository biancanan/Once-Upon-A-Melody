#include "Challenge.h"

Challenge::Challenge(const Melody& melody, const Keyboard& keyboard): melody_(melody), keyboard_(keyboard), position_(0), noteCorrect_(melody.noteCount(), true), correct_(0), mistakes_(0){}
Challenge::Challenge(const Challenge& other):melody_(other.melody_), keyboard_(other.keyboard_), position_(other.position_), noteCorrect_(other.noteCorrect_), correct_(other.correct_), mistakes_(other.mistakes_){}
Challenge& Challenge::operator=(const Challenge& other){
    if(this != &other){
        melody_= other.melody_;
        keyboard_ = other.keyboard_;
        position_ = other.position_;
        noteCorrect_ = other.noteCorrect_;
        correct_ = other.correct_;
        mistakes_ = other.mistakes_;
    }
    return *this;
 }
 Challenge::~Challenge(){}
bool Challenge::isFinished() const{
    return position_ >= melody_.noteCount();
}

PressResult Challenge::press(char key){
    if(this->isFinished()) return PressResult::Ignored;
    int currentKeyNumber = keyboard_.findKey(key);
    if(currentKeyNumber == -1) return PressResult::Ignored;
    if(currentKeyNumber == melody_.noteAt(position_).getKeyNumber()){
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

double Challenge::accuracy()const {
    int totalPressCount = correct_ + mistakes_;
    if(totalPressCount == 0) return 0.0;
    return (100.0 * correct_) /totalPressCount; 
}

int Challenge::stars()const {
    if(!this->isFinished()) return 0;
    if(mistakes_ == 0) return 3;
    double accuracyPercentage = this->accuracy();
    if(accuracyPercentage > 80) return 2;
    if(accuracyPercentage > 50) return 1;
    return 0;
}

std::size_t Challenge::position() const {
    return position_;
}

std::ostream& operator<<(std::ostream& os, const Challenge& challenge){
   os<< challenge.melody_;
    os << "Challenge: " << challenge.position_ << "/" << challenge.melody_.noteCount() << " notes | correct " << challenge.correct_ << " | mistakes " << challenge.mistakes_ << " | accuracy " <<challenge.accuracy()<< "% | stars " << challenge.stars() << "\n";
    return os;
}