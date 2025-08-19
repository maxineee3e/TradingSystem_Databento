#include "engine.h"
#include "csv_src.h"
#include <iomanip>
#include <iostream>

int main() {
  qd::Engine eng;
  eng.add_listener([](const qd::Quote& q){
    std::cout << q.symbol << " "
              << std::fixed << std::setprecision(2) << q.last_price
              << " ts=" << q.ts_ns << "\n";
  });
  qd::feed_csv("data/sample.csv", eng);
  return 0;
}
