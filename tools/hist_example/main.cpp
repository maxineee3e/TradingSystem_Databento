// main.cpp
#include <databento/dbn.hpp>
#include <databento/historical.hpp>
#include <databento/symbol_map.hpp>
#include <iostream>
#include <fstream>

using namespace databento;

int main() {
  // 1) 构建客户端（从环境变量读 API Key）
  auto client = HistoricalBuilder{}.SetKeyFromEnv().Build();

  // 你要改的参数（ equities 常用 XNAS.ITCH；期货例子是 GLBX.MDP3 ）
  const std::string dataset = "XNAS.ITCH";        // ← 改：数据集
  const std::vector<std::string> symbols = {"AAPL"}; // ← 改：符号列表
  const auto schema = Schema::Trades;             // ← 改：Trades / Mbp1 / Ohlcv1S 等
  const auto sType  = SType::RawSymbol;          // ← equities 多用 RawSymbol；期货例子常用 InstrumentId
  const std::string start = "2024-06-01T14:30";  // ← 改：起始时间（UTC，RFC3339）
  const std::string end   = "2024-06-01T14:40";  // ← 改：结束时间

  // —— A) 直接逐条打印（最简单验证） ——
  {
    TsSymbolMap symbol_map;
    auto decode_symbols = [&symbol_map](const Metadata& md) {
      symbol_map = md.CreateSymbolMap();
    };
    auto print_trades = [&symbol_map](const Record& record) {
      // 仅处理成交消息
      if (!record.Is<TradeMsg>()) return KeepGoing::Continue;
      const auto& t = record.Get<TradeMsg>();
      std::cout << symbol_map.At(t) << " px=" << t.px << " ts=" << t.ts_event << "\n";
      return KeepGoing::Continue;
    };

    client.TimeseriesGetRange(
      dataset,
      symbols,
      schema,
      sType,
      // 可选参数：start/end/限制等
      {.start = start, .end = end},
      {},                 // filters
      decode_symbols,
      print_trades
    );
  }

  // —— B) 保存到 DBN → 再转 CSV（用于你的引擎回放 data/sample.csv） ——
  {
    const std::string dbn_path = "data/aapl_trades.dbn";
    const std::string csv_path = "data/sample.csv";

    // 直接把同一段时间的数据落盘到 DBN
    client.TimeseriesGetRange(
      dataset,
      symbols,
      schema,
      sType,
      {.start = start, .end = end, .path = dbn_path}
    );
    std::cout << "Saved DBN: " << dbn_path << "\n";

    // 用 DBNStore 读出并写 CSV（符号,价格,时间戳）
    auto store = DBNStore::FromFile(dbn_path);
    TsSymbolMap symbol_map = store.Metadata().CreateSymbolMap();

    std::ofstream fout(csv_path);
    fout << "symbol,last_price,ts_ns\n";
    for (const auto& rec : store.Records()) {
      if (!rec.Is<TradeMsg>()) continue;
      const auto& t = rec.Get<TradeMsg>();
      const auto sym = symbol_map.At(t);
      fout << sym << "," << t.px << "," << t.ts_event << "\n";
    }
    std::cout << "Saved CSV: " << csv_path << "\n";
  }

  return 0;
}
