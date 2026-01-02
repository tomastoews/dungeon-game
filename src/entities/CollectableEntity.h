#pragma once

class CollectableEntity : public Entity {
public:
    CollectableEntity(SDL_Texture* sprite, int gridX, int gridY) : Entity(sprite, gridX, gridY) {}
};
