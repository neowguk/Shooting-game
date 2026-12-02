#pragma once

#include "enemy/parts/Attack.hpp"

#include <random>

namespace attack {

struct RandomBurstParams {
    float firstDelay = 1.f;
    float interval = 1.f;
    int count = 1;
    float speed = 175.f;
    int bullets = 3;
};

inline Attack randomBurst(RandomBurstParams p = {}) {
    Attack a;
    a.firstDelay = p.firstDelay;
    a.interval = p.interval;
    a.count = p.count;
    a.shoot = [p](BulletField& field, sf::Vector2f origin, sf::Vector2f) {
        static std::mt19937 rng{std::random_device{}()};
        std::uniform_real_distribution<float> angle(-detail::Pi, detail::Pi);

        for (int i = 0; i < p.bullets; ++i) {
            field.fireShot(origin, angle(rng), p.speed);
        }
    };
    return a;
}

}