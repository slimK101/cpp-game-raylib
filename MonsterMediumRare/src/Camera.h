#ifndef CAMERA_H
#define CAMERA_H

#include <iostream>
#include "Entity.h"



class CameraEntity : public Entity {
    public :

        Camera3D camera;
        Vector2 *target;
        bool isFollowingTarget = false;
        CameraEntity::CameraEntity();
        CameraEntity::CameraEntity(Vector2 &target , bool isFollowing);
        int load() override;
        void start() override;
        void update(float deltaTime) override;
        virtual void lateUpdate(float deltaTime) override;
        void draw() override;

};


#endif