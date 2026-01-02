#include "Player.h"

Player::Player() {
    
}

Player::~Player() {

}

void Player::init(GameContext& ctx) {
    m_size = utils::size(Config::TILE_SIZE, Config::TILE_SIZE);
    playerFrontSprite = ctx.resourceManager.getSpriteSheet("Player_Tileset")->getSprite("PlayerFront");
    playerBackSprite = ctx.resourceManager.getSpriteSheet("Player_Tileset")->getSprite("PlayerBack");
    playerLeftSprite = ctx.resourceManager.getSpriteSheet("Player_Tileset")->getSprite("PlayerLeft");
    playerRightSprite = ctx.resourceManager.getSpriteSheet("Player_Tileset")->getSprite("PlayerRight");
    activeSprite = playerFrontSprite;
}

void Player::setPosition(int gridX, int gridY) {
    m_gridPosition.x = gridX;
    m_gridPosition.y = gridY;
    m_worldPosition.x = gridX * Config::TILE_SIZE;
    m_worldPosition.y = gridY * Config::TILE_SIZE;
}

utils::position Player::getGridPosition() {
    return m_gridPosition;
}

void Player::moveUp() {
    setPosition(m_gridPosition.x, m_gridPosition.y-1);
    activeSprite = playerBackSprite;
}

void Player::moveDown() {
    setPosition(m_gridPosition.x, m_gridPosition.y+1);
    activeSprite = playerFrontSprite;
}

void Player::moveLeft() {
    setPosition(m_gridPosition.x-1, m_gridPosition.y);
    activeSprite = playerLeftSprite;
}

void Player::moveRight() {
    setPosition(m_gridPosition.x+1, m_gridPosition.y);
    activeSprite = playerRightSprite;
}

void Player::handleEvents(GameContext& ctx, SDL_Event& event) {

}

void Player::update() {

}

void Player::render(GameContext& ctx) {
    SDL_Rect playerRect = {
        .x = m_worldPosition.x, 
        .y = m_worldPosition.y,
        .w = Config::TILE_SIZE,
        .h = Config::TILE_SIZE
    };
    ctx.renderer.drawSprite(activeSprite, playerRect);
}
