#include "UI.h"

#include <stddef.h>
#include <stdio.h>


/*
    Paths to the seven Kitty Tetris block images.

    The order must match BlockTextureIndex.
*/
static const char* const BLOCK_TEXTURE_PATHS
[BLOCK_TEXTURE_COUNT] =
{
    "assets/blocks/blue.png",
    "assets/blocks/cyan.png",
    "assets/blocks/green.png",
    "assets/blocks/pink.png",
    "assets/blocks/purple.png",
    "assets/blocks/red.png",
    "assets/blocks/yellow.png"
};


/*
    Paths to the four player avatar images.
*/
static const char* const PLAYER_SPRITE_PATHS
[UI_PLAYER_SPRITE_COUNT] =
{
    "assets/players/player1.png",
    "assets/players/player2.png",
    "assets/players/player3.png",
    "assets/players/player4.png"
};


/*
    Main-menu button labels.
*/
static const char* const MAIN_MENU_LABELS
[MAIN_MENU_OPTION_COUNT] =
{
    "START GAME",
    "EXIT"
};


/*
    Text displayed inside the game-over buttons.
*/
static const char* const GAME_OVER_LABELS
[GAME_OVER_OPTION_COUNT] =
{
    "REMATCH",
    "MAIN MENU"
};


/*
    Draws text centred around one horizontal point.
*/
static void UI_DrawCentredText(
    const char* text,
    int centreX,
    int y,
    int fontSize,
    Color colour
)
{
    int textWidth;

    if (text == NULL)
    {
        return;
    }

    textWidth =
        MeasureText(
            text,
            fontSize
        );

    DrawText(
        text,
        centreX - textWidth / 2,
        y,
        fontSize,
        colour
    );
}


/*
    Draws the final controller hints
    at the bottom of the Playing page.
*/
static void UI_DrawPlayingHints(
    const PCUI* ui
)
{
    if (ui == NULL)
    {
        return;
    }

    UI_DrawCentredText(
        "LEFT / RIGHT: MOVE    UP: ROTATE    DOWN: SPEED UP",
        ui->screenWidth / 2,
        642,
        17,
        Color{ 255, 226, 240, 255 }
    );

    UI_DrawCentredText(
        "Y: CONFIRM / MENU    X: DROP",
        ui->screenWidth / 2,
        672,
        18,
        Color{ 255, 226, 240, 255 }
    );
}


/*
    Draws one player's score inside a panel.
*/
static void UI_DrawPlayerScorePanel(
    const PCUI* ui,
    int playerIndex,
    int x,
    int y,
    int width,
    int height
)
{
    char scoreText[64];

    if (ui == NULL)
    {
        return;
    }

    if (playerIndex < 0 ||
        playerIndex >= UI_PLAYER_COUNT)
    {
        return;
    }

    snprintf(
        scoreText,
        sizeof(scoreText),
        "SCORE: %d",
        ui->playerScores[playerIndex]
    );

    /*
        Panel shadow.
    */
    DrawRectangle(
        x + 5,
        y + 5,
        width,
        height,
        Color{ 25, 13, 35, 120 }
    );

    /*
        Panel background.
    */
    DrawRectangle(
        x,
        y,
        width,
        height,
        Color{ 67, 38, 91, 235 }
    );

    DrawRectangleLinesEx(
        Rectangle{
            (float)x,
            (float)y,
            (float)width,
            (float)height
        },
        3.0f,
        Color{ 226, 188, 232, 255 }
    );

    UI_DrawCentredText(
        ui->playerNames[playerIndex],
        x + width / 2,
        y + 10,
        18,
        Color{ 248, 221, 240, 255 }
    );

    UI_DrawCentredText(
        scoreText,
        x + width / 2,
        y + 39,
        25,
        RAYWHITE
    );
}


/*
    Returns the main title for one skill.
*/
static const char* UI_GetSkillMessageTitle(
    UISkillMessageType skillType
)
{
    switch (skillType)
    {
    case UI_SKILL_MESSAGE_CHAOS_NEXT:
    {
        return "CHAOS NEXT";
    }

    case UI_SKILL_MESSAGE_HIDDEN_NEXT:
    {
        return "HIDDEN NEXT";
    }

    case UI_SKILL_MESSAGE_RANDOM_SPEED:
    {
        return "RANDOM SPEED";
    }

    case UI_SKILL_MESSAGE_GARBAGE_LINE:
    {
        return "GARBAGE LINE";
    }

    case UI_SKILL_MESSAGE_BLIND_BOARD:
    {
        return "BLIND BOARD";
    }

    case UI_SKILL_MESSAGE_THREE_NEXT:
    {
        return "3 NEXT PIECES";
    }

    case UI_SKILL_MESSAGE_EXTRA_ROW:
    {
        return "EXTRA ROW DELETE";
    }

    case UI_SKILL_MESSAGE_SPEED_SCORE:
    {
        return "SPEED + 2X SCORE";
    }

    case UI_SKILL_MESSAGE_SLOW_PIECE:
    {
        return "SLOW CURRENT PIECE";
    }

    case UI_SKILL_MESSAGE_REPLACE_NEXT:
    {
        return "REPLACE NEXT";
    }

    case UI_SKILL_MESSAGE_ONE_BY_ONE:
    {
        return "1X1 BLOCK";
    }

    case UI_SKILL_MESSAGE_REVIVE:
    {
        return "ONE REVIVE";
    }

    case UI_SKILL_MESSAGE_MYSTERY:
    {
        return "MYSTERY SKILL";
    }

    case UI_SKILL_MESSAGE_NONE:
    default:
    {
        return "";
    }
    }
}


/*
    Returns the description displayed below
    the skill title.
*/
static const char* UI_GetSkillMessageDescription(
    UISkillMessageType skillType
)
{
    switch (skillType)
    {
    case UI_SKILL_MESSAGE_CHAOS_NEXT:
    {
        return "NEXT PIECE RANDOMISED!";
    }

    case UI_SKILL_MESSAGE_HIDDEN_NEXT:
    {
        return "NEXT PREVIEWS HIDDEN!";
    }

    case UI_SKILL_MESSAGE_RANDOM_SPEED:
    {
        return "FALLING SPEEDS CHANGED!";
    }

    case UI_SKILL_MESSAGE_GARBAGE_LINE:
    {
        return "GARBAGE ROW ADDED TO BOTH BOARDS!";
    }

    case UI_SKILL_MESSAGE_BLIND_BOARD:
    {
        return "FIXED BLOCKS WILL BE HIDDEN!";
    }

    case UI_SKILL_MESSAGE_THREE_NEXT:
    {
        return "BOTH PLAYERS CAN SEE 3 NEXT PIECES!";
    }

    case UI_SKILL_MESSAGE_EXTRA_ROW:
    {
        return "AFTER THE NEXT CLEAR, CHOOSE ONE EXTRA ROW!";
    }

    case UI_SKILL_MESSAGE_SPEED_SCORE:
    {
        return "ONE LEVEL FASTER; NEXT CLEAR SCORE X2!";
    }

    case UI_SKILL_MESSAGE_SLOW_PIECE:
    {
        return "CURRENT PIECES FALL SLOWLY UNTIL LANDING!";
    }

    case UI_SKILL_MESSAGE_REPLACE_NEXT:
    {
        return "NEXT PIECES HAVE BEEN REPLACED!";
    }

    case UI_SKILL_MESSAGE_ONE_BY_ONE:
    {
        return "CURRENT PIECES BECOME 1X1 BLOCKS!";
    }

    case UI_SKILL_MESSAGE_REVIVE:
    {
        return "THE TEAM HAS ONE REVIVE!";
    }

    case UI_SKILL_MESSAGE_MYSTERY:
    {
        return "A RANDOM SHARED SKILL WAS ACTIVATED!";
    }

    case UI_SKILL_MESSAGE_NONE:
    default:
    {
        return "";
    }
    }
}


