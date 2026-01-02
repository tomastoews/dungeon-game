#include "MessageBox.h"

MessageBox::MessageBox(GameContext& ctx, std::string text) {
    int textHeight = 20;
    // TODO: Break a long text into multiple text rows
    boxRect = SDL_Rect{
        .x = 20,
        .y = 20,
        .w = 200,
        .h = 100
    };
    textElement = new Text(
        ctx,
        text, 
        black, 
        boxRect.x+10, 
        boxRect.y+10,
        textHeight, 
        ctx.resourceManager.getFontPath("PrimaryFont")
    );
    SDL_Rect textRect = textElement->getRect();
    boxRect.w = textRect.w + 20;
    boxRect.h = textRect.h + 20;
}

MessageBox::~MessageBox() {
    delete textElement;
}

void MessageBox::draw(GameContext& ctx) {
    ctx.renderer.drawFilledRectangle(&boxRect, white);
    ctx.renderer.drawRectangle(&boxRect, black);
    textElement->render();
}
