#pragma once
#include "cocos2d.h"
#include <unordered_map>

class CardView;
class GameModel;

/**
 * @brief GameView
 * 游戏整体视图
 */
class GameView : public cocos2d::Node {
public:
    static GameView* create(GameModel* model);

    void moveCardToWithCallback(int cardId, const cocos2d::Vec2& pos, const std::function<void()>& cb);
    void refreshLayout();
    void moveCardToTray(int cardId);
    cocos2d::Vec2 getCardPosition(int cardId) const;
    void setCardZOrder(int cardId, int z);


    void setCardClickCallback(
        std::function<void(int)> callback
    );

private:
    bool initWithModel(GameModel* model);

private:
    GameModel* _gameModel = nullptr;
    std::unordered_map<int, CardView*> _cardViews;
    std::function<void(int)> _cardClickCb;
};