/*
    Returns the accent colour for one skill.
*/
static Color UI_GetSkillMessageColour(
    UISkillMessageType skillType
)
{
    switch (skillType)
    {
    case UI_SKILL_MESSAGE_CHAOS_NEXT:
    {
        return Color{ 210, 133, 255, 255 };
    }

    case UI_SKILL_MESSAGE_HIDDEN_NEXT:
    {
        return Color{ 154, 177, 255, 255 };
    }

    case UI_SKILL_MESSAGE_RANDOM_SPEED:
    {
        return Color{ 104, 231, 255, 255 };
    }

    case UI_SKILL_MESSAGE_GARBAGE_LINE:
    {
        return Color{ 255, 187, 94, 255 };
    }

    case UI_SKILL_MESSAGE_BLIND_BOARD:
    {
        return Color{ 255, 105, 147, 255 };
    }

    case UI_SKILL_MESSAGE_THREE_NEXT:
    {
        return Color{ 104, 231, 255, 255 };
    }

    case UI_SKILL_MESSAGE_EXTRA_ROW:
    {
        return Color{ 255, 187, 94, 255 };
    }

    case UI_SKILL_MESSAGE_SPEED_SCORE:
    {
        return Color{ 255, 221, 92, 255 };
    }

    case UI_SKILL_MESSAGE_SLOW_PIECE:
    {
        return Color{ 154, 177, 255, 255 };
    }

    case UI_SKILL_MESSAGE_REPLACE_NEXT:
    {
        return Color{ 210, 133, 255, 255 };
    }

    case UI_SKILL_MESSAGE_ONE_BY_ONE:
    {
        return Color{ 248, 248, 248, 255 };
    }

    case UI_SKILL_MESSAGE_REVIVE:
    {
        return Color{ 121, 255, 156, 255 };
    }

    case UI_SKILL_MESSAGE_MYSTERY:
    {
        return Color{ 255, 105, 147, 255 };
    }

    case UI_SKILL_MESSAGE_NONE:
    default:
    {
        return RAYWHITE;
    }
    }
}


/*
    Draws the common background.
*/
static void UI_DrawBackground(
    const PCUI* ui
)
{
    if (ui == NULL)
    {
        return;
    }

    DrawRectangleGradientV(
        0,
        0,
        ui->screenWidth,
        ui->screenHeight,
        Color{ 73, 37, 105, 255 },
        Color{ 239, 143, 193, 255 }
    );

    DrawRectangle(
        0,
        0,
        ui->screenWidth,
        7,
        Color{ 255, 194, 225, 255 }
    );
}


/*
    Releases all loaded Kitty block textures.
*/
static void UI_UnloadBlockTextures(
    PCUI* ui
)
{
    int index;

    if (ui == NULL)
    {
        return;
    }

    for (index = 0;
        index < BLOCK_TEXTURE_COUNT;
        index++)
    {
        if (ui->blockTexturesLoaded[index])
        {
            UnloadTexture(
                ui->blockTextures[index]
            );

            ui->blockTexturesLoaded[index] =
                false;
        }
    }
}


/*
    Releases all loaded player sprites.
*/
static void UI_UnloadPlayerSprites(
    PCUI* ui
)
{
    int index;

    if (ui == NULL)
    {
        return;
    }

    for (index = 0;
        index < UI_PLAYER_SPRITE_COUNT;
        index++)
    {
        if (ui->playerSpritesLoaded[index])
        {
            UnloadTexture(
                ui->playerSprites[index]
            );

            ui->playerSpritesLoaded[index] =
                false;
        }
    }
}


/*
    Loads all Kitty block textures.
*/
static bool UI_LoadBlockTextures(
    PCUI* ui
)
{
    int index;

    if (ui == NULL)
    {
        return false;
    }

    for (index = 0;
        index < BLOCK_TEXTURE_COUNT;
        index++)
    {
        ui->blockTextures[index] =
            Texture2D{ 0 };

        ui->blockTexturesLoaded[index] =
            false;

        ui->blockTextures[index] =
            LoadTexture(
                BLOCK_TEXTURE_PATHS[index]
            );

        /*
            raylib 5.5 uses IsTextureValid().
        */
        ui->blockTexturesLoaded[index] =
            IsTextureValid(
                ui->blockTextures[index]
            );

        if (!ui->blockTexturesLoaded[index])
        {
            TraceLog(
                LOG_ERROR,
                "Failed to load block texture: %s",
                BLOCK_TEXTURE_PATHS[index]
            );

            UI_UnloadBlockTextures(ui);

            return false;
        }

        SetTextureFilter(
            ui->blockTextures[index],
            TEXTURE_FILTER_POINT
        );
    }

    return true;
}


/*
    Loads all player sprites.
*/
static bool UI_LoadPlayerSprites(
    PCUI* ui
)
{
    int index;

    if (ui == NULL)
    {
        return false;
    }

    for (index = 0;
        index < UI_PLAYER_SPRITE_COUNT;
        index++)
    {
        ui->playerSprites[index] =
            Texture2D{ 0 };

        ui->playerSpritesLoaded[index] =
            false;

        ui->playerSprites[index] =
            LoadTexture(
                PLAYER_SPRITE_PATHS[index]
            );

        ui->playerSpritesLoaded[index] =
            IsTextureValid(
                ui->playerSprites[index]
            );

        if (!ui->playerSpritesLoaded[index])
        {
            TraceLog(
                LOG_ERROR,
                "Failed to load player sprite: %s",
                PLAYER_SPRITE_PATHS[index]
            );

            UI_UnloadPlayerSprites(ui);

            return false;
        }

        /*
            Preserve sharp pixel-art edges.
        */
        SetTextureFilter(
            ui->playerSprites[index],
            TEXTURE_FILTER_POINT
        );
    }

    return true;
}


/*
    Draws one Kitty Tetris block texture.
*/
static void UI_DrawBlockTexture(
    const PCUI* ui,
    int textureIndex,
    int x,
    int y,
    int displaySize
)
{
    Rectangle source;
    Rectangle destination;
    Vector2 origin;

    if (ui == NULL)
    {
        return;
    }

    if (textureIndex < 0 ||
        textureIndex >= BLOCK_TEXTURE_COUNT)
    {
        return;
    }

    if (!ui->blockTexturesLoaded[textureIndex])
    {
        return;
    }

    source = Rectangle{
        0.0f,
        0.0f,
        (float)ui->blockTextures[textureIndex].width,
        (float)ui->blockTextures[textureIndex].height
    };

    destination = Rectangle{
        (float)x,
        (float)y,
        (float)displaySize,
        (float)displaySize
    };

    origin = Vector2{
        0.0f,
        0.0f
    };

    DrawTexturePro(
        ui->blockTextures[textureIndex],
        source,
        destination,
        origin,
        0.0f,
        WHITE
    );
}


/*
    Draws one player avatar sprite.
*/
static void UI_DrawPlayerSprite(
    const PCUI* ui,
    int spriteIndex,
    int x,
    int y,
    int displaySize
)
{
    Rectangle source;
    Rectangle destination;
    Vector2 origin;

    if (ui == NULL)
    {
        return;
    }

    if (spriteIndex < 0 ||
        spriteIndex >= UI_PLAYER_SPRITE_COUNT)
    {
        return;
    }

    if (!ui->playerSpritesLoaded[spriteIndex])
    {
        return;
    }

    source = Rectangle{
        0.0f,
        0.0f,
        (float)ui->playerSprites[spriteIndex].width,
        (float)ui->playerSprites[spriteIndex].height
    };

    destination = Rectangle{
        (float)x,
        (float)y,
        (float)displaySize,
        (float)displaySize
    };

    origin = Vector2{
        0.0f,
        0.0f
    };

    DrawTexturePro(
        ui->playerSprites[spriteIndex],
        source,
        destination,
        origin,
        0.0f,
        WHITE
    );
}


/*
    Resets player names and selected avatars.
*/
static void UI_ResetPlayerSetup(
    PCUI* ui
)
{
    int playerIndex;

    if (ui == NULL)
    {
        return;
    }

    for (playerIndex = 0;
        playerIndex < UI_PLAYER_COUNT;
        playerIndex++)
    {
        ui->playerNames[playerIndex][0] =
            '\0';

        ui->playerNameLengths[playerIndex] =
            0;
    }

    /*
        Give both players different default sprites.
    */
    ui->selectedPlayerSprite[0] = 0;
    ui->selectedPlayerSprite[1] = 1;

    ui->activeSetupPlayer = 0;
    ui->setupError = false;
}


/*
    Gives a player a default name when
    no name has been entered.
*/
static void UI_SetDefaultPlayerName(
    PCUI* ui,
    int playerIndex
)
{
    const char* defaultName;
    int characterIndex;

    if (ui == NULL)
    {
        return;
    }

    if (playerIndex < 0 ||
        playerIndex >= UI_PLAYER_COUNT)
    {
        return;
    }

    if (playerIndex == 0)
    {
        defaultName = "PLAYER 1";
    }
    else
    {
        defaultName = "PLAYER 2";
    }

    characterIndex = 0;

    while (defaultName[characterIndex] != '\0' &&
        characterIndex < UI_PLAYER_NAME_MAX_LENGTH)
    {
        ui->playerNames[playerIndex]
            [characterIndex] =
            defaultName[characterIndex];

        characterIndex++;
    }

    ui->playerNames[playerIndex]
        [characterIndex] =
        '\0';

    ui->playerNameLengths[playerIndex] =
        characterIndex;
}


