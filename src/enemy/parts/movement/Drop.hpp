#pragma once

#include "enemy/parts/Movement.hpp"

namespace movement {

struct DropParams {
    float x = 200.f;
    float startY = -32.f;
    float speed = 150.f;
    float offscreenMargin = 32.f;
};

inline Movement drop(DropParams p = {}) {
    Movement m;
    m.positionAt = [=](float age, sf::Vector2f view, bool fromRight) {
        return sf::Vector2f{detail::mirrorX(p.x, view, fromRight),
                            p.startY + age * p.speed};
    };

    m.exitAge = [=](sf::Vector2f view) {
        return (view.y + p.offscreenMargin - p.startY) / p.speed;
    };

    return m;
}

}