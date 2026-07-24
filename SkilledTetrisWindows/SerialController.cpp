#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include "SerialController.h"

#include <cstddef>

namespace
{
HANDLE ToHandle(void* value)
{
    return static_cast<HANDLE>(value);
}

void* FromHandle(HANDLE value)
{
    return static_cast<void*>(value);
}
}

SerialController::SerialController(const std::string& portName)
    : portName(portName),
      handle(FromHandle(INVALID_HANDLE_VALUE))
{
}

SerialController::~SerialController()
{
    disconnect();
}

std::string SerialController::makeWindowsPortPath(
    const std::string& name) const
{
    // \\.\COMx also works for COM10 and above.
    if (name.rfind("\\\\.\\", 0) == 0)
        return name;

    return "\\\\.\\" + name;
}

bool SerialController::connect()
{
    disconnect();

    if (portName.empty())
        return false;

    const std::string path = makeWindowsPortPath(portName);

    HANDLE serialHandle = CreateFileA(
        path.c_str(),
        GENERIC_READ | GENERIC_WRITE,
        0,
        nullptr,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        nullptr
    );

    if (serialHandle == INVALID_HANDLE_VALUE)
        return false;

    handle = FromHandle(serialHandle);

    DCB dcb{};
    dcb.DCBlength = sizeof(dcb);

    if (!GetCommState(serialHandle, &dcb))
    {
        disconnect();
        return false;
    }

    dcb.BaudRate = CBR_115200;
    dcb.ByteSize = 8;
    dcb.Parity = NOPARITY;
    dcb.StopBits = ONESTOPBIT;
    dcb.fBinary = TRUE;
    dcb.fParity = FALSE;
    dcb.fOutxCtsFlow = FALSE;
    dcb.fOutxDsrFlow = FALSE;
    dcb.fDsrSensitivity = FALSE;
    dcb.fOutX = FALSE;
    dcb.fInX = FALSE;
    // Do not hold ESP32 auto-reset lines active. Keeping DTR/RTS enabled
    // can leave some ESP32 boards continuously resetting or unable to boot.
    dcb.fDtrControl = DTR_CONTROL_DISABLE;
    dcb.fRtsControl = RTS_CONTROL_DISABLE;

    if (!SetCommState(serialHandle, &dcb))
    {
        disconnect();
        return false;
    }

    COMMTIMEOUTS timeouts{};

    // Non-blocking reads: ReadFile returns immediately with currently
    // available bytes, or zero bytes if nothing has arrived.
    timeouts.ReadIntervalTimeout = MAXDWORD;
    timeouts.ReadTotalTimeoutMultiplier = 0;
    timeouts.ReadTotalTimeoutConstant = 0;

    timeouts.WriteTotalTimeoutMultiplier = 0;
    timeouts.WriteTotalTimeoutConstant = 100;

    if (!SetCommTimeouts(serialHandle, &timeouts))
    {
        disconnect();
        return false;
    }

    if (!SetupComm(serialHandle, 4096, 4096))
    {
        disconnect();
        return false;
    }

    PurgeComm(
        serialHandle,
        PURGE_RXABORT | PURGE_RXCLEAR | PURGE_TXABORT | PURGE_TXCLEAR
    );

    receiveBuffer.clear();

    // Give the USB-UART bridge a brief moment to settle. The ESP32 also
    // sends PING repeatedly, and main_ui.cpp replies whenever PING arrives.
    Sleep(250);
    sendLine("PONG");
    sendLine("MODE:MULTIPLAYER");

    return true;
}

void SerialController::disconnect()
{
    HANDLE serialHandle = ToHandle(handle);

    if (serialHandle != INVALID_HANDLE_VALUE && serialHandle != nullptr)
    {
        CloseHandle(serialHandle);
    }

    handle = FromHandle(INVALID_HANDLE_VALUE);
    receiveBuffer.clear();
}

bool SerialController::isConnected() const
{
    const HANDLE serialHandle = ToHandle(handle);
    return serialHandle != INVALID_HANDLE_VALUE && serialHandle != nullptr;
}

const std::string& SerialController::getPortName() const
{
    return portName;
}

bool SerialController::sendLine(const std::string& message)
{
    if (!isConnected())
        return false;

    const std::string data = message + "\n";
    DWORD written = 0;

    const BOOL success = WriteFile(
        ToHandle(handle),
        data.data(),
        static_cast<DWORD>(data.size()),
        &written,
        nullptr
    );

    if (!success)
    {
        disconnect();
        return false;
    }

    return written == static_cast<DWORD>(data.size());
}

void SerialController::poll(std::vector<std::string>& messages)
{
    if (!isConnected())
        return;

    char buffer[256];

    while (true)
    {
        DWORD errors = 0;
        COMSTAT status{};

        if (!ClearCommError(ToHandle(handle), &errors, &status))
        {
            disconnect();
            return;
        }

        if (status.cbInQue == 0)
            break;

        const DWORD requested =
            status.cbInQue < sizeof(buffer)
                ? status.cbInQue
                : static_cast<DWORD>(sizeof(buffer));

        DWORD bytesRead = 0;
        if (!ReadFile(
                ToHandle(handle),
                buffer,
                requested,
                &bytesRead,
                nullptr))
        {
            disconnect();
            return;
        }

        if (bytesRead == 0)
            break;

        receiveBuffer.append(buffer, buffer + bytesRead);
    }

    std::size_t newlinePosition = 0;
    while ((newlinePosition = receiveBuffer.find('\n')) != std::string::npos)
    {
        std::string line = receiveBuffer.substr(0, newlinePosition);
        receiveBuffer.erase(0, newlinePosition + 1);

        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (!line.empty())
            messages.push_back(line);
    }

    // Prevent malformed input or boot logs without newlines from growing the
    // buffer indefinitely.
    if (receiveBuffer.size() > 4096)
        receiveBuffer.clear();
}
