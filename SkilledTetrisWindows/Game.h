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
    Piece nextPiece;
    bool hasCurrentPiece;

    bool gameOver;
    bool hideNextPiece;
    unsigned long hideNextPieceEndTime;

    unsigned long lastFallTime;
    unsigned long fallDelay;

    void spawnPiece();

public:

    // Constructor
    Game();


    // Main game update
    bool update();


    // Handle player input
    void handleInput(InputAction action);

    bool updateInput(Input& input);

    void activateSkill(int skillNumber);

    // Player controls
    void moveLeft();
    void moveRight();
    void playerMoveDown();
    void rotate();
    void hardDrop();

	// Skill effect
    void addGarbageLine();

    bool hideBoard;
    bool hideBoardCountdown;
    unsigned long hideBoardStartTime;
    int piecesUntilVisible;

    void hideBoardForThreePieces();

    bool isBoardHidden() const;
    bool isBoardCountdown() const;
    int getCountdownNumber() const;

    void pieceLocked();

    // Rendering access
    Board& getBoard();
    Piece& getCurrentPiece();
    Piece& getNextPiece();
    void setNextPiece(const Piece& piece);
    void setHideNextPiece(bool hide);
    void hideNextPieceFor(unsigned long milliseconds);
    bool isNextPieceHidden() const;

    bool isGameOver() const;

	// Fall delay accessors
    void setFallDelay(unsigned long delay);
    unsigned long getFallDelay() const;
};

#endif // GAME_H