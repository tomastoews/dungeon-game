#pragma once

class GroundEntity : public Entity {
public:
    GroundEntity(SDL_Texture* sprite, int gridX, int gridY) : Entity(sprite, gridX, gridY) {}
};
