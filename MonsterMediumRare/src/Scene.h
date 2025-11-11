#ifndef SCENE_H
#define SCENE_H

#include <iostream>
#include "Entity.h"
#include <unordered_map>
#include <vector>
#include <cstdlib>

class Scene
{

    struct Cell
    {
        Entity entity;
        bool isReserved;
        Cell(bool res)
        {
            isReserved = res;
        };

        Cell(Entity entity, bool res)
        {
            entity = entity;
            isReserved = res;
        }
    };

public:
    int gridWidth;
    int gridHeight;
    std::vector<Cell> grid;
    std::string sceneName;
    std::vector<Entity> savedEntities;
    std::unordered_map<uint16_t, Entity *> entities;

    Scene(std::string sceneName, int gridWidth, int gridHeight);
    void addEntity(Entity *entity);
    int loadSaved();
    uint16_t genId();

    Cell getGridIdx(int x, int y);
    void setGridIdx(int x, int y, Entity &entity);
};

#endif