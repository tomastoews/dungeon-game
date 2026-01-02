#pragma once

#include <vector>
#include "../core/GameContext.h"

class Inventory {
public:
    Inventory();
    ~Inventory();
    void init(GameContext& ctx);
    void reset();
    void addCoin();
    void addKey();
    bool hasKey();
    int getCoinCount();
    int getKeyCount();
private:
    std::vector<Entity*> items;
    int coinCount = 0;
    int keyCount = 0;
};
