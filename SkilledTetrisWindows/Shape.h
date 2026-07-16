#ifndef SHAPE_H
#define SHAPE_H

#include "Config.h"

enum class ShapeType
{
    I,
    O,
    T,
    S,
    Z,
    J,
    L
};

class Shape
{
public:

    // Returns the number of rotations for a shape
    static int getRotationCount(ShapeType type)
    {
        switch (type)
        {
        case ShapeType::I: return 2;
        case ShapeType::O: return 1;
        case ShapeType::S: return 2;
        case ShapeType::Z: return 2;
        case ShapeType::T: return 4;
        case ShapeType::J: return 4;
        case ShapeType::L: return 4;
        }
        return 1;
    }

    // Returns the width and height of the current rotation
    static void getDimensions(ShapeType type, int rotation, int& rows, int& cols)
    {
        const int (*shape)[PIECE_SIZE] = getRotation(type, rotation);

        rows = 0;
        cols = 0;

        for (int r = 0; r < PIECE_SIZE; r++)
        {
            bool rowUsed = false;
            for (int c = 0; c < PIECE_SIZE; c++)
            {
                if (shape[r][c] != 0)
                {
                    rowUsed = true;
                    if (c + 1 > cols)
                        cols = c + 1;
                }
            }

            if (rowUsed)
                rows = r + 1;
        }
    }

    // Returns a pointer to a 4x4 matrix representing the rotation
    static const int (*getRotation(ShapeType type, int rotation))[PIECE_SIZE]
    {
        rotation %= getRotationCount(type);

        switch (type)
        {
        case ShapeType::I:
            return I[rotation];

        case ShapeType::O:
            return O[0];

        case ShapeType::T:
            return T[rotation];

        case ShapeType::S:
            return S[rotation];

        case ShapeType::Z:
            return Z[rotation];

        case ShapeType::J:
            return J[rotation];

        case ShapeType::L:
            return L[rotation];
        }

        return O[0];
    }

private:

    static constexpr int I[2][4][4] =
    {
        {
            {1,1,1,1},
            {0,0,0,0},
            {0,0,0,0},
            {0,0,0,0}
        },
        {
            {1,0,0,0},
            {1,0,0,0},
            {1,0,0,0},
            {1,0,0,0}
        }
    };

    static constexpr int O[1][4][4] =
    {
        {
            {1,1,0,0},
            {1,1,0,0},
            {0,0,0,0},
            {0,0,0,0}
        }
    };

    static constexpr int T[4][4][4] =
    {
        {
            {0,1,0,0},
            {1,1,1,0},
            {0,0,0,0},
            {0,0,0,0}
        },
        {
            {1,0,0,0},
            {1,1,0,0},
            {1,0,0,0},
            {0,0,0,0}
        },
        {
            {1,1,1,0},
            {0,1,0,0},
            {0,0,0,0},
            {0,0,0,0}
        },
        {
            {0,1,0,0},
            {1,1,0,0},
            {0,1,0,0},
            {0,0,0,0}
        }
    };

    static constexpr int S[2][4][4] =
    {
        {
            {0,1,1,0},
            {1,1,0,0},
            {0,0,0,0},
            {0,0,0,0}
        },
        {
            {1,0,0,0},
            {1,1,0,0},
            {0,1,0,0},
            {0,0,0,0}
        }
    };

    static constexpr int Z[2][4][4] =
    {
        {
            {1,1,0,0},
            {0,1,1,0},
            {0,0,0,0},
            {0,0,0,0}
        },
        {
            {0,1,0,0},
            {1,1,0,0},
            {1,0,0,0},
            {0,0,0,0}
        }
    };

    static constexpr int J[4][4][4] =
    {
        {
            {1,0,0,0},
            {1,1,1,0},
            {0,0,0,0},
            {0,0,0,0}
        },
        {
            {1,1,0,0},
            {1,0,0,0},
            {1,0,0,0},
            {0,0,0,0}
        },
        {
            {1,1,1,0},
            {0,0,1,0},
            {0,0,0,0},
            {0,0,0,0}
        },
        {
            {0,1,0,0},
            {0,1,0,0},
            {1,1,0,0},
            {0,0,0,0}
        }
    };

    static constexpr int L[4][4][4] =
    {
        {
            {0,0,1,0},
            {1,1,1,0},
            {0,0,0,0},
            {0,0,0,0}
        },
        {
            {1,0,0,0},
            {1,0,0,0},
            {1,1,0,0},
            {0,0,0,0}
        },
        {
            {1,1,1,0},
            {1,0,0,0},
            {0,0,0,0},
            {0,0,0,0}
        },
        {
            {1,1,0,0},
            {0,1,0,0},
            {0,1,0,0},
            {0,0,0,0}
        }
    };
};

#endif