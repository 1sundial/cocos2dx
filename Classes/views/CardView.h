#pragma once
#include "cocos2d.h"
#include <functional>
#include "../models/CardModel.h"

/**
 * @brief CardView
 * 卡牌视图，只负责显示和点击
 */
class CardView : public cocos2d::Node {
public:
    static CardView* create(CardModel* model);

    void setClickCallback(std::function<void(int)> callback);
    CardModel* getModel() const { return _model; }

private:
    bool initWithModel(CardModel* model);
    void initTouch();

private:
    CardModel* _model = nullptr;          // 只读使用
    std::function<void(int)> _clickCb;    // 点击回调

    std::string getSuitImage(CardSuitType suit);
    std::string getNumberImage(CardSuitType suit, CardFaceType face, bool isBig);
};
