#include <iostream>
#include <raylib.h>

#include "Game.h"
#include "Camera.h"
#include "Player.h"
#include "MonsterEnemy.h"

class myGame : public Game
{
public:
    Camera3D *mainCamera;
    CameraEntity mainCameraObject;
    Player playerObject;
    MonsterEnemy enemy;
    Model plane;
    Texture2D planeTexture;

    myGame()
    {
        playerObject = Player();
        enemy = MonsterEnemy();
        enemy.target = &playerObject;
        enemy.setModelSize(4);
        mainCameraObject = CameraEntity(playerObject.gamePosition, false);
        mainCamera = &(mainCameraObject.camera);
        playerObject.cameraRef = mainCamera;
        currentScene.addEntity(&mainCameraObject);
        currentScene.addEntity(&playerObject);
        currentScene.addEntity(&enemy);

        
    }
    int load() override
    {
        //plane = LoadModelFromMesh(GenMeshPlane(currentScene.gridWidth * 2.0f, currentScene.gridHeight * 2.0f, 1, 1));
        plane = LoadModelFromMesh(GenMeshPlane(10,10, 1, 1));
        planeTexture = LoadTexture("../../Assets/Textures/plane.png");
        SetTextureWrap(planeTexture, TEXTURE_WRAP_REPEAT);

        SetTextureFilter(planeTexture, TEXTURE_FILTER_BILINEAR);
        plane.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = planeTexture;
        Mesh *mesh = &plane.meshes[0];
        for (int i = 0; i < mesh->vertexCount * 2; i += 2)
        {
            mesh->texcoords[i] *= 4.0f;     // U coordinate scale
            mesh->texcoords[i + 1] *= 4.0f; // V coordinate scale
        }

        // Upload updated mesh to the GPU
        UploadMesh(mesh, false);
        
        for (auto entity : currentScene.entities)
        {
            entity.second->load();
        }
        return 0;
    }

    void start() override
    {

        std::cout << "Current Scene : " << this->currentScene.sceneName << "\n";
        std::cout << playerObject.name;

        //
        for (auto entity : currentScene.entities)
        {
            entity.second->start();
        }
    }

    void update(float deltaTime) override
    {

        for (auto entity : currentScene.entities)
        {
            entity.second->update(deltaTime);
        }

        for (auto entity : currentScene.entities)
        {
            entity.second->lateUpdate(deltaTime);
        }
    }

    void drawGfx() override
    {
        BeginMode3D(*mainCamera);
        DrawGrid(currentScene.gridHeight / 2.0f, 2.0f);
        DrawModel(plane, {0.0f, -2, 0.0f}, 1.0f, WHITE);
        // DrawPlane({0.0f , -1.0f , 0.0f }, {currentScene.gridWidth * 2.0f , currentScene.gridHeight * 2.0f }, RED);
        for (auto entity : currentScene.entities)
        {
            entity.second->draw();
        }

        EndMode3D();
    }
    
    void end() override{
        Game::end();
        for (auto entity : currentScene.entities)
        {
            entity.second->end();
        }
    }
};

int main()
{
    auto mygame = myGame();
    mygame.setupWindow(1080, 720, "Monster Medium Rare");
    mygame.run();
    return 0;
}
