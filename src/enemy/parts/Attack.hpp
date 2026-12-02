#pragma once

#include "bullets/BulletField.hpp"

#include <SFML/System/Vector2.hpp>

#include <functional>

// 탄 한 번 발사: (탄 보관소, 적 위치, 플레이어 위치)
using ShotFn = std::function<
    void(BulletField&, sf::Vector2f origin, sf::Vector2f target)>;

struct Attack {
    ShotFn shoot;
    float firstDelay = 1.f;   // 등장 후 첫 발사까지
    float interval = 1.f;     // 발사 간격
    int count = 1;            // 총 발사 횟수

    template <class Fire>
    void fireCrossed(float previousAge, float age, Fire&& fire) const {
        for (int k = 0; k < count; ++k) {
            const float t = firstDelay + static_cast<float>(k) * interval;
            if (previousAge < t && age >= t) {
                fire(t);
            }
        }
    }
};

namespace attack::detail {
constexpr float Pi = 3.14159265f;
}