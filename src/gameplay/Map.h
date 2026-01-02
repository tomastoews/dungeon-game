#pragma once

#include <string>
#include "../utils/utils.h"

struct CMap {
    std::string name;
    utils::position playerStartPosition = { 0, 0 };
    utils::position playerCurrentPosition = { 0, 0 };
    std::vector<GroundEntity*> groundLayer;
    std::vector<InteractableEntity*> interactableItemsLayer;
    std::vector<CollectableEntity*> collectableItemsLayer;
    ~CMap() {
        for (auto* entity : groundLayer) delete entity;
        for (auto* entity : interactableItemsLayer) delete entity;
        for (auto* entity : collectableItemsLayer) delete entity;
        groundLayer.clear();
        interactableItemsLayer.clear();
        collectableItemsLayer.clear();
        std::printf("Map deleted\n");
    }
};
