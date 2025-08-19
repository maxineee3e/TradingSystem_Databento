#pragma once
#include <cstdint>

namespace qd {
struct Quote {
  char   symbol[32]{};
  double last_price{0.0};
  int64_t ts_ns{0};
};
} // namespace qd
