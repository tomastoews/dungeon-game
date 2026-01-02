#include <iostream>
#include <print>
#include <string>
#include <cmath>
#include "../utils/utils.h"
#include "../systems/LevelLoader.h"
#include "World.h"

World::World() {

}

World::~World() {
    if (level) {
        delete level;
    }
    labels.clear();
}

void World::init(GameContext &ctx) {

}

void World::setLevel(GameContext& ctx, Level* newLevel) {
    if (level) {
        delete this->level;
    }
    this->level = newLevel;
    this->level->mapCurrentIndex = this->level->mapStartIndex;
    const CMap* map = this->level->maps.at(this->level->mapStartIndex);
    ctx.player.setPosition(
        map->playerCurrentPosition.x,
        map->playerCurrentPosition.y
    );
    ctx.inventory.reset();
}

void World::movePlayer(GameContext& ctx, size_t otherEntityIndex, MovementDirection direction) {
    CMap* map = level->maps.at(level->mapCurrentIndex);
    bool canMove = true;

    // Check ground tiles
    GroundEntity* groundEntity = map->groundLayer.at(otherEntityIndex);
    if (groundEntity->isSolid()) {
        canMove = false;
    }

    // Check interactable tiles
    InteractableEntity* interactableEntity = map->interactableItemsLayer.at(otherEntityIndex);
    if (interactableEntity != nullptr && interactableEntity->isSolid()) {
        canMove = false;
    }

    // Check collectable tiles
    CollectableEntity* collectableEntity = map->collectableItemsLayer.at(otherEntityIndex);
    if (collectableEntity != nullptr && collectableEntity->isSolid()) {
        canMove = false;
    }

    if (canMove) {
        switch(direction) {
        case MovementDirection::UP:
            ctx.player.moveUp();
            break;
        case MovementDirection::DOWN:
            ctx.player.moveDown();
            break;
        case MovementDirection::RIGHT:
            ctx.player.moveRight();
            break;
        case MovementDirection::LEFT:
            ctx.player.moveLeft();
            break;
        }
    }
}

void World::interactWithCurrentTile(GameContext& ctx) {
    CMap* map = level->maps.at(level->mapCurrentIndex);
    utils::position playerGridPos = ctx.player.getGridPosition();
    int index = utils::coordsToArrayIndex(playerGridPos.x, playerGridPos.y);
    bool closeMessageBox = true;

    // Check interactable tiles
    InteractableEntity* interactableEntity = map->interactableItemsLayer.at(index);
    if (interactableEntity != nullptr && interactableEntity->getTileID() == "SpawnPoint") {
        std::string spawnPointID = interactableEntity->getSpawnPointID();
        std::printf("Spawn Point: %s\n", spawnPointID.c_str());
    }
    else if (interactableEntity != nullptr && interactableEntity->getTileID() == "Teleport") {
        closeMessageBox = false;
        if (!ctx.inventory.hasKey()) {
            if (messageBox == nullptr) {
                messageBox = new MessageBox(ctx, "You need a key for this door.");
            }
        }
        if (ctx.inventory.hasKey()) {
            std::string teleportTarget = interactableEntity->getTeleportTarget();
            size_t sepPos = teleportTarget.find(':');
            std::string mapName = teleportTarget.substr(0, sepPos);
            std::string spawnPointID = teleportTarget.substr(sepPos+1, teleportTarget.size()-1);
            std::printf("Teleport Target: %s\n", teleportTarget.c_str());
            std::printf("mapName: %s\n", mapName.c_str());
            std::printf("spawnPointID: %s\n", spawnPointID.c_str());
            size_t mapIndex = 0;
            for (int i = 0; i < level->maps.size(); i++) {
                CMap* otherMap = level->maps.at(i);
                if (otherMap->name == mapName) {
                    mapIndex = i;
                    for (InteractableEntity* entity : otherMap->interactableItemsLayer) {
                        if (entity == nullptr) continue;      
                        if (entity->getTileID() == "SpawnPoint" && entity->getSpawnPointID() == spawnPointID) {
                            std::printf("Found spawn point in map %d at (%d, %d)", 
                                mapIndex, entity->getGridPosition().x, entity->getGridPosition().y
                            );
                            level->mapCurrentIndex = mapIndex;
                            utils::position newPlayerPosition = entity->getGridPosition();
                            ctx.player.setPosition(
                                newPlayerPosition.x,
                                newPlayerPosition.y
                            );
                            return;
                        }
                    }
                }
            }
        }
    }
    
    // Check collectable tiles
    CollectableEntity* collectableEntity = map->collectableItemsLayer.at(index);
    if (collectableEntity != nullptr && collectableEntity->getTileID() == "Coin") {
        ctx.inventory.addCoin();
        collectableEntitiesRemoveList.push_back(index);
    }
    else if (collectableEntity != nullptr && collectableEntity->getTileID() == "GoldenKey") {
        ctx.inventory.addKey();
        collectableEntitiesRemoveList.push_back(index);
    }

    if (closeMessageBox && messageBox != nullptr) {
        delete messageBox;
        messageBox = nullptr;
    }
}

