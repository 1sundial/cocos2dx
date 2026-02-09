#pragma once
#include "configs/models/LevelConfig.h"

class LevelConfigLoader {
public:
    static LevelConfig loadFromFile(const std::string& path);
    static LevelConfig loadDemoLevel();
};
