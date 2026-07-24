#include "Game.h"
#include "Time.h"
#include <algorithm>
#include <cstdlib>

Game::Game()
    : board(), bag(), currentPiece(ShapeType::I),
      previewPieces{Piece(ShapeType::I), Piece(ShapeType::I), Piece(ShapeType::I)},
      hasCurrentPiece(false), gameOver(false), score(0), totalLines(0),
      lastFallTime(0), fallDelay(FALL_DELAY), showThreeNextPieces(false),
      extraRowDeletePending(false), selectingExtraRow(false),
      extraRowAbove(-1), extraRowBelow(-1), doubleNextClearScore(false),
      fasterUntilClear(false), speedBeforeSkill3(FALL_DELAY),
      slowCurrentPiece(false), speedBeforeSkill4(FALL_DELAY),
      reviveAvailable(false), lastActivatedSkill(0)
{
}

unsigned long Game::fasterDelay(unsigned long delay) const
{
    return std::max<unsigned long>(100, delay * 3 / 4);
}

unsigned long Game::slowerDelay(unsigned long delay) const
{
    return std::min<unsigned long>(5000, delay * 2);
}

void Game::spawnPiece()
{
    if (!hasCurrentPiece)
    {
        currentPiece = bag.nextPiece();
        previewPieces[0] = bag.nextPiece();
        previewPieces[1] = bag.nextPiece();
        previewPieces[2] = bag.nextPiece();
        hasCurrentPiece = true;
    }
    else
    {
        currentPiece = previewPieces[0];
        previewPieces[0] = previewPieces[1];
        previewPieces[1] = previewPieces[2];
        previewPieces[2] = bag.nextPiece();
    }

    currentPiece.setRow(0);
    currentPiece.setCol(currentPiece.getShape() == ShapeType::Single ? 4 : 3);
    currentPiece.setRotation(0);

    if (!board.canMove(currentPiece, 0, 0))
    {
        if (reviveAvailable)
        {
            reviveAvailable = false;
            board.clearTopRows(5);
            if (!board.canMove(currentPiece, 0, 0))
            {
                currentPiece.setCol(4);
            }
        }

        if (!board.canMove(currentPiece, 0, 0))
        {
            gameOver = true;
        }
    }
}

void Game::finishPieceLock()
{
    board.placePiece(currentPiece);

    if (slowCurrentPiece)
    {
        fallDelay = speedBeforeSkill4;
        slowCurrentPiece = false;
    }

    int topCleared = -1;
    int bottomCleared = -1;
    const int clearedLines = board.clearLines(&topCleared, &bottomCleared);

    if (clearedLines > 0)
    {
        totalLines += clearedLines;
        addLineClearScore(clearedLines);

        if (extraRowDeletePending)
        {
            extraRowDeletePending = false;
            selectingExtraRow = true;
            extraRowAbove = std::max(0, topCleared - clearedLines);
            extraRowBelow = std::min(BOARD_HEIGHT - 1, bottomCleared);
        }

        if (fasterUntilClear)
        {
            fallDelay = speedBeforeSkill3;
            fasterUntilClear = false;
        }
    }

    spawnPiece();
}

bool Game::update()
{
    if (gameOver || selectingExtraRow) return false;

    bool changed = false;
    if (!hasCurrentPiece)
    {
        spawnPiece();
        changed = true;
    }

    const unsigned long now = millis();
    if (now - lastFallTime >= fallDelay)
    {
        if (board.canMove(currentPiece, 0, 1))
            currentPiece.moveDown();
        else
            finishPieceLock();

        lastFallTime = now;
        changed = true;
    }
    return changed;
}

void Game::addLineClearScore(int clearedLines)
{
    int gained = 0;
    switch (clearedLines)
    {
    case 1: gained = 100; break;
    case 2: gained = 300; break;
    case 3: gained = 500; break;
    case 4: gained = 800; break;
    default: break;
    }

    if (doubleNextClearScore && gained > 0)
    {
        gained *= 2;
        doubleNextClearScore = false;
    }
    score += gained;
}

void Game::handleInput(InputAction action)
{
    if (gameOver || !hasCurrentPiece) return;
    if (selectingExtraRow)
    {
        if (action == InputAction::Left) chooseExtraRowLeft();
        else if (action == InputAction::Right) chooseExtraRowRight();
        return;
    }

    switch (action)
    {
    case InputAction::Left: moveLeft(); break;
    case InputAction::Right: moveRight(); break;
    case InputAction::Down: playerMoveDown(); break;
    case InputAction::Rotate: rotate(); break;
    case InputAction::Drop: hardDrop(); break;
    default: break;
    }
}

bool Game::updateInput(Input& input)
{
    if (gameOver || !hasCurrentPiece) return false;
    bool changed = false;
    if (input.isLeftPressed()) { handleInput(InputAction::Left); changed = true; }
    if (input.isRightPressed()) { handleInput(InputAction::Right); changed = true; }
    if (!selectingExtraRow)
    {
        if (input.isDownPressed()) { playerMoveDown(); changed = true; }
        if (input.rotateJustPressed()) { rotate(); changed = true; }
        if (input.dropJustPressed()) { hardDrop(); changed = true; }
    }
    return changed;
}

