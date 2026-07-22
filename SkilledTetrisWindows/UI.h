#ifndef UI_H
#define UI_H

#include "raylib.h"

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720

#define UI_BOARD_COLUMNS 10
#define UI_BOARD_ROWS 20
#define UI_CELL_SIZE 28

#define BLOCK_TEXTURE_COUNT 7

typedef enum BlockVisualType
{
    BLOCK_EMPTY = 0,

    BLOCK_CYAN,
    BLOCK_YELLOW,
    BLOCK_PURPLE,
    BLOCK_GREEN,
    BLOCK_RED,
    BLOCK_BLUE,
    BLOCK_PINK

} BlockVisualType;

typedef struct UIAssets
{
    Texture2D blocks[BLOCK_TEXTURE_COUNT];

    bool loaded;

} UIAssets;

typedef struct PCUI
{
    UIAssets assets;

    
    int playerOneBoard[UI_BOARD_ROWS][UI_BOARD_COLUMNS];
    int playerTwoBoard[UI_BOARD_ROWS][UI_BOARD_COLUMNS];

} PCUI;

// open the PC window and load all UI assets
bool UI_Init(PCUI* ui);