/*
    Checks whether one character can be used
    inside a player name.
*/
static bool UI_IsAllowedNameCharacter(
    int character
)
{
    if (character >= 'A' &&
        character <= 'Z')
    {
        return true;
    }

    if (character >= 'a' &&
        character <= 'z')
    {
        return true;
    }

    if (character >= '0' &&
        character <= '9')
    {
        return true;
    }

    if (character == ' ' ||
        character == '-' ||
        character == '_')
    {
        return true;
    }

    return false;
}


/*
    Adds one typed character
    to the active player's name.
*/
static void UI_AddNameCharacter(
    PCUI* ui,
    int character
)
{
    int playerIndex;
    int nameLength;

    if (ui == NULL)
    {
        return;
    }

    if (!UI_IsAllowedNameCharacter(character))
    {
        return;
    }

    playerIndex =
        ui->activeSetupPlayer;

    nameLength =
        ui->playerNameLengths[playerIndex];

    if (nameLength >= UI_PLAYER_NAME_MAX_LENGTH)
    {
        return;
    }

    ui->playerNames[playerIndex]
        [nameLength] =
        (char)character;

    nameLength++;

    ui->playerNames[playerIndex]
        [nameLength] =
        '\0';

    ui->playerNameLengths[playerIndex] =
        nameLength;

    ui->setupError = false;
}


/*
    Removes the final character
    from the active player's name.
*/
static void UI_RemoveNameCharacter(
    PCUI* ui
)
{
    int playerIndex;
    int nameLength;

    if (ui == NULL)
    {
        return;
    }

    playerIndex =
        ui->activeSetupPlayer;

    nameLength =
        ui->playerNameLengths[playerIndex];

    if (nameLength <= 0)
    {
        return;
    }

    nameLength--;

    ui->playerNames[playerIndex]
        [nameLength] =
        '\0';

    ui->playerNameLengths[playerIndex] =
        nameLength;

    ui->setupError = false;
}


/*
    Selects the previous avatar
    for the active player.
*/
static void UI_SelectPreviousSprite(
    PCUI* ui
)
{
    int playerIndex;

    if (ui == NULL)
    {
        return;
    }

    playerIndex =
        ui->activeSetupPlayer;

    ui->selectedPlayerSprite[playerIndex]--;

    if (ui->selectedPlayerSprite[playerIndex] < 0)
    {
        ui->selectedPlayerSprite[playerIndex] =
            UI_PLAYER_SPRITE_COUNT - 1;
    }
}


/*
    Selects the next avatar
    for the active player.
*/
static void UI_SelectNextSprite(
    PCUI* ui
)
{
    int playerIndex;

    if (ui == NULL)
    {
        return;
    }

    playerIndex =
        ui->activeSetupPlayer;

    ui->selectedPlayerSprite[playerIndex]++;

    if (ui->selectedPlayerSprite[playerIndex] >=
        UI_PLAYER_SPRITE_COUNT)
    {
        ui->selectedPlayerSprite[playerIndex] = 0;
    }
}


/*
    Draws one reusable menu button.
*/
static void UI_DrawMenuButton(
    const char* text,
    int x,
    int y,
    int width,
    int height,
    bool selected
)
{
    Color backgroundColour;
    Color borderColour;
    Color textColour;

    int fontSize;
    int textWidth;
    int textX;
    int textY;

    fontSize = 28;

    if (selected)
    {
        backgroundColour =
            Color{ 255, 221, 239, 255 };

        borderColour =
            Color{ 255, 255, 255, 255 };

        textColour =
            Color{ 95, 48, 125, 255 };
    }
    else
    {
        backgroundColour =
            Color{ 82, 45, 111, 210 };

        borderColour =
            Color{ 215, 165, 220, 255 };

        textColour =
            Color{ 255, 232, 245, 255 };
    }

    DrawRectangle(
        x + 6,
        y + 6,
        width,
        height,
        Color{ 45, 22, 62, 120 }
    );

    DrawRectangle(
        x,
        y,
        width,
        height,
        backgroundColour
    );

    DrawRectangleLinesEx(
        Rectangle{
            (float)x,
            (float)y,
            (float)width,
            (float)height
        },
        selected ? 4.0f : 2.0f,
        borderColour
    );

    textWidth =
        MeasureText(
            text,
            fontSize
        );

    textX =
        x + (width - textWidth) / 2;

    textY =
        y + (height - fontSize) / 2;

    DrawText(
        text,
        textX,
        textY,
        fontSize,
        textColour
    );

    if (selected)
    {
        DrawText(
            ">",
            x + 24,
            textY,
            fontSize,
            textColour
        );
    }
}


/*
    Draws the currently active skill message.
*/
static void UI_DrawSkillMessage(
    const PCUI* ui
)
{
    const int boxWidth = 520;
    const int boxHeight = 138;

    const int progressMargin = 16;
    const int progressHeight = 7;

    int boxX;
    int boxY;
    int progressWidth;

    float timeRatio;

    const char* title;
    const char* description;

    Color accentColour;
    Color accentBackground;

    if (ui == NULL)
    {
        return;
    }

    if (!ui->skillMessageVisible)
    {
        return;
    }

    if (ui->activeSkillMessage ==
        UI_SKILL_MESSAGE_NONE)
    {
        return;
    }

    title =
        UI_GetSkillMessageTitle(
            ui->activeSkillMessage
        );

    description =
        UI_GetSkillMessageDescription(
            ui->activeSkillMessage
        );

    accentColour =
        UI_GetSkillMessageColour(
            ui->activeSkillMessage
        );

    accentBackground = Color{
        accentColour.r,
        accentColour.g,
        accentColour.b,
        48
    };

    boxX =
        (ui->screenWidth - boxWidth) / 2;

    boxY = 292;

    if (ui->skillMessageDuration > 0.0f)
    {
        timeRatio =
            ui->skillMessageTimeRemaining /
            ui->skillMessageDuration;
    }
    else
    {
        timeRatio = 0.0f;
    }

    if (timeRatio < 0.0f)
    {
        timeRatio = 0.0f;
    }

    if (timeRatio > 1.0f)
    {
        timeRatio = 1.0f;
    }

    progressWidth =
        (int)(
            (boxWidth -
                progressMargin * 2) *
            timeRatio
            );

    /*
        Popup shadow.
    */
    DrawRectangle(
        boxX + 9,
        boxY + 9,
        boxWidth,
        boxHeight,
        Color{ 24, 11, 34, 145 }
    );

    /*
        Popup background.
    */
    DrawRectangle(
        boxX,
        boxY,
        boxWidth,
        boxHeight,
        Color{ 38, 25, 51, 248 }
    );

    /*
        Coloured inner background.
    */
    DrawRectangle(
        boxX + 5,
        boxY + 5,
        boxWidth - 10,
        boxHeight - 10,
        accentBackground
    );

    /*
        Popup border.
    */
    DrawRectangleLinesEx(
        Rectangle{
            (float)boxX,
            (float)boxY,
            (float)boxWidth,
            (float)boxHeight
        },
        4.0f,
        accentColour
    );

    UI_DrawCentredText(
        "SKILL ACTIVATED",
        ui->screenWidth / 2,
        boxY + 17,
        16,
        Color{ 235, 218, 239, 255 }
    );

    UI_DrawCentredText(
        title,
        ui->screenWidth / 2,
        boxY + 42,
        31,
        RAYWHITE
    );

    UI_DrawCentredText(
        description,
        ui->screenWidth / 2,
        boxY + 84,
        18,
        Color{ 245, 226, 238, 255 }
    );

    DrawRectangle(
        boxX + progressMargin,
        boxY + boxHeight -
        progressHeight -
        12,
        boxWidth -
        progressMargin * 2,
        progressHeight,
        Color{ 21, 15, 29, 190 }
    );

    DrawRectangle(
        boxX + progressMargin,
        boxY + boxHeight -
        progressHeight -
        12,
        progressWidth,
        progressHeight,
        accentColour
    );
}


