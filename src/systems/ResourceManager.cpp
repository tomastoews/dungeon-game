#include <stdexcept>
#include <format>
#include "Renderer.h"
#include "ResourceManager.h"

ResourceManager::ResourceManager(Renderer& renderer) {
    spriteSheets.insert({
        "Dungeon_Tileset",
        new SpriteSheet(
            "./spritesheets/Dungeon_Tileset.png",
            renderer,
            10,
            10,
            16,
            16,
            {
                // Tile ID                            Index 
                { "WallTopLeftInsideCorner",            1 },
                { "WallTop_Type1",                      2 },
                { "WallTop_Type2",                      3 },
                { "WallTop_Type3",                      4 },
                { "WallTop_Type4",                      5 },
                { "WallTopRightInsideCorner",           6 },
                { "WallRight_Type1",                   16 },
                { "WallRight_Type2",                   26 },
                { "WallRight_Type3",                   36 },
                { "WallBottomRightInsideCorner",       46 },
                { "WallTopLeftOutsideCorner_Type1",    51 },
                { "WallTopLeftOutsideCorner_Type2",    55 },
                { "WallTopLeftOutsideCorner",          51 },
                { "WallTopRightOutsideCorner_Type1",   54 },
                { "WallTopRightOutsideCorner_Type2",   56 },
                { "WallBottom_Type1",                  42 },
                { "WallBottom_Type2",                  43 },
                { "WallBottom_Type3",                  44 },
                { "WallBottom_Type4",                  45 },
                { "WallBottom_Type5",                  52 },
                { "WallBottom_Type6",                  53 },
                { "WallBottomLeftInsideCorner",        41 },
                { "WallLeft_Type1",                    11 },
                { "WallLeft_Type2",                    21 },
                { "WallLeft_Type3",                    31 },
                // TODO: Put wall sprites with n shapes here
                // Floor
                { "Floor_Type1",                        7 },
                { "Floor_Type2",                        8 },
                { "Floor_Type3",                        9 }, 
                { "Floor_Type4",                       10 },
                { "Floor_Type5",                       17 },
                { "Floor_Type6",                       18 },
                { "Floor_Type7",                       19 },
                { "Floor_Type8",                       20 },
                { "Floor_Type9",                       27 },
                { "Floor_Type10",                      28 },
                { "Floor_Type11",                      29 },
                { "Floor_Type12",                      30 },
                { "Floor_Type13",                      12 },
                { "Floor_Type14",                      13 },
                { "Floor_Type15",                      14 },
                { "Floor_Type16",                      15 },
                { "Floor_Type17",                      22 },
                { "Floor_Type18",                      23 },
                { "Floor_Type19",                      24 },
                { "Floor_Type20",                      25 },
                { "Floor_Type21",                      32 },
                { "Floor_Type22",                      33 },
                { "Floor_Type23",                      34 },
                { "Floor_Type24",                      35 },
                { "Floor_Type25",                      61 },
                { "Floor_Type26",                      62 },
                { "Floor_Type27",                      63 },
                { "Floor_Type28",                      64 },
                { "Floor_Type29",                      71 },
                { "Floor_Type30",                      72 },
                { "Floor_Type31",                      73 },
                { "Floor_Type32",                      74 },
                { "FloorClean",                        80 },
                { "Void",                              79 },
                { "Void2",                             70 },
                // Items          
                { "TopDoorLeftWing_Type1",             37 },
                { "TopDoorRightWing_Type1",            38 },
                { "DoorTrap",                          39 },
                { "Gutter",                            40 },
                { "CenterSideDoorLeftWing_Type2",      47 },
                { "CenterSideDoorRightWing_Type2",     57 },
                { "LeftSideDoorLeftWing_Type2",        48 },
                { "LeftSideDoorRightWing_Type2",       58 },
                { "RightSideDoorLeftWing_Type2",       49 },
                { "RightSideDoorRightWing_Type2",      59 },
                { "UnkownItem1",                       50 },
                { "UnkownItem2",                       60 },
                { "UnkownItem3",                       65 },
                { "UnkownItem4",                       66 },
                { "TopDoorLeftWing_Type2",             67 },
                { "TopDoorRightWing_Type2",            68 },
                { "UnknownItem5",                      69 },
                { "Ribbon",                            75 },
                { "Chain_Type1",                       76 },
                { "Chain_Type2",                       77 },
                { "UnknownItem6",                      78 },
                { "BrownChestSmall",                   81 },
                { "WhiteChestSmall_Type1",             82 },
                { "WhiteChestLarge_Type1",             83 },
                { "BrownChestLarge",                   84 },
                { "WhiteChestLarge_Type2",             85 },
                { "WhiteChestSmall_Type2",             86 },
                { "Coin",                              87 },
                { "WhiteBottleSmall",                  88 },
                { "SilverKey",                         89 },
                { "RedBottleLarge",                    90 },
                { "TorchFront",                        91 },
                { "TorchSide",                         92 },
                { "TorchSocket",                       93 },
                { "TableFireOnLarge",                  94 },
                { "TableFireOffLarge",                 95 },
                { "TableFireOnSmall",                  96 },
                { "TableFireOffSmall",                 97 },
                { "WhiteBottleLarge",                  98 },
                { "RedBottleSmall",                    99 },
                { "GoldenKey",                        100 },
                // Interactive items
                { "Teleport",                          65 },
                { "SpawnPoint",                        66 }
            }
        )
    });

    spriteSheets.insert({
        "Player_Tileset",
        new SpriteSheet(
            "./spritesheets/Player_Tileset.png",
            renderer,
            4,
            2,
            100,
            146,
            {
                // Tile ID      Index 
                { "PlayerFront", 0 },
                { "PlayerBack", 1 },
                { "PlayerLeft", 4 },
                { "PlayerRight", 6 }
            }
        )
    });

    fonts.insert({
        { "PrimaryFont", "./fonts/cross-boxed.bold.ttf" },
        { "LogoFont", "./fonts/halther.regular.ttf" }
    });
}

ResourceManager::~ResourceManager() {
    for (auto& spriteSheet : spriteSheets) {
        delete spriteSheet.second;
    }
    spriteSheets.clear();
}

SpriteSheet* ResourceManager::getSpriteSheet(const std::string name) {
    if (spriteSheets.find(name) == spriteSheets.end()) {
        throw std::runtime_error(
            std::format("Failed to get spritesheet using key '{}'", name)
        );
    }
    return spriteSheets.at(name);
}

std::string ResourceManager::getFontPath(std::string fontKey) {
    if (fonts.find(fontKey) == fonts.end()) {
        throw std::runtime_error(
            std::format("Failed to get font path using key '{}'", fontKey)
        );
    }
    return fonts.at(fontKey);
}
