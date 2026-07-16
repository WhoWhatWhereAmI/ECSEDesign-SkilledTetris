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
    // Constructor
    Piece(ShapeType shape = ShapeType::I);

    // Movement
    void moveLeft();
    void moveRight();
    void moveDown();

    // Rotation
    void rotate();
    void undoRotate();

    // Getters
    ShapeType getShape() const;
    int getRow() const;
    int getCol() const;
    int getRotation() const;

    // Setters (optional, useful for spawning/resetting)
    void setRow(int row);
    void setCol(int col);
    void setRotation(int rotation);
};

#endif // PIECE_H