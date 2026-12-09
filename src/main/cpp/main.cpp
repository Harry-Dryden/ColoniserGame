//
// Created by Bland on 21/05/2025.
//

#include <iostream>
#include <cstdlib>
#include <ctime>
#include "raylib.h"
#include "Game.h"
#include "MapGenerator.h"

using namespace std;

//main - starting point for program
int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr))); // seed for random

    InitWindow(1280, 720, "Settlers and Rulers Start Screen");
    SetTargetFPS(60);

    std::string name = "";

    while (!WindowShouldClose()) {

        int key = GetCharPressed();
        while (key > 0) {
            if ((key >= 32) && (key <= 125)) { // Standard printable characters
                name += (char)key;
            }
            key = GetCharPressed(); // Check if multiple keys were pressed in the same frame
        }

        if (IsKeyPressed(KEY_BACKSPACE) && !name.empty()) {
            name.pop_back();
        }

        if (IsKeyPressed(KEY_ENTER) && !name.empty()) {
            break;
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);
        
        DrawText("Settlers and Rulers", 260, 200, 40, BLUE);
        DrawText("Enter your name:", 260, 280, 20, DARKGRAY);
        DrawText(name.c_str(), 460, 280, 20, DARKGRAY);
        DrawText("Press Enter to start", 260, 320, 20, DARKGRAY);
        
        EndDrawing();
    }

    Game game(name); //construct then run game
    game.initGame();
    bool running = true;
    while(running){
        running = game.run();
    }

    CloseWindow();
    return 0;
}
