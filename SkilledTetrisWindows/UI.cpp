#include "UI.h"
#include <raylib.h>


#include <stddef.h>

static const char* const BLOCK_TEXTURE_PATHS[BLOCK_TEXTURE_COUNT] =
{
	"assets/blocks/blue.png",
	"assets/blocks/cyan.png",
	"assets/blocks/green.png",
	"assets/blocks/pink.png",
	"assets/blocks/purple.png",
	"assets/blocks/red.png",
	"assets/blocks/yellow.png"
};
static const char* const BLOCK_TEXTURE_NAMES[BLOCK_TEXTURE_COUNT] =
{
	"Blue",
	"Cyan",
	"Green",
	"Pink",
	"Purple",
	"Red",
	"Yellow"
};

static void UI_UnloadBlockTextures(PCUI* ui) {
	int index;
	if (ui == NULL) {
		return;
	}
	for (index = 0; index < BLOCK_TEXTURE_COUNT; index++) {
		if (ui->blockTexturesLoaded[index]) {
			UnloadTexture(ui->blockTextures[index]);
			ui->blockTexturesLoaded[index] = false;
		}
	}
}
static bool UI_LoadBlockTextures(PCUI* ui) {
	int index;
	if (ui == NULL) {
		return false;
	}
	for (index = 0; index < BLOCK_TEXTURE_COUNT; index++) {
		ui->blockTextures[index] = Texture2D{ 0 };
		ui->blockTexturesLoaded[index] = false;
		ui->blockTextures[index] = LoadTexture(BLOCK_TEXTURE_PATHS[index]);
		ui->blockTexturesLoaded[index] = IsTextureValid(ui->blockTextures[index]);
		if (!ui->blockTexturesLoaded[index]) {
			TraceLog(LOG_ERROR, "Failed to load %s", BLOCK_TEXTURE_PATHS[index]);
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


// open the window and initialize the UI
bool UI_Init(PCUI* ui)
{
	int index;

	if (ui == NULL)
	{
		return false;
	}

	/*
		Set the PC window size.
	*/
	ui->screenWidth = 1280;
	ui->screenHeight = 720;

	/*
		Initialise texture information.
	*/
	for (index = 0; index < BLOCK_TEXTURE_COUNT; index++)
	{
		ui->blockTextures[index] = Texture2D{ 0 };
		ui->blockTexturesLoaded[index] = false;
	}

	/*
		Create the raylib window.
	*/
	InitWindow(
		ui->screenWidth,
		ui->screenHeight,
		"Kitty Block Battle"
	);

	if (!IsWindowReady())
	{
		return false;
	}

	SetTargetFPS(60);

	/*
		Load all Kitty block images.
	*/
	if (!UI_LoadBlockTextures(ui))
	{
		CloseWindow();

		return false;
	}

	return true;
}
// check th window close or not
bool UI_ShouldClose() {
	return WindowShouldClose();
}

// drawing
void UI_Draw(const PCUI* ui)
{
    const char* title = "Kitty Block Battle";
    const char* pageTitle = "Kitty Texture Gallery";

    const int titleFontSize = 48;
    const int pageTitleFontSize = 28;

    const int blockSize = 28;
    const int blockGap = 18;
    const int blockY = 350;

    int titleWidth;
    int pageTitleWidth;
    int galleryWidth;
    int galleryStartX;

    int index;

    if (ui == NULL)
    {
        return;
    }

    titleWidth = MeasureText(
        title,
        titleFontSize
    );

    pageTitleWidth = MeasureText(
        pageTitle,
        pageTitleFontSize
    );

    /*
        Seven blocks plus six spaces between them.
    */
    galleryWidth =
        BLOCK_TEXTURE_COUNT * blockSize
        + (BLOCK_TEXTURE_COUNT - 1) * blockGap;

    galleryStartX =
        (ui->screenWidth - galleryWidth) / 2;

    BeginDrawing();

    /*
        Draw the pink-purple background.
    */
    DrawRectangleGradientV(
        0,
        0,
        ui->screenWidth,
        ui->screenHeight,
        Color{ 92, 48, 125, 255 },
        Color{ 245, 155, 197, 255 }
    );

    /*
        Draw the decorative top line.
    */
    DrawRectangle(
        0,
        0,
        ui->screenWidth,
        7,
        Color{ 255, 195, 222, 255 }
    );

    /*
        Draw the main title.
    */
    DrawText(
        title,
        (ui->screenWidth - titleWidth) / 2,
        90,
        titleFontSize,
        RAYWHITE
    );

    /*
        Draw the texture gallery heading.
    */
    DrawText(
        pageTitle,
        (ui->screenWidth - pageTitleWidth) / 2,
        225,
        pageTitleFontSize,
        Color{ 255, 225, 240, 255 }
    );

    /*
        Draw all seven textures.
    */
    for (index = 0; index < BLOCK_TEXTURE_COUNT; index++)
    {
        int blockX;
        int labelWidth;

        Rectangle sourceRectangle;
        Rectangle destinationRectangle;

        Vector2 textureOrigin;

        blockX =
            galleryStartX
            + index * (blockSize + blockGap);

        /*
            Draw a small translucent background
            behind each block.
        */
        DrawRectangle(
            blockX - 4,
            blockY - 4,
            blockSize + 8,
            blockSize + 8,
            Color{ 255, 255, 255, 80 }
        );

        sourceRectangle = Rectangle{
            0.0f,
            0.0f,
            (float)ui->blockTextures[index].width,
            (float)ui->blockTextures[index].height
        };

        destinationRectangle = Rectangle{
            (float)blockX,
            (float)blockY,
            (float)blockSize,
            (float)blockSize
        };

        textureOrigin = Vector2{
            0.0f,
            0.0f
        };

        if (ui->blockTexturesLoaded[index])
        {
            DrawTexturePro(
                ui->blockTextures[index],
                sourceRectangle,
                destinationRectangle,
                textureOrigin,
                0.0f,
                WHITE
            );
        }

        /*
            Draw the colour name under the block.
        */
        labelWidth = MeasureText(
            BLOCK_TEXTURE_NAMES[index],
            14
        );

        DrawText(
            BLOCK_TEXTURE_NAMES[index],
            blockX + (blockSize - labelWidth) / 2,
            blockY + 43,
            14,
            RAYWHITE
        );
    }

    DrawText(
        "All seven textures are displayed at 28 x 28.",
        410,
        470,
        22,
        Color{ 255, 225, 240, 255 }
    );

    DrawText(
        "Press ESC to close the window.",
        470,
        650,
        22,
        Color{ 255, 225, 240, 255 }
    );

    EndDrawing();
}

void UI_Close(PCUI* ui) {
	UI_UnloadBlockTextures(ui);
	CloseWindow();
}
