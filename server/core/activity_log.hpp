#pragma once

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <filesystem>
#include <fstream>
#include <map>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>
#include <utility>
#include <vector>

namespace florr::core {

struct ParsedUserAgent {
  std::string browser;
  std::string os;
};

[[nodiscard]] ParsedUserAgent parse_user_agent(std::string_view ua);
[[nodiscard]] std::string format_utc8_iso(std::int64_t unix_ms);
[[nodiscard]] std::string format_utc8_date(std::int64_t unix_ms);

class ActivityLog {
 public:
  enum class Kind : std::uint8_t {
    discrete,
    craft,
    km,
    pickup,
    equipment,
    talents,
  };

  struct Event {
    std::int64_t ts_ms{};
    Kind kind{Kind::discrete};
    std::string event;
    std::string account;
    std::string name;
    std::string ip;
    std::string ua;
    std::string map;
    std::string detail_json;
    std::uint32_t item_type{};
    std::int32_t rarity{};
    std::uint64_t attempts{};
    std::uint64_t successes{};
    std::uint64_t consumed{};
    std::uint64_t produced{};
    std::uint64_t count{};
    std::uint64_t xp{};
    bool force_immediate{};
  };

  struct Stats {
    bool enabled{};
    std::uint64_t written_lines{};
    std::uint64_t aggregated_events{};
    std::uint64_t dropped_events{};
    std::size_t queued{};
    std::uint32_t retention_days{};
    std::uint32_t window_ms{};
    std::string directory;
    std::string active_file;
  };

  struct Config {
    std::filesystem::path directory;
    std::uint32_t retention_days{14};
    std::uint32_t aggregation_window_ms{60000};
    std::size_t max_queue{65536};
    std::size_t recent_limit{500};
    bool write_files{true};
  };

  explicit ActivityLog(Config config);
  ~ActivityLog();

  ActivityLog(const ActivityLog&) = delete;
  ActivityLog& operator=(const ActivityLog&) = delete;

  struct Query {
    std::string account;
    std::string ip;
    std::string query;
    std::vector<std::string> events;
    std::string date_from;
    std::string date_to;
    std::int64_t since_ms{};
    std::int64_t until_ms{};
    std::int64_t before_ts_ms{};
    std::size_t limit{150};
    std::string cursor;
    std::size_t max_scan_bytes{64u * 1024u * 1024u};
  };

  struct QueryResult {
    std::vector<std::string> entries;
    std::vector<std::string> available_dates;
    std::size_t scanned_files{};
    std::size_t scanned_lines{};
    std::uint64_t scanned_bytes{};
    std::uint64_t total_bytes{};
    std::string next_cursor;
    bool truncated{};
    bool has_more{};
    bool done{true};
  };

  void record(Event event);
  void flush(bool flush_aggregations = true);
  [[nodiscard]] std::vector<std::string> recent(std::size_t limit = 100,
                                                std::string_view account_filter = {},
                                                std::string_view event_filter = {}) const;
  struct ForensicIpDevice {
    std::string ip;
    std::string browser;
    std::string os;
    std::int64_t first_ts_ms{};
    std::int64_t last_ts_ms{};
    std::uint64_t count{};
    std::map<std::string, std::uint64_t> events;
    bool has_sensitive{};
  };

  struct ForensicResult {
    std::vector<ForensicIpDevice> ip_devices;
    std::map<std::string, std::vector<std::pair<std::string, std::string>>> linked_accounts;
    std::vector<std::string> auth_events;
    std::size_t scanned_files{};
    std::size_t scanned_lines{};
    std::uint64_t scanned_bytes{};
    std::uint64_t total_bytes{};
    std::string next_cursor;
    bool truncated{};
    bool done{true};
  };

  struct SuspectIpEntry {
    std::string ip;
    std::uint64_t failed_logins{};
    std::uint64_t throttled_logins{};
    std::uint64_t password_resets{};
    std::uint64_t account_logins{};
    std::int64_t last_ts_ms{};
    std::vector<std::string> target_names;
    std::vector<std::pair<std::string, std::string>> linked_accounts;
  };

  struct SuspectsResult {
    std::vector<SuspectIpEntry> ips;
    std::vector<std::string> available_dates;
    std::size_t scanned_files{};
    std::size_t scanned_lines{};
    std::uint64_t scanned_bytes{};
    std::uint64_t total_bytes{};
    std::string next_cursor;
    bool truncated{};
    bool done{true};
  };

