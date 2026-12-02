#pragma once

#include "stages/Wave.hpp"

#include "enemy/parts/movement/RiseTurn.hpp"
#include "enemy/parts/movement/Hover.hpp"
#include "enemy/parts/attack/Aimed.hpp"

namespace stage01 {

inline Wave aimedRise() {
    EnemySpec enemy{
        movement::riseTurn(),
        attack::aimed({1.08f, 1.f, 2}),
        Look{"assets/enemy/enemy_aimed.png", 56.f},
        10
    };

    return Wave(enemy, WaveLayout{});
}

// 내려와서 멈춘 채 3초마다 조준탄을 쏘는 적 1마리
inline Wave hoverAimed() {
    movement::HoverParams hoverMove;
    hoverMove.x = 300.f;
    hoverMove.stopY = 160.f;
    hoverMove.holdTime = 7.f;      // 멈춰 있는 시간

    EnemySpec enemy{
        movement::hover(hoverMove),
        attack::aimed({1.f, 3.f, 3}),   // 1초 후 시작, 3초 간격, 3번
        Look{"assets/enemy/enemy_aimed.png", 56.f},
        10
    };

    WaveLayout layout;
    layout.groupSize = 1;   // 한 그룹에 1마리
    layout.groups = 1;      // 그룹은 1개

    return Wave(enemy, layout);
}

}