#include "models\GameModel.h"
using namespace cocos2d;


bool GameModel::canSelect(int cardId)
{
    for (auto* card : playFieldCards)
    {
        if (card->id == cardId)
            return true;   // playfield cards selectable
    }

    for (auto* card : stackCards)
    {
        if (card->id == cardId)
            return true;   // stack (hand) cards selectable
    }

    return false;
}


bool GameModel::moveToTray(int cardId, UndoRecord* outRec)
{
    for (auto it = playFieldCards.begin();
        it != playFieldCards.end();
        ++it)
    {
        if ((*it)->id == cardId)
        {
            auto* card = *it;
            if (!trayCards.empty())
            {
                auto* oldTop = trayCards.back();
                if (canMatch(card, oldTop))
                {
                    if (outRec) {
                        outRec->cardId = cardId;
                        outRec->prevTrayCardId = oldTop->id;
                        outRec->fromPos = card->position;
                        outRec->toPos = oldTop->position;
                        outRec->prevZone = (int)card->zone;
                        outRec->prevColumn = card->column;
                        outRec->prevRow = card->row;
                    }

                    card->zone = CardZone::Tray;

                    trayCards.push_back(card);
                    playFieldCards.erase(it);
                    return true;
                }
            }
        }
    }

    // try stack cards as well
    for (auto it = stackCards.begin(); it != stackCards.end(); ++it)
    {
        if ((*it)->id == cardId)
        {
            auto* card = *it;
            // from stack can always move to tray
            if (outRec) {
                outRec->cardId = cardId;
                outRec->prevTrayCardId = trayCards.empty() ? -1 : trayCards.back()->id;
                outRec->fromPos = card->position;
                outRec->toPos = trayCards.empty() ? Vec2::ZERO : trayCards.back()->position;
                outRec->prevZone = (int)card->zone;
                outRec->prevStackIndex = (int)(it - stackCards.begin());
            }

            card->zone = CardZone::Tray;
            trayCards.push_back(card);
            stackCards.erase(it);
            return true;
        }
    }

    return false;
}

bool GameModel::isCardBlocked(int cardId) const
{
    CardModel* target = nullptr;

    for (auto* card : playFieldCards)
    {
        if (card->id == cardId)
        {
            target = card;
            break;
        }
    }

    if (!target)
        return false;

    // 查找同列中是否有 row 更大的牌
    for (auto* card : playFieldCards)
    {
        if (card == target)
            continue;

        if (card->column == target->column &&
            card->row > target->row)
        {
            return true;  // 被压住
        }
    }

    return false;
}

bool GameModel::canMatch(CardModel* a, CardModel* b)
{
    int diff = abs((int)a->face - (int)b->face);
    return diff == 1;
}
