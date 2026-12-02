#pragma once

#include "enemy/parts/Attack.hpp"

#include <cmath>

namespace attack {

struct AimedParams {
    float firstDelay = 1.f;
    float interval = 1.f;
    int count = 1;
    float speed = 220.f;
    int bullets = 1;        // 한 번에 쏘는 탄 수
    float spacing = 0.15f;  // 탄 사이 각도 (라디안)
};

inline Attack aimed(AimedParams p = {}) {
    Attack a;
    a.firstDelay = p.firstDelay;
    a.interval = p.interval;
    a.count = p.count;
    a.shoot = [p](BulletField& field, sf::Vector2f origin,
                  sf::Vector2f target) {
        const auto d = target - origin;
        const float aim = std::atan2(d.y, d.x);

        for (int i = 0; i < p.bullets; ++i) {
            const float offset =
                (static_cast<float>(i) - (p.bullets - 1) * 0.5f) * p.spacing;
            field.fireShot(origin, aim + offset, p.speed);
        }
    };
    return a;
}

}