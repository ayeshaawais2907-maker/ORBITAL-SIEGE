// Inventory.h - holds the salvage a ship has collected.
#pragma once

class Inventory {
public:
    void addSalvage(int n);
    bool spend(int n);   // false (and no change) if there is not enough
    int salvage() const { return salvage_; }

private:
    int salvage_{0};
};
