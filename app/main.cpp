#include <iostream>
#include <exception>
#include <string>
#include <cctype>
#include "Challenge.h"
#include "DataLoader.h"


int main() {
       try {
        Melody melody = loadMelody("assets/melodies/piano_easy.json");
        Keyboard keyboard = loadKeyboard("assets/keyboards/piano_easy.json");

        std::cout << "Melody duration: " << melody.durationInSeconds() << " s\n";

        std::cout<< keyboard;
        Challenge fresh(melody, keyboard);
        Challenge attempt = fresh;
        Challenge best = fresh;

        std::string line;
        while(std::getline(std::cin, line)){
            for(char c : line){
                char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
                attempt.press(upper);
            }
            std::cout<<attempt;
            if(attempt.isFinished() && attempt.accuracy() > best.accuracy()) best = attempt;
            attempt = fresh;
        }
        std::cout<< "Best attempt: \n" << best;
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
    
}
