#include <iostream>
#include <raylib.h>
#include "obj.h"

// Globals
const int cellSize = 30;           // Size of one grid cell in pixels
const int cellCount = 23;          // Number of cells per row/column in the grid
const int offset = 75; //Determine width of the border

int screenWidth = (cellSize * cellCount);  // Screen width in pixels (30 * 23 = 690)
int screenHeight = (cellSize * cellCount); // Screen height in pixels (30 * 23 = 690)
double lastUpdateTime = 0;         // Timestamp of the last game update


// Colors used for drawing
Color green = {173, 204, 96, 255};
Color darkGreen = {43, 51, 24, 255};


int main(){

    std::cout << "Starting Game \n";
    // Create the window. Arguments are (width, height, title).
    InitWindow(2 * offset + screenWidth, 2 * offset + screenHeight, "Snake Game");
    SetTargetFPS(60); // Target frame rate for smoother movement
    
    //obj creations
    Game  game;
    
    while(WindowShouldClose() == false){
            BeginDrawing();// Creates a Black canvas
            if(eventTriggered(0.2)){
                game.update();//For movement update
            }
            //Controls
            if((IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) && game.snake.direction.y != 1){
                game.snake.direction = {0, -1};
                game.running = true;
            }
            if((IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))&& game.snake.direction.y != -1){ //Down direction
                game.snake.direction = {0, 1};
                game.running = true;
            }

            if((IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) && game.snake.direction.x != 1){ //Left direction
                game.snake.direction = {-1, 0};
                game.running = true;
            }
            if((IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) && game.snake.direction.x != -1){ //Right direction
                game.snake.direction = {1, 0};
                game.running = true;
            }





            ClearBackground(green);//Clears canvas to green
            DrawRectangleLinesEx(Rectangle{(float)offset - 5, (float)offset - 5, (float)cellSize * cellCount + 10, (float)cellSize * cellCount + 10}, 5, darkGreen);

            game.Draw();

            EndDrawing();//terminate the draw function            
        }

    CloseWindow();//terminating window instance
    return 0;
}