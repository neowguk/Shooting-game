#pragma once

#include <SFML/Graphics.hpp>

class UI {
public:
    UI();

    bool processEvents();
    sf::Vector2f center() const;
    sf::RenderTarget& target();

    void clear();
    void display();
    bool hasFocus() const;

private:
    sf::RenderWindow window_;
};