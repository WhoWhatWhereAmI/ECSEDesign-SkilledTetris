#ifndef KEYBOARDINPUT_H
#define KEYBOARDINPUT_H

#include "Input.h"

class KeyboardInput : public Input
{
public:
    KeyboardInput() = default;
    ~KeyboardInput() override = default;

    InputAction poll() override;
};

#endif // KEYBOARDINPUT_H