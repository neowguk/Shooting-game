#pragma once

#include "Enemy.hpp"

class AimedEnemy final : public Enemy {
private:
    static constexpr int MaxHealth = 10;
    static constexpr float MoveSpeed = 85.f;
    static constexpr float ShotInterval = 1.5f;
    static constexpr float RespawnDelay = 3.f;
    static constexpr ShotPattern Pattern = ShotPattern::Aimed;

public:
    explicit AimedEnemy(sf::Vector2f position)
        : Enemy(position, EnemyConfig{
              MaxHealth,
              MoveSpeed,
              ShotInterval,
              RespawnDelay,
              Pattern
          }) {}
};