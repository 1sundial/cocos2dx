#include "GameScene.h"
#include "models/UndoModel.h"
#include "configs/loaders/LevelConfigLoader.h"
#include "services/GameModelFromLevelGenerator.h"
#include "views/GameView.h"
#include "models/CardModel.h"

USING_NS_CC;

Scene* GameScene::createScene() {
    return GameScene::create();
}

bool GameScene::init() {
    if (!Scene::init()) {
        return false;
    }

    // 加载关卡配置
    auto levelConfig = LevelConfigLoader::loadDemoLevel();

    // 生成运行时模型
    _gameModel = GameModelFromLevelGenerator::generate(levelConfig);

    // 创建 GameView
    _gameView = GameView::create(_gameModel);

    _gameView->setCardClickCallback(
        [this](int cardId)
        {
            if (this->_gameModel->isCardBlocked(cardId))
            {
                CCLOG("Card %d is blocked", cardId);
                return;
            }

            // 记录原始位置
            Vec2 fromPos = this->_gameView->getCardPosition(cardId);

            // 先判断是否允许点击
            if (this->_gameModel->canSelect(cardId))
            {
                // 若有 tray 顶牌，记录 prev id
                int prevTopId = -1;
                if (!this->_gameModel->trayCards.empty()) prevTopId = this->_gameModel->trayCards.back()->id;

                // 修改数据
                UndoRecord rec;
                bool moved = this->_gameModel->moveToTray(cardId, &rec);
                if (!moved) return;

                // 动画：移动到 tray 顶部位置
                Vec2 toPos = this->_gameView->getCardPosition(prevTopId >= 0 ? prevTopId : -1);
                if (prevTopId < 0) {
                    // use default tray position
                    auto winSize = Director::getInstance()->getWinSize();
                    toPos = Vec2(winSize.width * 0.2f * 3, winSize.height * 0.15f);
                }

                rec.cardId = cardId;
                rec.fromPos = fromPos;
                rec.toPos = toPos;
                rec.prevTrayCardId = prevTopId;
                this->_undoStack.push_back(rec);

                this->_gameView->moveCardToTray(cardId);
            }
        }
    );


    // 回退按钮（响应触摸）
    auto winSize = Director::getInstance()->getWinSize();
    auto undoLabel = Label::createWithSystemFont("BACK", "fonts/arial.ttf", 48);
    undoLabel->setPosition(winSize.width * 0.85f, winSize.height * 0.15f);
    this->addChild(undoLabel);

    // 添加触摸监听
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = [undoLabel](Touch* t, Event*) {
        return undoLabel->getBoundingBox().containsPoint(t->getLocation());
    };
    listener->onTouchEnded = [this](Touch*, Event*) {
        if (this->_undoStack.empty()) return;
        auto rec = this->_undoStack.back();
        this->_undoStack.pop_back();

        // 根据prevZone恢复模型状态，并移回顶部
        CardModel* card = nullptr;
        if (!this->_gameModel->trayCards.empty() && this->_gameModel->trayCards.back()->id == rec.cardId)
        {
            card = this->_gameModel->trayCards.back();
            this->_gameModel->trayCards.pop_back();
        }

        if (card)
        {
            // 先更新模型容器，以便之后refreshLayout能获取到正确的数据
            if (rec.prevZone == (int)CardZone::PlayField)
            {
                card->zone = CardZone::PlayField;
                card->column = rec.prevColumn;
                card->row = rec.prevRow;
                this->_gameModel->playFieldCards.push_back(card);
            }
            else if (rec.prevZone == (int)CardZone::Stack)
            {
                card->zone = CardZone::Stack;
                int idx = rec.prevStackIndex;
                if (idx < 0 || idx > (int)this->_gameModel->stackCards.size())
                    this->_gameModel->stackCards.push_back(card);
                else
                    this->_gameModel->stackCards.insert(this->_gameModel->stackCards.begin() + idx, card);
            }
            else
            {
                card->zone = CardZone::PlayField;
                this->_gameModel->playFieldCards.push_back(card);
            }

            // 将视图设置为顶层最高顺序，这样在动画过程中就不会被遮挡
            this->_gameView->setCardZOrder(rec.cardId, 10000);

            // 动画回退，然后设置正确的z-order并刷新布局
            this->_gameView->moveCardToWithCallback(rec.cardId, rec.fromPos, [this, rec]() {
                if (rec.prevZone == (int)CardZone::PlayField)
                {
                    this->_gameView->setCardZOrder(rec.cardId, rec.prevRow);
                }
                else if (rec.prevZone == (int)CardZone::Stack)
                {
                    int idx = rec.prevStackIndex;
                    int z = 100 + (idx < 0 ? 0 : idx);
                    this->_gameView->setCardZOrder(rec.cardId, z);
                }
                else
                {
                    this->_gameView->setCardZOrder(rec.cardId, rec.prevRow);
                }
                this->_gameView->refreshLayout();
            });
        }
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

    // 显示出来
    this->addChild(_gameView);

    return true;
}
