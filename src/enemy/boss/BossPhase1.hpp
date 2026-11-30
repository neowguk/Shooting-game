#pragma once

#include "../../bullets/BulletField.hpp"

class BossPhase1 {
public:
    static constexpr int MaxHealth = 80;
    static constexpr float ShotInterval = 0.1f;

    void fire(BulletField& bullets, sf::Vector2f origin) {
        constexpr float DegToRad = 3.14159265f / 180.f;

        bullets.fireOctagon(origin, angleDeg_ * DegToRad);

        // 0° → 5° → 10° → ... → 355° → 0°
        angleDeg_ = (angleDeg_ + 5) % 360;
    }

private:
    int angleDeg_ = 0;
};