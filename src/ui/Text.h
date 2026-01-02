#pragma once

#include <SDL2/SDL_ttf.h>
#include "../utils/utils.h"
#include "../core/GameContext.h"

class Text {
public:
    Text() = delete;
    Text(
        GameContext& ctx,
        std::string text, 
        SDL_Color color, 
        int xPos, 
        int yPos,
        int textHeight, 
        std::string fontFilePath
    );
    ~Text();
    void setText(std::string text);
    std::string getText() const;
    void setColor(SDL_Color color);
    SDL_Color getColor() const;
    void setPosition(int x, int y);
    utils::position getPosition() const;
    utils::size getSize() const;
    SDL_Rect getRect() const;
    void render();
private:
    void create();
private:
    GameContext& ctx;
    std::string m_text;
    std::string m_fontFilePath;
    int m_textHeight;
    TTF_Font* m_font = nullptr;
    SDL_Texture* m_imageTexture = nullptr;
    SDL_Rect m_rect;
    SDL_Color m_color;
};
