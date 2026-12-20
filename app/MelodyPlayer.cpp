#include "MelodyPlayer.h"

MelodyPlayer::MelodyPlayer(): playing_(false), index_(0), nextTime_(0.0){}

void MelodyPlayer::start(){
    playing_ = true;
    index_ = 0;
    nextTime_= 0.0;
    clock_.restart();
}

bool MelodyPlayer::isPlaying() const {
    return playing_;
}

std::size_t MelodyPlayer::currentNote() const {
    if(index_ == 0) return 0;
    return index_ - 1;
}

void MelodyPlayer::update(const Melody& melody, SoundBank& soundbank){
    if(!isPlaying()) return;

    if(clock_.getElapsedTime().asSeconds() < nextTime_) return;

    if(index_ == melody.noteCount()) {
        playing_ = false;
        return;
    }
    soundbank.play(melody.noteAt(index_).getKeyNumber());
    nextTime_ += melody.noteSeconds(index_);
    index_++;
}