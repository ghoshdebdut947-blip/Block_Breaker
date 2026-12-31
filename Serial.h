#pragma once
#include <cstdio>
#include <cstring>

// Prevent Windows.h macros/functions from colliding with Raylib names
#define WIN32_LEAN_AND_MEAN
#define NOGDI
#define NOUSER
#include <windows.h>

class ArduinoJoystick {
private:
    HANDLE hSerial = INVALID_HANDLE_VALUE;
    bool connected = false;
    char lineBuffer[64];
    int bufferIndex = 0;

    int rawX = 512;
    int rawY = 512;
    bool rawButton = false;
    bool prevButton = false;

    const int DEADZONE_LOW = 460;
    const int DEADZONE_HIGH = 564;

    float NormalizeAxis(int rawValue, bool invert) const {
        if (rawValue > DEADZONE_LOW && rawValue < DEADZONE_HIGH) {
            return 0.0f;
        }
        float normalized = (rawValue - 512.0f) / 512.0f;
        if (normalized < -1.0f) normalized = -1.0f;
        if (normalized > 1.0f) normalized = 1.0f;
        return invert ? -normalized : normalized;
    }

public:
    float moveAxis = 0.0f;      // Horizontal: -1.0 (Left) to +1.0 (Right)
    float moveY = 0.0f;         // Vertical:   -1.0 (Up)   to +1.0 (Down)
    bool buttonClicked = false; // True for 1 frame when joystick is clicked
    bool invertX = false;       // Set to true if left/right feels reversed

    ArduinoJoystick(const char* portName, bool invertHorizontal = false) : invertX(invertHorizontal) {
        char fullPort[32];
        snprintf(fullPort, sizeof(fullPort), "\\\\.\\%s", portName);

        hSerial = CreateFileA(fullPort, GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
        if (hSerial == INVALID_HANDLE_VALUE) {
            return;
        }

        DCB dcb = { 0 };
        dcb.DCBlength = sizeof(DCB);
        if (GetCommState(hSerial, &dcb)) {
            dcb.BaudRate = CBR_115200;
            dcb.ByteSize = 8;
            dcb.StopBits = ONESTOPBIT;
            dcb.Parity = NOPARITY;
            dcb.fDtrControl = DTR_CONTROL_ENABLE; // Cleanly resets Uno on connect
            SetCommState(hSerial, &dcb);
        }

        // Immediate non-blocking reads so the game stays locked at 60 FPS
        COMMTIMEOUTS timeouts = { 0 };
        timeouts.ReadIntervalTimeout = MAXDWORD;
        timeouts.ReadTotalTimeoutMultiplier = 0;
        timeouts.ReadTotalTimeoutConstant = 0;
        SetCommTimeouts(hSerial, &timeouts);

        PurgeComm(hSerial, PURGE_RXCLEAR | PURGE_TXCLEAR);
        connected = true;
    }

    ~ArduinoJoystick() {
        if (connected && hSerial != INVALID_HANDLE_VALUE) {
            CloseHandle(hSerial);
        }
    }

    bool IsConnected() const {
        return connected;
    }

    void Update() {
        buttonClicked = false;
        if (!connected) {
            moveAxis = 0.0f;
            moveY = 0.0f;
            return;
        }

        char incoming[128];
        DWORD bytesRead = 0;

        while (ReadFile(hSerial, incoming, sizeof(incoming), &bytesRead, nullptr) && bytesRead > 0) {
            for (DWORD i = 0; i < bytesRead; i++) {
                char c = incoming[i];
                if (c == '\n') {
                    lineBuffer[bufferIndex] = '\0';
                    int x = 512, y = 512, b = 0;
                    if (sscanf(lineBuffer, "%d,%d,%d", &x, &y, &b) == 3) {
                        rawX = x;
                        rawY = y;
                        rawButton = (b == 1);
                    }
                    bufferIndex = 0;
                } else if (c != '\r' && bufferIndex < (int)sizeof(lineBuffer) - 1) {
                    lineBuffer[bufferIndex++] = c;
                }
            }
        }

        moveAxis = NormalizeAxis(rawY, invertX);
        moveY = NormalizeAxis(rawY, false);

        if (rawButton && !prevButton) {
            buttonClicked = true;
        }
        prevButton = rawButton;
    }
};