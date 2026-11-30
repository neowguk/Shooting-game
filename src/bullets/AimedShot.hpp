#pragma once

#include "Bullet.hpp"

class AimedShot {
public:
    Bullet create(sf::Vector2f start,
                  sf::Vector2f target,
                  sf::Vector2f arenaSize) const {
        constexpr float Speed = 280.f;

        auto direction = target - start;

        if (direction.lengthSquared() == 0.f) {
            direction = arenaSize / 2.f - start;
        }

        return Bullet(start,
                      direction.normalized() * Speed ,
                      sf::Color::Red);
    }
};