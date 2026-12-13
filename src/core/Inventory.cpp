#include "Inventory.h"

void Inventory::addSalvage(int n) { salvage_ += n; }
bool Inventory::spend(int n) {
    if (n > salvage_) return false;
    salvage_ -= n;
    return true;
}
