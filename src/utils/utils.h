#pragma once

#include <string>
#include "SDL2/SDL.h"
#include "SDL2/SDL_ttf.h"
#include "../core/config.h"

namespace utils {

    struct size {
        size() : width(0), height(0) {}
        size(int width, int height) : width(width), height(height) {}
        int width;
        int height;
    };

    struct position {
        position() : x(0), y(0) {}
        position(int x, int y) : x(x), y(y) {}
        int x;
        int y;
    };

    size_t coordsToArrayIndex(size_t x, size_t y);

    utils::position indexToSpritesheetCoords(
        size_t index,
        size_t spriteCountX,
        size_t tileSizeX,
        size_t tileSizeY,
        SDL_Texture* spriteSheet
    );

    utils::size getTextSize(std::string text, std::string fontPath, int _textHeight);

    SDL_Texture* extractSprite(SDL_Renderer* renderer, SDL_Texture* spriteSheet, SDL_Rect srcRect);

}
