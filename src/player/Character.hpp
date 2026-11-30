#pragma once

#include <SFML/Graphics.hpp>

#include <array>
#include <cstddef>

class Character {
public:
    explicit Character(sf::Vector2f position);

    void setMoveVisual(sf::Vector2f direction);
    void draw(sf::RenderTarget& target) const;
    void move(sf::Vector2f offset);
    void keepInside(sf::Vector2f arenaSize);

    sf::FloatRect bounds() const;
    sf::Vector2f position() const;

private:
    enum Pose : std::size_t {
        Idle,
        Up,
        Left,
        Right,
        Down,
        PoseCount
    };

    sf::RectangleShape body_;
    std::array<sf::Texture, PoseCount> textures_;
    Pose pose_ = Idle;
};