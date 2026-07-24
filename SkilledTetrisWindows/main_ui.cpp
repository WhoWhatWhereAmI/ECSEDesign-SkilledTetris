#include "UI.h"
#include "Game.h"
#include "SerialController.h"

#include <stdio.h>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>

static void UpdatePlayerOneKeyboard(Game& game)
{
    if (IsKeyPressed(KEY_A)) game.moveLeft();
    if (IsKeyPressed(KEY_D)) game.moveRight();
    if (IsKeyPressed(KEY_W)) game.rotate();
    if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_LEFT_SHIFT)) game.playerMoveDown();
    if (IsKeyPressed(KEY_SPACE)) game.hardDrop();
}

static void UpdatePlayerTwoKeyboard(Game& game, bool& enterDropArmed)
{
    if (IsKeyPressed(KEY_LEFT)) game.moveLeft();
    if (IsKeyPressed(KEY_RIGHT)) game.moveRight();
    if (IsKeyPressed(KEY_UP)) game.rotate();
    if (IsKeyPressed(KEY_DOWN)) game.playerMoveDown();

    if (!enterDropArmed)
    {
        if (IsKeyUp(KEY_ENTER)) enterDropArmed = true;
    }
    else if (IsKeyPressed(KEY_ENTER))
    {
        game.hardDrop();
    }

    if (IsKeyPressed(KEY_RIGHT_SHIFT)) game.hardDrop();
}

static void UpdateSkillTestKeys(Game& player1, Game& player2)
{
    const bool targetPlayerTwo =
        IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
    Game& target = targetPlayerTwo ? player2 : player1;

    if (IsKeyPressed(KEY_F1)) target.activateSkill(1);
    if (IsKeyPressed(KEY_F2)) target.activateSkill(2);
    if (IsKeyPressed(KEY_F3)) target.activateSkill(3);
    if (IsKeyPressed(KEY_F4)) target.activateSkill(4);
    if (IsKeyPressed(KEY_F5)) target.activateSkill(5);
    if (IsKeyPressed(KEY_F6)) target.activateSkill(6);
    if (IsKeyPressed(KEY_F7)) target.activateSkill(7);
    if (IsKeyPressed(KEY_F8)) target.activateSkill(8);
}

static bool ParseNumberAfterPrefix(
    const std::string& message,
    const std::string& prefix,
    int& value)
{
    if (message.rfind(prefix, 0) != 0) return false;
    try
    {
        value = std::stoi(message.substr(prefix.size()));
        return true;
    }
    catch (...)
    {
        return false;
    }
}

static void HandleControllerMessage(
    const std::string& message,
    SerialController& controller,
    Game& controlledGame,
    Game& player1,
    Game& player2,
    SerialController& controller1,
    SerialController& controller2,
    PCUI& ui
)
{
    if (message == "PING")
    {
        controller.sendLine("PONG");
        controller.sendLine("MODE:MULTIPLAYER");
        return;
    }

    if (message == "READY")
    {
        std::cout << controller.getPortName() << ": controller ready\n";
        return;
    }

    int skill = 0;
    if (ParseNumberAfterPrefix(message, "NFC:", skill))
    {
        if (skill >= 1 && skill <= 8 && ui.currentPage == UI_PAGE_PLAYING)
        {
            // Multiplayer has one shared NFC reader. A detected card applies
            // the same skill to both players. For mystery skill 8, choose the
            // random result once so both players receive the identical effect.
            const int sharedSkill =
                (skill == 8) ? (1 + (std::rand() % 7)) : skill;

            player1.activateSkill(sharedSkill);
            player2.activateSkill(sharedSkill);

            controller1.sendLine("VIBRATE:NORMAL");
            controller2.sendLine("VIBRATE:NORMAL");

            std::cout << controller.getPortName()
                      << ": shared NFC skill " << sharedSkill
                      << " applied to both players";
            if (skill == 8)
                std::cout << " (mystery card)";
            std::cout << "\n";
        }
        return;
    }

    if (message.rfind("BTN:", 0) != 0) return;
    const std::string button = message.substr(4);

    // Y is the Gameboy pause/resume button. It is already edge-triggered by
    // the controller firmware, so one physical press produces one transition.
    if (button == "Y")
    {
        if (ui.currentPage == UI_PAGE_PLAYING)
        {
            ui.currentPage = UI_PAGE_PAUSED;
            controller.sendLine("VIBRATE:SHORT");
        }
        else if (ui.currentPage == UI_PAGE_PAUSED)
        {
            ui.currentPage = UI_PAGE_PLAYING;
            controller.sendLine("VIBRATE:SHORT");
        }
        return;
    }

    if (ui.currentPage != UI_PAGE_PLAYING) return;

    if (button == "LEFT") controlledGame.moveLeft();
    else if (button == "RIGHT") controlledGame.moveRight();
    else if (button == "DOWN") controlledGame.playerMoveDown();
    else if (button == "ROTATE") controlledGame.rotate();
    else if (button == "X" || button == "DROP") controlledGame.hardDrop();
}

