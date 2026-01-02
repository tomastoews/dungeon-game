#include "BaseEntity.h"

Entity::Entity(SDL_Texture* sprite, int gridX, int gridY) {
    m_sprite = sprite;
    m_gridPosition.x = gridX;
    m_gridPosition.y = gridY;
    m_worldRect = {
        .x = gridX * Config::TILE_SIZE,
        .y = gridY * Config::TILE_SIZE,
        .w = Config::TILE_SIZE,
        .h = Config::TILE_SIZE
    };
}

const SDL_Rect& Entity::getWorldRect() const {
    return m_worldRect;
}

SDL_Texture* Entity::getSprite() const {
    return m_sprite;
}

utils::position Entity::getGridPosition() const {
    return m_gridPosition;
}

void Entity::setPositions(int gridX, int gridY) {
    m_gridPosition.x = gridX;
    m_gridPosition.y = gridY;
    m_worldRect.x = gridX * Config::TILE_SIZE;
    m_worldRect.y = gridY * Config::TILE_SIZE;
}

void Entity::setSolid(bool isSolid) {
    m_isSolid = isSolid;
}

bool Entity::isSolid() const {
    return m_isSolid;
}

void Entity::update() {
    
}
