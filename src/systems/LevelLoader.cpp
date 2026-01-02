#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <vector>
#include <string>
#include <format>
#include <print>

#include "../core/config.h"
#include "LevelLoader.h"

void LevelLoader::readXmlFile(const std::string& filePath, tinyxml2::XMLDocument& xmlDocument) {
    if (!std::filesystem::exists(std::filesystem::path(filePath))) {
        throw std::runtime_error(
            std::format("File does not exist: {}", filePath.c_str())
        );
    }
    xmlDocument.LoadFile(filePath.c_str());
}

TsxTileSet LevelLoader::loadTileset(tinyxml2::XMLDocument& xmlTileset) {
    TsxTileSet tileset;
    tinyxml2::XMLElement* ts = xmlTileset.FirstChildElement("tileset");
    tinyxml2::XMLElement* image = ts->FirstChildElement("image");
    tinyxml2::XMLElement* entry = ts->FirstChildElement("tile");

    tileset.tileWidth = ts->IntAttribute("tilewidth", 0);
    tileset.tileHeight = ts->IntAttribute("tileheight", 0);
    tileset.tilecount = ts->IntAttribute("tilecount", 0);
    tileset.columns = ts->IntAttribute("columns", 0);
    tileset.imageWidth = image->IntAttribute("width", 0);
    tileset.imageHeight = image->IntAttribute("height", 0);

    while (entry != nullptr) {
        TsxTile tile;
        tile.id = entry->IntAttribute("id", -1);

        tinyxml2::XMLElement* property = entry->FirstChildElement("properties")->FirstChildElement();

        while (property != nullptr) {
            const char* propNamePtr = property->Attribute("name");
            const char* propValuePtr = property->Attribute("value");
            std::string propName = propNamePtr;
            if (propName == "TileID") {
                tile.tileID = propValuePtr;
            }
            else if (propName == "Solid") {
                tile.solid = property->BoolAttribute("value", false);
            }

            property = property->NextSiblingElement("property");
        }
        
        tileset.tiles.push_back(tile);
        entry = entry->NextSiblingElement("tile");
    }

    return tileset;
}

