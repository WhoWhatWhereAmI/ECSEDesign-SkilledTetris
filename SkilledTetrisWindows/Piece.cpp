#include "Piece.h"

Piece::Piece(ShapeType shape) : shape(shape), row(0), col(4), rotation(0) {}
void Piece::moveLeft() { col--; }
void Piece::moveRight() { col++; }
void Piece::moveDown() { row++; }
void Piece::rotate() { rotation = (rotation + 1) % Shape::getRotationCount(shape); }
void Piece::undoRotate()
{
    rotation--;
    if (rotation < 0) rotation = Shape::getRotationCount(shape) - 1;
}
ShapeType Piece::getShape() const { return shape; }
int Piece::getRow() const { return row; }
int Piece::getCol() const { return col; }
int Piece::getRotation() const { return rotation; }
void Piece::setShape(ShapeType newShape)
{
    shape = newShape;
    rotation = 0;
}
void Piece::setRow(int newRow) { row = newRow; }
void Piece::setCol(int newCol) { col = newCol; }
void Piece::setRotation(int newRotation)
{
    rotation = newRotation % Shape::getRotationCount(shape);
    if (rotation < 0) rotation += Shape::getRotationCount(shape);
}
