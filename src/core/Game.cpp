#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include "../utils/utils.h"
#include "GameContext.h"
#include "../systems/ResourceManager.h"
#include "../systems/Inventory.h"
#include "../screens/MainMenu.h"
#include "../screens/Help.h"
#include "../screens/World.h"
#include "../screens/LevelSelector.h"
#include "../gameplay/Player.h"
#include "Game.h"

Game::Game() {
    init();
}

Game::~Game() {
    shutdown();
}

void Game::init() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        throw std::runtime_error(std::format("SDL_Init() failed: {}", SDL_GetError()));
        exit(1);
    }
    if (TTF_Init() != 0) {
        throw std::runtime_error(std::format("TTF_Init() failed: {}", SDL_GetError()));
        exit(1);
    }
    window = SDL_CreateWindow(
        "Dungeon Game", 
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 
        Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT, 
        SDL_WINDOW_SHOWN
    );

    // For font rendering
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
    sdlRenderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    // To enable alpha blending (transparency) with RenderDraw functions.
    // https://wiki.libsdl.org/SDL2/SDL_SetRenderDrawBlendMode
    SDL_SetRenderDrawBlendMode(sdlRenderer, SDL_BLENDMODE_BLEND);
}

void Game::shutdown() {
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(sdlRenderer);
    SDL_Quit();
}

void Game::handleEvents(GameContext& ctx) {
    SDL_Event event;
    while(SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            running = false;
            break;
        }
        switch(displayState) {
            case DisplayState::MAIN_MENU:
                ctx.mainMenu.handleEvents(ctx, event);
                break;
            case DisplayState::HELP:
                ctx.help.handleEvents(ctx, event);
                break;
            case DisplayState::LEVEL_SELECTOR:
                ctx.levelSelector.handleEvents(ctx, event);
                break;
            case DisplayState::WORLD:
                ctx.world.handleEvents(ctx, event);
                ctx.player.handleEvents(ctx, event);
                ctx.hud.handleEvents(ctx, event);
                break;
        }
    }
}

void Game::update(GameContext& ctx) {
    switch(displayState) {
        case DisplayState::MAIN_MENU:
            ctx.mainMenu.update();
            break;
        case DisplayState::HELP:
            ctx.help.update();
            break;
        case DisplayState::LEVEL_SELECTOR:
            ctx.levelSelector.update();
            break;
        case DisplayState::WORLD:
            ctx.world.update();
            ctx.player.update();
            ctx.hud.update(ctx);
            break;
    }
}

void Game::render(GameContext& ctx) {
    SDL_RenderClear(sdlRenderer);
    switch(displayState) {
        case DisplayState::MAIN_MENU:
            ctx.mainMenu.render(ctx);
            break;
        case DisplayState::HELP:
            ctx.help.render(ctx);
            break;
        case DisplayState::LEVEL_SELECTOR:
            ctx.levelSelector.render(ctx);
            break;
        case DisplayState::WORLD:
            ctx.world.render(ctx);
            ctx.player.render(ctx);
            ctx.hud.render(ctx);
            break;
    }
    SDL_SetRenderDrawColor(sdlRenderer, 0, 0, 0, 255);
    SDL_RenderPresent(sdlRenderer);
}

Uint32 Game::timeLeft(size_t nextTime) {
    Uint32 now;
    now = SDL_GetTicks();
    return (nextTime <= now) ? 0 : (nextTime - now);
}

Uint32 Game::delay(Uint32 nextTime) {
    SDL_Delay(timeLeft(nextTime));
    nextTime += Config::TICK_INTERVAL;
    return nextTime;
}

void Game::run() {
    Renderer renderer(sdlRenderer);
    ResourceManager resourceManager(renderer);
    MainMenu mainMenu;
    Help help;
    World world;
    LevelSelector levelSelector;
    Inventory inventory;
    HUD hud;
    Player player;
    
    std::function<void(DisplayState display)> setDisplayFuntion = [this] (DisplayState display) {
        this->previousDisplayState = this->displayState;
        this->displayState = display;
    };
    std::function<DisplayState()> getPreviousDisplayFunction = [this] () {
        return this->previousDisplayState;
    };
    std::function<void()> exitGameFunction = [this] () {
        this->running = false;
    };
    
    GameContext context(
        renderer,
        world,
        mainMenu,
        help,
        levelSelector,
        inventory,
        hud,
        player,
        resourceManager,
        setDisplayFuntion,
        getPreviousDisplayFunction,
        exitGameFunction
    );

    mainMenu.init(context);
    help.init(context);
    world.init(context);
    levelSelector.init(context);
    inventory.init(context);
    hud.init(context);
    player.init(context);

    size_t nextTime = SDL_GetTicks() + Config::TICK_INTERVAL;

    while (running) {
        handleEvents(context);
        update(context);
        render(context);
        nextTime = delay(nextTime);
    }
}
