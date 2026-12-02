#pragma once

#include "enemy/parts/Movement.hpp"

#include <cmath>

namespace movement {

struct SineDropParams {
    float x = 200.f;
    float startY = -32.f;
    float speed = 120.f;
    float amplitude = 80.f;   // 좌우 흔들림 폭
    float frequency = 0.5f;   // 초당 왕복 횟수
    float offscreenMargin = 32.f;
};

inline Movement sineDrop(SineDropParams p = {}) {
    constexpr float TwoPi = 6.2831853f;

    Movement m;
    m.positionAt = [=](float age, sf::Vector2f view, bool fromRight) {
        const float x =
            p.x + p.amplitude * std::sin(TwoPi * p.frequency * age);
        return sf::Vector2f{detail::mirrorX(x, view, fromRight),
                            p.startY + age * p.speed};
    };

    m.exitAge = [=](sf::Vector2f view) {
        return (view.y + p.offscreenMargin - p.startY) / p.speed;
    };

    return m;
}

}