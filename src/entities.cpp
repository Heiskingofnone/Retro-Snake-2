#include "obj.h"
#include <iostream>

// Food rendering and placement
void Food::Draw(){
    // `position` stores grid coordinates; multiply by `cellSize` to get pixels
    DrawTexture(texture, offset + position.x*cellSize, offset + position.y*cellSize, WHITE );
}

Food::Food(std::deque<Vector2> snakeBody){
    // Load the food image from the assets folder and create a texture
    
    try{image = LoadImage("assets/Fruit Sprite/food_1/food/apple.png");
    
    texture = LoadTextureFromImage(image);
    }
    catch(const std::runtime_error& e){
        TraceLog(LOG_WARNING, e.what());

    }
    // Place the food at a random grid cell that does not overlap the snake
    position = GenerateRandomFoodPos(snakeBody);
}

Food::~Food(){
    // Free resources allocated for the food
    UnloadImage(image);
    UnloadTexture(texture);
}

Vector2 Food::GenerateRandomFoodCell(){
    // Return a random grid cell (X,Y) within the valid range [0, cellCount-1]
    float x = GetRandomValue(0, cellCount-1);
    float y = GetRandomValue(0, cellCount-1);
    return Vector2{x,y};
}

Vector2 Food::GenerateRandomFoodPos(std::deque<Vector2> snakeBody){
    // Pick random cells until we find one that does not collide with the snake
    Vector2 position = GenerateRandomFoodCell();
    while(elementInDeque(position, snakeBody)){
        position = GenerateRandomFoodCell();
    }
    return position;
}


// Snake rendering and movement
void Snake::Draw(){
    // Draw each segment of the snake: body stores grid cells, convert to pixels
    for(int i = 0; i < body.size(); ++i){
        int x = body[i].x;
        int y = body[i].y;

        Rectangle segment = Rectangle{
            (float)(offset + x*cellSize), // X position in pixels
            (float)(offset + y*cellSize), // Y position in pixels
            (float)(cellSize),   // width in pixels
            (float)(cellSize)    // height in pixels
        };
        // Draw a rounded rectangle for a smoother look
        DrawRectangleRounded(segment, 0.5, 6, darkGreen);
    }
}

void Snake::movement(){
    // Advance the snake: remove the tail and add a new head in `direction`
    
    body.push_front(Vector2Add(body[0], direction));
    
    if(addSegment == true){
        addSegment = false;
    }else{
        body.pop_back();
    }//In any case pushfront is done regardless, and most cases the else statement is true until the snake eats foos then the true for that statement occurs
    //for that single frames where the snake eates the apple, a popback does not occur.
    //This is called refactoring.

}

void Game::gameOver(){

    
    {
    snake.body={Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}};
    snake.direction = {1,0};
    running = false;
    food.position = food.GenerateRandomFoodPos(snake.body);


    }
    
}

bool eventTriggered(double interval){
    // Return true when `interval` seconds have elapsed since the last update
    double currentTime = GetTime();
    if(currentTime - lastUpdateTime >= interval){
        lastUpdateTime = currentTime;
        return true;
    } else return false;
}

bool elementInDeque(Vector2 element, std::deque<Vector2> deque){
    // Check whether `element` matches any element in `deque`
    // Used in generateRandomFoodPos to make sure food is not generated on snake
    for(unsigned int i = 0; i < deque.size(); ++i){
        if(Vector2Equals(element, deque[i])){
            return true;
        }
    }
    return false;
}

void Game::CheckCollisionWithFood(){
    // If the snake's head is on the food position, handle eating
    if(Vector2Equals(snake.body[0], food.position)){
        std::cout << "eating food\n";
        // Generate a new food position that does not overlap the snake
        food.position = food.GenerateRandomFoodPos(snake.body);
        snake.addSegment = true;
    }
}

Game::Game() : food(snake.body) {
    // Ensure the food starts at a valid position after Game construction
    food.position = food.GenerateRandomFoodPos(snake.body);

}
void Game::CheckCollisionWithEdges(){

    if(snake.body[0].x == cellCount || snake.body[0].x == -1){
        std::cout << "Game Over!\n";
        gameOver();
        food.position = food.GenerateRandomFoodPos(snake.body);
    }
    if(snake.body[0].y == cellCount || snake.body[0].y == -1){
        std::cout << "Game Over!\n";
        gameOver();
        food.position = food.GenerateRandomFoodPos(snake.body);
    }
}

void Game::CheckCollisionWithTail(){
    std::deque<Vector2> headlessBody = snake.body;
    headlessBody.pop_front();
    if(elementInDeque(snake.body[0], headlessBody)){
        std::cout<<"Game over\n";
        gameOver();
    }
    
}

/*bool headOnBody(std::deque<Vector2> deque){
    for (unsigned int i = 1; i < deque.size(); ++i){
        if((deque[0].x == deque[i].x)){
            return true;
        }
        
    }
    return false;
}*/