void World::handleEvents(GameContext& ctx, SDL_Event &event) {
    if (!level) return;
    CMap* map = level->maps.at(level->mapCurrentIndex);
    utils::position playerGridPos = ctx.player.getGridPosition();
    
    if (event.type == SDL_KEYDOWN) {
        if (event.key.keysym.sym == SDLK_SPACE) {
            std::printf("\n");
            int index = utils::coordsToArrayIndex(playerGridPos.x, playerGridPos.y);
            GroundEntity* groundEntity = map->groundLayer.at(index);
            CollectableEntity* collectableEntity = map->collectableItemsLayer.at(index);
            InteractableEntity* interactableEntity = map->interactableItemsLayer.at(index);
            std::printf(
                "Ground Tile Info:\n   TileID: %s\n   Grid Position: (%d, %d)\n",
                groundEntity->getTileID().c_str(),
                groundEntity->getGridPosition().x,
                groundEntity->getGridPosition().y
            );
            if (collectableEntity) {
                std::printf(
                    "Collectable Tile Info:\nTileID: %s\nGrid Position: (%d, %d)\n",
                    collectableEntity->getTileID().c_str(),
                    collectableEntity->getGridPosition().x,
                    collectableEntity->getGridPosition().y
                );
            } else {
                std::printf("Collectable Tile Info:\n   None\n");
            }
            if (interactableEntity) {
                std::printf(
                    "Interactable Tile Info:\nTileID: %s\nGrid Position: (%d, %d)\nSpawnPointID: %s\n",
                    interactableEntity->getTileID().c_str(),
                    interactableEntity->getGridPosition().x,
                    interactableEntity->getGridPosition().y,
                    interactableEntity->getSpawnPointID().c_str()
                );
            } else {
                std::printf("Interactable Tile Info:\n   None\n");
            }
            std::printf("\n");
        }
        else if (event.key.keysym.sym == SDLK_UP || event.key.keysym.sym == SDLK_w) {
            int otherTileIndex = utils::coordsToArrayIndex(playerGridPos.x, playerGridPos.y-1);
            movePlayer(ctx, otherTileIndex, MovementDirection::UP);
            interactWithCurrentTile(ctx);
        }
        else if (event.key.keysym.sym == SDLK_DOWN || event.key.keysym.sym == SDLK_s) {
            int otherTileIndex = utils::coordsToArrayIndex(playerGridPos.x, playerGridPos.y+1);
            movePlayer(ctx, otherTileIndex, MovementDirection::DOWN);
            interactWithCurrentTile(ctx);
        }
        else if (event.key.keysym.sym == SDLK_LEFT || event.key.keysym.sym == SDLK_a) {
            int otherTileIndex = utils::coordsToArrayIndex(playerGridPos.x-1, playerGridPos.y);
            movePlayer(ctx, otherTileIndex, MovementDirection::LEFT);
            interactWithCurrentTile(ctx);
        }
        else if (event.key.keysym.sym == SDLK_RIGHT || event.key.keysym.sym == SDLK_d) {
            int otherTileIndex = utils::coordsToArrayIndex(playerGridPos.x+1, playerGridPos.y);
            movePlayer(ctx, otherTileIndex, MovementDirection::RIGHT);
            interactWithCurrentTile(ctx);
        }
        else if (event.key.keysym.sym == SDLK_ESCAPE) {
            ctx.setDisplay(DisplayState::MAIN_MENU);
        }
        else if (event.key.keysym.sym == SDLK_F1) {
            ctx.setDisplay(DisplayState::LEVEL_SELECTOR);
        }
        else if (event.key.keysym.sym == SDLK_F2) {
            ctx.debugMode = !ctx.debugMode;
        }
    }
}

void World::update() {
    if (!level || collectableEntitiesRemoveList.size() == 0) return;
    std::printf("Removable entities = %d\n", collectableEntitiesRemoveList.size());
    CMap* map = level->maps.at(level->mapCurrentIndex);
    // Delete all entites that are marked for removal
    for (size_t tileIndex : collectableEntitiesRemoveList) {
        delete map->collectableItemsLayer[tileIndex];
        map->collectableItemsLayer[tileIndex] = nullptr;
    }
    collectableEntitiesRemoveList.clear();
}

void World::render(GameContext &ctx) {
    if (level) {
        const CMap* map = level->maps.at(level->mapCurrentIndex);
        for (const auto& tile : map->groundLayer) {
            if (tile) ctx.renderer.drawEntity(tile);
        }
        for (const auto& tile : map->interactableItemsLayer) {
            if (tile) {
                bool isDebugDrawTile = (tile->getTileID() == "Teleport" || tile->getTileID() == "SpawnPoint");
                if (isDebugDrawTile && !ctx.debugMode) continue;
                ctx.renderer.drawEntity(tile);
            }
        }
        for (const auto& tile : map->collectableItemsLayer) {
            if (tile) ctx.renderer.drawEntity(tile);
        }
    }
        
    for (std::unique_ptr<Text>& label : labels) {
        label->render();
    }

    if (messageBox) {
        messageBox->draw(ctx);
    }
}
