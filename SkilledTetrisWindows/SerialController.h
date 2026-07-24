#ifndef SERIAL_CONTROLLER_H
#define SERIAL_CONTROLLER_H

#include <string>
#include <vector>

// Windows API types are intentionally hidden from this header.
// This prevents windows.h from colliding with raylib names such as
// Rectangle, CloseWindow and ShowCursor in main_ui.cpp.
class SerialController
{
public:
    explicit SerialController(const std::string& portName = "");
    ~SerialController();

    SerialController(const SerialController&) = delete;
    SerialController& operator=(const SerialController&) = delete;

    bool connect();
    void disconnect();
    bool isConnected() const;
    const std::string& getPortName() const;

    // Reads every complete newline-terminated message currently available.
    void poll(std::vector<std::string>& messages);

    // Sends one UTF-8/ASCII command followed by a newline.
    bool sendLine(const std::string& message);

private:
    std::string makeWindowsPortPath(const std::string& name) const;

    std::string portName;

    // Stores a Windows HANDLE without exposing windows.h to users of this file.
    void* handle;

    std::string receiveBuffer;
};

#endif
