#pragma once

#include "stages/StageRunner.hpp"
#include "stages/stage01/waves/Stage01Waves.hpp"

namespace stage01 {

inline StageData make() {
    StageData data;
    data.waves.push_back(aimedRise());
    data.waves.push_back(hoverAimed());
    return data;
}

}