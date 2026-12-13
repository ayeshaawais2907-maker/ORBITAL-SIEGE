#include "Score.h"

Score& Score::operator+=(int n) { value_ += n; return *this; }
Score& Score::operator+=(const Score& o) { value_ += o.value_; return *this; }
bool Score::operator<(const Score& o) const { return value_ < o.value_; }
