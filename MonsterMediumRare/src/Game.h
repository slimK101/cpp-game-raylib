#ifndef GAME_H
#define GAME_H

#include <iostream>
#include "Scene.h"

class Game{
    int screenWidth;
    int screenHeight;
    
  
    public:
        Scene currentScene; 
        Game();
        int setupWindow(int width, int height,char * title);

         
        void run();
        virtual int load();
        virtual void start();
        virtual void update(float deltaTime);
        virtual void drawGfx(); 
        void draw();
        virtual void end();

};

#endif