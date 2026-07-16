#include "ConsoleRenderer.h"

#include <iostream>

void ConsoleRenderer::render(Game& game)
{
    Board& board = game.getBoard();

    const int(&grid)[BOARD_HEIGHT][BOARD_WIDTH] = board.getGrid();

    char screen[BOARD_HEIGHT][BOARD_WIDTH];

    // Copy the fixed blocks
    for (int r = 0; r < BOARD_HEIGHT; r++)
    {
        for (int c = 0; c < BOARD_WIDTH; c++)
        {
            screen[r][c] = (grid[r][c] == 0) ? '.' : '#';
        }
    }

    // Draw the current falling piece
    Piece& piece = game.getCurrentPiece();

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
                screen[boardRow][boardCol] = '#';
            }
        }
    }

    print(screen);
}

void ConsoleRenderer::print(char screen[BOARD_HEIGHT][BOARD_WIDTH])
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif

    std::cout << "+----------+" << std::endl;

    for (int r = 0; r < BOARD_HEIGHT; r++)
    {
        std::cout << "|";

        for (int c = 0; c < BOARD_WIDTH; c++)
        {
            std::cout << screen[r][c];
        }

        std::cout << "|" << std::endl;
    }

    std::cout << "+----------+" << std::endl;

    std::cout << std::endl;
    std::cout << "Controls:" << std::endl;
    std::cout << "A / Left Arrow  - Move Left" << std::endl;
    std::cout << "D / Right Arrow - Move Right" << std::endl;
    std::cout << "S / Down Arrow  - Soft Drop" << std::endl;
    std::cout << "W / Up Arrow    - Rotate" << std::endl;
    std::cout << "Space           - Hard Drop" << std::endl;
    std::cout << "Q               - Quit" << std::endl;
}