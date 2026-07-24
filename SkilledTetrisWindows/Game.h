#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include "PieceBag.h"
#include "Config.h"
#include "Input.h"
#include "SkillManager.h"

class Game
{
private:
    Board board;
    PieceBag bag;
    SkillManager skillManager;

    Piece currentPiece;
    Piece previewPieces[3];
    bool hasCurrentPiece;

    bool gameOver;
    int score;
    int totalLines;
    unsigned long lastFallTime;
    unsigned long fallDelay;

    bool showThreeNextPieces;
    bool extraRowDeletePending;
    bool selectingExtraRow;
    int extraRowAbove;
    int extraRowBelow;

    bool doubleNextClearScore;
    bool fasterUntilClear;
    unsigned long speedBeforeSkill3;

    bool slowCurrentPiece;
    unsigned long speedBeforeSkill4;

    bool reviveAvailable;
    int lastActivatedSkill;

    void spawnPiece();
    void finishPieceLock();
    void addLineClearScore(int clearedLines);
    unsigned long fasterDelay(unsigned long delay) const;
    unsigned long slowerDelay(unsigned long delay) const;

public:
    Game();
    bool update();
    void handleInput(InputAction action);
    bool updateInput(Input& input);
    void activateSkill(int skillNumber);

    void moveLeft();
    void moveRight();
    void playerMoveDown();
    void rotate();
    void hardDrop();

    void enableThreePiecePreview();
    void armExtraRowDelete();
    void enableFastDoubleScore();
    void slowCurrentUntilLanding();
    void replaceNextPiece();
    void makeCurrentPieceSingle();
    void enableRevive();

    bool chooseExtraRowLeft();
    bool chooseExtraRowRight();
    bool isChoosingExtraRow() const;
    int getExtraRowAbove() const;
    int getExtraRowBelow() const;

    Board& getBoard();
    Piece& getCurrentPiece();
    Piece& getNextPiece();
    const Piece& getPreviewPiece(int index) const;
    int getPreviewCount() const;
    void setNextPiece(const Piece& piece);

    bool isGameOver() const;
    int getScore() const;
    int getTotalLines() const;
    int getLastActivatedSkill() const;
    bool hasRevive() const;
    bool hasDoubleScorePending() const;
    bool hasSlowPieceActive() const;
    bool isNextPieceHidden() const;
    bool isBoardHidden() const;

    void setFallDelay(unsigned long delay);
    unsigned long getFallDelay() const;
};

#endif
