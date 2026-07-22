#ifndef UI_H
#define UI_H
#include <raylib.h>
//Block Texture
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

//Stores the basic settings for the PC UI.

typedef struct PCUI
{
    int screenWidth;
    int screenHeight;

    Texture2D blockTextures[BLOCK_TEXTURE_COUNT];
	bool blockTexturesLoaded[BLOCK_TEXTURE_COUNT];

} PCUI;
//Opens the raylib window.
//Returns true if the UI starts successfully.

bool UI_Init(PCUI* ui);

//Returns true when the user clicks the close button or presses the Escape key.

bool UI_ShouldClose(void);

//Draws one frame of the PC UI.

void UI_Draw(const PCUI* ui);

//Closes the raylib window.

void UI_Close(PCUI* ui);
#endif
