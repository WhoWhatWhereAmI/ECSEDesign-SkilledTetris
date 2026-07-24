#include "Board.h"
#include "Shape.h"
#include <cstdlib>

Board::Board()
{
    for (int r = 0; r < BOARD_HEIGHT; r++)
        for (int c = 0; c < BOARD_WIDTH; c++)
            grid[r][c] = 0;
}

bool Board::isOccupied(int row, int col) const { return grid[row][col] != 0; }

bool Board::canMove(const Piece& piece, int dx, int dy) const
{
    const int (*shape)[PIECE_SIZE] = Shape::getRotation(piece.getShape(), piece.getRotation());
    for (int r = 0; r < PIECE_SIZE; r++)
    {
        for (int c = 0; c < PIECE_SIZE; c++)
        {
            if (shape[r][c] == 0) continue;
            const int newRow = piece.getRow() + r + dy;
            const int newCol = piece.getCol() + c + dx;
            if (newRow < 0 || newRow >= BOARD_HEIGHT || newCol < 0 || newCol >= BOARD_WIDTH)
                return false;
            if (grid[newRow][newCol] != 0) return false;
        }
    }
    return true;
}

void Board::placePiece(const Piece& piece)
{
    const int (*shape)[PIECE_SIZE] = Shape::getRotation(piece.getShape(), piece.getRotation());
    int colourValue = static_cast<int>(piece.getShape()) + 1;
    if (piece.getShape() == ShapeType::Single) colourValue = 8;
    for (int r = 0; r < PIECE_SIZE; r++)
    {
        for (int c = 0; c < PIECE_SIZE; c++)
        {
            if (shape[r][c] == 0) continue;
            const int boardRow = piece.getRow() + r;
            const int boardCol = piece.getCol() + c;
            if (boardRow >= 0 && boardRow < BOARD_HEIGHT && boardCol >= 0 && boardCol < BOARD_WIDTH)
                grid[boardRow][boardCol] = colourValue;
        }
    }
}

int Board::clearLines() { return clearLines(nullptr, nullptr); }

int Board::clearLines(int* topClearedRow, int* bottomClearedRow)
{
    int cleared = 0;
    int top = BOARD_HEIGHT;
    int bottom = -1;
    for (int row = BOARD_HEIGHT - 1; row >= 0; row--)
    {
        bool full = true;
        for (int col = 0; col < BOARD_WIDTH; col++)
        {
            if (grid[row][col] == 0) { full = false; break; }
        }
        if (!full) continue;
        if (row < top) top = row;
        if (row > bottom) bottom = row;
        cleared++;
        for (int r = row; r > 0; r--)
            for (int c = 0; c < BOARD_WIDTH; c++)
                grid[r][c] = grid[r - 1][c];
        for (int c = 0; c < BOARD_WIDTH; c++) grid[0][c] = 0;
        row++;
    }
    if (topClearedRow) *topClearedRow = cleared > 0 ? top : -1;
    if (bottomClearedRow) *bottomClearedRow = cleared > 0 ? bottom : -1;
    return cleared;
}

void Board::deleteRow(int row)
{
    if (row < 0 || row >= BOARD_HEIGHT) return;
    for (int r = row; r > 0; r--)
        for (int c = 0; c < BOARD_WIDTH; c++)
            grid[r][c] = grid[r - 1][c];
    for (int c = 0; c < BOARD_WIDTH; c++) grid[0][c] = 0;
}

void Board::clearTopRows(int count)
{
    if (count < 1) return;
    if (count > BOARD_HEIGHT) count = BOARD_HEIGHT;
    for (int r = 0; r < count; r++)
        for (int c = 0; c < BOARD_WIDTH; c++)
            grid[r][c] = 0;
}

void Board::addGarbageLine()
{
    for (int r = 0; r < BOARD_HEIGHT - 1; r++)
        for (int c = 0; c < BOARD_WIDTH; c++)
            grid[r][c] = grid[r + 1][c];
    for (int c = 0; c < BOARD_WIDTH; c++) grid[BOARD_HEIGHT - 1][c] = 1;
    grid[BOARD_HEIGHT - 1][rand() % BOARD_WIDTH] = 0;
}

const int(&Board::getGrid() const)[BOARD_HEIGHT][BOARD_WIDTH] { return grid; }
