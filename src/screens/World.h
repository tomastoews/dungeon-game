#pragma once

#include <memory>
#include <format>
#include <stdexcept>
#include <string>
#include <vector>
#include "../core/GameContext.h"
#include "../systems/Renderer.h"
#include "../systems/Inventory.h"
#include "../ui/Text.h"
#include "../entities/Entity.h"
#include "../entities/Entity.h"
#include "../gameplay/Level.h"
#include "../ui/MessageBox.h"
#include "../ui/HUD.h"
#include "../gameplay/Player.h"

enum MovementDirection {
    UP, DOWN, RIGHT, LEFT
};

class World {
public:
    World();
    ~World();
    void init(GameContext &ctx);
    void update();
    void handleEvents(GameContext& ctx, SDL_Event &event);
    void render(GameContext &ctx);
    void setLevel(GameContext& ctx, Level* level);
    void movePlayer(GameContext& ctx, size_t otherEntityIndex, MovementDirection direction);
    void interactWithCurrentTile(GameContext& ctx);
private:
    std::vector<size_t> collectableEntitiesRemoveList;
    Level* level = nullptr;
    MessageBox* messageBox = nullptr;
    std::vector<std::unique_ptr<Text>> labels;
};
