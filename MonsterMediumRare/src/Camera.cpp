#include "Camera.h"

CameraEntity::CameraEntity() = default;
CameraEntity::CameraEntity(Vector2 &target, bool isFollowing)
{
    this->target = &target;
    this->isFollowingTarget = isFollowing;
}

int CameraEntity::load()
{
    return 0;
}

void CameraEntity::start()
{
    camera = {0};
    camera.position = {0.0f, 20.0f, 10.0f}; // Camera position
    camera.target = {0.0f, 0.0f, 0.0f};     // Camera looking at point
    camera.up = {0.0f, 1.0f, 0.0f};         // Camera up vector (rotation towards target)
    camera.fovy = 45.0f;                    // Camera field-of-view Y
    camera.projection = CAMERA_PERSPECTIVE;
    isFollowingTarget = true; // Ca
}

void CameraEntity::update(float deltaTime)
{
}

void CameraEntity::lateUpdate(float deltaTime)
{
    if (isFollowingTarget)
    {
        camera.target = {target->x, 0.0f, target->y};
        camera.position = {target->x, 20.0f, 10.0f + target->y};
    }
}

void CameraEntity::draw()
{
}