#include <stdexcept>
#include <format>
#include <SDL2/SDL_image.h>
#include "Renderer.h"
#include "SpriteSheet.h"

SpriteSheet::SpriteSheet(
    const std::string filePath,
    Renderer& renderer, 
    int tileCountX,
    int tileCountY,
    int tileSizeX,
    int tileSizeY,
    std::map<std::string,size_t> spriteIndexes
) {
    this->tileCountX = tileCountX;
    this->tileCountY = tileCountY;
    this->tileSizeX = tileSizeX;
    this->tileSizeY = tileSizeY;
    this->filePath = filePath;
    this->spriteIndexes = spriteIndexes;

    spriteSheet = IMG_LoadTexture(renderer.getSDLRenderer(), filePath.c_str());

    // const char* errMsg = SDL_GetError();
    if (spriteSheet == nullptr) {
        throw std::runtime_error(std::format(
            "Failed to load spritesheet texture file '{}': {}",
            filePath,
            SDL_GetError()
        ));
    }

    for (const auto& spriteIndex : spriteIndexes) {
        std::string id = spriteIndex.first;
        size_t index = spriteIndex.second;
        // Only for Dungeon_Tileset.png!
        if (filePath.find("Dungeon_Tileset.png") != std::string::npos) {
            index = index - 1;
        }
        utils::position posInSpriteSheet = utils::indexToSpritesheetCoords(
            index, 
            tileCountX,
            tileSizeX,
            tileSizeY,
            spriteSheet
        );
        SDL_Rect rect = { posInSpriteSheet.x, posInSpriteSheet.y, tileSizeX, tileSizeY };
        SDL_Texture* texture = utils::extractSprite(renderer.getSDLRenderer(), spriteSheet, rect);
        std::pair<std::string,SDL_Texture*> pair(id, texture);
        sprites.insert(pair);
    }
}

SpriteSheet::~SpriteSheet() {
    SDL_DestroyTexture(spriteSheet);
    for (auto& sprite : sprites) {
        SDL_DestroyTexture(sprite.second);
    }
}

SDL_Texture* SpriteSheet::getSprite(const std::string& spriteID) {
    // TODO: Return a 16x16 "not-found"-sprite if no sprite could be found.
    if (sprites.find(spriteID) == sprites.end()) {
        throw std::runtime_error(
            std::format("Failed to get sprite using key '{}' from spritesheet '{}'", spriteID, filePath)
        );
    }
    return sprites.at(spriteID);
}