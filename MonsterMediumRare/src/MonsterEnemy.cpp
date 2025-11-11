#include "MonsterEnemy.h"

int MonsterEnemy::load()
{
    loadModel("MonsterEnemy");
    switchAnimation("Run", false);
    return 0;
}

void MonsterEnemy::start()
{
    gamePosition = {0.0f, 0.0f};
}

void MonsterEnemy::update(float deltaTime)
{
    Entity::update(deltaTime);
    followTarget(target, deltaTime);

    if (!canAttack)
    {
        attackCdTimer += deltaTime;
        if (attackCdTimer > attackCdDuration)
        {
            canAttack = true && moveAttack;
            attackCdTimer = 0.0f;
        }
    }

    if (canAttack)
    {
        switchAnimation("Attack.001", true);
        attackTimer += deltaTime;
        if(attackTimer > attackDuration){
            attackTimer = 0.0f;
            canAttack = false;
        }
    }
    else
    {
        if (isMoving)
        {
            switchAnimation("Run", true);
        }
        else
        {
            switchAnimation("Idle", true);
        }
    }
}

void MonsterEnemy::lateUpdate(float deltaTime)
{
}

void MonsterEnemy::draw()
{
    Entity::draw();
}

void MonsterEnemy::followTarget(Entity *target, float deltaTime)
{
    float rotation = atan2(this->gamePosition.y - target->gamePosition.y, target->gamePosition.x - this->gamePosition.x);
    model.transform = MatrixRotateXYZ({0.0f, rotation + PI / 2, 0.0f});
    if (Vector2Distance(this->gamePosition, target->gamePosition) > range)
    {   
        moveAttack = false;
        isMoving = true;
        this->gamePosition.x += 7.0f * cos(rotation) * deltaTime;
        this->gamePosition.y -= 7.0f * sin(rotation) * deltaTime;
    }
    else
    {   
        moveAttack = true;
        isMoving = false;
    }
}
