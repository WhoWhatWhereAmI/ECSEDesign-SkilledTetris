#include "Game.h"
#include "Time.h"

// Constructor
Game::Game()
    : board(),
    bag(),
    currentPiece(ShapeType::I),
    hasCurrentPiece(false),
    gameOver(false),
    lastFallTime(0)
{
}


// Spawn a new piece
void Game::spawnPiece()
{
    currentPiece = bag.nextPiece();


    // Reset position after taking piece from bag
    currentPiece.setRow(0);
    currentPiece.setCol(3);
    currentPiece.setRotation(0);


    if (!board.canMove(currentPiece, 0, 0))
    {
        gameOver = true;
    }


    hasCurrentPiece = true;
}


// Main game update
bool Game::update()
{
    if (gameOver)
        return false;


    bool changed = false;


    // First spawn
    if (!hasCurrentPiece)
    {
        spawnPiece();

        changed = true;
    }


    unsigned long now = millis();


    // Automatic falling
    if (now - lastFallTime >= FALL_DELAY)
    {

        if (board.canMove(currentPiece, 0, 1))
        {
            currentPiece.moveDown();
        }
        else
        {
            board.placePiece(currentPiece);

            board.clearLines();

            spawnPiece();
        }


        lastFallTime = now;

        changed = true;
    }


    return changed;
}



// New function
// Converts input from keyboard/buttons into game actions
void Game::handleInput(InputAction action)
{
    if (gameOver || !hasCurrentPiece)
        return;


    switch (action)
    {

    case InputAction::Left:
        moveLeft();
        break;


    case InputAction::Right:
        moveRight();
        break;


    case InputAction::Down:
        playerMoveDown();
        break;


    case InputAction::Rotate:
        rotate();
        break;


    case InputAction::Drop:
        hardDrop();
        break;


    default:
        break;
    }
}

bool Game::updateInput(Input& input)
{
    if (gameOver || !hasCurrentPiece)
    {
        return false;
    }
    bool changed = false;

    if (input.isLeftPressed())
    {
        moveLeft();
        changed = true;
    }

    if (input.isRightPressed())
    {
        moveRight();
        changed = true;
    }

    if (input.isDownPressed())
    {
        playerMoveDown();
        changed = true;
    }

    if (input.rotateJustPressed())
    {
        rotate();
        changed = true;
    }

    if (input.dropJustPressed())
    {
        hardDrop();
        changed = true;
    }
    return changed;
}

// Move left
void Game::moveLeft()
{
    if (board.canMove(currentPiece, -1, 0))
    {
        currentPiece.moveLeft();
    }
}


// Move right
void Game::moveRight()
{
    if (board.canMove(currentPiece, 1, 0))
    {
        currentPiece.moveRight();
    }
}


// Soft drop
void Game::playerMoveDown()
{
    if (board.canMove(currentPiece, 0, 1))
    {
        currentPiece.moveDown();
    }
}


// Rotate
void Game::rotate()
{
    currentPiece.rotate();


    if (!board.canMove(currentPiece, 0, 0))
    {
        currentPiece.undoRotate();
    }
}


// Hard drop
void Game::hardDrop()
{
    while (board.canMove(currentPiece, 0, 1))
    {
        currentPiece.moveDown();
    }


    board.placePiece(currentPiece);

    board.clearLines();

    spawnPiece();
}



// Get board
Board& Game::getBoard()
{
    return board;
}


// Get current piece
Piece& Game::getCurrentPiece()
{
    return currentPiece;
}


// Game over check
bool Game::isGameOver() const
{
    return gameOver;
}