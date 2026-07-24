#ifndef PIECE_H
#define PIECE_H

#include "Shape.h"

class Piece
{
private:
    ShapeType shape;
    int row;
    int col;
    int rotation;

public:
    Piece(ShapeType shape = ShapeType::I);
    void moveLeft();
    void moveRight();
    void moveDown();
    void rotate();
    void undoRotate();
    ShapeType getShape() const;
    int getRow() const;
    int getCol() const;
    int getRotation() const;
    void setShape(ShapeType shape);
    void setRow(int row);
    void setCol(int col);
    void setRotation(int rotation);
};

#endif
