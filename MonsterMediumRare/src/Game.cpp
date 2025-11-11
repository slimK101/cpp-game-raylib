#include "Game.h"
#include "raylib.h"

Game::Game() : currentScene("Empty Scene",100,100){

}

int Game::setupWindow(int width, int height,char * title){
    screenWidth = width;
    screenHeight = height;

    InitWindow(screenWidth, screenHeight, title);
    SetTargetFPS(144);  
    return 0;
}

void Game::draw(){
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Update
        this->update(GetFrameTime());
      
        // Draw
        BeginDrawing();
            
            ClearBackground(RAYWHITE);
            DrawText("FPS : " , 0 , 0 , 20 , RED);
            DrawText(std::to_string(GetFPS()).c_str(),70, 0 , 20 , RED);
            //Draw Graphics
            this->drawGfx(); 

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    Game::end();
}

void Game::end(){
      CloseWindow();
}




int Game::load()
{
    return 0;
}

void Game::start(){
    std::cout<<"Start : \n";
}

void Game::update(float deltaTime){
    return;
}

void Game::drawGfx(){
    return;
}

void Game::run()
{
    this->load();
    this->start();
    this->draw();
}
