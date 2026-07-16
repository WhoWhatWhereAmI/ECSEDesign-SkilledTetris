#include "PieceBag.h"
#include <cstdlib>

PieceBag::PieceBag()
{
    index = 7; // Force refill on first nextPiece()
}

void PieceBag::refill()
{
    pieces[0] = Piece(ShapeType::I);
    pieces[1] = Piece(ShapeType::O);
    pieces[2] = Piece(ShapeType::T);
    pieces[3] = Piece(ShapeType::S);
    pieces[4] = Piece(ShapeType::Z);
    pieces[5] = Piece(ShapeType::J);
    pieces[6] = Piece(ShapeType::L);

    // Fisher-Yates shuffle
    for (int i = PIECE_COUNT - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);

        Piece temp = pieces[i];
        pieces[i] = pieces[j];
        pieces[j] = temp;
    }

    index = 0;
}

Piece PieceBag::nextPiece()
{
    if (index >= PIECE_COUNT)
    {
        refill();
    }

    return pieces[index++];
}