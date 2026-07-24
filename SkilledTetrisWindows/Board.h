#ifndef BOARD_H
#define BOARD_H

#include "Piece.h"
#include "Config.h"

class Board
{
private:
    int grid[BOARD_HEIGHT][BOARD_WIDTH];

public:
    Board();
    bool isOccupied(int row, int col) const;
    bool canMove(const Piece& piece, int dx, int dy) const;
    void placePiece(const Piece& piece);
    int clearLines();
    int clearLines(int* topClearedRow, int* bottomClearedRow);
    void deleteRow(int row);
    void clearTopRows(int count);
    void addGarbageLine();
    const int(&getGrid() const)[BOARD_HEIGHT][BOARD_WIDTH];
    static constexpr int getWidth() { return BOARD_WIDTH; }
    static constexpr int getHeight() { return BOARD_HEIGHT; }
};

#endif
