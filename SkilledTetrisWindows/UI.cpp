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
	// Raylib initialization
	InitWindow(ui->screenWidth, ui->screenHeight, "Kitty Block Battle");
	// Set the target FPS
	SetTargetFPS(60);
	// Check if the window was created successfully
	return IsWindowReady();
}
// check th window close or not
bool UI_ShouldClose() {
	return WindowShouldClose();
}

// draw one frame
void UI_Draw(const PCUI* ui) {
	const char* title = "Kitty Block Battle";
	const int titleFontSize = 48;
	int titleWidth;
	if (ui == NULL) {
		return;
	}
	// Measure and centre the text
	titleWidth = MeasureText(title, titleFontSize);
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
	DrawText("Raylib window is working.", 444, 340, 30, RAYWHITE);
	DrawText("Press ESC to close the window.", 510, 610, 22, Color{ 255,255,240,255 });
	// finish drawing
	EndDrawing();

}
// close the window and clean up
void UI_Close() {
	CloseWindow();
}
