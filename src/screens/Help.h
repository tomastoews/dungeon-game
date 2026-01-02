#pragma once

#include <SDL2/SDL.h>
#include <memory>
#include <vector>
#include "../core/config.h"
#include "../utils/utils.h"
#include "../ui/Text.h"
#include "../core/GameContext.h"

struct InfoEntryBaseData {
    std::string infoText;
    std::string keyText;
};

struct InfoEntry {
    std::unique_ptr<Text> infoText;
    std::unique_ptr<Text> keyText;
};

class Help {
public:
    Help();
    ~Help();
    void init(GameContext& ctx);
    void handleEvents(GameContext& ctx, SDL_Event &event);
    void update();
    void render(GameContext &ctx);
private:
    SDL_Rect container;
    SDL_Color white = { 255, 255, 255, 255 };
    std::unique_ptr<Text> titleText;
    std::vector<InfoEntry> infoEntries;
};
