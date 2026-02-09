#include "configs/loaders/LevelConfigLoader.h"

using namespace cocos2d;

LevelConfig LevelConfigLoader::loadDemoLevel() {
    LevelConfig config;

    // === Playfield ===
    config.playFieldCards.push_back({ CardFaceType(12), CardSuitType(0), 0, 0 });
    config.playFieldCards.push_back({ CardFaceType(2),  CardSuitType(0), 0, 1});
    config.playFieldCards.push_back({ CardFaceType(2),  CardSuitType(1), 0, 2 });

    config.playFieldCards.push_back({ CardFaceType(2),  CardSuitType(0), 1, 0 });
    config.playFieldCards.push_back({ CardFaceType(2),  CardSuitType(0), 1, 1 });
    config.playFieldCards.push_back({ CardFaceType(1),  CardSuitType(3), 1, 2 });


    // === Stack ===
    config.stackCards.push_back({ CardFaceType(2), CardSuitType(0), 0, 0 });
    config.stackCards.push_back({ CardFaceType(0), CardSuitType(2), 0, 0 });
    config.stackCards.push_back({ CardFaceType(3), CardSuitType(0), 0, 0 });

    return config;
}
