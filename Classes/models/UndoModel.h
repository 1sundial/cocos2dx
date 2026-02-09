#pragma once
#include "cocos2d.h"

/**
 * @brief UndoRecord
 * 描述一次可回退的操作记录
 */
struct UndoRecord {
    int cardId = -1;               // 被操作的卡牌ID
    cocos2d::Vec2 fromPos;         // 原位置
    cocos2d::Vec2 toPos;           // 目标位置

    int prevTrayCardId = -1;       // 上一次的手牌顶部
    // 额外信息用于支持撤销
    int prevZone = -1;            // CardZone value
    int prevColumn = -1;          // 之前的列
    int prevRow = -1;             // 之前的行
    int prevStackIndex = -1;      // 之前的堆栈索引
};