/*
    Draws the main menu.
*/
static void UI_DrawMainMenu(
    const PCUI* ui
)
{
    const char* title;
    const char* subtitle;

    const int titleFontSize = 58;
    const int subtitleFontSize = 24;

    const int decorationSize = 44;
    const int decorationGap = 14;

    const int buttonWidth = 380;
    const int buttonHeight = 66;
    const int buttonGap = 22;

    int titleWidth;
    int subtitleWidth;

    int decorationWidth;
    int decorationStartX;

    int buttonStartX;
    int buttonStartY;

    int index;

    if (ui == NULL)
    {
        return;
    }

    title = "KITTY BLOCK BATTLE";
    subtitle = "A SKILLED TETRIS BATTLE";

    titleWidth =
        MeasureText(
            title,
            titleFontSize
        );

    subtitleWidth =
        MeasureText(
            subtitle,
            subtitleFontSize
        );

    UI_DrawBackground(ui);

    DrawText(
        title,
        (ui->screenWidth - titleWidth) / 2,
        82,
        titleFontSize,
        RAYWHITE
    );

    DrawText(
        subtitle,
        (ui->screenWidth - subtitleWidth) / 2,
        160,
        subtitleFontSize,
        Color{ 255, 215, 237, 255 }
    );

    decorationWidth =
        BLOCK_TEXTURE_COUNT *
        decorationSize +
        (BLOCK_TEXTURE_COUNT - 1) *
        decorationGap;

    decorationStartX =
        (ui->screenWidth - decorationWidth) / 2;

    for (index = 0;
        index < BLOCK_TEXTURE_COUNT;
        index++)
    {
        int blockX;
        int blockY;

        blockX =
            decorationStartX +
            index *
            (decorationSize + decorationGap);

        if (index % 2 == 0)
        {
            blockY = 218;
        }
        else
        {
            blockY = 228;
        }

        DrawRectangle(
            blockX - 3,
            blockY - 3,
            decorationSize + 6,
            decorationSize + 6,
            Color{ 255, 255, 255, 75 }
        );

        UI_DrawBlockTexture(
            ui,
            index,
            blockX,
            blockY,
            decorationSize
        );
    }

    buttonStartX =
        (ui->screenWidth - buttonWidth) / 2;

    buttonStartY = 350;

    for (index = 0;
        index < MAIN_MENU_OPTION_COUNT;
        index++)
    {
        UI_DrawMenuButton(
            MAIN_MENU_LABELS[index],
            buttonStartX,
            buttonStartY +
            index *
            (buttonHeight + buttonGap),
            buttonWidth,
            buttonHeight,
            index ==
            ui->selectedMainMenuOption
        );
    }

    DrawText(
        "MOVE: W / S OR UP / DOWN",
        485,
        600,
        20,
        Color{ 255, 222, 239, 255 }
    );

    DrawText(
        "SELECT: ENTER OR SPACE",
        510,
        636,
        20,
        Color{ 255, 222, 239, 255 }
    );
}


/*
    Draws one player setup panel.
*/
static void UI_DrawPlayerSetupPanel(
    const PCUI* ui,
    int playerIndex,
    int x,
    int y,
    int width,
    int height
)
{
    const char* playerLabel;
    const char* placeholder;

    Color panelColour;
    Color borderColour;

    int panelCentreX;
    int spriteSize;
    int spriteX;
    int spriteY;

    int inputX;
    int inputY;
    int inputWidth;
    int inputHeight;

    int textX;
    int textY;
    int cursorX;

    bool active;
    bool cursorVisible;

    if (ui == NULL)
    {
        return;
    }

    if (playerIndex < 0 ||
        playerIndex >= UI_PLAYER_COUNT)
    {
        return;
    }

    if (playerIndex == 0)
    {
        playerLabel = "PLAYER 1";
        placeholder = "PLAYER 1";
    }
    else
    {
        playerLabel = "PLAYER 2";
        placeholder = "PLAYER 2";
    }

    active =
        ui->activeSetupPlayer ==
        playerIndex;

    panelCentreX =
        x + width / 2;

    panelColour =
        Color{ 66, 34, 92, 220 };

    if (active)
    {
        borderColour =
            Color{ 255, 255, 255, 255 };
    }
    else
    {
        borderColour =
            Color{ 202, 157, 216, 255 };
    }

    DrawRectangle(
        x + 8,
        y + 8,
        width,
        height,
        Color{ 39, 19, 54, 120 }
    );

    DrawRectangle(
        x,
        y,
        width,
        height,
        panelColour
    );

    DrawRectangleLinesEx(
        Rectangle{
            (float)x,
            (float)y,
            (float)width,
            (float)height
        },
        active ? 5.0f : 2.0f,
        borderColour
    );

    UI_DrawCentredText(
        playerLabel,
        panelCentreX,
        y + 22,
        30,
        RAYWHITE
    );

    if (active)
    {
        UI_DrawCentredText(
            "EDITING",
            panelCentreX,
            y + 62,
            17,
            Color{ 255, 222, 135, 255 }
        );
    }

    spriteSize = 128;

    spriteX =
        panelCentreX -
        spriteSize / 2;

    spriteY = y + 95;

    DrawRectangle(
        spriteX - 8,
        spriteY - 8,
        spriteSize + 16,
        spriteSize + 16,
        Color{ 255, 255, 255, 65 }
    );

    UI_DrawPlayerSprite(
        ui,
        ui->selectedPlayerSprite[playerIndex],
        spriteX,
        spriteY,
        spriteSize
    );

    DrawText(
        "<",
        x + 70,
        spriteY + 45,
        44,
        active ?
        RAYWHITE :
        Color{ 180, 150, 190, 255 }
    );

    DrawText(
        ">",
        x + width - 95,
        spriteY + 45,
        44,
        active ?
        RAYWHITE :
        Color{ 180, 150, 190, 255 }
    );

    UI_DrawCentredText(
        "LEFT / RIGHT: CHOOSE CHARACTER",
        panelCentreX,
        y + 245,
        16,
        Color{ 230, 202, 232, 255 }
    );

    inputWidth =
        width - 90;

    inputHeight = 62;

    inputX = x + 45;
    inputY = y + 292;

    DrawText(
        "NAME",
        inputX,
        inputY - 28,
        20,
        Color{ 255, 224, 240, 255 }
    );

    DrawRectangle(
        inputX + 5,
        inputY + 5,
        inputWidth,
        inputHeight,
        Color{ 32, 16, 45, 100 }
    );

    DrawRectangle(
        inputX,
        inputY,
        inputWidth,
        inputHeight,
        Color{ 39, 25, 55, 240 }
    );

    DrawRectangleLinesEx(
        Rectangle{
            (float)inputX,
            (float)inputY,
            (float)inputWidth,
            (float)inputHeight
        },
        active ? 4.0f : 2.0f,
        borderColour
    );

    textX =
        inputX + 18;

    textY =
        inputY + 15;

    if (ui->playerNameLengths[playerIndex] == 0)
    {
        DrawText(
            placeholder,
            textX,
            textY,
            28,
            Color{ 151, 126, 160, 255 }
        );
    }
    else
    {
        DrawText(
            ui->playerNames[playerIndex],
            textX,
            textY,
            28,
            RAYWHITE
        );
    }

    cursorVisible =
        ((int)(GetTime() * 2.0) % 2) == 0;

    if (active && cursorVisible)
    {
        cursorX =
            textX +
            MeasureText(
                ui->playerNames[playerIndex],
                28
            ) +
            3;

        DrawRectangle(
            cursorX,
            textY,
            3,
            31,
            RAYWHITE
        );
    }
}


/*
    Draws the complete player setup page.
*/
static void UI_DrawPlayerSetupPage(
    const PCUI* ui
)
{
    if (ui == NULL)
    {
        return;
    }

    UI_DrawBackground(ui);

    UI_DrawCentredText(
        "PLAYER SETUP",
        ui->screenWidth / 2,
        35,
        48,
        RAYWHITE
    );

    UI_DrawCentredText(
        "CHOOSE A CHARACTER - NAME IS OPTIONAL",
        ui->screenWidth / 2,
        93,
        20,
        Color{ 255, 217, 238, 255 }
    );

    UI_DrawPlayerSetupPanel(
        ui,
        0,
        105,
        140,
        480,
        430
    );

    UI_DrawPlayerSetupPanel(
        ui,
        1,
        695,
        140,
        480,
        430
    );

    if (ui->activeSetupPlayer == 0)
    {
        UI_DrawCentredText(
            "ENTER: CONFIRM PLAYER 1",
            ui->screenWidth / 2,
            600,
            21,
            Color{ 255, 231, 243, 255 }
        );
    }
    else
    {
        UI_DrawCentredText(
            "ENTER: START LOCAL 1V1",
            ui->screenWidth / 2,
            600,
            21,
            Color{ 255, 231, 243, 255 }
        );
    }

    UI_DrawCentredText(
        "LEFT / RIGHT: CHARACTER     TAB OR UP / DOWN: SWITCH PLAYER",
        ui->screenWidth / 2,
        635,
        17,
        Color{ 235, 205, 230, 255 }
    );

    UI_DrawCentredText(
        "BACKSPACE: DELETE     ESC: BACK",
        ui->screenWidth / 2,
        666,
        18,
        Color{ 235, 205, 230, 255 }
    );
}


