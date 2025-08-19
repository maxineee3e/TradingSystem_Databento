#include "engine.h"

namespace qd {

void Engine::add_listener(QuoteHandler cb) {
  std::lock_guard<std::mutex> lk(mtx_);
  listeners_.push_back(std::move(cb));
}

void Engine::on_quote(const Quote& q) {
  std::vector<QuoteHandler> cbs;
  {
    std::lock_guard<std::mutex> lk(mtx_);
    last_[q.symbol] = q;
    cbs = listeners_;
  }
  for (auto& cb : cbs) if (cb) cb(q);
}

bool Engine::get_last(const std::string& sym, Quote& out) const {
  std::lock_guard<std::mutex> lk(mtx_);
  auto it = last_.find(sym);
  if (it == last_.end()) return false;
  out = it->second;
  return true;
}

} // namespace qd
