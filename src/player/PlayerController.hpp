#pragma once

#include <SFML/System/Clock.hpp>

class Character;

class PlayerController {
public:
    void update(Character& player, bool windowFocused);

private:
    sf::Clock frameClock_;
    static constexpr float MoveSpeed = 240.f;
};