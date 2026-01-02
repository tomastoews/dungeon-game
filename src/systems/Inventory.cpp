#include "Inventory.h"

Inventory::Inventory() {

}

Inventory::~Inventory() {

}

void Inventory::init(GameContext& ctx) {

}

void Inventory::reset() {
    coinCount = 0;
    keyCount = 0;
}

void Inventory::addCoin() {
    coinCount++;
}

void Inventory::addKey() {
    keyCount++;
}

bool Inventory::hasKey() {
    return keyCount > 0;
}

int Inventory::getCoinCount() {
    return coinCount;
}

int Inventory::getKeyCount() {
    return keyCount;
}
