// Score.h - score counter with overloaded operators.
#pragma once

class Score {
public:
    Score& operator+=(int n);
    Score& operator+=(const Score& o);
    bool operator<(const Score& o) const;
    int value() const { return value_; }

private:
    int value_{0};
};
