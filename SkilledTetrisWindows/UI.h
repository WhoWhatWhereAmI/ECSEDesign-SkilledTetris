#ifndef UI_H
#define UI_H
#include <raylib.h>

//Stores the basic settings for the PC UI.

typedef struct PCUI
{
    int screenWidth;
    int screenHeight;

    Texture2D blueBlock;
	bool blueBlockLoaded;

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
