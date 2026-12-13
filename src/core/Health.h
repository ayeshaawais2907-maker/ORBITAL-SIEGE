// Health.h - hit points component (owned by every Ship).
#pragma once

class Health {
public:
    explicit Health(int maxHp = 100);
    void takeDamage(int amount);
    void heal(int amount);
    void setMax(int m);   // raising the maximum also grants the difference as current health
    int current() const { return cur_; }
    int max() const { return max_; }
    bool isDead() const { return cur_ <= 0; }
    float fraction() const;

private:
    int max_, cur_;
};
