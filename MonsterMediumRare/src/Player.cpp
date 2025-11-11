#include "Player.h"

int Player::load()
{
    loadModel("Fox");
    switchAnimation("Idle" , false);
    return 0;
}

void Player::start()
{
    gamePosition = {0.0f, 0.0f};
    inputVec = {0.0f, 0.0f};
}

void Player::update(float deltaTime)
{
    Entity::update(deltaTime);
    inputVec.x = IsKeyDown(KEY_D) - IsKeyDown(KEY_A);
    inputVec.y = IsKeyDown(KEY_S) - IsKeyDown(KEY_W);

    Vector2Normalize(inputVec);

    gamePosition += inputVec * player_speed * deltaTime;
    

    if (inputVec.x == 0 && inputVec.y == 0)
    {
        model.transform = MatrixRotateXYZ({0.0f, lastAngle, 0.0f});
    }
    else
    {
        lastAngle = LerpAngle(lastAngle, atan2(-inputVec.y, inputVec.x) + 3.14f / 2, 10 * deltaTime);
        model.transform = MatrixRotateXYZ({0.0f, lastAngle, 0.0f});
    }

    if (inputVec.x == 0 && inputVec.y == 0)
    {
        switchAnimation("Idle" , true);
    }
    else
    {
        switchAnimation("Run" , true);
    }
   
}

void Player::lateUpdate(float deltaTime)
{
}

void Player::draw()
{
    Entity::draw();
}
