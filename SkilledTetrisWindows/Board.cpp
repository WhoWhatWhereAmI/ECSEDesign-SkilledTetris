#include "Board.h"
#include "Shape.h"

#include <cstdlib>

// Constructor
Board::Board()
{
    for (int r = 0; r < BOARD_HEIGHT; r++)
    {
        for (int c = 0; c < BOARD_WIDTH; c++)
        {
            grid[r][c] = 0;
        }
    }
}

bool Board::isOccupied(int row, int col) const
{
    return grid[row][col] != 0;
}

bool Board::canMove(const Piece& piece, int dx, int dy) const
{
    const int (*shape)[PIECE_SIZE] =
        Shape::getRotation(piece.getShape(), piece.getRotation());

    for (int r = 0; r < PIECE_SIZE; r++)
    {
        for (int c = 0; c < PIECE_SIZE; c++)
        {
            if (shape[r][c] == 0)
                continue;

            int newRow = piece.getRow() + r + dy;
            int newCol = piece.getCol() + c + dx;

            // Outside board
            if (newRow < 0 || newRow >= BOARD_HEIGHT)
                return false;

            if (newCol < 0 || newCol >= BOARD_WIDTH)
                return false;

            // Collision with placed blocks
            if (grid[newRow][newCol] != 0)
                return false;
        }
    }

    return true;
}

void Board::placePiece(const Piece& piece)
{
    const int (*shape)[PIECE_SIZE] =
        Shape::getRotation(piece.getShape(), piece.getRotation());

    for (int r = 0; r < PIECE_SIZE; r++)
    {
        for (int c = 0; c < PIECE_SIZE; c++)
        {
            if (shape[r][c] == 0)
                continue;

            int boardRow = piece.getRow() + r;
            int boardCol = piece.getCol() + c;

            if (boardRow >= 0 &&
                boardRow < BOARD_HEIGHT &&
                boardCol >= 0 &&
                boardCol < BOARD_WIDTH)
            {
                grid[boardRow][boardCol] = 1;
            }
        }
    }
}

void Board::clearLines()
{
    for (int row = BOARD_HEIGHT - 1; row >= 0; row--)
    {
        bool full = true;

        for (int col = 0; col < BOARD_WIDTH; col++)
        {
            if (grid[row][col] == 0)
            {
                full = false;
                break;
            }
        }

        if (full)
        {
            // Shift rows down
            for (int r = row; r > 0; r--)
            {
                for (int c = 0; c < BOARD_WIDTH; c++)
                {
                    grid[r][c] = grid[r - 1][c];
                }
            }

            // Clear top row
            for (int c = 0; c < BOARD_WIDTH; c++)
            {
                grid[0][c] = 0;
            }

            // Recheck same row after shifting
            row++;
        }
    }
}

void Board::addGarbageLine()
{
    // Move every row up by one.
    for (int r = 0; r < BOARD_HEIGHT - 1; r++)
    {
        for (int c = 0; c < BOARD_WIDTH; c++)
        {
            grid[r][c] = grid[r + 1][c];
        }
    }

    // Fill the bottom row.
    for (int c = 0; c < BOARD_WIDTH; c++)
    {
        grid[BOARD_HEIGHT - 1][c] = 1;
    }

    // Create one random hole.
    int hole = rand() % BOARD_WIDTH;

    grid[BOARD_HEIGHT - 1][hole] = 0;
}

const int(&Board::getGrid() const)[BOARD_HEIGHT][BOARD_WIDTH]
{
    return grid;
}