TmxMap LevelLoader::loadMap(const TsxTileSet& tileset, tinyxml2::XMLDocument& xmlMap, const std::string& tmxMapFilePath) {
    TmxMap map;
    tinyxml2::XMLElement* m = xmlMap.FirstChildElement("map");

    map.tilesetFirstGID = m->FirstChildElement("tileset")->IntAttribute("firstgid");
    map.width = m->IntAttribute("width");
    map.height = m->IntAttribute("height");
    map.tileWidth = m->IntAttribute("tilewidth");
    map.tileHeight = m->IntAttribute("tileheight");

    std::filesystem::path filePath (tmxMapFilePath);
    map.name = filePath.stem().c_str();

    tinyxml2::XMLElement* xmlObjectGroup = m->FirstChildElement("objectgroup");

    while (xmlObjectGroup != nullptr) {
        TmxMapObjectGroup group;
        group.id = xmlObjectGroup->IntAttribute("id", 0);
        const char* namePtr = xmlObjectGroup->Attribute("name");
        group.name = namePtr;

        tinyxml2::XMLElement* xmlObject = xmlObjectGroup->FirstChildElement("object");

        while (xmlObject != nullptr) {
            TmxMapTileObject object;
            object.id = xmlObject->IntAttribute("id", -1);
            object.gid = xmlObject->IntAttribute("gid", -1);
            object.worldX = xmlObject->IntAttribute("x", -1);
            object.worldY = xmlObject->IntAttribute("y", -1);
            object.width = xmlObject->IntAttribute("width", -1);
            object.height = xmlObject->IntAttribute("height", -1);

            // <... width="30" height="20" tilewidth="16" tileheight="16"...>
            object.gridX = floor(object.worldX / map.tileWidth);
            object.gridY = floor(object.worldY / map.tileHeight);

            // Populate object.propertiesFromTileset
            // -> Calculate id of tile in tileset.
            int tilesetTileID = object.gid - map.tilesetFirstGID;
            TsxTile tilesetTile;
            for (const TsxTile& tile : tileset.tiles) {
                if (tile.id == tilesetTileID) {
                    tilesetTile = tile;
                    break;
                }
            }
            
            object.propertiesFromTileset.tileID = tilesetTile.tileID;
            object.propertiesFromTileset.solid = tilesetTile.solid;

            tinyxml2::XMLElement* properties = xmlObject->FirstChildElement("properties");
            if (properties != nullptr) {
                tinyxml2::XMLElement* xmlProperty = properties->FirstChildElement("property");
                while(xmlProperty != nullptr) {
                    const char* namePtr = xmlProperty->Attribute("name");
                    const char* valuePtr = xmlProperty->Attribute("value");
                    std::string name = namePtr;
                    std::string value = valuePtr;
                    object.properties.insert({name, value});
                    // Overwrite solid
                    if (name == "Solid") {
                        object.propertiesFromTileset.solid = xmlProperty->BoolAttribute("value");
                    }
                    xmlProperty = xmlProperty->NextSiblingElement("property");
                }
            }

            group.tileObjects.push_back(object);
            xmlObject = xmlObject->NextSiblingElement("object");
        }

        if (group.name == "Ground") {
            map.groundObjectsGroup = group;
        }
        else if (group.name == "Collectables") {
            map.collectableObjectsGroup = group;
        }
        else if (group.name == "Interactables") {
            map.interactableObjectsGroup = group;
        }
        else if (group.name == "Main Objects") {
            map.mainObjectsGroup = group;
        }

        xmlObjectGroup = xmlObjectGroup->NextSiblingElement("objectgroup");
    }

    // Sort all tiles to be in right-down rendering order
    auto sortLayerObjects = [](std::vector<TmxMapTileObject>& tileObjects) {
        std::sort(tileObjects.begin(), tileObjects.end(), 
        [] (const TmxMapTileObject& a, const TmxMapTileObject& b) {
            if (a.gridY != b.gridY) {
                return a.gridY < b.gridY;
            }
            return a.gridX < b.gridX;
        });
    };

    sortLayerObjects(map.groundObjectsGroup.tileObjects);
    sortLayerObjects(map.collectableObjectsGroup.tileObjects);
    sortLayerObjects(map.interactableObjectsGroup.tileObjects);

    std::printf("Ground tiles count = %d\n", map.groundObjectsGroup.tileObjects.size());

    return map;
}

void LevelLoader::validateMap(const TmxMap& map, const std::string& tmxMapFilePath) {
    std::vector<std::string> errors;

    if (map.name == "") {
        errors.push_back(std::format("Map name is empty"));
    }

    // Check if the map has the correct width and height (x and y tile count)
    const int xCount = Config::TILES_COUNT_X;
    const int yCount = Config::TILES_COUNT_Y;
    if (map.width != xCount || map.height != yCount) {
        errors.push_back(std::format("Map width or height must be {}x{} (Tiles count)", xCount, yCount));
    }

    // Check if each tile has unque coordinates
    auto countTileCoords = [] (const TmxMapObjectGroup& group, size_t x, size_t y) -> size_t {
        size_t count = 0;
        for (const TmxMapTileObject& object : group.tileObjects) {
            if (object.gridX == x && object.gridY == y) {
                count++;
            }
        }
        return count;
    };

    for (const TmxMapTileObject& object : map.groundObjectsGroup.tileObjects) {
        size_t count = countTileCoords(map.groundObjectsGroup, object.gridX, object.gridY);
        if (count > 1) {
            errors.push_back(std::format(
                "Duplicate tile coordinates ({}, {}) -> exists {} times. Search x=\"{}\" y=\"{}\"",
                object.gridX, object.gridY, count, object.worldX, object.worldY
            ));
        } 
    }

    // int width = Config::TILES_COUNT_X * Config::TILES_COUNT_Y;
    // if (map.groundObjectsGroup.tileObjects.size() != width) {
    //     errors.push_back("The array groundObjectsGroup.tileObjects does not have 600 tiles!");
    // }

    // Check if all index and coordinate calculations are correct
    // for (int i = 0; i < map.groundObjectsGroup.tileObjects.size()-1; i++) {
    //     const TmxMapTileObject& tile = map.groundObjectsGroup.tileObjects.at(i);
    //     int calculatedIndex = utils::coordsToArrayIndex(tile.gridX, tile.gridY);
    //     if (i != calculatedIndex) {
    //         errors.push_back(std::format(
    //             "Array index does not match calculated index: {} -> ({}, {}) = {}", 
    //             i, tile.gridX, tile.gridY,
    //             calculatedIndex
    //         ));
    //     }
    // }

    // Check if each map's name is unique

    // Check if all tiles have valid TileIDs
    {
        auto checkTileIDs = [&errors] (const TmxMapObjectGroup& objectGroup) {
            for (const TmxMapTileObject& object : objectGroup.tileObjects) {
                if (object.propertiesFromTileset.tileID == "") {
                    errors.push_back(std::format(
                        "Empty TileID for tile at ({}, {}) in object group {}", 
                        object.gridX, object.gridY, objectGroup.name
                    ));
                }
            }
        };
        checkTileIDs(map.groundObjectsGroup);
        checkTileIDs(map.interactableObjectsGroup);
        checkTileIDs(map.collectableObjectsGroup);
    }
   
    // Check if all teleport tiles reference valid maps and spawn points
    {

    }

    // Check if excacly one player start position exists
    {

    }

    // Check if all interactive tiles have their required properties
    {

    }


    if (errors.size() > 0) {
        std::string finalMessage;
        finalMessage.append(std::format("\nInvalid map '{}':\n", tmxMapFilePath));
        for (const auto& error : errors) {
            finalMessage.append(std::format("-> {}\n", error));
        }
        throw std::runtime_error(finalMessage);
    }
}

