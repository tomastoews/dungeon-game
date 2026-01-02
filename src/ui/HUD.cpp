#include "HUD.h"

HUD::HUD() {

}

HUD::~HUD() {

}

void HUD::init(GameContext& ctx) {
    int hudWidth = 100;
    int hudHeight = 100;
    int padding = 15;
    int xGap = 10;
    int yGap = 20;
    int iconSize = 30;
    std::string fontPath = ctx.resourceManager.getFontPath("PrimaryFont");

    hudRect = {
        .x = Config::WINDOW_WIDTH - (hudWidth + padding),
        .y = padding,
        .w = hudWidth, 
        .h = hudHeight
    };

    // Coin 
    coinRect = {
        .x = hudRect.x + padding,
        .y = hudRect.y + padding,
        .w = iconSize,
        .h = iconSize
    };

    coinCountText = std::make_unique<Text>(
        ctx,
        "0",
        white,
        coinRect.x + coinRect.w + xGap,
        coinRect.y + yGap,
        20,
        fontPath
    );

    SDL_Rect coinTextRect = coinCountText->getRect();

    coinCountText->setPosition(
        coinTextRect.x,
        (coinRect.y + coinRect.h) - coinTextRect.h
    );

    // Key

    keyRect = {
        .x = hudRect.x + padding,
        .y = hudRect.y + coinRect.y + yGap,
        .w = iconSize,
        .h = iconSize
    };

    keyCountText = std::make_unique<Text>(
        ctx,
        "0",
        white,
        keyRect.x + keyRect.w + xGap,
        keyRect.y + yGap,
        20,
        fontPath
    );

    SDL_Rect keyTextRect = keyCountText->getRect();

    keyCountText->setPosition(
        keyTextRect.x,
        (keyRect.y + keyRect.h) - keyTextRect.h
    );

    coinTexture = ctx.resourceManager.getSpriteSheet("Dungeon_Tileset")->getSprite("Coin");
    keyTexture = ctx.resourceManager.getSpriteSheet("Dungeon_Tileset")->getSprite("GoldenKey");

    // Debug Text
    std::string debugTextStr = "Debug Mode";
    int debugTextHeight = 15;
    int debugTextPadding = 10;
    utils::size debugTextSize = utils::getTextSize(debugTextStr, fontPath, debugTextHeight);

    debugRect = {
        .x = hudRect.x - (debugTextSize.width + (debugTextPadding * 2) + 10),
        .y = hudRect.y,
        .w = debugTextSize.width + (debugTextPadding * 2),
        .h = debugTextSize.height + (debugTextPadding * 2)
    };

    debugText = std::make_unique<Text>(
        ctx,
        debugTextStr,
        red,
        debugRect.x + debugTextPadding,
        debugRect.y + debugTextPadding,
        debugTextHeight,
        fontPath
    );
}

void HUD::reset() {
    setCoinCount(0);
    setKeyCount(0);    
}

void HUD::setCoinCount(int count) {
    coinCount = count;
    coinCountText->setText(std::to_string(count));
}

void HUD::setKeyCount(int count) {
    keyCount = count;
    keyCountText->setText(std::to_string(count));
}

void HUD::handleEvents(GameContext& ctx, SDL_Event &event) {

}

void HUD::update(GameContext& ctx) {
    int inventoryCoints = ctx.inventory.getCoinCount();
    int inventoryKeys = ctx.inventory.getKeyCount();
    if (inventoryCoints != coinCount) {
        setCoinCount(inventoryCoints);
    }
    if (inventoryKeys != keyCount) {
        setKeyCount(inventoryKeys);
    }
}

void HUD::render(GameContext &ctx) {
    ctx.renderer.drawFilledRectangle(&hudRect, background);

    SDL_Rect coinTextRect = coinCountText->getRect();
    SDL_Rect keyTextRect = keyCountText->getRect();
    
    ctx.renderer.drawSprite(coinTexture, coinRect);
    ctx.renderer.drawSprite(keyTexture, keyRect);

    coinCountText->render();
    keyCountText->render();

    if (ctx.debugMode) {
        ctx.renderer.drawFilledRectangle(&debugRect, background);
        debugText->render();
    }

    // ctx.renderer.drawRectangle(&coinRect, red);
    // ctx.renderer.drawRectangle(&keyRect, red);
    // ctx.renderer.drawRectangle(&coinTextRect, red);
    // ctx.renderer.drawRectangle(&keyTextRect, red);
}
