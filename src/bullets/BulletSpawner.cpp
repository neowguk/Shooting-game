#include "BulletSpawner.hpp"

float BulletSpawner::randomBetween(float min, float max) {
    return std::uniform_real_distribution<float>{min, max}(random_);
}

sf::Vector2f BulletSpawner::randomEdgePosition(sf::Vector2f arenaSize) {
    constexpr float Margin = 24.f;
    const int side = std::uniform_int_distribution<int>{0, 3}(random_);

    switch (side) {
        case 0:
            return {randomBetween(0.f, arenaSize.x), -Margin};
        case 1:
            return {arenaSize.x + Margin, randomBetween(0.f, arenaSize.y)};
        case 2:
            return {randomBetween(0.f, arenaSize.x), arenaSize.y + Margin};
        default:
            return {-Margin, randomBetween(0.f, arenaSize.y)};
    }
}

Bullet BulletSpawner::spawn(sf::Vector2f arenaSize) {
    const auto start = randomEdgePosition(arenaSize);
    return randomShot_.create(start, arenaSize, random_);
}

Bullet BulletSpawner::spawnAimed(sf::Vector2f arenaSize, sf::Vector2f target) {
    const auto start = randomEdgePosition(arenaSize);
    return aimedShot_.create(start, target, arenaSize);
}