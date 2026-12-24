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

    public:
        Level(const std::string& name, const std::string& melodyPath, const std::string& layoutPath, int listens, bool hideNotes, bool rhythmStar, double tempoTolerance);
        bool canListen(int used) const;
        bool showNote(std::size_t i, std::size_t position, bool listening) const;
        bool isLate(double gap, double noteSeconds) const;
        int maxStars(bool inRhythm) const;
        int listensLeft(int used) const;
        const std::string& name() const;
        const std::string& melodyPath() const;
        const std::string& layoutPath() const;
        friend std::ostream& operator<<(std::ostream& os, const Level& level);
};
#endif