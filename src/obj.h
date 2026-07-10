#pragma once
#include "raylib.h"
#include "raymath.h"
#include <deque>

extern const int cellSize;
extern const int cellCount;
extern const int offset;
extern Color darkGreen;
extern double lastUpdateTime;

//The extern keyword promises other files that these variables exist
// The extern variables above are defined in another translation unit (e.g. main.cpp)

class Food{
    public:
        // Constructor requires the current snake body so the food can be placed
        // somewhere that does not overlap the snake.
        Food(std::deque<Vector2> snakeBody);
        ~Food();

        // Render the food to the screen (uses `position` in grid cells).
        void Draw();

        // Grid position of the food (stored as a Vector2 of cell indices).
        Vector2 position;

        // Generate a random grid cell (unused by the caller if it collides).
        Vector2 GenerateRandomFoodCell();

        // Generate a random grid position that does not collide with `snakeBody`.
        Vector2 GenerateRandomFoodPos(std::deque<Vector2> snakeBody);

        // Graphics resources for the food sprite
        Texture2D texture;
        Image image;
};

class Snake{
    public:
        // Draw the snake and update movement and growth
        void Draw();
        void movement();
        bool addSegment = false;
        

        // `body` stores grid coordinates for each segment (head at index 0).
        std::deque<Vector2> body={Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}};

        // Direction is a small vector such as {1,0}, {0,-1}, etc.
        Vector2 direction = {1,0};
        
        
        
};

class Game{
    public:
    Snake snake;
    Food food;
    Game();

    void Draw(){
        // Draw game objects in the scene
        food.Draw();
        snake.Draw();
    }

    void update(){
        if(running == true){
        // Advance game state (movement, collisions, etc.)
        snake.movement();
        CheckCollisionWithFood();
        CheckCollisionWithEdges();
        CheckCollisionWithTail();
        }
    }

    // Check whether the snake has eaten the food
    void CheckCollisionWithFood();

    void CheckCollisionWithEdges();
    void CheckCollisionWithTail();
    void gameOver();
    bool running = true;
        

    
};

// Utility functions
bool eventTriggered(double interval);
bool elementInDeque(Vector2 element, std::deque<Vector2> deque);
