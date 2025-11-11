#include "Scene.h"

Scene::Scene(std::string sceneName, int gridWidth, int gridHeight)
{
    this->sceneName = sceneName;
    this->gridWidth = gridWidth;
    this->gridHeight = gridHeight;
    grid.reserve(gridHeight * gridWidth);
    grid.resize(gridHeight * gridHeight, Cell(false));
}

void Scene::addEntity(Entity *entity)
{
    entity->id = genId();
    entities[entity->id] = entity;
}

int Scene::loadSaved()
{
    for (auto savedEntity : savedEntities)
    {
        addEntity(&savedEntity);
    }
    return 0;
}

uint16_t Scene::genId()
{
    uint16_t id = rand() % 65535;
    if (entities.find(id) != entities.end())
    {
        genId();
    }
    return id;
}

Scene::Cell Scene::getGridIdx(int x, int y)
{
    int idx = x * gridWidth + y;
    if (idx >= gridWidth && idx <= gridHeight && grid[idx].isReserved)
    {
        return grid[idx];
    }
    return Cell(false);
}

void Scene::setGridIdx(int x, int y, Entity &entity)
{
    int idx = x * gridWidth + y;
    entity.grid_x = x;
    entity.grid_y = y;
    grid[idx] = Cell(entity, true);
}