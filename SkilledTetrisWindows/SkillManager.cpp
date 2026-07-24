#include "SkillManager.h"
#include "Game.h"

void SkillManager::activateSkill(Game& game, int skillNumber)
{
    switch (skillNumber)
    {
    case 1: game.enableThreePiecePreview(); break;
    case 2: game.armExtraRowDelete(); break;
    case 3: game.enableFastDoubleScore(); break;
    case 4: game.slowCurrentUntilLanding(); break;
    case 5: game.replaceNextPiece(); break;
    case 6: game.makeCurrentPieceSingle(); break;
    case 7: game.enableRevive(); break;
    default: break;
    }
}
