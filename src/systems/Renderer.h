#pragma once

#include <string>
#include <SDL2/SDL.h>
#include "../entities/Entity.h"

class Renderer {
public:
    Renderer(SDL_Renderer* r) : renderer(r) {}
    SDL_Renderer* getSDLRenderer();
    SDL_Texture* createTextureFromSurface(SDL_Surface* surface);
    void drawSprite(SDL_Texture* sprite, const SDL_Rect& rect);
    void drawEntity(Entity* entity);
    void drawText(SDL_Texture* texture, SDL_Rect rect);
    void drawRectangle(SDL_Rect* rect, SDL_Color color);
    void drawFilledRectangle(SDL_Rect* rect, SDL_Color color);
    Renderer* operator*() { return this; }
private:
    SDL_Renderer* renderer = nullptr;
};
