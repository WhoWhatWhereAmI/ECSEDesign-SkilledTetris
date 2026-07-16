#ifndef CONSOLERENDERER_H
#define CONSOLERENDERER_H

#include "Renderer.h"
#include "Game.h"
#include "Config.h"

class ConsoleRenderer : public Renderer
{
public:
    ConsoleRenderer() = default;
    ~ConsoleRenderer() override = default;

    void render(Game& game) override;

private:
    void print(char screen[BOARD_HEIGHT][BOARD_WIDTH]);
};

#endif // CONSOLERENDERER_H