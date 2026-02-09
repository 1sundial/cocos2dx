#pragma once
#include <vector>
#include "cocos2d.h"
#include "models/CardModel.h"

/**
 * @brief LevelConfig
 * 描述一个关卡的静态配置（从JSON读取）
 */
class LevelConfig {
public:
    struct LevelCardConfig {
        CardFaceType face = CFT_NONE;       // 点数
        CardSuitType suit = CST_NONE;       // 花色
        int column;
        int row;
    };

    std::vector<LevelCardConfig> playFieldCards; // 主牌区
    std::vector<LevelCardConfig> stackCards;     // 备用牌堆
};
