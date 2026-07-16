#ifndef INPUT_H
#define INPUT_H

// Actions that the player can perform.
enum class InputAction
{
    None,
    Left,
    Right,
    Down,
    Rotate,
    Drop,
    Quit
};

// Abstract base class for all input devices.
// Different platforms (PC keyboard, Arduino buttons, etc.)
// will inherit from this class.
class Input
{
public:
    virtual ~Input() = default;

    // Returns the next input action.
    // If no input is available, return InputAction::None.
    virtual InputAction poll() = 0;
};

#endif // INPUT_H