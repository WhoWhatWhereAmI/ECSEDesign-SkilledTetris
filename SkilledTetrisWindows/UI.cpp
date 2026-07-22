#include "UI.h"
#include <raylib.h>


#include <stddef.h>
// open the window and initialize the UI
bool UI_Init(PCUI* ui) {
	if (ui == NULL) {
		return false;
	}
	// set the default screen width and height
	ui->screenWidth = 1280;
	ui->screenHeight = 720;
	//initialise the blue block texture
	ui->blueBlock = Texture2D{ 0 };
	ui->blueBlockLoaded = false;
	// Raylib initialization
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
	// Load the blue block texture
	ui->blueBlock = LoadTexture("assets/blocks/blue.png");
	ui->blueBlockLoaded = IsTextureValid(ui->blueBlock);
	if (!ui->blueBlockLoaded) {
		TraceLog(LOG_ERROR,"Failed to load assets/blocks/blue.png");
		CloseWindow();
		return false;
	}
	SetTextureFilter(ui->blueBlock, TEXTURE_FILTER_POINT);
	return true;

	
}
// check th window close or not
bool UI_ShouldClose() {
	return WindowShouldClose();
}

// draw one frame
void UI_Draw(const PCUI* ui) {
	const char* title = "Kitty Block Battle";
	const int titleFontSize = 48;
	const int blockSize = 28;

	int titleWidth;
	int blockX;
	int blockY;
	Rectangle sourceRectangle;
	Rectangle destinationRectangle;

	Vector2 textureOrigin;
	if (ui == NULL) {
		return;
	}
	// Measure and centre the text
	titleWidth = MeasureText(title, titleFontSize);
	blockX =
		(ui->screenWidth - blockSize) / 2;

	blockY = 360;

	/*
		Use the entire original PNG as the texture source.
	*/
	sourceRectangle = Rectangle{
		0.0f,
		0.0f,
		(float)ui->blueBlock.width,
		(float)ui->blueBlock.height
	};

	/*
		Display the PNG as exactly 28 x 28 pixels.
	*/
	destinationRectangle = Rectangle{
		(float)blockX,
		(float)blockY,
		(float)blockSize,
		(float)blockSize
	};

	/*
		Draw from the top-left corner of the destination.
	*/
	textureOrigin = Vector2{
		0.0f,
		0.0f
	};
	BeginDrawing();
	// draw a vertical pinkpurple background
	DrawRectangleGradientV(
		0,
		0,
		ui->screenWidth,
		ui->screenHeight,
		Color {
		92, 48, 125, 255
	},
		Color {
		245, 155, 197, 255
	}
	);
	// draw a line for decoration
	DrawRectangle(0, 0, ui->screenWidth, 7, Color{ 255,195,222,255 });
	//draw the game title
	DrawText(title, (ui->screenWidth - titleWidth) / 2, 110, titleFontSize, RAYWHITE);
	//draw the temporary ui text
	DrawText("PC UI Test", 548, 205, 28, Color{ 255,225,240,255 });
	DrawText(
		"Blue Kitty Block Test",
		485,
		250,
		26,
		Color{ 255, 225, 240, 255 }
	);
	DrawRectangle(
		blockX - 5,
		blockY - 5,
		blockSize + 10,
		blockSize + 10,
		Color{ 255, 255, 255, 100 }
	);
	if (ui->blueBlockLoaded)
	{
		DrawTexturePro(
			ui->blueBlock,
			sourceRectangle,
			destinationRectangle,
			textureOrigin,
			0.0f,
			WHITE
		);
	}

	DrawText(
		"Displayed size: 28 x 28",
		520,
		430,
		22,
		Color{ 255, 225, 240, 255 }
	);
	DrawText("Press ESC to close the window.", 510, 610, 22, Color{ 255,255,240,255 });
	// finish drawing
	EndDrawing();

}
// close the window and clean up
void UI_Close(PCUI* ui) {
	if (ui != NULL)
	{
		if (ui->blueBlockLoaded)
		{
			UnloadTexture(ui->blueBlock);

			ui->blueBlockLoaded = false;
		}
	}
	CloseWindow();
}
