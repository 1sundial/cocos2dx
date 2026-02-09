#pragma once
#include "models/GameModel.h"
#include "configs/models/LevelConfig.h"

class GameModelFromLevelGenerator {
public:
    static GameModel* generate(const LevelConfig& config);
};
