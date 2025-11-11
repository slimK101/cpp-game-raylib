#ifndef ENTITY_H
#define ENTITY_H

#include <iostream>
#include <sstream>
#include <map>
#include <vector>
#include "raylib.h"
#include <raymath.h>

class Entity
{
public:
    uint16_t id;
    int grid_x;
    int grid_y;

    Vector3 worldPosition;
    Vector2 gamePosition;
    float z_offset = 0.0f;

    char *name;
    std::vector<std::string> textureMap = {"DIFFUSE", "ALPHA", "NORMAL"};
    std::map<std::string, MaterialMapIndex> materialMap = {
        {"ALPHA", MATERIAL_MAP_ALBEDO},
        {"DIFFUSE", MATERIAL_MAP_DIFFUSE},
        {"NORMAL", MATERIAL_MAP_NORMAL},
    };

    Model model;
    Texture2D texture;
    ModelAnimation *modelAnimations;
    std::map<std::string , int> animationNames ;


    bool render_model = true;
    float model_size = 2.5f;
    bool is_animated = true;
    bool transitioning = false;
    float transDuration = 10.0f;
    float blendingAmount = 0.0f;
    float frameCounter = 0;
    char *blendFrom;
    char *blendTo;
    int animsCount = 0;
    char *currentAnimation= "default";
    unsigned int animIndex = 4;
    unsigned int animCurrentFrame = 0;
    unsigned int animBlendToFrame = 0;


    virtual int load();
    virtual void start();
    virtual void update(float deltaTime);
    virtual void lateUpdate(float deltaTime);
    virtual void draw();
    virtual void end();

    //animation
    void switchAnimation( char *animationName , bool blend);
    void Entity::blendAnimations(ModelAnimation *startAnimation , ModelAnimation *endAnimation , int frameA , int frameB , float blend);
    void playAnimation(float deltaTime);
    
    void loadModel(char *modelNam);
    void Entity::setModelSize(float size);

    float LerpAngle(float a, float b, float t);

    void posInGrid();


    //ai 
     Entity *target;
};

class IFollow {
    public : 
    virtual void followTarget(Entity *target,float detlaTime) = 0;
};


#endif