void Game::moveLeft()
{
    if (selectingExtraRow) { chooseExtraRowLeft(); return; }
    if (board.canMove(currentPiece, -1, 0)) currentPiece.moveLeft();
}
void Game::moveRight()
{
    if (selectingExtraRow) { chooseExtraRowRight(); return; }
    if (board.canMove(currentPiece, 1, 0)) currentPiece.moveRight();
}
void Game::playerMoveDown()
{
    if (!selectingExtraRow && board.canMove(currentPiece, 0, 1)) currentPiece.moveDown();
}
void Game::rotate()
{
    if (selectingExtraRow || currentPiece.getShape() == ShapeType::Single) return;
    currentPiece.rotate();
    if (!board.canMove(currentPiece, 0, 0)) currentPiece.undoRotate();
}
void Game::hardDrop()
{
    if (gameOver || selectingExtraRow || !hasCurrentPiece) return;
    while (board.canMove(currentPiece, 0, 1)) currentPiece.moveDown();
    finishPieceLock();
}

void Game::activateSkill(int skillNumber)
{
    if (skillNumber == 8) skillNumber = 1 + (std::rand() % 7);
    lastActivatedSkill = skillNumber;
    skillManager.activateSkill(*this, skillNumber);
}

void Game::enableThreePiecePreview() { showThreeNextPieces = true; }
void Game::armExtraRowDelete() { extraRowDeletePending = true; }
void Game::enableFastDoubleScore()
{
    if (!fasterUntilClear)
    {
        speedBeforeSkill3 = fallDelay;
        fasterUntilClear = true;
        fallDelay = fasterDelay(fallDelay);
    }
    doubleNextClearScore = true;
}
void Game::slowCurrentUntilLanding()
{
    if (!slowCurrentPiece)
    {
        speedBeforeSkill4 = fallDelay;
        slowCurrentPiece = true;
        fallDelay = slowerDelay(fallDelay);
    }
}
void Game::replaceNextPiece()
{
    ShapeType oldShape = previewPieces[0].getShape();
    ShapeType newShape = oldShape;
    while (newShape == oldShape)
        newShape = static_cast<ShapeType>(std::rand() % PIECE_COUNT);
    previewPieces[0] = Piece(newShape);
}
void Game::makeCurrentPieceSingle()
{
    if (!hasCurrentPiece || gameOver) return;
    currentPiece.setShape(ShapeType::Single);
    currentPiece.setRotation(0);
    currentPiece.setCol(std::clamp(currentPiece.getCol(), 0, BOARD_WIDTH - 1));
    if (!board.canMove(currentPiece, 0, 0))
    {
        for (int c = 0; c < BOARD_WIDTH; c++)
        {
            currentPiece.setCol(c);
            if (board.canMove(currentPiece, 0, 0)) break;
        }
    }
}
void Game::enableRevive() { reviveAvailable = true; }

bool Game::chooseExtraRowLeft()
{
    if (!selectingExtraRow) return false;
    board.deleteRow(extraRowAbove);
    selectingExtraRow = false;
    extraRowAbove = extraRowBelow = -1;
    return true;
}
bool Game::chooseExtraRowRight()
{
    if (!selectingExtraRow) return false;
    board.deleteRow(extraRowBelow);
    selectingExtraRow = false;
    extraRowAbove = extraRowBelow = -1;
    return true;
}
bool Game::isChoosingExtraRow() const { return selectingExtraRow; }
int Game::getExtraRowAbove() const { return extraRowAbove; }
int Game::getExtraRowBelow() const { return extraRowBelow; }

Board& Game::getBoard() { return board; }
Piece& Game::getCurrentPiece() { return currentPiece; }
Piece& Game::getNextPiece() { return previewPieces[0]; }
const Piece& Game::getPreviewPiece(int index) const
{
    if (index < 0) index = 0;
    if (index > 2) index = 2;
    return previewPieces[index];
}
int Game::getPreviewCount() const { return showThreeNextPieces ? 3 : 1; }
void Game::setNextPiece(const Piece& piece) { previewPieces[0] = piece; }

bool Game::isGameOver() const { return gameOver; }
int Game::getScore() const { return score; }
int Game::getTotalLines() const { return totalLines; }
int Game::getLastActivatedSkill() const { return lastActivatedSkill; }
bool Game::hasRevive() const { return reviveAvailable; }
bool Game::hasDoubleScorePending() const { return doubleNextClearScore; }
bool Game::hasSlowPieceActive() const { return slowCurrentPiece; }
bool Game::isNextPieceHidden() const { return false; }
bool Game::isBoardHidden() const { return false; }
void Game::setFallDelay(unsigned long delay) { fallDelay = delay; }
unsigned long Game::getFallDelay() const { return fallDelay; }
