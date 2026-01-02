#pragma once

#include <optional>
#include <unordered_map>
#include "../vendors/tinyxml2/tinyxml2.h"
#include "../gameplay/Level.h"
#include "../core/GameContext.h"

struct TsxTile {
    int id;
    std::string tileID;
    bool solid;
};

struct TsxTileSet {
    int tileWidth;
    int tileHeight;
    int tilecount;
    int columns;
    int imageWidth;
    int imageHeight;
    std::vector<TsxTile> tiles;
};

struct TmxMapTileObject {
    int id;
    int gid;
    int gridX;
    int gridY;
    int worldX;
    int worldY;
    int width;
    int height;
    struct {
        std::string tileID;
        bool solid;
    } propertiesFromTileset;
    std::map<std::string, std::string> properties;
};

struct TmxMapObjectGroup {
    int id;
    std::string name;
    std::vector<TmxMapTileObject> tileObjects;
};

struct TmxMap {
    int tilesetFirstGID;
    int width;
    int height;
    int tileWidth;
    int tileHeight;
    std::string name;
    TmxMapObjectGroup groundObjectsGroup;
    TmxMapObjectGroup interactableObjectsGroup;
    TmxMapObjectGroup collectableObjectsGroup;
    TmxMapObjectGroup mainObjectsGroup;
};

struct LevelLoaderResult {
    std::optional<Level*> level;
    std::optional<std::string> errorMessage;
};

class LevelLoader {
private:
    static void readXmlFile(const std::string& filePath, tinyxml2::XMLDocument& xmlDocument);
    static TsxTileSet loadTileset(tinyxml2::XMLDocument& xmlTileset);
    static TmxMap loadMap(const TsxTileSet& tileset, tinyxml2::XMLDocument& xmlMap, const std::string& tmxMapFilePath);
    static void validateMap(const TmxMap& map, const std::string& tmxMapFilePath);
    static void printMap(const TmxMap& map);
public:
    static Level* loadLevel(const std::string& levelFolder, const GameContext& ctx);
};
