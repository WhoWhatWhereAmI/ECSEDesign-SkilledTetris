#ifndef RENDERER_H
#define RENDERER_H

class Game;

// Abstract base class for all renderers.
class Renderer
{
public:
    virtual ~Renderer() = default;

    // Draw the current game state.
    virtual void render(Game& player1, Game& player2) = 0;
};

#endif // RENDERER_H