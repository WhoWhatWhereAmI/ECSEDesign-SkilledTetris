#include <iostream>
#include <thread>
#include <cstdlib>
#include <ctime>

#include "Game.h"
#include "KeyboardInput.h"
#include "ConsoleRenderer.h"


int main()
{

    std::srand(static_cast<unsigned>(std::time(nullptr)));
    Game game;

    KeyboardInput input;

    ConsoleRenderer renderer;


    bool running = true;


    // Initial draw
    game.update();
    renderer.render(game);


    while (running)
    {
        /*
            Read keyboard input
        */
        InputAction action = input.poll();


        if (action == InputAction::Quit)
        {
            running = false;
            continue;
        }


        if (action != InputAction::None)
        {
            game.handleInput(action);
        }


        /*
            Update gravity
        */
        if (game.update())
        {
            renderer.render(game);
        }


        /*
            Prevent CPU from running at 100%
        */
        std::this_thread::sleep_for(
            std::chrono::milliseconds(20)
        );


        if (game.isGameOver())
        {
            renderer.render(game);

            std::cout << "\nGAME OVER\n";
            break;
        }
    }


    return 0;
}