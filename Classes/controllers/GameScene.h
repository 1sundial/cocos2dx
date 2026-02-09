#pragma once

#include "cocos2d.h"
#include "models/UndoModel.h"
#include <vector>

class GameScene : public cocos2d::Scene {
public:
    static cocos2d::Scene* createScene();
    virtual bool init() override;

    CREATE_FUNC(GameScene);
private:
    class GameModel* _gameModel = nullptr;
    class GameView* _gameView = nullptr;
    std::vector<UndoRecord> _undoStack;
};
