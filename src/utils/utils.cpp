#include <format>
#include <exception>
#include <print>
#include "utils.h"

size_t utils::coordsToArrayIndex(size_t x, size_t y) {
    const size_t width = Config::TILES_COUNT_X;
    const size_t height = Config::TILES_COUNT_Y;
    
    if (x > width || y > height) {
        throw std::runtime_error(
            std::format("Invalid coords for coordsToArrayIndex: ({}, {})", x, y)
        );
    }

    // i = y * row_width + x
    return y * width + x;
}

utils::size utils::getTextSize(std::string text, std::string fontPath, int _textHeight) {
    int textWidth = 0;
    int textHeight = 0;

    TTF_Font* font = TTF_OpenFont(fontPath.c_str(), _textHeight);
    TTF_SizeUTF8(font, text.c_str(), &textWidth, &textHeight);
    TTF_CloseFont(font);

    return utils::size(textWidth, textHeight);
}

utils::position utils::indexToSpritesheetCoords(
    size_t index,
    size_t tileCountX,
    size_t tileSizeX,
    size_t tileSizeY,
    SDL_Texture* spriteSheet
) {
    int tWidth = 0;
    int tHeight = 0;
    Uint32 tFormat;
    int tAccess;
    SDL_QueryTexture(spriteSheet, &tFormat, &tAccess, &tWidth, &tHeight);

    utils::position pos;
    pos.x = (index % tileCountX) * tileSizeX;
    pos.y = (index / tileCountX) * tileSizeY;

    return pos;
}

SDL_Texture* utils::extractSprite(SDL_Renderer* renderer, SDL_Texture* spriteSheet, SDL_Rect srcRect) {
    int spritesheetWidth = 0;
    int spritesheetHeight = 0;
    Uint32 format;
    int access;
    SDL_QueryTexture(spriteSheet, &format, &access, &spritesheetWidth, &spritesheetHeight);

    SDL_Texture* sprite = SDL_CreateTexture(
        renderer, 
        format, 
        SDL_TEXTUREACCESS_TARGET, 
        srcRect.w, 
        srcRect.h
    );

    SDL_SetTextureBlendMode(sprite, SDL_BLENDMODE_BLEND);

    SDL_Texture* oldTarget = SDL_GetRenderTarget(renderer);

     // Set render target to new texture
    SDL_SetRenderTarget(renderer, sprite);

    /*if (SDL_GetError()) {
        std::printf("Failed to extract texture: %s\n", SDL_GetError());
        exit(1);
    }*/

    // Copy entire texture
    SDL_RenderCopy(renderer, spriteSheet, &srcRect, NULL);

    // Restore old render target
    SDL_SetRenderTarget(renderer, oldTarget);

    return sprite;
}