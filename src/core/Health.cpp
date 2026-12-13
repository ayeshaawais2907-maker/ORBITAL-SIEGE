#include "Health.h"
#include <algorithm>

Health::Health(int maxHp) : max_(maxHp), cur_(maxHp) {}
void Health::takeDamage(int amount) { cur_ = std::max(0, cur_ - amount); }
void Health::heal(int amount) { cur_ = std::min(max_, cur_ + amount); }
void Health::setMax(int m) {
    int diff = m - max_;
    max_ = std::max(1, m);
    cur_ = std::clamp(cur_ + std::max(0, diff), 1, max_);
}
float Health::fraction() const { return max_ > 0 ? static_cast<float>(cur_) / max_ : 0.f; }
