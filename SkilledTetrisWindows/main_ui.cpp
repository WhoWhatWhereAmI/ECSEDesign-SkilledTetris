#include "UI.h"
#include "Game.h"
#include "SerialController.h"

#include <stdio.h>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>


struct ControllerFeedbackState
{
    bool initialized = false;
    int lastRow = 0;
    int lastLines = 0;
    int lastLevel = 1;
};

static void SendClearFeedback(SerialController& controller, int cleared)
{
    if (cleared <= 0) return;
    if (cleared > 4) cleared = 4;

    controller.sendLine("SOUND:CLEAR" + std::to_string(cleared));
    controller.sendLine("VIBRATE:NORMAL");
}

static void SyncControllerGameFeedback(
    Game& game,
    SerialController& controller,
    ControllerFeedbackState& state)
{
    if (!controller.isConnected()) return;

    const int row = game.getCurrentPiece().getRow();
    const int lines = game.getTotalLines();
    const int level = 1 + lines / 10;

    if (!state.initialized)
    {
        state.initialized = true;
        state.lastRow = row;
        state.lastLines = lines;
        state.lastLevel = level;
        return;
    }

    // A newly spawned piece returns near the top after the previous piece lands.
    if (row < state.lastRow)
    {
        controller.sendLine("SOUND:DROP");
        controller.sendLine("VIBRATE:NORMAL");
    }

    const int cleared = lines - state.lastLines;
    if (cleared > 0)
        SendClearFeedback(controller, cleared);

    if (level > state.lastLevel)
        controller.sendLine("SOUND:LEVELUP");

    state.lastRow = row;
    state.lastLines = lines;
    state.lastLevel = level;
}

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