static void PollController(
    SerialController& controller,
    Game& controlledGame,
    Game& player1,
    Game& player2,
    SerialController& controller1,
    SerialController& controller2,
    PCUI& ui
)
{
    if (!controller.isConnected()) return;

    std::vector<std::string> messages;
    controller.poll(messages);
    for (const std::string& message : messages)
    {
        HandleControllerMessage(
            message,
            controller,
            controlledGame,
            player1,
            player2,
            controller1,
            controller2,
            ui
        );
    }
}

int main(int argc, char* argv[])
{
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    // Usage: SkilledTetrisUI.exe COM7 COM8
    const std::string playerOnePort = argc >= 2 ? argv[1] : "COM3";
    const std::string playerTwoPort = argc >= 3 ? argv[2] : "COM4";

    SerialController controller1(playerOnePort);
    SerialController controller2(playerTwoPort);

    const bool controller1Connected = controller1.connect();
    const bool controller2Connected = controller2.connect();

    std::cout << "Player 1 controller " << playerOnePort << ": "
              << (controller1Connected ? "connected" : "not connected") << "\n";
    std::cout << "Player 2 controller " << playerTwoPort << ": "
              << (controller2Connected ? "connected" : "not connected") << "\n";
    std::cout << "Keyboard controls remain available as fallback.\n";

    PCUI ui;
    Game player1;
    Game player2;
    UIPage previousPage = UI_PAGE_MAIN_MENU;
    bool playerTwoEnterDropArmed = true;
    bool gameOverFeedbackSent = false;

    if (!UI_Init(&ui))
    {
        printf("Failed to initialize UI.\n");
        return 1;
    }

    while (!UI_ShouldClose(&ui))
    {
        previousPage = ui.currentPage;
        UI_Update(&ui);

        // Poll in every UI state so PING/PONG and controller reconnect messages
        // are not lost while the PC is in menus.
        PollController(
            controller1, player1, player1, player2,
            controller1, controller2, ui
        );
        PollController(
            controller2, player2, player1, player2,
            controller1, controller2, ui
        );

        if (ui.currentPage == UI_PAGE_PLAYING &&
            (previousPage == UI_PAGE_PLAYER_SETUP || ui.rematchRequested))
        {
            player1 = Game();
            player2 = Game();
            ui.rematchRequested = false;
            playerTwoEnterDropArmed = false;
            gameOverFeedbackSent = false;
            UI_ResetScores(&ui);

            player1.update();
            player2.update();

            controller1.sendLine("START");
            controller2.sendLine("START");
        }

        if (ui.currentPage == UI_PAGE_PLAYING)
        {
            player1.update();
            player2.update();

            UpdatePlayerOneKeyboard(player1);
            UpdatePlayerTwoKeyboard(player2, playerTwoEnterDropArmed);
            UpdateSkillTestKeys(player1, player2);

            UI_SetPlayerScore(&ui, 0, player1.getScore());
            UI_SetPlayerScore(&ui, 1, player2.getScore());

            if (player1.isGameOver() || player2.isGameOver())
            {
                const int winnerIndex = player1.isGameOver() ? 1 : 0;
                UI_ShowGameOver(&ui, winnerIndex);

                if (!gameOverFeedbackSent)
                {
                    if (winnerIndex == 0)
                    {
                        controller1.sendLine("RESULT:WIN");
                        controller2.sendLine("RESULT:LOSE");
                    }
                    else
                    {
                        controller1.sendLine("RESULT:LOSE");
                        controller2.sendLine("RESULT:WIN");
                    }
                    gameOverFeedbackSent = true;
                }
            }
        }

        UI_Draw(&ui, &player1, &player2);
    }

    controller1.sendLine("STOP");
    controller2.sendLine("STOP");
    UI_Close(&ui);
    return 0;
}
