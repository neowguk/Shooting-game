#pragma once

#include "enemy/parts/Movement.hpp"

#include <algorithm>

namespace movement {

struct RiseTurnParams {
    float startX = 80.f;
    float startHeight = -24.f;
    float riseSpeed = 300.f;
    float turnHeight = 600.f;
    float turnRise = 150.f;
    float turnDuration = 1.f;
    float turnDistance = 150.f;
    float straightSpeed = 300.f;
    float offscreenMargin = 32.f;
};

inline Movement riseTurn(RiseTurnParams p = {}) {
    const float turnStart = (p.turnHeight - p.startHeight) / p.riseSpeed;

    Movement m;
    m.positionAt = [=](float age, sf::Vector2f view, bool fromRight) {
        float x = p.startX;
        float height = p.startHeight + age * p.riseSpeed;

        if (age >= turnStart) {
            const float turnAge = age - turnStart;
            const float u = std::min(turnAge / p.turnDuration, 1.f);

            x += p.turnDistance * u * u
                + p.straightSpeed * std::max(0.f, turnAge - p.turnDuration);
            height = p.turnHeight + p.turnRise * (2.f * u - u * u);
        }

        return sf::Vector2f{detail::mirrorX(x, view, fromRight),
                            view.y - height};
    };

    m.exitAge = [=](sf::Vector2f view) {
        return turnStart + p.turnDuration
            + std::max(0.f, view.x + p.offscreenMargin
                             - p.startX - p.turnDistance) / p.straightSpeed;
    };

    return m;
}

}