#pragma once

#include <vector>
#include "../entities/Entity.h"
#include "Map.h"

struct Level {
public:
    size_t mapStartIndex = -1;
    size_t mapCurrentIndex = 0;
    std::vector<CMap*> maps;
    ~Level() {
        for (auto* map : maps) delete map;
        maps.clear();
        std::printf("Level deleted\n");
    }
};
