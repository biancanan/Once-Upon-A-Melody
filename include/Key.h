#ifndef KEY_H
#define KEY_H

#include <ostream>
class Key {
    public:
        Key(int keyNumber, char computerKey);
        int getKeyNumber() const;
        char getComputerKey() const;
        bool isBlack() const;

        friend std::ostream& operator<<(std::ostream& os, const Key& key);
    private:
        int keyNumber_;
        char computerKey_;
        
};
#endif