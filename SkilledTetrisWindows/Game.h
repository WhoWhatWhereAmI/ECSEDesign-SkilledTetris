#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include "PieceBag.h"
#include "Config.h"
#include "Input.h"

class Game
{
private:

    Board board;
    PieceBag bag;

    Piece currentPiece;
    bool hasCurrentPiece;

    bool gameOver;

    unsigned long lastFallTime;

    void spawnPiece();

public:

    // Constructor
    Game();


    // Main game update
    bool update();


    // Handle player input
    void handleInput(InputAction action);


    // Player controls
    void moveLeft();
    void moveRight();
    void playerMoveDown();
    void rotate();
    void hardDrop();


    // Rendering access
    Board& getBoard();
    Piece& getCurrentPiece();


    bool isGameOver() const;
};

#endif // GAME_H