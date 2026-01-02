#pragma once

#include <SDL2/SDL.h>
#include "../../core/GameContext.h"
#include "../../systems/Inventory.h"

class InventoryModal {
public:
    InventoryModal();
    ~InventoryModal();
    void init(GameContext& ctx);
    void handleEvents(GameContext& ctx, SDL_Event &event);
    void update();
    void render(GameContext& ctx);
};
