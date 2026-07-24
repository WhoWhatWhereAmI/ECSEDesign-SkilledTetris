#ifndef UI_H
#define UI_H

#include <raylib.h>
#include "Game.h"

#define UI_PLAYER_COUNT 2
#define UI_PLAYER_NAME_MAX_LENGTH 12
#define UI_PLAYER_SPRITE_COUNT 4


/*
    Identifies each Kitty block texture.
*/
typedef enum BlockTextureIndex
{
    BLOCK_BLUE = 0,
    BLOCK_CYAN,
    BLOCK_GREEN,
    BLOCK_PINK,
    BLOCK_PURPLE,
    BLOCK_RED,
    BLOCK_YELLOW,

    BLOCK_TEXTURE_COUNT

} BlockTextureIndex;


/*
    Identifies the current PC UI page.
*/
typedef enum UIPage
{
    UI_PAGE_MAIN_MENU = 0,
	UI_PAGE_PLAYER_SETUP,
    UI_PAGE_PLAYING,
    UI_PAGE_PAUSED,
    UI_PAGE_GAME_OVER

} UIPage;


/*
    Main menu options.
*/
typedef enum MainMenuOption
{
    MAIN_MENU_START = 0,
    MAIN_MENU_EXIT,

    MAIN_MENU_OPTION_COUNT

} MainMenuOption;

/*
    Game-over page options.
*/
typedef enum GameOverOption
{
    GAME_OVER_REMATCH = 0,
    GAME_OVER_MAIN_MENU,

    GAME_OVER_OPTION_COUNT

} GameOverOption;
/*
    Skills activation message
*/
typedef enum UISkillMessageType
{
    UI_SKILL_MESSAGE_NONE = 0,

    UI_SKILL_MESSAGE_CHAOS_NEXT,
    UI_SKILL_MESSAGE_HIDDEN_NEXT,
    UI_SKILL_MESSAGE_RANDOM_SPEED,
    UI_SKILL_MESSAGE_GARBAGE_LINE,
    UI_SKILL_MESSAGE_BLIND_BOARD,

    // Shared co-op NFC skills 1-8
    UI_SKILL_MESSAGE_THREE_NEXT,
    UI_SKILL_MESSAGE_EXTRA_ROW,
    UI_SKILL_MESSAGE_SPEED_SCORE,
    UI_SKILL_MESSAGE_SLOW_PIECE,
    UI_SKILL_MESSAGE_REPLACE_NEXT,
    UI_SKILL_MESSAGE_ONE_BY_ONE,
    UI_SKILL_MESSAGE_REVIVE,
    UI_SKILL_MESSAGE_MYSTERY,

    UI_SKILL_MESSAGE_COUNT

} UISkillMessageType;


/*
    Stores the PC UI settings, state and resources.
*/
typedef struct PCUI
{
    int screenWidth;
    int screenHeight;

    /*
        Current page displayed by the PC UI.
    */
    UIPage currentPage;

    /*
        Currently selected main menu option.
    */
    int selectedMainMenuOption;

    /*
        Becomes true when the user chooses Exit.
    */
    bool shouldExit;

    char playerNames
        [UI_PLAYER_COUNT]
		[UI_PLAYER_NAME_MAX_LENGTH + 1];
	int playerNameLengths[UI_PLAYER_COUNT];
    int playerScores[UI_PLAYER_COUNT];

    int activeSetupPlayer;
	int selectedPlayerSprite[UI_PLAYER_COUNT];
    bool setupError;

    int winnerIndex;
    int selectedGameOverOption;
    bool rematchRequested;

	UISkillMessageType activeSkillMessage;
    bool skillMessageVisible;
    float skillMessageTimeRemaining;
    float skillMessageDuration;

    Texture2D blockTextures[BLOCK_TEXTURE_COUNT];
    bool blockTexturesLoaded[BLOCK_TEXTURE_COUNT];

    Texture2D playerSprites[UI_PLAYER_SPRITE_COUNT];
    bool playerSpritesLoaded[UI_PLAYER_SPRITE_COUNT];
} PCUI;


/*
    Opens the window and loads all UI resources.
*/
bool UI_Init(PCUI* ui);


/*
    Updates keyboard navigation and page state.
*/
void UI_Update(PCUI* ui);


/*
    Returns true when the program should close.
*/
bool UI_ShouldClose(const PCUI* ui);


/*
    Draws one complete UI frame.
*/
void UI_Draw(
    const PCUI* ui,
    Game* player1,
    Game* player2
);

/*
    Opens the game-over page and records
    which player won.
*/
void UI_ShowGameOver(
    PCUI* ui,
    int winnerIndex
);
/*
    Displays an activation message
    for one skill.
*/
void UI_ShowSkillMessage(
    PCUI* ui,
    UISkillMessageType skillType
);


/*
    Updates the displayed score
    for one player.
*/
void UI_SetPlayerScore(
    PCUI* ui,
    int playerIndex,
    int score
);


/*
    Resets both displayed scores to zero.
*/
void UI_ResetScores(
    PCUI* ui
);

/*
    Releases resources and closes the window.
*/
void UI_Close(PCUI* ui);


#endif