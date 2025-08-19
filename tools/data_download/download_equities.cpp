#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include <databento/dbn.hpp>
#include <databento/historical.hpp>
#include <databento/symbol_map.hpp>

namespace db = databento;

int main() {
  // 1) API key
  const char* key_c = std::getenv("DATABENTO_API_KEY");
  if (!key_c || std::string(key_c).empty()) {
    std::cerr << "Error: please export DATABENTO_API_KEY\n";
    return 1;
  }
  std::string key{key_c};

  // 2) 参数 —— 按需修改
  const std::string dataset = "XNAS.ITCH";
  const std::vector<std::string> symbols = {"AAPL"};
  const auto schema = db::Schema::Trades;
  const auto stype_in  = db::SType::RawSymbol;
  const auto stype_out = db::SType::InstrumentId; 
  const std::string start = "2024-06-01T14:30";
  const std::string end   = "2024-06-01T14:40";
  const std::string csv_path = "data/sample.csv";

  // 3) 构造 Historical（v0.40.0：多参数构造）
  auto client = db::HistoricalBuilder{}.SetKeyFromEnv().Build();

  // 4) metadata 回调：建立符号映射
  db::TsSymbolMap sym_map;
  auto on_meta = [&](const db::Metadata& md) {
    sym_map = md.CreateSymbolMap();
  };

  // 5) 打开 CSV 输出
  std::ofstream fout(csv_path);
  if (!fout.is_open()) {
    std::cerr << "Error: cannot open " << csv_path << " for writing\n";
    return 2;
  }
  fout << "symbol,last_price,ts_ns\n";

  // 6) record 回调：仅处理成交 TradeMsg
  auto on_record = [&](const db::Record& rec) -> db::KeepGoing {
    if (const auto* t = rec.GetIf<db::TradeMsg>()) {
      const std::string sym = sym_map.At(*t);

      // v0.40.0 常见字段：price 在 TradeMsg，时间戳在 header 里
      const double price = t->price;                     // 若报错再试 t->px
      const long long ts =
        std::chrono::time_point_cast<std::chrono::nanoseconds>(t->hd.ts_event)
          .time_since_epoch().count();
            // UnixNanos → 整数纳秒

      fout << sym << "," << price << "," << ts << "\n";
    }
    return db::KeepGoing::Continue;
  };

  // 7) 拉取（9参版本）
  client.TimeseriesGetRange(
      dataset,
      db::DateTimeRange<std::string>{start, end},
      symbols,
      schema,
      stype_in,
      stype_out,
      /*limit*/ 0,
      on_meta,
      on_record
  );

  std::cout << "Saved CSV: " << csv_path << "\n";
  return 0;
}
