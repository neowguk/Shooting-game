#pragma once

#include <SFML/System/Vector2.hpp>

#include <functional>

struct Movement {
    // age초 뒤의 위치. fromRight가 true면 좌우 반전
    std::function<sf::Vector2f(float age, sf::Vector2f view, bool fromRight)>
        positionAt;
    // 화면에서 완전히 사라지는 시간
    std::function<float(sf::Vector2f view)> exitAge;
};

namespace movement::detail {

inline float mirrorX(float x, sf::Vector2f view, bool fromRight) {
    return fromRight ? view.x - x : x;
}

}