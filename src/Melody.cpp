#include "Melody.h"
#include <stdexcept>
#include <string>

Melody::Melody(const std::string& title, int tempo, const std::vector<Note>& notes): title_(title), tempo_(tempo), notes_(notes) {
    validate();
}

const std::string& Melody::getTitle() const {
    return title_;
}

void Melody::validate() const {
    const int minTempo = 30;
    const int maxTempo = 240;

    if(tempo_< minTempo || tempo_ > maxTempo){
       throw std::invalid_argument("Invalid tempo: "+ std::to_string(tempo_) + 
                " (allowed range: " + std::to_string(minTempo) + "-" + std::to_string(maxTempo) + ")");
    }

    if (notes_.empty()) {
        throw std::invalid_argument("Melody \"" + title_ + "\" has no notes");
    }
}

double Melody::durationInSeconds() const {
    double beats = 0.0;
    for(const auto& note: notes_){
        beats += note.getDurationInBeats();
    }
    return beats * (60.0 / tempo_);
}

std::size_t Melody::noteCount() const{
    return notes_.size();
}

const Note& Melody::noteAt(std::size_t poz) const {
    return notes_.at(poz);
}

double Melody::noteSeconds(std::size_t pos) const {
    return noteAt(pos).getDurationInBeats() * (60.0 /tempo_);
}

std::ostream& operator<<(std::ostream& os, const Melody& melody){
    os << melody.title_ << " (" << melody.tempo_ << " bpm, " << melody.notes_.size() << " notes)\n";
    for(const auto& note: melody.notes_){
        os<< " " << note << "\n";
    }
    return os;
}