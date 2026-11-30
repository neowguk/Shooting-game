#pragma once

#include "Bullet.hpp"
#include <random>

class RandomShot {
public:
    Bullet create(sf::Vector2f start,
                  sf::Vector2f arenaSize,
                  std::mt19937& rng) const {
        const sf::Vector2f target{
            std::uniform_real_distribution<float>{
                arenaSize.x * 0.1f, arenaSize.x * 0.9f
            }(rng),
            std::uniform_real_distribution<float>{
                arenaSize.y * 0.1f, arenaSize.y * 0.9f
            }(rng)
        };

        const float speed =
            std::uniform_real_distribution<float>{170.f, 300.f}(rng);

        return Bullet(start, (target - start).normalized() * speed, sf::Color::Yellow);
    }
};