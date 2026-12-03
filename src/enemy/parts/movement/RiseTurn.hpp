#pragma once

#include "enemy/parts/Movement.hpp"

#include <algorithm>

namespace movement {

struct RiseTurnParams {
    float startX = 80.f;
    float startHeight = -32.f;
    float riseSpeed = 300.f;

    float turnHeight = 600.f;
    float turnRise = 150.f;
    float turnDuration = 1.f;
    float turnDistance = 150.f;
    float straightSpeed = 300.f;

    float wallMargin = 28.f;       // 이미지 크기 56 기준, 중심과 벽 사이 간격
    float returnSpeedX = 90.f;    // 벽에서 돌아올 때 가로 속도
    float descendSpeed = 100.f;   // 벽에서 돌아올 때 아래쪽 속도
    float offscreenMargin = 32.f;
};

inline Movement riseTurn(RiseTurnParams p = {}) {
    // 위치 계산과 종료 시간 계산이 같은 경계와 시간을 쓰도록 한다.
    const auto pathFor = [p](sf::Vector2f view) {
        struct Path {
            float left;
            float right;
            float startX;
            float cornerX;
            float turnHeight;
            float topHeight;
            float turnStart;
            float turnEnd;
            float wallTime;
        };

        const float left = std::min(p.wallMargin, view.x * 0.5f);
        const float right = view.x - left;
        const float startX = std::clamp(p.startX, left, right);
        const float cornerX = std::min(startX + p.turnDistance, right);

        // height는 바닥부터 잰 높이. 창이 작아도 꼭대기에서 화면 위로 나가지 않는다.
        const float topLimit =
            view.y - std::min(p.wallMargin, view.y * 0.5f);
        const float topHeight = std::min(p.turnHeight + p.turnRise, topLimit);
        const float turnHeight = std::clamp(
            topHeight - p.turnRise, p.startHeight, topHeight
        );

        const float turnStart = (turnHeight - p.startHeight) / p.riseSpeed;
        const float turnEnd = turnStart + p.turnDuration;
        const float wallTime = turnEnd + (right - cornerX) / p.straightSpeed;

        return Path{
            left, right, startX, cornerX, turnHeight, topHeight,
            turnStart, turnEnd, wallTime
        };
    };

    Movement m;

    m.positionAt = [p, pathFor](float age, sf::Vector2f view, bool fromRight) {
        const auto path = pathFor(view);
        float x;
        float height;

        if (age < path.turnStart) {
            // 왼쪽 아래에서 수직 상승
            x = path.startX;
            height = p.startHeight + age * p.riseSpeed;
        } else if (age < path.turnEnd) {
            // 위로 올라오면서 오른쪽으로 꺾기
            const float u = (age - path.turnStart) / p.turnDuration;
            x = path.startX + (path.cornerX - path.startX) * u * u;
            height = path.turnHeight
                + (path.topHeight - path.turnHeight) * (2.f * u - u * u);
        } else if (age < path.wallTime) {
            // 오른쪽 벽까지 수평 이동
            x = path.cornerX + p.straightSpeed * (age - path.turnEnd);
            height = path.topHeight;
        } else {
            // 벽에서 방향을 바꿔 왼쪽 아래로 천천히 이동
            const float t = age - path.wallTime;
            x = std::max(path.left, path.right - p.returnSpeedX * t);
            height = path.topHeight - p.descendSpeed * t;
        }

        return sf::Vector2f{
            detail::mirrorX(x, view, fromRight),
            view.y - height
        };
    };

    m.exitAge = [p, pathFor](sf::Vector2f view) {
        const auto path = pathFor(view);
        return path.wallTime
            + (path.topHeight + p.offscreenMargin) / p.descendSpeed;
    };

    return m;
}

} // namespace movement