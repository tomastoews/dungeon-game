#pragma once

#include "../core/GameContext.h"
#include "../utils/utils.h"

class Player {
public:
    Player();
    ~Player();
    void init(GameContext& ctx);
    void handleEvents(GameContext& ctx, SDL_Event& event);
    void update();
    void render(GameContext& ctx);
    utils::position getGridPosition();
    void setPosition(int gridX, int gridY);
    void moveUp();
    void moveDown();
    void moveLeft();
    void moveRight();
private:
    SDL_Texture* activeSprite = nullptr;
    SDL_Texture* playerFrontSprite = nullptr;
    SDL_Texture* playerBackSprite = nullptr;
    SDL_Texture* playerLeftSprite = nullptr;
    SDL_Texture* playerRightSprite = nullptr;
    utils::position m_gridPosition;
    utils::position m_worldPosition;
    utils::size m_size;
};
