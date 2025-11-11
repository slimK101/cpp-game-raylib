#ifndef MONSTERENEMY_H
#define MONSTERENEMY_H

#include <iostream>
#include "Entity.h"


class MonsterEnemy : public Entity , public IFollow
{
public:
        
    float range = 4.0f;
    bool isMoving = false;
    bool moveAttack = false;
    float attackCdDuration = 1.0f;
    float attackCdTimer = 0.0f;
    float attackDuration = 2.0f;
    float attackTimer = attackDuration;
    
    

    bool canAttack = false;

    int load() override;
    void start() override;
    void update(float deltaTime) override;
    virtual void lateUpdate(float deltaTime) override;
    void draw() override;

    
    
    virtual void followTarget(Entity *target , float detlaTime) override;

    
};

#endif