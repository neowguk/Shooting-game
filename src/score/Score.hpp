#pragma once

#include <SFML/Graphics.hpp>

#include <iostream>
#include <string>

class Score {
public:
    Score() {
        fontLoaded_ = font_.openFromFile("C:/Windows/Fonts/arial.ttf");

        if (!fontLoaded_) {
            std::cerr << "Could not load score font\n";
        }
    }

    void update(float dt) {
        elapsed_ += dt;

        while (elapsed_ >= SecondsPerPoint) {
            elapsed_ -= SecondsPerPoint;
            ++points_;
        }
    }

    void reset() {
        points_ = 0;
        elapsed_ = 0.f;
    }

    void draw(sf::RenderTarget& target, int bestPoints) const {
    if (!fontLoaded_) {
        return;
    }

    sf::Text currentText(font_, "SCORE: " + std::to_string(points_), 24);
    currentText.setPosition({16.f, 12.f});
    currentText.setFillColor(sf::Color::White);
    target.draw(currentText);

    sf::Text bestText(font_, "BEST: " + std::to_string(bestPoints), 24);
    bestText.setPosition({16.f, 42.f});
    bestText.setFillColor(sf::Color::Yellow);
    target.draw(bestText);
}
    int points() const {
    return points_;
}

private:
    static constexpr float SecondsPerPoint = 0.1f;

    sf::Font font_;
    bool fontLoaded_ = false;
    float elapsed_ = 0.f;
    int points_ = 0;
};