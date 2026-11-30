#pragma once

#include "Enemy.hpp"

class RandomEnemy final : public Enemy {
private:
    static constexpr int MaxHealth = 10;
    static constexpr float MoveSpeed = 85.f;
    static constexpr float ShotInterval = 2.f;
    static constexpr float RespawnDelay = 3.f;
    static constexpr ShotPattern Pattern = ShotPattern::Random;

public:
    explicit RandomEnemy(sf::Vector2f position)
        : Enemy(position, EnemyConfig{
              MaxHealth,
              MoveSpeed,
              ShotInterval,
              RespawnDelay,
              Pattern
          }) {}
};