void LevelLoader::printMap(const TmxMap& map) {
    std::printf(
        "<TmxMap>\ntilesetFirstGID: %d\nwidth: %d\nheight: %d\ntilewidth: %d\ntileheight: %d\n", 
        map.tilesetFirstGID, map.width, map.height, map.tileWidth, map.tileHeight
    );
    
    auto print = [] (const TmxMapObjectGroup& objectGroup) {
        std::printf(
            "  <TmxMapObjectGroup>\n  id: %d\n  name: %s\n",
            objectGroup.id, objectGroup.name
        );
        for (const TmxMapTileObject& tileObject : objectGroup.tileObjects) {
            std::printf(
                "    <TmxMapTileObject>\n    -> id: %d\n    -> gid: %d\n    -> x: %d\n    -> y: %d\n    -> width: %d\n    -> height: %d\n    -> tileID: %s\n    -> solid: %d\n    -> properties: %d\n",
                tileObject.id,
                tileObject.gid,
                tileObject.worldX,
                tileObject.worldY,
                tileObject.width,
                tileObject.height,
                tileObject.propertiesFromTileset.tileID.c_str(),
                tileObject.propertiesFromTileset.solid,
                tileObject.properties.size()
            );
            for (const auto& property : tileObject.properties) {
                std::printf(
                    "      <property>\n        -> name: %s\n        -> value: %s\n",
                    property.first, property.second
                );
            }
        }
    };

    print(map.groundObjectsGroup);
    print(map.collectableObjectsGroup);
    print(map.interactableObjectsGroup);
    print(map.mainObjectsGroup);
}

