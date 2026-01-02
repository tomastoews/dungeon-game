#pragma once

#include <string>

namespace Config {
    constexpr int TICK_INTERVAL = 16;
    constexpr int TILE_SIZE = 48; // 16 * 3
    constexpr int TILES_COUNT_X = 30;
    constexpr int TILES_COUNT_Y = 20;
    constexpr int TILES_SUM = TILES_COUNT_X * TILES_COUNT_Y;
    constexpr int WINDOW_WIDTH = TILE_SIZE * TILES_COUNT_X;
    constexpr int WINDOW_HEIGHT = TILE_SIZE * TILES_COUNT_Y;
}
