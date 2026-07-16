#include "KeyboardInput.h"

#include <conio.h>
#include <cctype>

InputAction KeyboardInput::poll()
{
    // No key pressed
    if (!_kbhit())
    {
        return InputAction::None;
    }

    int key = _getch();

    // Arrow keys return two codes:
    // First: 0 or 224
    // Second: actual key code
    if (key == 0 || key == 224)
    {
        key = _getch();

        switch (key)
        {
        case 72: // Up Arrow
            return InputAction::Rotate;

        case 75: // Left Arrow
            return InputAction::Left;

        case 77: // Right Arrow
            return InputAction::Right;

        case 80: // Down Arrow
            return InputAction::Down;

        default:
            return InputAction::None;
        }
    }

    // Make WASD case-insensitive
    key = std::tolower(key);

    switch (key)
    {
    case 'a':
        return InputAction::Left;

    case 'd':
        return InputAction::Right;

    case 's':
        return InputAction::Down;

    case 'w':
        return InputAction::Rotate;

    case ' ':
        return InputAction::Drop;

    case 'q':
        return InputAction::Quit;

    default:
        return InputAction::None;
    }
}