Level* LevelLoader::loadLevel(const std::string& levelFolder, const GameContext& ctx) {
    Level* level = new Level(); // Owner will be LevelSelector

    std::string tsxTilesetFilePath = "tiled/Dungeon Tileset.tsx";
    tinyxml2::XMLDocument tilesetXML;
    readXmlFile(tsxTilesetFilePath, tilesetXML);
    if (tilesetXML.Error()) {
        tilesetXML.PrintError();
        throw std::runtime_error(std::format(
            "Failed to load tileset file {}: {}", 
            tsxTilesetFilePath.c_str(), 
            tilesetXML.ErrorStr())
        );
    }
    
    TsxTileSet tileset = loadTileset(tilesetXML);

    std::filesystem::path levelDir(levelFolder);
    std::filesystem::directory_iterator dirIter(levelDir);
    std::vector<std::string> mapFiles;

    for (const auto& file : dirIter) {
        if (file.is_regular_file() && file.path().extension() == ".tmx") {
            mapFiles.push_back(file.path());
        }
    }

    if (mapFiles.empty()) {
        throw std::runtime_error(std::format("No map files found for level {}", levelFolder));
    }

    size_t mapIndex = 0;
    for (const std::string& tmxMapFilePath : mapFiles) {
        tinyxml2::XMLDocument map1XML;
        readXmlFile(tmxMapFilePath, map1XML);
        if (map1XML.Error()) {
            throw std::runtime_error(std::format(
                "Failed to load map file {}: {}", 
                tmxMapFilePath.c_str(), 
                map1XML.ErrorStr())
            );
        }

        TmxMap tmxMap = loadMap(tileset, map1XML, tmxMapFilePath);
        validateMap(tmxMap, tmxMapFilePath);
        // printMap(tmxMap);

        CMap* map = new CMap(); // Owner will be LevelSelector
        // Most of the entries in these arrays will stay empty
        map->interactableItemsLayer.resize(Config::TILES_SUM, nullptr);
        map->collectableItemsLayer.resize(Config::TILES_SUM, nullptr);

        auto getTileProperty = [] (const TmxMapTileObject& object, const std::string& key) {
            std::string value = "";
            for (const auto& property : object.properties) {
                if (property.first == key) {
                    value = property.second;
                    break;
                }
            }
            return value;
        };

        map->name = tmxMap.name;
        map->playerStartPosition = { -1, -1 };

        for (const TmxMapTileObject& object : tmxMap.groundObjectsGroup.tileObjects) {
            SDL_Texture* texture = ctx.resourceManager.getSpriteSheet("Dungeon_Tileset")->getSprite(object.propertiesFromTileset.tileID);
            GroundEntity* tile = new GroundEntity(texture, object.gridX, object.gridY);
            tile->setTileID(object.propertiesFromTileset.tileID);
            tile->setSolid(object.propertiesFromTileset.solid);
            map->groundLayer.push_back(tile);
        }
    
        for (const TmxMapTileObject& object : tmxMap.interactableObjectsGroup.tileObjects) {
            int index = utils::coordsToArrayIndex(object.gridX, object.gridY);
            SDL_Texture* texture = ctx.resourceManager.getSpriteSheet("Dungeon_Tileset")->getSprite(object.propertiesFromTileset.tileID);
            InteractableEntity* tile = new InteractableEntity(texture, object.gridX, object.gridY);
            tile->setTileID(object.propertiesFromTileset.tileID);
            tile->setSolid(object.propertiesFromTileset.solid);
            if (tile->getTileID() == "SpawnPoint") {
                tile->setSpawnPointID(getTileProperty(object, "SpawnID"));
            }
            else if (tile->getTileID() == "Teleport") {
                tile->setTeleportTarget(getTileProperty(object, "TeleportTo"));
            }
            map->interactableItemsLayer[index] = tile;
        }

        for (const TmxMapTileObject& object : tmxMap.collectableObjectsGroup.tileObjects) {
            int index = utils::coordsToArrayIndex(object.gridX, object.gridY);
            SDL_Texture* texture = ctx.resourceManager.getSpriteSheet("Dungeon_Tileset")->getSprite(object.propertiesFromTileset.tileID);
            CollectableEntity* tile = new CollectableEntity(texture, object.gridX, object.gridY);
            tile->setTileID(object.propertiesFromTileset.tileID);
            tile->setSolid(object.propertiesFromTileset.solid);
            map->collectableItemsLayer[index] = tile;
        }

        // Get Player object
        for (TmxMapTileObject& object : tmxMap.mainObjectsGroup.tileObjects) {
            if (object.propertiesFromTileset.tileID == "Player") {
                map->playerStartPosition = { object.gridX, object.gridY };
                map->playerCurrentPosition = { object.gridX, object.gridY };
                level->mapStartIndex = mapIndex;
                std::printf("PlayerTile found in map %d at (%d, %d)\n", mapIndex, object.gridX, object.gridY);
            }
        }

        std::printf("Map name: %s\n", map->name.c_str());
        level->maps.push_back(map);
        mapIndex++;
    }

    // TODO: Check if the player position has bee set
    if (level->mapStartIndex == -1) {
        std::runtime_error("Player object tile was not found");
    }

    return level;
}
