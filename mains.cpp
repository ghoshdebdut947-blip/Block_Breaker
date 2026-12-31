#include "raylib.h"
#include "game.h"
#include "serial.h"

int main() {

    InitWindow(640, 720, "BRICK BREAKER");
    SetTargetFPS(60);


    ArduinoJoystick joystick("COM3", false);
    BrickBreakerGame game;

  
    while (!WindowShouldClose()) {

        joystick.Update();


        float moveAxis = joystick.moveAxis;
        if (IsKeyDown(KEY_LEFT))  moveAxis -= 1.0f;
        if (IsKeyDown(KEY_RIGHT)) moveAxis += 1.0f;

        if (moveAxis < -1.0f) moveAxis = -1.0f;
        if (moveAxis >  1.0f) moveAxis = 1.0f;

        bool actionPressed = joystick.buttonClicked || IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER);

        game.Update(moveAxis, actionPressed);
        game.Draw();
    }
    CloseWindow();
    return 0;
}