static void UI_DrawEmptyBoard(
    int x,
    int y,
    int cellSize
);


/*
    Maps a Tetris shape to its matching block texture.
*/
static int UI_GetBlockTextureForShape(
    ShapeType shape
)
{
    switch (shape)
    {
    case ShapeType::I: return BLOCK_CYAN;
    case ShapeType::O: return BLOCK_YELLOW;
    case ShapeType::T: return BLOCK_PURPLE;
    case ShapeType::S: return BLOCK_GREEN;
    case ShapeType::Z: return BLOCK_RED;
    case ShapeType::J: return BLOCK_BLUE;
    case ShapeType::L: return BLOCK_PINK;
    }

    return BLOCK_BLUE;
}


/*
    Converts the stored board value back to a block texture.
    Board values are ShapeType + 1, while zero means empty.
*/
static int UI_GetBlockTextureForBoardValue(
    int value
)
{
    if (value <= 0)
    {
        return BLOCK_BLUE;
    }

    return UI_GetBlockTextureForShape(
        static_cast<ShapeType>(value - 1)
    );
}


/*
    Draws one complete game board, including locked blocks
    and the currently falling piece.
*/
static void UI_DrawGameBoard(
    const PCUI* ui,
    Game* game,
    int x,
    int y,
    int cellSize
)
{
    if (ui == NULL || game == NULL)
    {
        return;
    }

    UI_DrawEmptyBoard(x, y, cellSize);

    if (game->isBoardHidden())
    {
        DrawRectangle(
            x + 4,
            y + 4,
            BOARD_WIDTH * cellSize - 8,
            BOARD_HEIGHT * cellSize - 8,
            Color{ 18, 10, 27, 245 }
        );

        UI_DrawCentredText(
            "BOARD HIDDEN",
            x + BOARD_WIDTH * cellSize / 2,
            y + BOARD_HEIGHT * cellSize / 2 - 12,
            22,
            RAYWHITE
        );

        return;
    }

    const int (&grid)[BOARD_HEIGHT][BOARD_WIDTH] =
        game->getBoard().getGrid();

    for (int row = 0; row < BOARD_HEIGHT; row++)
    {
        for (int column = 0; column < BOARD_WIDTH; column++)
        {
            const int value = grid[row][column];

            if (value == 0)
            {
                continue;
            }

            UI_DrawBlockTexture(
                ui,
                UI_GetBlockTextureForBoardValue(value),
                x + column * cellSize,
                y + row * cellSize,
                cellSize
            );
        }
    }

    const Piece& piece = game->getCurrentPiece();
    const int (*shape)[PIECE_SIZE] =
        Shape::getRotation(piece.getShape(), piece.getRotation());

    const int textureIndex =
        UI_GetBlockTextureForShape(piece.getShape());

    for (int localRow = 0; localRow < PIECE_SIZE; localRow++)
    {
        for (int localColumn = 0;
            localColumn < PIECE_SIZE;
            localColumn++)
        {
            if (shape[localRow][localColumn] == 0)
            {
                continue;
            }

            const int boardRow = piece.getRow() + localRow;
            const int boardColumn = piece.getCol() + localColumn;

            if (boardRow < 0 || boardRow >= BOARD_HEIGHT ||
                boardColumn < 0 || boardColumn >= BOARD_WIDTH)
            {
                continue;
            }

            UI_DrawBlockTexture(
                ui,
                textureIndex,
                x + boardColumn * cellSize,
                y + boardRow * cellSize,
                cellSize
            );
        }
    }
}


/*
    Draws the next piece inside a next-piece panel.
*/
static void UI_DrawNextPiece(
    const PCUI* ui,
    Game* game,
    int panelX,
    int panelY
)
{
    if (ui == NULL || game == NULL || game->isNextPieceHidden())
    {
        return;
    }

    int previewCount = game->getPreviewCount();
    if (previewCount < 1)
    {
        previewCount = 1;
    }
    if (previewCount > 3)
    {
        previewCount = 3;
    }

    /*
        Normal state: draw one large preview exactly as before.
    */
    if (previewCount == 1)
    {
        const Piece& piece = game->getPreviewPiece(0);
        const int (*shape)[PIECE_SIZE] =
            Shape::getRotation(piece.getShape(), 0);

        int rows = 0;
        int columns = 0;
        Shape::getDimensions(piece.getShape(), 0, rows, columns);

        const int cellSize = 24;
        const int pieceWidth = columns * cellSize;
        const int pieceHeight = rows * cellSize;
        const int startX = panelX + (150 - pieceWidth) / 2;
        const int startY = panelY + 76 + (58 - pieceHeight) / 2;
        const int textureIndex =
            UI_GetBlockTextureForShape(piece.getShape());

        for (int row = 0; row < PIECE_SIZE; row++)
        {
            for (int column = 0; column < PIECE_SIZE; column++)
            {
                if (shape[row][column] == 0)
                {
                    continue;
                }

                UI_DrawBlockTexture(
                    ui,
                    textureIndex,
                    startX + column * cellSize,
                    startY + row * cellSize,
                    cellSize
                );
            }
        }
        return;
    }

    /*
        Skill 1 state: show all three queued pieces in the same NEXT panel.
        Each piece receives one 46-pixel-wide slot and uses smaller cells.
    */
    const int slotWidth = 46;
    const int firstSlotX = panelX + 6;
    const int previewAreaTop = panelY + 82;
    const int previewAreaHeight = 50;
    const int cellSize = 10;

    for (int index = 0; index < previewCount; index++)
    {
        const Piece& piece = game->getPreviewPiece(index);
        const int (*shape)[PIECE_SIZE] =
            Shape::getRotation(piece.getShape(), 0);

        int rows = 0;
        int columns = 0;
        Shape::getDimensions(piece.getShape(), 0, rows, columns);

        const int pieceWidth = columns * cellSize;
        const int pieceHeight = rows * cellSize;
        const int slotX = firstSlotX + index * slotWidth;
        const int startX = slotX + (slotWidth - pieceWidth) / 2;
        const int startY =
            previewAreaTop + (previewAreaHeight - pieceHeight) / 2;
        const int textureIndex =
            UI_GetBlockTextureForShape(piece.getShape());

        for (int row = 0; row < PIECE_SIZE; row++)
        {
            for (int column = 0; column < PIECE_SIZE; column++)
            {
                if (shape[row][column] == 0)
                {
                    continue;
                }

                UI_DrawBlockTexture(
                    ui,
                    textureIndex,
                    startX + column * cellSize,
                    startY + row * cellSize,
                    cellSize
                );
            }
        }
    }
}


/*
    Draws an empty 10 x 20 Tetris board.
*/
static void UI_DrawEmptyBoard(
    int x,
    int y,
    int cellSize
)
{
    const int columns = 10;
    const int rows = 20;

    int boardWidth;
    int boardHeight;

    int column;
    int row;

    boardWidth =
        columns * cellSize;

    boardHeight =
        rows * cellSize;

    DrawRectangle(
        x + 7,
        y + 7,
        boardWidth,
        boardHeight,
        Color{ 30, 15, 42, 120 }
    );

    DrawRectangle(
        x,
        y,
        boardWidth,
        boardHeight,
        Color{ 31, 23, 44, 240 }
    );

    DrawRectangleLinesEx(
        Rectangle{
            (float)x,
            (float)y,
            (float)boardWidth,
            (float)boardHeight
        },
        4.0f,
        Color{ 239, 209, 243, 255 }
    );

    for (column = 1;
        column < columns;
        column++)
    {
        DrawLine(
            x + column * cellSize,
            y,
            x + column * cellSize,
            y + boardHeight,
            Color{ 83, 66, 96, 145 }
        );
    }

    for (row = 1;
        row < rows;
        row++)
    {
        DrawLine(
            x,
            y + row * cellSize,
            x + boardWidth,
            y + row * cellSize,
            Color{ 83, 66, 96, 145 }
        );
    }
}


/*
    Draws a placeholder
    for the next-piece panel.
*/
static void UI_DrawNextPanel(
    int x,
    int y,
    const char* playerLabel
)
{
    DrawRectangle(
        x + 6,
        y + 6,
        150,
        150,
        Color{ 31, 15, 44, 110 }
    );

    DrawRectangle(
        x,
        y,
        150,
        150,
        Color{ 67, 38, 91, 225 }
    );

    DrawRectangleLinesEx(
        Rectangle{
            (float)x,
            (float)y,
            150.0f,
            150.0f
        },
        3.0f,
        Color{ 218, 177, 228, 255 }
    );

    UI_DrawCentredText(
        playerLabel,
        x + 75,
        y + 18,
        16,
        Color{ 245, 218, 239, 255 }
    );

    UI_DrawCentredText(
        "NEXT",
        x + 75,
        y + 48,
        22,
        RAYWHITE
    );

    UI_DrawCentredText(
        "?",
        x + 75,
        y + 83,
        42,
        Color{ 255, 223, 240, 255 }
    );
}


