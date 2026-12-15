#include "Challenge.h"

Challenge::Challenge(const Melody& melody, const Keyboard& keyboard): melody_(melody), keyboard_(keyboard), position_(0), correct_(0), mistakes_(0){}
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
        return PressResult::Wrong;
    }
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