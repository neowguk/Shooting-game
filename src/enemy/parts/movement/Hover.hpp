#pragma once

#include "enemy/parts/Movement.hpp"

namespace movement {

struct HoverParams {
    float x = 300.f;
    float startY = -32.f;
    float stopY = 160.f;       // 멈추는 높이
    float speed = 200.f;       // 내려오고 올라가는 속도
    float holdTime = 2.f;      // 멈춰 있는 시간
    float returnSpeed = 60.f;  // 다시 내려올 때의 느린 속도
    float offscreenMargin = 32.f;
};

// 내려와서 멈춤 → 위로 올라감 → 천천히 다시 내려와 아래로 사라짐
inline Movement hover(HoverParams p = {}) {
    const float enterTime = (p.stopY - p.startY) / p.speed;
    const float leaveTime = (p.stopY - p.startY) / p.speed;
    const float holdEnd = enterTime + p.holdTime;
    const float riseEnd = holdEnd + leaveTime;

    Movement m;
    m.positionAt = [=](float age, sf::Vector2f view, bool fromRight) {
        float y = 0.f;

        if (age < enterTime) {
            y = p.startY + age * p.speed;
        } else if (age < holdEnd) {
            y = p.stopY;
        } else if (age < riseEnd) {
            y = p.stopY - (age - holdEnd) * p.speed;
        } else {
            y = p.startY + (age - riseEnd) * p.returnSpeed;
        }

        return sf::Vector2f{detail::mirrorX(p.x, view, fromRight), y};
    };

    m.exitAge = [=](sf::Vector2f view) {
        return riseEnd
            + (view.y + p.offscreenMargin - p.startY) / p.returnSpeed;
    };

    return m;
}

}