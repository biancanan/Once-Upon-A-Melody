#ifndef LEVEL_H
#define LEVEL_H
#include <string>
#include <ostream>
#include <cstddef>

class Level{
    private:
        std::string name_;
        std::string melodyPath_;
        std::string layoutPath_;
        int listens_;
        bool hideNotes_;
        bool rhythmStar_;
        double tempoTolerance_;
        std::string nextName_;

    public:
        Level(const std::string& name, const std::string& melodyPath, const std::string& layoutPath, int listens, bool hideNotes, bool rhythmStar, double tempoTolerance, const std::string& nextName);
        bool canListen(int used) const;
        bool showNote(std::size_t i, std::size_t position, bool listening) const;
        bool isLate(double gap, double noteSeconds) const;
        int maxStars(bool inRhythm) const;
        int listensLeft(int used) const;
        bool hasNext() const;
        const std::string& name() const;
        const std::string& melodyPath() const;
        const std::string& layoutPath() const;
        const std::string& nextName() const;
        
        friend std::ostream& operator<<(std::ostream& os, const Level& level);
};
#endif