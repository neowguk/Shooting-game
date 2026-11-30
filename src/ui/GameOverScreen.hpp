#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>

class GameOverScreen {
public:
    GameOverScreen() {
        fontLoaded_ = font_.openFromFile("C:/Windows/Fonts/arial.ttf");

        if (!fontLoaded_) {
            std::cerr << "Could not load game over font\n";
        }
    }

    void draw(sf::RenderTarget& target, sf::Vector2f arenaSize) const {
        sf::RectangleShape overlay(arenaSize);
        overlay.setFillColor(sf::Color{0, 0, 0, 160});
        target.draw(overlay);

        if (!fontLoaded_) {
            return;
        }

        sf::Text title(font_, "GAME OVER", 56);
        title.setFillColor(sf::Color::White);

        const auto bounds = title.getLocalBounds();
        title.setOrigin(bounds.position + bounds.size / 2.f);
        title.setPosition(arenaSize / 2.f);

        target.draw(title);
    }

private:
    sf::Font font_;
    bool fontLoaded_ = false;
};