/*
    Draws the Local 1v1 game-page layout.

    The boards and next pieces are placeholders
    until real game data is connected.
*/
static void UI_DrawPlayingPage(
    const PCUI* ui,
    Game* player1,
    Game* player2
)
{
    const int cellSize = 28;
    const int boardWidth = 10 * cellSize;

    const int leftBoardX = 50;
    const int rightBoardX = 950;
    const int boardY = 110;

    int leftPlayerCentreX;
    int rightPlayerCentreX;

    char player1ScoreText[64];
    char player2ScoreText[64];

    if (ui == NULL)
    {
        return;
    }

    leftPlayerCentreX =
        leftBoardX +
        boardWidth / 2;

    rightPlayerCentreX =
        rightBoardX +
        boardWidth / 2;

    snprintf(
        player1ScoreText,
        sizeof(player1ScoreText),
        "SCORE: %d",
        ui->playerScores[0]
    );

    snprintf(
        player2ScoreText,
        sizeof(player2ScoreText),
        "SCORE: %d",
        ui->playerScores[1]
    );

    UI_DrawBackground(ui);

    UI_DrawCentredText(
        "LOCAL 1V1",
        ui->screenWidth / 2,
        20,
        32,
        RAYWHITE
    );

    /*
        Player 1 avatar.
    */
    UI_DrawPlayerSprite(
        ui,
        ui->selectedPlayerSprite[0],
        leftBoardX,
        28,
        64
    );

    /*
        Player 1 name.
    */
    UI_DrawCentredText(
        ui->playerNames[0],
        leftPlayerCentreX + 20,
        41,
        26,
        Color{ 226, 237, 255, 255 }
    );

    /*
        Player 1 score.
    */
    UI_DrawCentredText(
        player1ScoreText,
        leftPlayerCentreX + 20,
        74,
        18,
        Color{ 255, 238, 162, 255 }
    );

    /*
        Player 2 avatar.
    */
    UI_DrawPlayerSprite(
        ui,
        ui->selectedPlayerSprite[1],
        rightBoardX +
        boardWidth -
        64,
        28,
        64
    );

    /*
        Player 2 name.
    */
    UI_DrawCentredText(
        ui->playerNames[1],
        rightPlayerCentreX - 20,
        41,
        26,
        Color{ 255, 226, 235, 255 }
    );

    /*
        Player 2 score.
    */
    UI_DrawCentredText(
        player2ScoreText,
        rightPlayerCentreX - 20,
        74,
        18,
        Color{ 255, 238, 162, 255 }
    );

    /*
        Player boards.
    */
    UI_DrawGameBoard(
        ui,
        player1,
        leftBoardX,
        boardY,
        cellSize
    );

    UI_DrawGameBoard(
        ui,
        player2,
        rightBoardX,
        boardY,
        cellSize
    );

    /*
        Next-piece placeholders.
    */
    UI_DrawNextPanel(
        390,
        125,
        "PLAYER 1"
    );

    UI_DrawNextPiece(
        ui,
        player1,
        390,
        125
    );

    UI_DrawNextPanel(
        740,
        125,
        "PLAYER 2"
    );

    UI_DrawNextPiece(
        ui,
        player2,
        740,
        125
    );

    /*
        Skill notification panel.
    */
    DrawRectangle(
        390,
        315,
        500,
        125,
        Color{ 68, 38, 92, 220 }
    );

    DrawRectangleLinesEx(
        Rectangle{
            390.0f,
            315.0f,
            500.0f,
            125.0f
        },
        3.0f,
        Color{ 219, 176, 228, 255 }
    );

    UI_DrawCentredText(
        "SKILL NOTIFICATION",
        ui->screenWidth / 2,
        338,
        23,
        RAYWHITE
    );

    UI_DrawCentredText(
        "CARD SKILL POP-UPS WILL APPEAR HERE",
        ui->screenWidth / 2,
        383,
        17,
        Color{ 241, 211, 236, 255 }
    );

    /*
        Active-skill status panel.
    */
    DrawRectangle(
        390,
        470,
        500,
        145,
        Color{ 68, 38, 92, 220 }
    );

    DrawRectangleLinesEx(
        Rectangle{
            390.0f,
            470.0f,
            500.0f,
            145.0f
        },
        3.0f,
        Color{ 219, 176, 228, 255 }
    );

    UI_DrawCentredText(
        "ACTIVE SKILLS",
        ui->screenWidth / 2,
        493,
        22,
        RAYWHITE
    );

    UI_DrawCentredText(
        "HIDDEN NEXT TIMER",
        ui->screenWidth / 2,
        535,
        17,
        Color{ 240, 211, 235, 255 }
    );

    UI_DrawCentredText(
        "BLIND BOARD STATUS",
        ui->screenWidth / 2,
        570,
        17,
        Color{ 240, 211, 235, 255 }
    );

    /*
        Final controller hints.
    */
    UI_DrawPlayingHints(ui);

    /*
        Draw the skill message last.
    */
    UI_DrawSkillMessage(ui);
}


/*
    Draws the complete pause page.
*/
static void UI_DrawPausedPage(
    const PCUI* ui,
    Game* player1,
    Game* player2
)
{
    const int panelX = 365;
    const int panelY = 130;
    const int panelWidth = 550;
    const int panelHeight = 460;

    if (ui == NULL)
    {
        return;
    }

    /*
        Draw the Playing page behind
        the pause overlay.
    */
    UI_DrawPlayingPage(
        ui,
        player1,
        player2
    );

    /*
        Dark overlay.
    */
    DrawRectangle(
        0,
        0,
        ui->screenWidth,
        ui->screenHeight,
        Color{ 20, 10, 29, 205 }
    );

    /*
        Pause-panel shadow.
    */
    DrawRectangle(
        panelX + 9,
        panelY + 9,
        panelWidth,
        panelHeight,
        Color{ 25, 12, 35, 140 }
    );

    /*
        Pause panel.
    */
    DrawRectangle(
        panelX,
        panelY,
        panelWidth,
        panelHeight,
        Color{ 75, 41, 102, 248 }
    );

    DrawRectangleLinesEx(
        Rectangle{
            (float)panelX,
            (float)panelY,
            (float)panelWidth,
            (float)panelHeight
        },
        4.0f,
        RAYWHITE
    );

    UI_DrawCentredText(
        "GAME PAUSED",
        ui->screenWidth / 2,
        panelY + 35,
        42,
        RAYWHITE
    );

    UI_DrawCentredText(
        "CURRENT SCORES",
        ui->screenWidth / 2,
        panelY + 100,
        22,
        Color{ 255, 220, 239, 255 }
    );

    /*
        Player 1 score.
    */
    UI_DrawPlayerScorePanel(
        ui,
        0,
        panelX + 35,
        panelY + 145,
        220,
        92
    );

    /*
        Player 2 score.
    */
    UI_DrawPlayerScorePanel(
        ui,
        1,
        panelX +
        panelWidth -
        255,
        panelY + 145,
        220,
        92
    );

    /*
        Temporary keyboard controls.

        These can be replaced when
        the ESP32 controllers are connected.
    */
    UI_DrawCentredText(
        "ESC: RESUME",
        ui->screenWidth / 2,
        panelY + 285,
        24,
        Color{ 255, 226, 240, 255 }
    );

    UI_DrawCentredText(
        "M: MAIN MENU",
        ui->screenWidth / 2,
        panelY + 340,
        24,
        Color{ 255, 226, 240, 255 }
    );

    UI_DrawCentredText(
        "CONTROLLER INPUT WILL BE CONNECTED LATER",
        ui->screenWidth / 2,
        panelY + 405,
        16,
        Color{ 226, 199, 230, 255 }
    );
}


