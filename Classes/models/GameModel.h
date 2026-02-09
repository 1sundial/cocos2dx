#pragma once
#include <vector>
#include "models/CardModel.h"
#include "models/UndoModel.h"

/**
 * @brief GameModel
 * 描述当前游戏关卡的运行时状态
 */
class GameModel {
public:
    std::vector<CardModel*> playFieldCards; // 桌面主牌区
    std::vector<CardModel*> stackCards;     // 备用牌堆
    std::vector<CardModel*> trayCards;      // 手牌区顶部牌

    bool canSelect(int cardId);
    bool moveToTray(int cardId, UndoRecord* outRec = nullptr);
    bool isCardBlocked(int cardId) const;
    bool canMatch(CardModel* a, CardModel* b);

};
