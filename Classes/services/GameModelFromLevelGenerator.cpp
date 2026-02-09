#include "services/GameModelFromLevelGenerator.h"
#include <stdio.h>

GameModel* GameModelFromLevelGenerator::generate(
    const LevelConfig& config
) {
    auto* gameModel = new GameModel();
    int nextId = 0;

    // =========================
    // 主牌区
    // =========================
    for (const auto& cfg : config.playFieldCards) {

        auto* card = new CardModel();

        card->id = nextId++;
        card->face = cfg.face;
        card->suit = cfg.suit;   // 保留
        card->column = cfg.column; // 新增
        card->row = cfg.row;    // 新增
        card->zone = CardZone::PlayField;

        gameModel->playFieldCards.push_back(card);
    }

    // =========================
    // 备用牌堆
    // =========================
    for (const auto& cfg : config.stackCards) {

        auto* card = new CardModel();

        card->id = nextId++;
        card->face = cfg.face;
        card->suit = cfg.suit;
        card->zone = CardZone::Stack;

        gameModel->stackCards.push_back(card);
    }

    // =========================
    // 初始化手牌区顶部
    // =========================
    if (!gameModel->stackCards.empty()) {

        auto* c = gameModel->stackCards.back();
        gameModel->stackCards.pop_back();
        c->zone = CardZone::Tray;
        gameModel->trayCards.push_back(c);
    }

    return gameModel;
}
