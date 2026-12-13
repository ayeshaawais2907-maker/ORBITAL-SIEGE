#include "Upgrade.h"

Upgrade::Upgrade(std::string name, std::string description, int baseCost, int maxLevel)
    : name_(std::move(name)), desc_(std::move(description)), baseCost_(baseCost), maxLevel_(maxLevel) {}

bool Upgrade::purchase(Inventory& inv) {
    if (maxed() || !inv.spend(cost())) return false;
    ++level_;
    return true;
}
