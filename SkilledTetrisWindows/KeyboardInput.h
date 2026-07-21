#ifndef KEYBOARDINPUT_H
#define KEYBOARDINPUT_H

#include "Input.h"

class KeyboardInput : public Input
{
private:
    int leftKey;
    int rightKey;
    int downKey;
    int rotateKey;
    int dropKey;
    int quitKey;
    bool previousRotatePressed;
    bool previousDropPressed;
    bool previousQuitPressed;
    bool previousSkillPressed[5];

public:
    KeyboardInput(
        int left,
        int right,
        int down,
        int rotate,
        int drop,
        int quit = 'Q'
    );

    bool isLeftPressed() override;
    bool isRightPressed() override;
    bool isDownPressed() override;

    bool rotateJustPressed() override;
    bool dropJustPressed() override;
    bool quitJustPressed() override;
    int skillJustPressed() override;
};

#endif // KEYBOARDINPUT_H