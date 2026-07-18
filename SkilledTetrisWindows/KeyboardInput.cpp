#include "KeyboardInput.h"

#include <Windows.h>

KeyboardInput::KeyboardInput(
    int left,
    int right,
    int down,
    int rotate,
    int drop,
    int quit)
{
    leftKey = left;
    rightKey = right;
    downKey = down;
    rotateKey = rotate;
    dropKey = drop;
    quitKey = quit;
    previousRotatePressed = false;
    previousDropPressed = false;
    previousQuitPressed = false;
}

bool KeyboardInput::isLeftPressed()
{
    return GetAsyncKeyState(leftKey) & 0x8000;
}

bool KeyboardInput::isRightPressed()
{
    return GetAsyncKeyState(rightKey) & 0x8000;
}

bool KeyboardInput::isDownPressed()
{
    return GetAsyncKeyState(downKey) & 0x8000;
}

bool KeyboardInput::rotateJustPressed()
{
    bool current = (GetAsyncKeyState(rotateKey) & 0x8000) != 0;

    bool pressed = current && !previousRotatePressed;

    previousRotatePressed = current;

    return pressed;
}

bool KeyboardInput::dropJustPressed()
{
    bool current = (GetAsyncKeyState(dropKey) & 0x8000) != 0;

    bool pressed = current && !previousDropPressed;

    previousDropPressed = current;

    return pressed;
}

bool KeyboardInput::quitJustPressed()
{
    bool current = (GetAsyncKeyState(quitKey) & 0x8000) != 0;

    bool pressed = current && !previousQuitPressed;

    previousQuitPressed = current;

    return pressed;
}