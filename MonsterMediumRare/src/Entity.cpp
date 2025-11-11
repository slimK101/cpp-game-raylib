#include "Entity.h"

int Entity::load()
{

    return 0;
}

void Entity::start()
{
}

void Entity::update(float deltaTime)
{
    worldPosition = {gamePosition.x, 0.0f, gamePosition.y};
    playAnimation(deltaTime);
}

void Entity::draw()
{
    if (render_model)
    {
        DrawModel(model, worldPosition, model_size, WHITE);
    }
}

void Entity::setModelSize(float size){
    model_size = size;
}

void Entity::end()
{
    UnloadModel(model);
    std::cout << "Unloaded model : " << name;
    UnloadTexture(texture);
    std::cout << "Unloaded texture : " << name;
    UnloadModelAnimation(*modelAnimations);
    std::cout << "Unloaded model animations : " << name;
}

void Entity::switchAnimation( char *animationName, bool blend)
{
    
    if (animationNames.find(animationName) == animationNames.end())
        return;
    
    
    if (!transitioning && currentAnimation == animationName)
        return;
    
    
    if (transitioning && blendTo == animationName)
        return;
    
    if (blend)
    {
        
        if (transitioning)
        {
            blendFrom = blendTo;
            animCurrentFrame = animBlendToFrame;
        }
        else
        {
            blendFrom = currentAnimation;
        }
        
        blendTo = animationName;
        transitioning = true;
        blendingAmount = 0.0f;
        animBlendToFrame = 0;  
    }
    else
    {
        
        currentAnimation = animationName;
        animCurrentFrame = 0;
        transitioning = false;
        blendingAmount = 0.0f;
        frameCounter = 0.0f;
    }
}

void Entity::blendAnimations(ModelAnimation *startAnimation, ModelAnimation *endAnimation, int frameA, int frameB, float blend)
{
    if (!startAnimation || !endAnimation) return;
    
    Transform *fromTrans = startAnimation->framePoses[frameA];
    Transform *toTrans = endAnimation->framePoses[frameB];
    
    int boneCount = startAnimation->boneCount;
    
    
    std::vector<Transform> blendedPose(boneCount);
    
    for (int j = 0; j < boneCount; j++) 
    {
        blendedPose[j].translation = Vector3Lerp(fromTrans[j].translation, toTrans[j].translation, blend);
        blendedPose[j].rotation = QuaternionSlerp(fromTrans[j].rotation, toTrans[j].rotation, blend);
        blendedPose[j].scale = Vector3Lerp(fromTrans[j].scale, toTrans[j].scale, blend);
    }
    
    
    Transform *originalPose = startAnimation->framePoses[0];
    startAnimation->framePoses[0] = blendedPose.data();
    
    UpdateModelAnimation(model, *startAnimation, 0);
    
    
    startAnimation->framePoses[0] = originalPose;
}

void Entity::playAnimation(float deltaTime)
{
    if (!transitioning)
    {
        animIndex = animationNames[currentAnimation];
        if (is_animated)
        {
            frameCounter += deltaTime;
            if (frameCounter > 1.0f / 60.0f)
            {
                animCurrentFrame = (animCurrentFrame + 1) % modelAnimations[animIndex].frameCount;
                frameCounter = 0;
            }

            UpdateModelAnimation(model, modelAnimations[animIndex], animCurrentFrame);
        }
    }
    else
    {
        
        blendingAmount += deltaTime / 0.1f;
        
        if (blendingAmount < 1.0f)
        {
            
            frameCounter += deltaTime;
            if (frameCounter > 1.0f / 60.0f)
            {
                
                animCurrentFrame = (animCurrentFrame + 1) % modelAnimations[animationNames[blendFrom]].frameCount;
                
                
                animBlendToFrame = (animBlendToFrame + 1) % modelAnimations[animationNames[blendTo]].frameCount;
                
                frameCounter = 0;
            }
            
            
            blendAnimations(
                &modelAnimations[animationNames[blendFrom]], 
                &modelAnimations[animationNames[blendTo]], 
                animCurrentFrame,  
                animBlendToFrame,  
                blendingAmount     
            );
        }
        else
        {
            
            blendingAmount = 0.0f;
            transitioning = false;
            frameCounter = 0;
            currentAnimation = blendTo;
            animCurrentFrame = animBlendToFrame; 
        }
    }
}

void Entity::lateUpdate(float deltaTime)
{
}

void Entity::loadModel(char *modelName)
{
    this->name = modelName;
    std::string modelPath = "../../Assets/Entities/Models/" + std::string(this->name) + ".glb";
    model = LoadModel(modelPath.c_str());
    std::string texturePath = "";

    for (int i = 0; i < textureMap.size(); i++)
    {
        texturePath = "../../Assets/Entities/Textures/" + std::string(this->name) + "/" + std::string(this->name) + "_" + textureMap[i] + ".png";
        texture = LoadTexture(texturePath.c_str());
        model.materials[0].maps[materialMap[textureMap[i]]].texture = texture;
    }

    modelAnimations = LoadModelAnimations(modelPath.c_str(), &animsCount);

    
    for (int i = 0; i < animsCount; i++)
    {
        animationNames[modelAnimations[i].name] = i;
    }
}

void Entity::posInGrid()
{
    gamePosition.x = grid_x * 2.0f;
    gamePosition.y = grid_y * 2.0f;

    worldPosition = {gamePosition.x, z_offset, gamePosition.y};
}

float Entity::LerpAngle(float a, float b, float t)
{
    const float twoPi = PI * 2;
    float delta = b - a;
    delta = Wrap(delta, 0, twoPi);
    if (delta > PI)
    {
        delta -= twoPi;
    }
    return a + delta * t;
}