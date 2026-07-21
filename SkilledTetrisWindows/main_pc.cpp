#include <iostream>
#include <thread>
#include <cstdlib>
#include <ctime>
#include <Windows.h>

#include "Game.h"
#include "KeyboardInput.h"
#include "ConsoleRenderer.h"


int main()
{

    std::srand(static_cast<unsigned>(std::time(nullptr)));
    Game player1;
    Game player2;

    KeyboardInput player1Input(
        'A',
        'D',
        'S',
        'W',
        VK_SPACE
    );

    KeyboardInput player2Input(
        'J',
        'L',
        'K',
        'I',
        'U'
    );

    ConsoleRenderer renderer;


    bool running = true;


    // Initial draw
    player1.update();
    player2.update();

    renderer.render(player1, player2);


    while (running)
    {
        /*
            Read keyboard input
        */
        if (player1Input.quitJustPressed())
        {
            running = false;
            continue;
        }

        bool changed = false;

        int skill = player1Input.skillJustPressed();

        if (skill != 0)
        {
            player1.activateSkill(skill);
            player2.activateSkill(skill);

            changed = true;
        }

        changed |= player1.updateInput(player1Input);
        changed |= player2.updateInput(player2Input);


        /*
            Update gravity
        */

        changed |= player1.update();
        changed |= player2.update();

        if (changed)
        {
            renderer.render(player1, player2);
        }


        /*
            Prevent CPU from running at 100%
        */
        std::this_thread::sleep_for(
            std::chrono::milliseconds(20)
        );


        if (player1.isGameOver() || player2.isGameOver())
        {
            renderer.render(player1, player2);

            std::cout << "\nGAME OVER\n";
            break;
        }
    }


    return 0;
}