/*
    Draws the complete game-over page.
*/
static void UI_DrawGameOverPage(
    const PCUI* ui
)
{
    const int spriteSize = 120;
    const int spriteGap = 42;
    const int totalSpriteWidth = spriteSize * 2 + spriteGap;
    const int spriteStartX = (ui->screenWidth - totalSpriteWidth) / 2;
    const int spriteY = 150;

    const int buttonWidth = 380;
    const int buttonHeight = 64;
    const int buttonGap = 20;
    const int buttonX = (ui->screenWidth - buttonWidth) / 2;
    const int buttonStartY = 470;

    int optionIndex;
    int teamScore;
    const char* teamScoreText;

    if (ui == NULL)
    {
        return;
    }

    teamScore =
        ui->playerScores[0] +
        ui->playerScores[1];

    teamScoreText = TextFormat(
        "TEAM SCORE: %d",
        teamScore
    );

    UI_DrawBackground(ui);

    UI_DrawCentredText(
        "GAME OVER",
        ui->screenWidth / 2,
        42,
        54,
        RAYWHITE
    );

    UI_DrawCentredText(
        "CO-OP RUN COMPLETE",
        ui->screenWidth / 2,
        108,
        22,
        Color{ 255, 218, 239, 255 }
    );

    for (int playerIndex = 0;
         playerIndex < UI_PLAYER_COUNT;
         playerIndex++)
    {
        const int spriteX =
            spriteStartX +
            playerIndex * (spriteSize + spriteGap);

        DrawRectangle(
            spriteX + 7,
            spriteY + 7,
            spriteSize,
            spriteSize,
            Color{ 40, 20, 55, 120 }
        );

        DrawRectangleLinesEx(
            Rectangle{
                (float)(spriteX - 7),
                (float)(spriteY - 7),
                (float)(spriteSize + 14),
                (float)(spriteSize + 14)
            },
            4.0f,
            RAYWHITE
        );

        UI_DrawPlayerSprite(
            ui,
            ui->selectedPlayerSprite[playerIndex],
            spriteX,
            spriteY,
            spriteSize
        );

        UI_DrawCentredText(
            ui->playerNames[playerIndex],
            spriteX + spriteSize / 2,
            spriteY + spriteSize + 18,
            20,
            Color{ 255, 236, 145, 255 }
        );
    }

    UI_DrawCentredText(
        teamScoreText,
        ui->screenWidth / 2,
        330,
        42,
        Color{ 255, 236, 145, 255 }
    );

    UI_DrawCentredText(
        TextFormat(
            "%s: %d     %s: %d",
            ui->playerNames[0],
            ui->playerScores[0],
            ui->playerNames[1],
            ui->playerScores[1]
        ),
        ui->screenWidth / 2,
        388,
        20,
        Color{ 255, 224, 240, 255 }
    );

    UI_DrawCentredText(
        "YOU PLAYED AS ONE TEAM",
        ui->screenWidth / 2,
        425,
        18,
        Color{ 226, 199, 230, 255 }
    );

    for (optionIndex = 0;
        optionIndex < GAME_OVER_OPTION_COUNT;
        optionIndex++)
    {
        UI_DrawMenuButton(
            GAME_OVER_LABELS[optionIndex],
            buttonX,
            buttonStartY +
            optionIndex *
            (buttonHeight + buttonGap),
            buttonWidth,
            buttonHeight,
            optionIndex ==
            ui->selectedGameOverOption
        );
    }

    UI_DrawCentredText(
        "MOVE: W / S OR UP / DOWN",
        ui->screenWidth / 2,
        650,
        18,
        Color{ 238, 208, 233, 255 }
    );

    UI_DrawCentredText(
        "SELECT: ENTER OR SPACE",
        ui->screenWidth / 2,
        680,
        18,
        Color{ 238, 208, 233, 255 }
    );
}


/*
    Opens the window and loads resources.
*/
bool UI_Init(
    PCUI* ui
)
{
    int index;

    if (ui == NULL)
    {
        return false;
    }

    ui->screenWidth = 1280;
    ui->screenHeight = 720;

    ui->currentPage =
        UI_PAGE_MAIN_MENU;

    ui->selectedMainMenuOption =
        MAIN_MENU_START;

    ui->shouldExit = false;

    /*
        Initialise scores.
    */
    ui->playerScores[0] = 0;
    ui->playerScores[1] = 0;

    /*
        Initialise game-over state.
    */
    ui->winnerIndex = 0;

    ui->selectedGameOverOption =
        GAME_OVER_REMATCH;

    ui->rematchRequested = false;

    /*
        Initialise skill-message state.
    */
    ui->activeSkillMessage =
        UI_SKILL_MESSAGE_NONE;

    ui->skillMessageVisible = false;
    ui->skillMessageDuration = 2.6f;
    ui->skillMessageTimeRemaining = 0.0f;

    UI_ResetPlayerSetup(ui);

    /*
        Initialise texture data.
    */
    for (index = 0;
        index < BLOCK_TEXTURE_COUNT;
        index++)
    {
        ui->blockTextures[index] =
            Texture2D{ 0 };

        ui->blockTexturesLoaded[index] =
            false;
    }

    for (index = 0;
        index < UI_PLAYER_SPRITE_COUNT;
        index++)
    {
        ui->playerSprites[index] =
            Texture2D{ 0 };

        ui->playerSpritesLoaded[index] =
            false;
    }

    InitWindow(
        ui->screenWidth,
        ui->screenHeight,
        "Kitty Block Battle"
    );

    if (!IsWindowReady())
    {
        return false;
    }

    /*
        Escape is handled manually.
    */
    SetExitKey(KEY_NULL);

    SetTargetFPS(60);

    if (!UI_LoadBlockTextures(ui))
    {
        CloseWindow();

        return false;
    }

    if (!UI_LoadPlayerSprites(ui))
    {
        UI_UnloadBlockTextures(ui);

        CloseWindow();

        return false;
    }

    return true;
}


/*
    Opens the game-over page and records
    which player won.
*/
void UI_ShowGameOver(
    PCUI* ui,
    int winnerIndex
)
{
    if (ui == NULL)
    {
        return;
    }

    if (winnerIndex < 0 ||
        winnerIndex >= UI_PLAYER_COUNT)
    {
        return;
    }

    ui->winnerIndex =
        winnerIndex;

    ui->selectedGameOverOption =
        GAME_OVER_REMATCH;

    ui->rematchRequested = false;

    ui->currentPage =
        UI_PAGE_GAME_OVER;
}


/*
    Displays an activation message
    for one skill.
*/
void UI_ShowSkillMessage(
    PCUI* ui,
    UISkillMessageType skillType
)
{
    if (ui == NULL)
    {
        return;
    }

    if (skillType <= UI_SKILL_MESSAGE_NONE ||
        skillType >= UI_SKILL_MESSAGE_COUNT)
    {
        return;
    }

    ui->activeSkillMessage =
        skillType;

    ui->skillMessageVisible =
        true;

    ui->skillMessageTimeRemaining =
        ui->skillMessageDuration;
}


/*
    Updates the displayed score
    for one player.
*/
void UI_SetPlayerScore(
    PCUI* ui,
    int playerIndex,
    int score
)
{
    if (ui == NULL)
    {
        return;
    }

    if (playerIndex < 0 ||
        playerIndex >= UI_PLAYER_COUNT)
    {
        return;
    }

    if (score < 0)
    {
        score = 0;
    }

    ui->playerScores[playerIndex] =
        score;
}


/*
    Resets both displayed scores.
*/
void UI_ResetScores(
    PCUI* ui
)
{
    int playerIndex;

    if (ui == NULL)
    {
        return;
    }

    for (playerIndex = 0;
        playerIndex < UI_PLAYER_COUNT;
        playerIndex++)
    {
        ui->playerScores[playerIndex] = 0;
    }
}


/*
    Updates the skill-message timer.
*/
static void UI_UpdateSkillMessage(
    PCUI* ui
)
{
    if (ui == NULL)
    {
        return;
    }

    if (!ui->skillMessageVisible)
    {
        return;
    }

    ui->skillMessageTimeRemaining -=
        GetFrameTime();

    if (ui->skillMessageTimeRemaining <= 0.0f)
    {
        ui->skillMessageTimeRemaining = 0.0f;

        ui->skillMessageVisible = false;

        ui->activeSkillMessage =
            UI_SKILL_MESSAGE_NONE;
    }
}


