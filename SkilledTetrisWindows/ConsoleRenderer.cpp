#include "ConsoleRenderer.h"

#include <iostream>

void ConsoleRenderer::render(Game& player1, Game& player2)
{
    char leftScreen[BOARD_HEIGHT][BOARD_WIDTH];

    char leftNext[PIECE_SIZE][PIECE_SIZE];

    if (player1.isNextPieceHidden())
    {
        for (int r = 0; r < PIECE_SIZE; r++)
        {
            for (int c = 0; c < PIECE_SIZE; c++)
            {
                leftNext[r][c] = '?';
            }
        }
    }
    else
    {
        for (int r = 0; r < PIECE_SIZE; r++)
        {
            for (int c = 0; c < PIECE_SIZE; c++)
            {
                leftNext[r][c] = '.';
            }
        }

        Piece& leftNextPiece = player1.getNextPiece();

        const int (*leftNextShape)[PIECE_SIZE] =
            Shape::getRotation(
                leftNextPiece.getShape(),
                leftNextPiece.getRotation()
            );

        for (int r = 0; r < PIECE_SIZE; r++)
        {
            for (int c = 0; c < PIECE_SIZE; c++)
            {
                if (leftNextShape[r][c])
                {
                    leftNext[r][c] = '#';
                }
            }
        }
    }

    char rightScreen[BOARD_HEIGHT][BOARD_WIDTH];

    char rightNext[PIECE_SIZE][PIECE_SIZE];

    if (player2.isNextPieceHidden())
    {
        for (int r = 0; r < PIECE_SIZE; r++)
        {
            for (int c = 0; c < PIECE_SIZE; c++)
            {
                rightNext[r][c] = '?';
            }
        }
    }
    else
    {
        for (int r = 0; r < PIECE_SIZE; r++)
        {
            for (int c = 0; c < PIECE_SIZE; c++)
            {
                rightNext[r][c] = '.';
            }
        }

        Piece& rightNextPiece = player2.getNextPiece();

        const int (*rightNextShape)[PIECE_SIZE] =
            Shape::getRotation(
                rightNextPiece.getShape(),
                rightNextPiece.getRotation()
            );

        for (int r = 0; r < PIECE_SIZE; r++)
        {
            for (int c = 0; c < PIECE_SIZE; c++)
            {
                if (rightNextShape[r][c])
                {
                    rightNext[r][c] = '#';
                }
            }
        }
    }

    //
    // ---------- PLAYER 1 ----------
    //

    Board& leftBoard = player1.getBoard();

    const int(&leftGrid)[BOARD_HEIGHT][BOARD_WIDTH] =
        leftBoard.getGrid();

    for (int r = 0; r < BOARD_HEIGHT; r++)
    {
        for (int c = 0; c < BOARD_WIDTH; c++)
        {
            if (player1.isBoardHidden())
            {
                leftScreen[r][c] = '.';
            }
            else
            {
                leftScreen[r][c] =
                    (leftGrid[r][c] == 0) ? '.' : '#';
            }
        }
    }

    Piece& leftPiece = player1.getCurrentPiece();

    const int (*leftShape)[PIECE_SIZE] =
        Shape::getRotation(
            leftPiece.getShape(),
            leftPiece.getRotation()
        );

    for (int r = 0; r < PIECE_SIZE; r++)
    {
        for (int c = 0; c < PIECE_SIZE; c++)
        {
            if (!leftShape[r][c])
                continue;

            int br = leftPiece.getRow() + r;
            int bc = leftPiece.getCol() + c;

            if (br >= 0 &&
                br < BOARD_HEIGHT &&
                bc >= 0 &&
                bc < BOARD_WIDTH)
            {
                leftScreen[br][bc] = '#';
            }
        }
    }

    //
    // ---------- PLAYER 2 ----------
    //

    Board& rightBoard = player2.getBoard();

    const int(&rightGrid)[BOARD_HEIGHT][BOARD_WIDTH] =
        rightBoard.getGrid();

    for (int r = 0; r < BOARD_HEIGHT; r++)
    {
        for (int c = 0; c < BOARD_WIDTH; c++)
        {
            if (player2.isBoardHidden())
            {
                rightScreen[r][c] = '.';
            }
            else
            {
                rightScreen[r][c] =
                    (rightGrid[r][c] == 0) ? '.' : '#';
            }
        }
    }

    Piece& rightPiece = player2.getCurrentPiece();

    const int (*rightShape)[PIECE_SIZE] =
        Shape::getRotation(
            rightPiece.getShape(),
            rightPiece.getRotation()
        );

    for (int r = 0; r < PIECE_SIZE; r++)
    {
        for (int c = 0; c < PIECE_SIZE; c++)
        {
            if (!rightShape[r][c])
                continue;

            int br = rightPiece.getRow() + r;
            int bc = rightPiece.getCol() + c;

            if (br >= 0 &&
                br < BOARD_HEIGHT &&
                bc >= 0 &&
                bc < BOARD_WIDTH)
            {
                rightScreen[br][bc] = '#';
            }
        }
    }

#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif

    std::cout << " PLAYER 1";

    if (player1.isBoardCountdown())
    {
        std::cout << "   " << player1.getCountdownNumber();
    }

    std::cout << "                 PLAYER 2";

    if (player2.isBoardCountdown())
    {
        std::cout << "   " << player2.getCountdownNumber();
    }

    std::cout << "\n";

    std::cout
        << "+----------+      +----------+\n";

    for (int r = 0; r < BOARD_HEIGHT; r++)
    {
        std::cout << "|";

        for (int c = 0; c < BOARD_WIDTH; c++)
        {
            std::cout << leftScreen[r][c];
        }

        std::cout << "|";

        if (r == 0)
        {
            std::cout << "   NEXT";
        }

        if (r >= 2 && r < 6)
        {
            std::cout << "   ";

            for (int c = 0; c < PIECE_SIZE; c++)
            {
                std::cout << leftNext[r - 2][c];
            }
        }
        else
        {
            std::cout << "       ";
        }

        std::cout << "   |";

        for (int c = 0; c < BOARD_WIDTH; c++)
        {
            std::cout << rightScreen[r][c];
        }

        std::cout << "|";

        if (r == 0)
        {
            std::cout << "   NEXT";
        }

        if (r >= 2 && r < 6)
        {
            std::cout << "   ";

            for (int c = 0; c < PIECE_SIZE; c++)
            {
                std::cout << rightNext[r - 2][c];
            }
        }

        std::cout << "\n";
    }

    std::cout
        << "+----------+      +----------+\n";

    std::cout << "\n";

    std::cout << "Player 1 : WASD + SPACE\n";
    std::cout << "Player 2 : IJKL + U\n";
    std::cout << "Quit     : Q\n";

    std::cout << "\n";
    std::cout << "========== SKILLS ==========\n";
    std::cout << "[1] Chaos Next\n";
    std::cout << "[2] Hidden Next\n";
    std::cout << "[3] Speed Up\n";
    std::cout << "[4] Garbage Line\n";
    std::cout << "[5] Blind Board\n";
    std::cout << "============================\n";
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