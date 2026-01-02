#pragma once

#include <string>
#include <map>
#include "Renderer.h"
#include "SpriteSheet.h"

class ResourceManager {
public:
    ResourceManager(Renderer& renderer);
    ~ResourceManager();
    SpriteSheet* getSpriteSheet(const std::string name);
    std::string getFontPath(std::string fontKey);
private:
    std::map<std::string, SpriteSheet*> spriteSheets;
    std::map<std::string, std::string> fonts;
};
