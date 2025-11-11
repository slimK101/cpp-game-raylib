#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include "Entity.h"


class Player : public Entity
{
public:
    
    Vector2 inputVec;
    Camera3D *cameraRef;
    float angleToMouse;
    float player_speed = 5.0f;
    float lastAngle = 0;
   
    int load() override;
    void start() override;
    void update(float deltaTime) override;
    virtual void lateUpdate(float deltaTime) override;
    void draw() override;
    
};

#endif