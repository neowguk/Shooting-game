#pragma once

#include "enemy/parts/Attack.hpp"

#include <cmath>

namespace attack {

struct FanParams {
    float firstDelay = 1.f;
    float interval = 1.f;
    int count = 1;
    float speed = 165.f;
    int bullets = 7;
    float spread = detail::Pi;   // 부채꼴 전체 각도 (라디안)
};

inline Attack fan(FanParams p = {}) {
    Attack a;
    a.firstDelay = p.firstDelay;
    a.interval = p.interval;
    a.count = p.count;
    a.shoot = [p](BulletField& field, sf::Vector2f origin,
                  sf::Vector2f target) {
        const auto d = target - origin;
        const float aim = std::atan2(d.y, d.x);
        const float step =
            p.bullets > 1 ? p.spread / static_cast<float>(p.bullets - 1) : 0.f;

        for (int i = 0; i < p.bullets; ++i) {
            const float angle =
                aim - p.spread * 0.5f + static_cast<float>(i) * step;
            field.fireShot(origin, angle, p.speed);
        }
    };
    return a;
}

}