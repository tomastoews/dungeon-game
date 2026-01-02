#include "Help.h"

Help::Help() {

}

Help::~Help() {

}

void Help::init(GameContext& ctx) {
    const size_t windowWidth = Config::WINDOW_WIDTH;
    const size_t windowHeight = Config::WINDOW_HEIGHT;

    titleText = std::make_unique<Text>(
        ctx, 
        "Help", 
        white, 
        50,
        50,
        40,
        ctx.resourceManager.getFontPath("PrimaryFont")
    );

    int containerPaddingX = 400;
    int containerPaddingY = 200;
    int entryYGap = 25;
    int entryTextHeight = 30;
    std::string fontPath = ctx.resourceManager.getFontPath("PrimaryFont");
        
    container = {
        .x = containerPaddingX,
        .y = containerPaddingY,
        .w = (int)windowWidth - (containerPaddingX * 2),
        .h = (int)windowHeight - (containerPaddingY * 2)
    };

    std::vector<InfoEntryBaseData> entries = {
        { "Open Main Menu", "ESCAPE" },
        { "Open level selector", "F1" },
        { "Toggle Debug Mode", "F2" }
    };

    for (int i = 0; i < entries.size(); i++) {
        InfoEntryBaseData& entry = entries.at(i);
        int infoTextX = container.x;
        int infoTextY = container.y + ((entryTextHeight + entryYGap) * i);
        utils::size keyTextSize = utils::getTextSize(entry.keyText, fontPath, entryTextHeight);
        int keyTextX = (container.x + container.w) - keyTextSize.width;
        int keyTextY = infoTextY;
        std::unique_ptr<Text> infoText = std::make_unique<Text>(
            ctx, 
            entry.infoText, 
            white, 
            infoTextX,
            infoTextY,
            entryTextHeight,
            fontPath
        );
        std::unique_ptr<Text> keyText = std::make_unique<Text>(
            ctx, 
            entry.keyText, 
            white, 
            keyTextX,
            keyTextY,
            entryTextHeight,
            fontPath
        );
        infoEntries.emplace_back(InfoEntry(
            std::move(infoText), 
            std::move(keyText)
        ));
    }
}

void Help::handleEvents(GameContext& ctx, SDL_Event &event) {
    if (event.type == SDL_KEYDOWN) {
        if (event.key.keysym.sym == SDLK_ESCAPE) {
            ctx.setDisplay(DisplayState::MAIN_MENU);
        }
    }
}

void Help::update() {

}

void Help::render(GameContext &ctx) {
    titleText->render();
    for (InfoEntry& entry : infoEntries) {
        entry.infoText->render();
        entry.keyText->render();
    }
}
