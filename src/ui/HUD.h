#pragma once

#include <memory>
#include <SDL2/SDL.h>
#include "../core/GameContext.h"
#include "../core/config.h"
#include "../systems/Inventory.h"
#include "../utils/utils.h"
#include "../ui/Text.h"

class HUD {
public:
    HUD();
    ~HUD();
    void init(GameContext& ctx);
    void reset();
    void handleEvents(GameContext& ctx, SDL_Event &event);
    void update(GameContext& ctx);
    void render(GameContext &ctx);
private:
    void setCoinCount(int count);
    void setKeyCount(int count);
private:
    int coinCount = 0;
    int keyCount = 0;
    SDL_Rect hudRect;
    SDL_Rect coinRect;
    SDL_Rect keyRect;
    SDL_Rect debugRect;
    std::unique_ptr<Text> coinCountText;
    std::unique_ptr<Text> keyCountText;
    std::unique_ptr<Text> debugText;
    SDL_Texture* coinTexture = nullptr;
    SDL_Texture* keyTexture = nullptr;
    SDL_Color background = { 0, 0, 0, 200 };
    SDL_Color white = { 255, 255, 255, 255 };
    SDL_Color red = { 255, 0, 0, 255 };
};
