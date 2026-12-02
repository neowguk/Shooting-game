#pragma once

#include "enemy/parts/Attack.hpp"

namespace attack {

struct RingParams {
    float firstDelay = 1.f;
    float interval = 1.f;
    int count = 1;
    float speed = 150.f;
    int bullets = 16;
    float startAngle = 0.f;   // 첫 탄 각도 (라디안)
};

inline Attack ring(RingParams p = {}) {
    Attack a;
    a.firstDelay = p.firstDelay;
    a.interval = p.interval;
    a.count = p.count;
    a.shoot = [p](BulletField& field, sf::Vector2f origin, sf::Vector2f) {
        for (int i = 0; i < p.bullets; ++i) {
            const float angle = p.startAngle
                + 2.f * detail::Pi * static_cast<float>(i)
                    / static_cast<float>(p.bullets);
            field.fireShot(origin, angle, p.speed);
        }
    };
    return a;
}

}