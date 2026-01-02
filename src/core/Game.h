#pragma once

#include "DisplayState.h"
#include "GameContext.h"
#include "config.h"

class Game {
public:
    Game();
    ~Game();
    void handleEvents(GameContext& ctx);
    void update(GameContext& ctx);
    void render(GameContext& ctx);
    Uint32 timeLeft(size_t nextTime);
    Uint32 delay(Uint32 nextTime);
    void run();
private:
    void init();
    void shutdown();
private:
    bool running = true;
    SDL_Window* window = nullptr;
    SDL_Renderer* sdlRenderer = nullptr;
    DisplayState displayState = DisplayState::MAIN_MENU;
    DisplayState previousDisplayState = DisplayState::MAIN_MENU;
};
