#pragma once

#include "enemy/parts/Attack.hpp"
#include "enemy/parts/Look.hpp"
#include "enemy/parts/Movement.hpp"

struct EnemySpec {
    Movement movement;
    Attack attack;
    Look look;
    int maxHealth = 10;
    float hitRadius = 18.f;
};