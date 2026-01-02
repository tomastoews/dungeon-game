#pragma once

#include "../core/GameContext.h"
#include "../ui/Text.h"

class MessageBox {
public:
    MessageBox(GameContext& ctx, std::string text);
    ~MessageBox();
    void draw(GameContext& ctx);
private:
    SDL_Color black = {0,0,0,255};
    SDL_Color white = {255,255,255,255};
    SDL_Rect boxRect;
    Text* textElement = nullptr;
};
