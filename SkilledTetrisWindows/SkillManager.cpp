#include "SkillManager.h"
#include "Game.h"
#include "Shape.h"

#include <cstdlib>

void SkillManager::activateSkill(Game& game, int skillNumber)
{
    switch (skillNumber)
    {
    case 1:
    {
        ShapeType randomShape =
            static_cast<ShapeType>(rand() % PIECE_COUNT);

        Piece randomPiece(randomShape);

        game.setNextPiece(randomPiece);

        break;
    }
    case 2:
    {
        game.hideNextPieceFor(60000);
        break;
    }

    case 3:
    {
        unsigned long randomDelay =
            400 + (rand() % 3601);

        game.setFallDelay(randomDelay);

        break;
    }

    case 4:
    {
        game.addGarbageLine();
        break;
    }

    case 5:
    {
        game.hideBoardForThreePieces();
        break;
    }

    default:
        break;
    }
}