  [[nodiscard]] std::vector<std::string> available_dates() const;
  [[nodiscard]] QueryResult query(const Query& filter) const;
  [[nodiscard]] ForensicResult forensic_account(
      std::string_view account_pub, std::string_view account_name = {},
      std::string_view date_from = {}, std::string_view date_to = {},
      std::string_view cursor = {}, const std::vector<std::string>& known_ips = {},
      std::size_t max_scan_bytes = 64u * 1024u * 1024u) const;
  [[nodiscard]] SuspectsResult suspect_ips(
      std::string_view date_from = {}, std::string_view date_to = {},
      std::string_view cursor = {}, const std::vector<std::string>& known_hot_ips = {},
      std::size_t max_scan_bytes = 64u * 1024u * 1024u) const;
  [[nodiscard]] Stats stats() const;
  [[nodiscard]] bool enabled() const { return enabled_; }

 private:
  struct RecentEntry {
    std::int64_t ts_ms{};
    std::string account;
    std::string event;
    std::string line;
  };

  struct CraftKey {
    std::string account;
    std::uint32_t type{};
    std::int32_t rarity{};
    auto operator<=>(const CraftKey&) const = default;
  };

  struct CraftAgg {
    std::int64_t first_ts_ms{};
    std::int64_t last_ts_ms{};
    std::string name, ip, ua, map;
    std::uint64_t attempts{};
    std::uint64_t successes{};
    std::uint64_t consumed{};
    std::uint64_t produced{};
  };

  struct AccountMapKey {
    std::string account;
    std::string map;
    auto operator<=>(const AccountMapKey&) const = default;
  };

  struct KmAgg {
    std::int64_t first_ts_ms{};
    std::int64_t last_ts_ms{};
    std::string name, ip, ua;
    std::uint64_t total_kills{};
    std::uint64_t total_xp{};
    std::map<std::pair<std::uint32_t, std::int32_t>, std::uint64_t> mobs;
  };

  struct PickupAgg {
    std::int64_t first_ts_ms{};
    std::int64_t last_ts_ms{};
    std::string name, ip, ua;
    std::uint64_t total_stacks{};
    std::uint64_t total_count{};
    std::map<std::pair<std::uint32_t, std::int32_t>, std::uint64_t> items;
  };

  struct EquipmentAgg {
    std::int64_t first_ts_ms{};
    std::int64_t last_ts_ms{};
    std::string name, ip, ua;
    std::uint64_t changes{};
    std::map<std::uint32_t, std::uint64_t> ops;
    std::uint32_t last_op{};
    std::uint64_t last_items{};
    std::int32_t last_loadout{-1};
  };

  struct TalentsAgg {
    std::int64_t first_ts_ms{};
    std::int64_t last_ts_ms{};
    std::string name, ip, ua;
    std::uint64_t changes{};
    std::uint64_t buy_count{};
    std::uint64_t refund_count{};
    std::uint64_t reset_count{};
    std::string last_action;
    std::int32_t last_talent{-1};
  };

  void worker_loop();
  void process_event(Event&& ev);
  void flush_expired_aggregations(std::int64_t now_ms, bool force_all);
  void emit_craft_bucket(const CraftKey& key, const CraftAgg& agg);
  void emit_km_bucket(const AccountMapKey& key, const KmAgg& agg);
  void emit_pickup_bucket(const AccountMapKey& key, const PickupAgg& agg);
  void emit_equipment_bucket(const AccountMapKey& key, const EquipmentAgg& agg);
  void emit_talents_bucket(const AccountMapKey& key, const TalentsAgg& agg);
  void emit_line(std::int64_t ts_ms, std::string_view event_name, std::string_view account,
                 std::string_view name, std::string_view ip, std::string_view ua,
                 std::string_view map, std::string_view detail_json,
                 bool include_raw_ua = true);
  void ensure_file_for_date(const std::string& date_str, std::int64_t current_day);
  void prune_old_files(std::int64_t current_day);

  Config config_;
  bool enabled_{};
  mutable std::mutex queue_mutex_;
  std::condition_variable queue_cv_;
  std::condition_variable flush_cv_;
  std::deque<Event> queue_;
  bool stopping_{};
  std::uint64_t flush_requested_{};
  bool flush_aggregations_requested_{};
  std::uint64_t flush_completed_{};

  mutable std::mutex recent_mutex_;
  std::deque<RecentEntry> recent_;
  std::string active_file_name_;

  std::atomic<std::uint64_t> written_lines_{0};
  std::atomic<std::uint64_t> aggregated_events_{0};
  std::atomic<std::uint64_t> dropped_events_{0};

  std::map<CraftKey, CraftAgg> craft_buckets_;
  std::map<AccountMapKey, KmAgg> km_buckets_;
  std::map<AccountMapKey, PickupAgg> pickup_buckets_;
  std::map<AccountMapKey, EquipmentAgg> equipment_buckets_;
  std::map<AccountMapKey, TalentsAgg> talents_buckets_;

  std::string open_date_;
  std::ofstream file_;
  std::thread worker_;
};

}  // namespace florr::core
