// Upgrade.h - one purchasable ship upgrade with levels and a rising price.
#pragma once
#include <string>
#include "Inventory.h"

class Upgrade {
public:
    Upgrade(std::string name, std::string description, int baseCost, int maxLevel);
    const std::string& name() const { return name_; }
    const std::string& description() const { return desc_; }
    int level() const { return level_; }
    int maxLevel() const { return maxLevel_; }
    bool maxed() const { return level_ >= maxLevel_; }
    int cost() const { return baseCost_ * (level_ + 1); }
    bool purchase(Inventory& inv);

private:
    std::string name_, desc_;
    int baseCost_, maxLevel_, level_{0};
};
