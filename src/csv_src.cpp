#include "csv_src.h"
#include <cstring>
#include <fstream>
#include <sstream>

namespace qd {

void feed_csv(const std::string& path, Engine& eng) {
  std::ifstream fin(path);
  if (!fin.is_open()) return;

  std::string line;
  if (std::getline(fin, line)) {
    if (line.find("symbol") == std::string::npos) {
      fin.clear(); fin.seekg(0);
    }
  }
  while (std::getline(fin, line)) {
    if (line.empty()) continue;
    std::stringstream ss(line);
    std::string sym, pxs, tss;
    if (!std::getline(ss, sym, ',')) continue;
    if (!std::getline(ss, pxs, ',')) continue;
    if (!std::getline(ss, tss, ',')) continue;

    Quote q{};
    std::strncpy(q.symbol, sym.c_str(), sizeof(q.symbol)-1);
    q.last_price = std::stod(pxs);
    q.ts_ns = std::stoll(tss);
    eng.on_quote(q);
  }
}

} // namespace qd
