#pragma once
#include "types.h"
#include <functional>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace qd {

using QuoteHandler = std::function<void(const Quote&)>;

class Engine {
public:
  void add_listener(QuoteHandler cb);
  void on_quote(const Quote& q);
  bool get_last(const std::string& symbol, Quote& out) const;

private:
  std::vector<QuoteHandler> listeners_;
  std::unordered_map<std::string, Quote> last_;
  mutable std::mutex mtx_;
};

} // namespace qd