/*
    Updates keyboard input and page transitions.
*/
void UI_Update(
    PCUI* ui
)
{
    if (ui == NULL)
    {
        return;
    }

    switch (ui->currentPage)
    {
    case UI_PAGE_MAIN_MENU:
    {
        bool moveUp;
        bool moveDown;
        bool confirm;

        moveUp =
            IsKeyPressed(KEY_UP) ||
            IsKeyPressed(KEY_W);

        moveDown =
            IsKeyPressed(KEY_DOWN) ||
            IsKeyPressed(KEY_S);

        confirm =
            IsKeyPressed(KEY_ENTER) ||
            IsKeyPressed(KEY_SPACE);

        if (moveUp)
        {
            ui->selectedMainMenuOption--;

            if (ui->selectedMainMenuOption < 0)
            {
                ui->selectedMainMenuOption =
                    MAIN_MENU_OPTION_COUNT - 1;
            }
        }

        if (moveDown)
        {
            ui->selectedMainMenuOption++;

            if (ui->selectedMainMenuOption >=
                MAIN_MENU_OPTION_COUNT)
            {
                ui->selectedMainMenuOption = 0;
            }
        }

        if (confirm)
        {
            if (ui->selectedMainMenuOption ==
                MAIN_MENU_START)
            {
                UI_ResetPlayerSetup(ui);

                ui->currentPage =
                    UI_PAGE_PLAYER_SETUP;
            }
            else if (
                ui->selectedMainMenuOption ==
                MAIN_MENU_EXIT)
            {
                ui->shouldExit = true;
            }
        }

        if (IsKeyPressed(KEY_ESCAPE))
        {
            ui->shouldExit = true;
        }

        break;
    }


    case UI_PAGE_PLAYER_SETUP:
    {
        int character;

        character =
            GetCharPressed();

        while (character > 0)
        {
            UI_AddNameCharacter(
                ui,
                character
            );

            character =
                GetCharPressed();
        }

        if (IsKeyPressed(KEY_BACKSPACE))
        {
            UI_RemoveNameCharacter(ui);
        }

        if (IsKeyPressed(KEY_LEFT))
        {
            UI_SelectPreviousSprite(ui);
        }

        if (IsKeyPressed(KEY_RIGHT))
        {
            UI_SelectNextSprite(ui);
        }

        if (IsKeyPressed(KEY_TAB))
        {
            ui->activeSetupPlayer =
                1 -
                ui->activeSetupPlayer;

            ui->setupError = false;
        }

        if (IsKeyPressed(KEY_UP))
        {
            ui->activeSetupPlayer = 0;
            ui->setupError = false;
        }

        if (IsKeyPressed(KEY_DOWN))
        {
            ui->activeSetupPlayer = 1;
            ui->setupError = false;
        }

        if (IsKeyPressed(KEY_ENTER))
        {
            int playerIndex;

            playerIndex =
                ui->activeSetupPlayer;

            if (ui->playerNameLengths[playerIndex] == 0)
            {
                UI_SetDefaultPlayerName(
                    ui,
                    playerIndex
                );
            }

            if (playerIndex == 0)
            {
                ui->activeSetupPlayer = 1;
                ui->setupError = false;
            }
            else
            {
                if (ui->playerNameLengths[0] == 0)
                {
                    UI_SetDefaultPlayerName(
                        ui,
                        0
                    );
                }

                ui->setupError = false;

                /*
                    Start every new match
                    with zero scores.
                */
                UI_ResetScores(ui);

                ui->currentPage =
                    UI_PAGE_PLAYING;
            }
        }

        if (IsKeyPressed(KEY_ESCAPE))
        {
            ui->currentPage =
                UI_PAGE_MAIN_MENU;

            ui->setupError = false;
        }

        break;
    }


    case UI_PAGE_PLAYING:
    {
        UI_UpdateSkillMessage(ui);

        /*
            F1 to F5 remain the five
            skill test keys.
        */
        if (IsKeyPressed(KEY_F1))
        {
            UI_ShowSkillMessage(
                ui,
                UI_SKILL_MESSAGE_CHAOS_NEXT
            );
        }

        if (IsKeyPressed(KEY_F2))
        {
            UI_ShowSkillMessage(
                ui,
                UI_SKILL_MESSAGE_HIDDEN_NEXT
            );
        }

        if (IsKeyPressed(KEY_F3))
        {
            UI_ShowSkillMessage(
                ui,
                UI_SKILL_MESSAGE_RANDOM_SPEED
            );
        }

        if (IsKeyPressed(KEY_F4))
        {
            UI_ShowSkillMessage(
                ui,
                UI_SKILL_MESSAGE_GARBAGE_LINE
            );
        }

        if (IsKeyPressed(KEY_F5))
        {
            UI_ShowSkillMessage(
                ui,
                UI_SKILL_MESSAGE_BLIND_BOARD
            );
        }

        /*
            Temporary score tests.

            8 adds 100 points to Player 1.
            9 adds 100 points to Player 2.

            Remove these when real Game score
            data is connected.
        */
        if (IsKeyPressed(KEY_EIGHT))
        {
            UI_SetPlayerScore(
                ui,
                0,
                ui->playerScores[0] + 100
            );
        }

        if (IsKeyPressed(KEY_NINE))
        {
            UI_SetPlayerScore(
                ui,
                1,
                ui->playerScores[1] + 100
            );
        }

        /*
            Escape temporarily opens Pause.

            This will later be replaced
            by the controller Y button.
        */
        if (IsKeyPressed(KEY_ESCAPE))
        {
            ui->currentPage =
                UI_PAGE_PAUSED;
        }

        break;
    }


    case UI_PAGE_PAUSED:
    {
        if (IsKeyPressed(KEY_ESCAPE))
        {
            ui->currentPage =
                UI_PAGE_PLAYING;
        }

        if (IsKeyPressed(KEY_M))
        {
            ui->currentPage =
                UI_PAGE_MAIN_MENU;
        }

        break;
    }


    case UI_PAGE_GAME_OVER:
    {
        bool moveUp;
        bool moveDown;
        bool confirm;

        moveUp =
            IsKeyPressed(KEY_UP) ||
            IsKeyPressed(KEY_W);

        moveDown =
            IsKeyPressed(KEY_DOWN) ||
            IsKeyPressed(KEY_S);

        confirm =
            IsKeyPressed(KEY_ENTER) ||
            IsKeyPressed(KEY_SPACE);

        if (moveUp)
        {
            ui->selectedGameOverOption--;

            if (ui->selectedGameOverOption < 0)
            {
                ui->selectedGameOverOption =
                    GAME_OVER_OPTION_COUNT - 1;
            }
        }

        if (moveDown)
        {
            ui->selectedGameOverOption++;

            if (ui->selectedGameOverOption >=
                GAME_OVER_OPTION_COUNT)
            {
                ui->selectedGameOverOption = 0;
            }
        }

        if (confirm)
        {
            if (ui->selectedGameOverOption ==
                GAME_OVER_REMATCH)
            {
                ui->rematchRequested = true;

                /*
                    Reset displayed scores.
                */
                UI_ResetScores(ui);

                ui->currentPage =
                    UI_PAGE_PLAYING;
            }
            else if (
                ui->selectedGameOverOption ==
                GAME_OVER_MAIN_MENU)
            {
                ui->rematchRequested = false;

                ui->currentPage =
                    UI_PAGE_MAIN_MENU;
            }
        }

        if (IsKeyPressed(KEY_ESCAPE))
        {
            ui->rematchRequested = false;

            ui->currentPage =
                UI_PAGE_MAIN_MENU;
        }

        break;
    }


    default:
    {
        ui->currentPage =
            UI_PAGE_MAIN_MENU;

        break;
    }
    }
}


/*
    Checks whether the program should close.
*/
bool UI_ShouldClose(
    const PCUI* ui
)
{
    if (ui == NULL)
    {
        return true;
    }

    return
        WindowShouldClose() ||
        ui->shouldExit;
}


/*
    Draws the current page.
*/
void UI_Draw(
    const PCUI* ui,
    Game* player1,
    Game* player2
)
{
    if (ui == NULL)
    {
        return;
    }

    BeginDrawing();

    switch (ui->currentPage)
    {
    case UI_PAGE_MAIN_MENU:
    {
        UI_DrawMainMenu(ui);

        break;
    }

    case UI_PAGE_PLAYER_SETUP:
    {
        UI_DrawPlayerSetupPage(ui);

        break;
    }

    case UI_PAGE_PLAYING:
    {
        UI_DrawPlayingPage(ui, player1, player2);

        break;
    }

    case UI_PAGE_PAUSED:
    {
        UI_DrawPausedPage(ui, player1, player2);

        break;
    }

    case UI_PAGE_GAME_OVER:
    {
        UI_DrawGameOverPage(ui);

        break;
    }

    default:
    {
        UI_DrawBackground(ui);

        UI_DrawCentredText(
            "UNKNOWN UI PAGE",
            ui->screenWidth / 2,
            330,
            34,
            RAYWHITE
        );

        break;
    }
    }

    EndDrawing();
}


/*
    Releases all resources
    and closes the window.
*/
void UI_Close(
    PCUI* ui
)
{
    UI_UnloadPlayerSprites(ui);
    UI_UnloadBlockTextures(ui);

    CloseWindow();
}