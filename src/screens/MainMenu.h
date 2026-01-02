#pragma once

#include <memory>
#include <vector>
#include <format>
#include <functional>
#include "../core/config.h"
#include "../utils/utils.h"
#include "../ui/Text.h"
#include "../core/GameContext.h"

enum class EntryState {
    Disabled = 0,
    Enabled
    // Hidden
};

struct MenuEntry;

struct MenuEntryBaseData {
    std::string text;
    EntryState state;
    std::function<void(MenuEntry&)> onClick;
};

struct MenuEntry {
    EntryState state;
    SDL_Rect boxRect;
    SDL_Color backgroundColor;
    std::unique_ptr<Text> text;
    std::function<void(MenuEntry&)> onClick;
};

class MainMenu {
public:
    MainMenu();
    ~MainMenu();
    void init(GameContext& ctx);
    void enableResumeEntry(bool value);
    void handleEvents(GameContext& ctx, SDL_Event &event);
    void update();
    void render(GameContext &ctx);
private:
    void selectMenuEntry(int newIndex);
private:
    SDL_Color black = { 0, 0, 0, 255 };
    SDL_Color gray = { 100, 100, 100, 255 };
    SDL_Color white = { 255, 255, 255, 255 };
    std::unique_ptr<Text> logoText1;
    std::unique_ptr<Text> logoText2;
    std::vector<MenuEntry> menuEntries;
    size_t selectedIndex = 0;
    bool isLevelLoaded = false;
};
