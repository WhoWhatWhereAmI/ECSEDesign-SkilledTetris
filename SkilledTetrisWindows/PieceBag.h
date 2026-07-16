#ifndef PIECEBAG_H
#define PIECEBAG_H

#include "Piece.h"
#include "Config.h"

class PieceBag
{
private:
    Piece pieces[PIECE_COUNT];
    int index;

    void refill();

public:
    PieceBag();

    Piece nextPiece();
};

#endif // PIECEBAG_H