#pragma once
#include "cocos2d.h"

/**
 * @brief 花色类型
 */
enum CardSuitType {
    CST_NONE = -1,
    CST_CLUBS,      // 梅花
    CST_DIAMONDS,   // 方块
    CST_HEARTS,     // 红桃
    CST_SPADES,     // 黑桃
    CST_NUM_CARD_SUIT_TYPES
};

/**
 * @brief 点数类型
 */
enum CardFaceType {
    CFT_NONE = -1,
    CFT_ACE,
    CFT_TWO,
    CFT_THREE,
    CFT_FOUR,
    CFT_FIVE,
    CFT_SIX,
    CFT_SEVEN,
    CFT_EIGHT,
    CFT_NINE,
    CFT_TEN,
    CFT_JACK,
    CFT_QUEEN,
    CFT_KING,
    CFT_NUM_CARD_FACE_TYPES
};

// 一张牌所属区域
enum CardZone {
    CZ_NONE = -1,
    PlayField,
    Tray,
    Stack
};

/**
 * @brief CardModel
 * 一张卡牌的运行时数据模型（不包含任何UI逻辑）
 */
class CardModel {
public:
    int id = -1;                        // 唯一ID
    int column;
    int row;
    CardFaceType face = CFT_NONE;       // 点数
    CardSuitType suit = CST_NONE;       // 花色
    CardZone zone = CZ_NONE;
    cocos2d::Vec2 position;             // 当前逻辑位置

    bool isCovered = false;             // 是否被压住（后续扩展用）
};
