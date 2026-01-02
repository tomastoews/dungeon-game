#pragma once

#include <functional>
#include "DisplayState.h"
#include "../systems/Renderer.h"
#include "../systems/ResourceManager.h"

class MainMenu;
class Help;
class LevelSelector;
class World;
class Inventory;
class HUD;
class Player;

struct GameContext {
    Renderer& renderer;
    World& world;
    MainMenu& mainMenu;
    Help& help;
    LevelSelector& levelSelector;
    Inventory& inventory;
    HUD& hud;
    Player& player;
    ResourceManager& resourceManager;
    std::function<void(DisplayState display)>& setDisplay;
    std::function<DisplayState()>& getPreviousDisplay;
    std::function<void()>& exitGame;
    bool debugMode = false;
    bool isLevelLoaded = false;
};
