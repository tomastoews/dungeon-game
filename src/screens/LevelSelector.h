#pragma once

#include <filesystem>
#include <memory>
#include <vector>
#include <format>
#include "../core/GameContext.h"
#include "../core/config.h"
#include "../utils/utils.h"
#include "../ui/Text.h"

struct LevelEntry {
    std::unique_ptr<Text> titleText;
    SDL_Rect boxRect;
    SDL_Color backgroundColor;
    SDL_Color borderColor;
    std::string levelFolder;
};

class LevelSelector {
public:
    LevelSelector();
    ~LevelSelector();
    void init(GameContext& ctx);
    void createLevelEntries(GameContext& ctx, std::vector<std::string>& levelFolders);
    void handleEvents(GameContext& ctx, SDL_Event &event);
    void update();
    void render(GameContext &ctx);
private:
    void selectLevelEntry(int newIndex);
private:
    SDL_Rect containerRect;
    SDL_Color black = { 0, 0, 0, 255 };
    SDL_Color white = { 255, 255, 255, 255 };
    std::unique_ptr<Text> logoText;
    std::unique_ptr<Text> titleText;
    std::vector<LevelEntry> levels;
    const size_t boxPadding = 30;
    const size_t levelCountX = 4;
    const size_t levelCountY = 2;
    const utils::size levelItemSize = { 200, 200 };
    size_t selectedIndex = 0;
};
