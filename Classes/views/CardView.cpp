#include "views/CardView.h"
#include "models/CardModel.h"

USING_NS_CC;

// 静态 create 函数
CardView* CardView::create(CardModel* model) {
	// 分配失败时返回 nullptr
    auto* ret = new (std::nothrow) CardView();
    if (ret && ret->initWithModel(model)) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool CardView::initWithModel(CardModel* model) {

    if (!Node::init()) {
        return false;
    }
	// 只读保存模型指针
    _model = model;
    setPosition(model->position);

    // ===== 1. 底图 =====
    auto bg = Sprite::create("res/card_general.png");
    this->addChild(bg);

    bg->setAnchorPoint(Vec2(0.5, 0.5));
    this->setContentSize(bg->getContentSize());

    // ===== 2. 左上小数字 =====
    auto smallNum = Sprite::create(
        getNumberImage(model->suit, model->face, 0)
    );
    smallNum->setScale(0.65f);
    smallNum->setAnchorPoint(Vec2(0, 1));
    smallNum->setPosition(Vec2(20, bg->getContentSize().height - 40));
    bg->addChild(smallNum);

    // ===== 3. 右上小花色 =====
    auto smallSuit = Sprite::create(
        getSuitImage(model->suit)
    );
    smallSuit->setScale(0.65f);
    // 将锚点改为右上角，使位置以精灵右上角为参考点
    smallSuit->setAnchorPoint(Vec2(1, 1));
    // 在背景的右上角绘制，保留原有的内边距和垂直偏移
    smallSuit->setPosition(Vec2(
        bg->getContentSize().width - 10,
        bg->getContentSize().height - 40
    ));
    bg->addChild(smallSuit);

    // ===== 4. 中间大数字 =====
    auto bigNum = Sprite::create(
        getNumberImage(model->suit, model->face, 1)
    );
    bigNum->setPosition(bg->getContentSize() / 2);
    bg->addChild(bigNum);

    initTouch();
    return true;
}

std::string CardView::getSuitImage(CardSuitType suit) {
    switch (suit) {
    case CST_HEARTS:   return "res/suits/heart.png";
    case CST_SPADES:   return "res/suits/spade.png";
    case CST_DIAMONDS: return "res/suits/diamond.png";
    case CST_CLUBS:    return "res/suits/club.png";
    }
    return "";
}

std::string CardView::getNumberImage(CardSuitType suit, CardFaceType face, bool isBig) {

    bool isRed = (suit == CST_HEARTS || suit == CST_DIAMONDS);

	std::string path = "res/number/";
    std::string big = isBig ? "big_" : "small_";
    std::string color = isRed ? "red_" : "black_";
    std::string value = "";

    switch (face) {
    case CFT_ACE: value = "A"; break;
    case CFT_TWO: value = "2"; break;
    case CFT_THREE: value = "3"; break;
    case CFT_FOUR: value = "4"; break;
    case CFT_FIVE: value = "5"; break;
    case CFT_SIX: value = "6"; break;
    case CFT_SEVEN: value = "7"; break;
    case CFT_EIGHT: value = "8"; break;
    case CFT_NINE: value = "9"; break;
    case CFT_TEN: value = "10"; break;
    case CFT_JACK: value = "J"; break;
    case CFT_QUEEN: value = "Q"; break;
    case CFT_KING: value = "K"; break;
    default: value = "A"; break;
    }

    return path + big + color + value + ".png";
}


void CardView::setClickCallback(std::function<void(int)> callback) {
    _clickCb = callback;
}

void CardView::initTouch() {
    // 一个 Sprite 一个监听器
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);

	// 判断是否点击在卡牌上
    listener->onTouchBegan = [this](Touch* t, Event*) {
        return this->getBoundingBox().containsPoint(t->getLocation());
        };

    listener->onTouchEnded = [this](Touch*, Event*) {
        if (_clickCb && _model) {
            _clickCb(_model->id);
        }
        };

    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
}
