#include <string>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "../utils/utils.h"
#include "Renderer.h"

SDL_Renderer* Renderer::getSDLRenderer() {
    return renderer;
}

SDL_Texture* Renderer::createTextureFromSurface(SDL_Surface* surface) {
    return SDL_CreateTextureFromSurface(renderer, surface);
}

void Renderer::drawSprite(SDL_Texture* sprite, const SDL_Rect& rect) {
    SDL_RenderCopy(
        renderer,
        sprite,
        NULL,
        &rect
    ); 
}

void Renderer::drawEntity(Entity* entity) {
    SDL_RenderCopy(
        renderer,
        entity->getSprite(), 
        NULL, 
        &(entity->getWorldRect())
    ); 
}

void Renderer::drawText(SDL_Texture* texture, SDL_Rect rect) {
    SDL_RenderCopy(
        renderer, 
        texture, 
        NULL,
        &rect
    );
}

void Renderer::drawRectangle(SDL_Rect* rect, SDL_Color color) {
    SDL_SetRenderDrawColor(
        renderer, 
        color.r, color.g, color.b, color.a
    );
    SDL_RenderDrawRect(renderer, rect);
}

void Renderer::drawFilledRectangle(SDL_Rect* rect, SDL_Color color) {
    SDL_SetRenderDrawColor(
        renderer, 
        color.r, color.g, color.b, color.a
    );
    SDL_RenderFillRect(renderer, rect);
}