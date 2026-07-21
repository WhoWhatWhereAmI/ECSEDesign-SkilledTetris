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
    virtual bool isLeftPressed() = 0;
    virtual bool isRightPressed() = 0;
    virtual bool isDownPressed() = 0;

    // For only once per pressed (held only 1 action)
    virtual bool rotateJustPressed() = 0;
    virtual bool dropJustPressed() = 0;
    virtual bool quitJustPressed() = 0;
    virtual int skillJustPressed() = 0;
};

#endif // INPUT_H