#pragma once

#include <SFML/Graphics.hpp>

class Bullet {
public:
    Bullet(sf::Vector2f position, 
           sf::Vector2f velocity,
           sf::Color color = sf::Color{255, 120, 75});

    void update(float dt);
    void draw(sf::RenderTarget& target) const;

    sf::FloatRect bounds() const;
    bool isOutside(sf::Vector2f arenaSize, float margin) const;

private:
    sf::CircleShape body_{7.f};
    sf::Vector2f velocity_;
};
