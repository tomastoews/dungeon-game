#pragma once

#include "../utils/utils.h"

class Entity {
public:
    Entity() = delete;
    Entity(SDL_Texture* sprite, int gridX, int gridY);
    virtual ~Entity() {}
    const SDL_Rect& getWorldRect() const;
    SDL_Texture* getSprite() const;
    utils::position getGridPosition() const;
    void setSolid(bool solid);
    bool isSolid() const;
    void update();
    void setTileID(std::string tileID) {
        m_tileID = tileID;
    }
    std::string getTileID() const {
        return m_tileID;
    }
private:
    void setPositions(int gridX, int gridY);
protected:
    SDL_Texture* m_sprite; // Reference pointer!
    SDL_Rect m_worldRect;
    utils::position m_gridPosition;
    bool m_isSolid = false;
    std::string m_tileID;
};
