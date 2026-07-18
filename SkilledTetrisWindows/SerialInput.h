#ifndef SERIALINPUT_H
#define SERIALINPUT_H

#include "Input.h"

#include <string>

class SerialInput : public Input
{
private:

    std::string portName;

public:

    explicit SerialInput(const std::string& port);

    InputAction poll() override;
};

#endif