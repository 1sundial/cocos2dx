#include "views/GameView.h"
#include "views/CardView.h"
#include "models/GameModel.h"

USING_NS_CC;

GameView* GameView::create(GameModel* model) {
    auto* ret = new (std::nothrow) GameView();
    if (ret && ret->initWithModel(model)) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool GameView::initWithModel(GameModel* model) {
    if (!Node::init()) {
        return false;
    }

    _gameModel = model;

    auto winSize = Director::getInstance()->getWinSize();

    float leftX = winSize.width * 0.2f;
    float rightX = winSize.width * 0.8f;

    float startY = winSize.height * 0.8f;
    float offsetY = 180.0f;

    int trayLeftIndex = 0;
	int trayRightIndex = 0;

    // ===== 主牌区 =====
    for (auto* card : model->playFieldCards) {

        auto* view = CardView::create(card);

        view->setClickCallback(
            [this](int cardId) {
                if (_cardClickCb) {
                    _cardClickCb(cardId);
                }
            }
        );

        // 核心：根据 column / row 算坐标
		float x = 0.f;
        if (card->column == 0) {
			x = leftX + trayLeftIndex * 80.f;
            trayLeftIndex++;
        }
        else {
			x = rightX - trayRightIndex * 80.f;
			trayRightIndex++;
        }
        float y = startY - card->row * offsetY;

        view->setPosition(x, y);

        // row 越大层级越高
        addChild(view, card->row);

        _cardViews[card->id] = view;
    }

    // ===== 托盘区 =====

    float trayY = winSize.height * 0.15f;
    float trayStartX = winSize.width * 0.2f;
    float trayOffsetX = 130.0f;

    int trayIndex = 0;

    for (auto* card : model->stackCards) {

        auto* view = CardView::create(card);

        view->setClickCallback(
            [this](int cardId) {
                if (_cardClickCb) {
                    _cardClickCb(cardId);
                }
            }
        );

        view->setPosition(
            trayStartX + trayIndex * trayOffsetX,
            trayY
        );

        addChild(view, 100 + trayIndex);

        _cardViews[card->id] = view;

        trayIndex++;
    }

	// 手牌区顶部牌
    for (auto* card : model->trayCards) {

        auto* view = CardView::create(card);

        view->setClickCallback(
            [this](int cardId) {
                if (_cardClickCb) {
                    _cardClickCb(cardId);
                }
            }
        );

        view->setPosition(
            trayStartX * 3,
            trayY
        );

        addChild(view, 100 + trayIndex);

        _cardViews[card->id] = view;
    }

    // 回退按钮
    auto undoLabel = Label::createWithSystemFont("BACK", "fonts/arial.ttf", 48);

    undoLabel->setPosition(
        winSize.width * 0.85f,
        winSize.height * 0.15f
    );

    this->addChild(undoLabel);


    return true;
}


void GameView::setCardClickCallback(
    std::function<void(int)> callback
) {
    _cardClickCb = callback;
}

void GameView::moveCardToWithCallback(int cardId, const Vec2& pos, const std::function<void()>& cb)
{
    auto it = _cardViews.find(cardId);
    if (it == _cardViews.end()) return;

    auto seq = Sequence::create(MoveTo::create(0.3f, pos), CallFunc::create(cb), nullptr);
    it->second->runAction(seq);
}

void GameView::setCardZOrder(int cardId, int z)
{
    auto it = _cardViews.find(cardId);
    if (it == _cardViews.end()) return;
    it->second->setLocalZOrder(z);
}

void GameView::refreshLayout()
{
    auto winSize = Director::getInstance()->getWinSize();

    float leftX = winSize.width * 0.2f;
    float rightX = winSize.width * 0.8f;

    float startY = winSize.height * 0.8f;
    float offsetY = 180.0f;

    float trayY = winSize.height * 0.15f;
    float trayStartX = winSize.width * 0.2f;
    float trayOffsetX = 130.0f;

    int trayLeftIndex = 0;
    int trayRightIndex = 0;
    int trayIndex = 0;

    // =============================
    // 主牌区
    // =============================
    for (auto* card : _gameModel->playFieldCards)
    {
        auto* view = _cardViews[card->id];

        float x = 0.f;

        if (card->column == 0)
        {
            x = leftX + trayLeftIndex * 80.f;
            trayLeftIndex++;
        }
        else
        {
            x = rightX - trayRightIndex * 80.f;
            trayRightIndex++;
        }

        float y = startY - card->row * offsetY;

        view->setLocalZOrder(card->row);

        view->runAction(
            MoveTo::create(0.2f, Vec2(x, y))
        );
    }

    // =============================
    // 托盘区（stackCards）
    // =============================
    for (auto* card : _gameModel->stackCards)
    {
        auto* view = _cardViews[card->id];

        Vec2 pos(
            trayStartX + trayIndex * trayOffsetX,
            trayY
        );

        view->setLocalZOrder(200 + trayIndex);

        view->runAction(
            MoveTo::create(0.2f, pos)
        );

        trayIndex++;
    }

    // =============================
    // 手牌区顶部牌（trayCards）
    // =============================
    for (auto* card : _gameModel->trayCards)
    {
        auto* view = _cardViews[card->id];

        Vec2 pos(
            trayStartX * 3,   // 和你当前规则一致
            trayY
        );

        // tray z-order base 200+ so it is above playfield and stack
        view->setLocalZOrder(200 + trayIndex);

        view->runAction(
            MoveTo::create(0.2f, pos)
        );
    }
}

void GameView::moveCardToTray(int cardId)
{
    auto it = _cardViews.find(cardId);
    if (it == _cardViews.end())
        return;

    auto* view = it->second;

    auto winSize = Director::getInstance()->getWinSize();

    float trayStartX = winSize.width * 0.2f;
    float trayY = winSize.height * 0.15f;
    float trayOffsetX = 130.0f;

    // 用 trayCards 的顺序决定位置
    int index = 0;
    for (int i = 0; i < _gameModel->trayCards.size(); ++i)
    {
        if (_gameModel->trayCards[i]->id == cardId)
        {
            index = i;
            break;
        }
    }

    Vec2 targetPos(
        trayStartX * 3,
        trayY
    );

    view->stopAllActions();  // 防止动画堆积
    // 动画期间置顶，动画完成后按 tray 的顺序设为 200+index
    view->setLocalZOrder(10000);

    auto seq = Sequence::create(
        MoveTo::create(0.2f, targetPos),
        CallFunc::create([view, index]() {
            view->setLocalZOrder(200 + index);
        }),
        nullptr
    );
    view->runAction(seq);
}

Vec2 GameView::getCardPosition(int cardId) const
{
    auto it = _cardViews.find(cardId);
    if (it == _cardViews.end()) return Vec2::ZERO;
    return it->second->getPosition();
}

