#pragma once

#include <fstream>
#include <iostream>

class HighScore {
public:
    HighScore() {
        std::ifstream file(FileName);
        int savedPoints = 0;

        if (file >> savedPoints && savedPoints >= 0) {
            best_ = savedPoints;
        }
    }

    int best() const {
        return best_;
    }

    void submit(int points) {
        if (points <= best_) {
            return;
        }

        std::ofstream file(FileName);
        if (!file) {
            std::cerr << "Could not open highscore.txt for writing\n";
            return;
        }

        file << points << '\n';
        file.close();

        if (!file) {
            std::cerr << "Could not save highscore.txt\n";
            return;
        }

        best_ = points;
    }

private:
    static constexpr const char* FileName = "highscore.txt";
    int best_ = 0;
};