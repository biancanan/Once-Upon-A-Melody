#include "Level.h"

Level::Level(const std::string& name, const std::string& melodyPath, const std::string& layoutPath, int listens, bool hideNotes, bool rhythmStar, double tempoTolerance, const std::string& nextName):name_(name), melodyPath_(melodyPath), layoutPath_(layoutPath), listens_(listens), hideNotes_(hideNotes), rhythmStar_(rhythmStar), tempoTolerance_(tempoTolerance), nextName_(nextName){}

bool Level::canListen(int used) const{
    if(listens_ == 0) return true;
    return used < listens_;
}

bool Level::showNote(std::size_t i, std::size_t position, bool listening) const {
    return i< position || listening || !hideNotes_;
}

bool Level::isLate(double gap, double noteSeconds) const {
    return gap > noteSeconds * tempoTolerance_;
}

int Level::maxStars(bool inRhythm) const {
    if(rhythmStar_ && !inRhythm) return 2;
    return 3;
}

int Level::listensLeft(int used) const {
    if(listens_ == 0) return -1;
    return listens_ - used;
}

bool Level::hasNext() const{
    return !nextName_.empty();
}

const std::string& Level::name() const {
    return name_;
}
        
const std::string& Level::melodyPath() const {
    return melodyPath_;
}
        
const std::string& Level::layoutPath() const {
    return layoutPath_;
}

const std::string& Level::nextName() const {
    return nextName_;
}

std::ostream& operator<<(std::ostream& os, const Level& level) {
    os <<level.name_<< ": ";
    if (level.listens_ == 0) os << "unlimited";
    else os<<level.listens_;
    os<<" listens"<< "\n";
    return os;
}