#pragma once

#include "RandomShot.hpp"
#include "AimedShot.hpp"
#include <random>

class BulletSpawner {
public:
    Bullet spawn(sf::Vector2f arenaSize);
    Bullet spawnAimed(sf::Vector2f arenaSize, sf::Vector2f target);

private:
    sf::Vector2f randomEdgePosition(sf::Vector2f arenaSize);
    float randomBetween(float min, float max);

    std::mt19937 random_{std::random_device{}()};
    RandomShot randomShot_;
    AimedShot aimedShot_;
};