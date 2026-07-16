#include "Piece.h"

// Constructor
Piece::Piece(ShapeType shape)
{
    this->shape = shape;
    this->row = 0;       // Spawn at the top
    this->col = 4;       // Center of a 10-column board
    this->rotation = 0;  // Default rotation
}

// Movement
void Piece::moveLeft()
{
    col--;
}

void Piece::moveRight()
{
    col++;
}

void Piece::moveDown()
{
    row++;
}

// Rotation
void Piece::rotate()
{
    rotation = (rotation + 1) % Shape::getRotationCount(shape);
}

void Piece::undoRotate()
{
    rotation--;

    if (rotation < 0)
    {
        rotation = Shape::getRotationCount(shape) - 1;
    }
}

// Getters
ShapeType Piece::getShape() const
{
    return shape;
}

int Piece::getRow() const
{
    return row;
}

int Piece::getCol() const
{
    return col;
}

int Piece::getRotation() const
{
    return rotation;
}

// Setters
void Piece::setRow(int row)
{
    this->row = row;
}

void Piece::setCol(int col)
{
    this->col = col;
}

void Piece::setRotation(int rotation)
{
    this->rotation = rotation % Shape::getRotationCount(shape);

    if (this->rotation < 0)
    {
        this->rotation += Shape::getRotationCount(shape);
    }
}