static UISkillMessageType SkillMessageForId(int skillId)
{
    switch (skillId)
    {
    case 1: return UI_SKILL_MESSAGE_THREE_NEXT;
    case 2: return UI_SKILL_MESSAGE_EXTRA_ROW;
    case 3: return UI_SKILL_MESSAGE_SPEED_SCORE;
    case 4: return UI_SKILL_MESSAGE_SLOW_PIECE;
    case 5: return UI_SKILL_MESSAGE_REPLACE_NEXT;
    case 6: return UI_SKILL_MESSAGE_ONE_BY_ONE;
    case 7: return UI_SKILL_MESSAGE_REVIVE;
    case 8: return UI_SKILL_MESSAGE_MYSTERY;
    default: return UI_SKILL_MESSAGE_NONE;
    }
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

            // Show the same activation banner used by the PC UI.
            // Mystery skill 8 displays the actual shared result chosen above.
            UI_ShowSkillMessage(&ui, SkillMessageForId(sharedSkill));

            controller1.sendLine("SOUND:SKILL");
            controller2.sendLine("SOUND:SKILL");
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

    if (button == "LEFT")
    {
        const int before = controlledGame.getCurrentPiece().getCol();
        controlledGame.moveLeft();
        if (controlledGame.getCurrentPiece().getCol() != before)
            controller.sendLine("SOUND:MOVE");
    }
    else if (button == "RIGHT")
    {
        const int before = controlledGame.getCurrentPiece().getCol();
        controlledGame.moveRight();
        if (controlledGame.getCurrentPiece().getCol() != before)
            controller.sendLine("SOUND:MOVE");
    }
    else if (button == "DOWN")
    {
        controlledGame.playerMoveDown();
    }
    else if (button == "ROTATE")
    {
        const int before = controlledGame.getCurrentPiece().getRotation();
        controlledGame.rotate();
        if (controlledGame.getCurrentPiece().getRotation() != before)
            controller.sendLine("SOUND:ROTATE");
    }
    else if (button == "X" || button == "DROP")
    {
        controlledGame.hardDrop();
    }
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


struct BgmState
{
    Music music{};
    bool audioReady = false;
    bool musicLoaded = false;
    bool playing = false;
    bool reducedForPause = false;
};

static constexpr float BGM_NORMAL_VOLUME = 0.35f;
static constexpr float BGM_PAUSE_VOLUME = 0.10f;

static const char* FindBgmPath()
{
    // The program is normally launched from SkilledTetrisWindows.
    // Put the music in either of these locations.
    static const char* candidates[] = {
        "sounds/bgm.mp3",
        "sounds/bgm.ogg",
        "assets/bgm.mp3",
        "assets/bgm.ogg",
        "bgm.mp3",
        "bgm.ogg"
    };

    for (const char* path : candidates)
    {
        if (FileExists(path)) return path;
    }
    return nullptr;
}

static void InitBgm(BgmState& bgm)
{
    InitAudioDevice();
    bgm.audioReady = IsAudioDeviceReady();
    if (!bgm.audioReady)
    {
        std::cout << "Audio device could not be initialized. BGM disabled.\n";
        return;
    }

    const char* path = FindBgmPath();
    if (path == nullptr)
    {
        std::cout << "BGM file not found. Put bgm.mp3 or bgm.ogg in the sounds folder.\n";
        return;
    }

    bgm.music = LoadMusicStream(path);
    // Compatibility with older raylib versions that do not provide IsMusicReady().
    bgm.musicLoaded = (bgm.music.stream.buffer != nullptr);
    if (!bgm.musicLoaded)
    {
        std::cout << "Failed to load BGM: " << path << "\n";
        return;
    }

    bgm.music.looping = true;
    SetMusicVolume(bgm.music, BGM_NORMAL_VOLUME);
    std::cout << "BGM loaded: " << path << "\n";
}

static void UpdateBgm(BgmState& bgm, UIPage currentPage)
{
    if (!bgm.musicLoaded) return;

    // Streaming music must be updated every frame.
    UpdateMusicStream(bgm.music);

    if (currentPage == UI_PAGE_PLAYING)
    {
        if (!bgm.playing)
        {
            SetMusicVolume(bgm.music, BGM_NORMAL_VOLUME);
            PlayMusicStream(bgm.music);
            bgm.playing = true;
        }
        else if (bgm.reducedForPause)
        {
            SetMusicVolume(bgm.music, BGM_NORMAL_VOLUME);
        }

        bgm.reducedForPause = false;
    }
    else if (currentPage == UI_PAGE_PAUSED)
    {
        // Keep the BGM playing, but lower its volume while the pause menu is open.
        if (bgm.playing && !bgm.reducedForPause)
        {
            SetMusicVolume(bgm.music, BGM_PAUSE_VOLUME);
            bgm.reducedForPause = true;
        }
    }
    else
    {
        // Main menu, setup and game-over pages do not play the match BGM.
        if (bgm.playing)
        {
            StopMusicStream(bgm.music);
            bgm.playing = false;
        }

        bgm.reducedForPause = false;
    }
}

static void CloseBgm(BgmState& bgm)
{
    if (bgm.musicLoaded)
    {
        StopMusicStream(bgm.music);
        UnloadMusicStream(bgm.music);
    }
    if (bgm.audioReady)
        CloseAudioDevice();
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
    ControllerFeedbackState player1Feedback;
    ControllerFeedbackState player2Feedback;

    if (!UI_Init(&ui))
    {
        printf("Failed to initialize UI.\n");
        return 1;
    }

    BgmState bgm;
    InitBgm(bgm);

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
            player1Feedback = ControllerFeedbackState{};
            player2Feedback = ControllerFeedbackState{};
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

            SyncControllerGameFeedback(player1, controller1, player1Feedback);
            SyncControllerGameFeedback(player2, controller2, player2Feedback);

            UI_SetPlayerScore(&ui, 0, player1.getScore());
            UI_SetPlayerScore(&ui, 1, player2.getScore());

            if (player1.isGameOver() || player2.isGameOver())
            {
                // Cooperative mode: if either board reaches game over, the
                // shared run ends for both players. There is no individual
                // winner; the game-over page displays the combined team score.
                UI_SetPlayerScore(&ui, 0, player1.getScore());
                UI_SetPlayerScore(&ui, 1, player2.getScore());
                UI_ShowGameOver(&ui, 0);

                if (!gameOverFeedbackSent)
                {
                    // Both Gameboys receive the same end-of-run result.
                    controller1.sendLine("RESULT:LOSE");
                    controller2.sendLine("RESULT:LOSE");
                    gameOverFeedbackSent = true;
                }
            }
        }

        UpdateBgm(bgm, ui.currentPage);
        UI_Draw(&ui, &player1, &player2);
    }

    controller1.sendLine("STOP");
    controller2.sendLine("STOP");
    CloseBgm(bgm);
    UI_Close(&ui);
    return 0;
}
