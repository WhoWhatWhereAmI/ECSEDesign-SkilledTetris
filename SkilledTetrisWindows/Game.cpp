#include "Game.h"
#include "Time.h"

// Constructor
Game::Game()
    : board(),
    bag(),
    currentPiece(ShapeType::I),
    nextPiece(ShapeType::I),
    hasCurrentPiece(false),
    gameOver(false),
    hideNextPiece(false),
    hideNextPieceEndTime(0),
    lastFallTime(0),
    hideBoard(false),
    hideBoardCountdown(false),
    hideBoardStartTime(0),
    piecesUntilVisible(0),
    fallDelay(FALL_DELAY)
{
}


// Spawn a new piece
void Game::spawnPiece()
{
    if (!hasCurrentPiece)
    {
        /*
            First piece of the game.
            Fill both current and next.
        */

        currentPiece = bag.nextPiece();
        nextPiece = bag.nextPiece();

        hasCurrentPiece = true;
    }
    else
    {
        /*
            Next becomes current.
            Draw another next piece.
        */

        currentPiece = nextPiece;
        nextPiece = bag.nextPiece();
    }

    currentPiece.setRow(0);
    currentPiece.setCol(3);
    currentPiece.setRotation(0);

    if (!board.canMove(currentPiece, 0, 0))
    {
        gameOver = true;
    }
}


// Main game update
bool Game::update()
{
    if (gameOver)
        return false;

    if (hideBoardCountdown)
    {
        if (millis() - hideBoardStartTime >= 3000)
        {
            hideBoardCountdown = false;
            hideBoard = true;
        }
    }

    if (hideNextPiece &&
        millis() >= hideNextPieceEndTime)
    {
        hideNextPiece = false;
    }

    bool changed = false;


    // First spawn
    if (!hasCurrentPiece)
    {
        spawnPiece();

        changed = true;
    }


    unsigned long now = millis();


    // Automatic falling
    if (now - lastFallTime >= fallDelay)
    {

        if (board.canMove(currentPiece, 0, 1))
        {
            currentPiece.moveDown();
        }
        else
        {
            board.placePiece(currentPiece);

            pieceLocked();

            board.clearLines();

            spawnPiece();
        }


        lastFallTime = now;

        changed = true;
    }


    return changed;
}

// Set and get fall delay
void Game::setFallDelay(unsigned long delay)
{
    fallDelay = delay;
}

unsigned long Game::getFallDelay() const
{
    return fallDelay;
}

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

    pieceLocked();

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

// Get next piece
Piece& Game::getNextPiece()
{
    return nextPiece;
}

// Set next piece
void Game::setNextPiece(const Piece& piece)
{
    nextPiece = piece;
}

// Hide next piece or not
void Game::setHideNextPiece(bool hide)
{
    hideNextPiece = hide;
}

// Hide next piece for ... (milliseconds)
void Game::hideNextPieceFor(unsigned long milliseconds)
{
    hideNextPiece = true;
    unsigned long now = millis();

    if (hideNextPiece && hideNextPieceEndTime > now)
    {
        hideNextPieceEndTime += milliseconds;
    }
    else
    {
        hideNextPiece = true;
        hideNextPieceEndTime = now + milliseconds;
    }
}

// Hide board for 3 pieces
void Game::hideBoardForThreePieces()
{
    hideBoardCountdown = true;
    hideBoard = false;

    hideBoardStartTime = millis();

    piecesUntilVisible = 3;
}

// Countdown state check
bool Game::isBoardCountdown() const
{
    return hideBoardCountdown;
}

// Check is board hidden
bool Game::isBoardHidden() const
{
    return hideBoard;
}

// Get countdown number
int Game::getCountdownNumber() const
{
    unsigned long elapsed = millis() - hideBoardStartTime;

    if (elapsed < 1000)
        return 3;

    if (elapsed < 2000)
        return 2;

    if (elapsed < 3000)
        return 1;

    return 0;
}

// Called when a piece is locked in place
void Game::pieceLocked()
{
    if (!hideBoard)
        return;

    piecesUntilVisible--;

    if (piecesUntilVisible <= 0)
    {
        hideBoard = false;
    }
}

// Check if next piece is hidden
bool Game::isNextPieceHidden() const
{
    return hideNextPiece;
}

// Game over check
bool Game::isGameOver() const
{
    return gameOver;
}

// Activate skill
void Game::activateSkill(int skillNumber)
{
    skillManager.activateSkill(*this, skillNumber);
}

// Skill to add garbage line
void Game::addGarbageLine()
{
    board.addGarbageLine();
}