#include "Text.h"

Text::Text(
    GameContext& ctx, 
    std::string text, 
    SDL_Color color, 
    int xPos, 
    int yPos,
    int textHeight,
    std::string fontFilePath
) : ctx(ctx) 
{
    m_text = text;
    m_fontFilePath = fontFilePath;
    m_textHeight = textHeight;
    m_color = color;
    m_rect.x = xPos;
    m_rect.y = yPos;
    m_font = TTF_OpenFont(m_fontFilePath.c_str(), m_textHeight);
    create();
}

Text::~Text() {
    SDL_DestroyTexture(m_imageTexture);
    TTF_CloseFont(m_font);
}

void Text::setText(std::string text) {
    m_text = text;
    create();
}

std::string Text::getText() const {
    return m_text;
}

void Text::setColor(SDL_Color color) {
    m_color = color;
    create();
}

SDL_Color Text::getColor() const {
    return m_color;
}

void Text::setPosition(int x, int y) {
    m_rect.x = x;
    m_rect.y = y;
}

utils::position Text::getPosition() const {
    return utils::position(m_rect.x, m_rect.y);
};

utils::size Text::getSize() const {
    return utils::size(m_rect.w, m_rect.h);
}

SDL_Rect Text::getRect() const {
    return m_rect;
}

void Text::render() {
    ctx.renderer.drawText(m_imageTexture, m_rect);
}

void Text::create() {
    SDL_Surface* surface = TTF_RenderUTF8_Blended(m_font, m_text.c_str(), m_color);
    if (m_imageTexture) SDL_DestroyTexture(m_imageTexture);
    m_imageTexture = ctx.renderer.createTextureFromSurface(surface);
    m_rect.w = surface->w;
    m_rect.h = surface->h;
    SDL_FreeSurface(surface);
}
