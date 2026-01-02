#pragma once

#include <string>
#include <map>
#include "Renderer.h"

class SpriteSheet {
public:
    ~SpriteSheet();
    SpriteSheet(
        const std::string filePath,
        Renderer& renderer, 
        int tileCountX,
        int tileCountY,
        int tileSizeX,
        int tileSizeY,
        std::map<std::string,size_t> spriteIndexes
    );
    SDL_Texture* getSprite(const std::string& name);
    SDL_Texture* getRandomSprite(const std::string& partialName);
private:
    int tileCountX;
    int tileCountY;
    int tileSizeX;
    int tileSizeY;
    SDL_Texture* spriteSheet = nullptr;
    std::string filePath;
    std::map<std::string,SDL_Texture*> sprites;
    std::map<std::string,size_t> spriteIndexes;
};
