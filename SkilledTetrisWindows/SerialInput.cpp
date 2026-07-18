#include "SerialInput.h"

SerialInput::SerialInput(const std::string& port)
{
    portName = port;
}

InputAction SerialInput::poll()
{
    // Placeholder.
    // Later this function will read COM3 or COM4.

    return InputAction::None;
}