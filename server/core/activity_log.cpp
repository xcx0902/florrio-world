#include "core/activity_log.hpp"

#include "core/json.hpp"

#include <algorithm>
#include <array>
#include <charconv>
#include <cstdio>
#include <functional>
#include <optional>
#include <set>
#include <unordered_set>

namespace florr::core {
namespace {

constexpr std::int64_t kUtc8OffsetMs = 8LL * 3600LL * 1000LL;
constexpr std::int64_t kMsPerDay = 86400LL * 1000LL;

struct CivilDate {
  std::int64_t year{};
  unsigned month{};
  unsigned day{};
};

// Howard Hinnant's civil-from-days algorithm (pure integer, TZ-independent).
CivilDate civil_from_days(std::int64_t z) {
  z += 719468;
  const std::int64_t era = (z >= 0 ? z : z - 146096) / 146097;
  const auto doe = static_cast<std::uint64_t>(z - era * 146097);
  const std::uint64_t yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
  std::int64_t y = static_cast<std::int64_t>(yoe) + era * 400;
  const std::uint64_t doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
  const std::uint64_t mp = (5 * doy + 2) / 153;
  const unsigned d = static_cast<unsigned>(doy - (153 * mp + 2) / 5 + 1);
  const unsigned m = static_cast<unsigned>(mp < 10 ? mp + 3 : mp - 9);
  y += (m <= 2 ? 1 : 0);
  return {y, m, d};
}

std::int64_t days_from_civil(std::int64_t y, unsigned m, unsigned d) {
  y -= m <= 2 ? 1 : 0;
  const std::int64_t era = (y >= 0 ? y : y - 399) / 400;
  const auto yoe = static_cast<std::uint64_t>(y - era * 400);
  const std::uint64_t doy = (153 * (m > 2 ? m - 3 : m + 9) + 2) / 5 + d - 1;
  const std::uint64_t doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return era * 146097 + static_cast<std::int64_t>(doe) - 719468;
}

std::int64_t utc8_day_number(std::int64_t unix_ms) {
  const std::int64_t shifted = unix_ms + kUtc8OffsetMs;
  return shifted >= 0 ? shifted / kMsPerDay : (shifted - kMsPerDay + 1) / kMsPerDay;
}

std::int64_t now_unix_ms() {
  return std::chrono::duration_cast<std::chrono::milliseconds>(
             std::chrono::system_clock::now().time_since_epoch())
      .count();
}

std::string sanitize_ua(std::string_view raw) {
  constexpr std::size_t kMaxUa = 240;
  std::string out;
  out.reserve(std::min(raw.size(), kMaxUa));
  for (const unsigned char c : raw) {
    if (out.size() >= kMaxUa) break;
    if (c < 0x20 || c == 0x7f) continue;
    out.push_back(static_cast<char>(c));
  }
  return out;
}

bool contains_ci(std::string_view haystack, std::string_view needle) {
  if (needle.empty() || haystack.size() < needle.size()) return false;
  for (std::size_t i = 0; i + needle.size() <= haystack.size(); ++i) {
    bool match = true;
    for (std::size_t j = 0; j < needle.size(); ++j) {
      unsigned char a = static_cast<unsigned char>(haystack[i + j]);
      unsigned char b = static_cast<unsigned char>(needle[j]);
      if (a >= 'A' && a <= 'Z') a = static_cast<unsigned char>(a - 'A' + 'a');
      if (b >= 'A' && b <= 'Z') b = static_cast<unsigned char>(b - 'A' + 'a');
      if (a != b) {
        match = false;
        break;
      }
    }
    if (match) return true;
  }
  return false;
}

std::optional<std::int64_t> parse_log_filename_day(std::string_view name) {
  // Format: activity-YYYY-MM-DD.jsonl (25 chars)
  if (name.size() != 25 || !name.starts_with("activity-") || !name.ends_with(".jsonl")) {
    return std::nullopt;
  }
  if (name[13] != '-' || name[16] != '-') return std::nullopt;
  auto parse_digits = [&](std::size_t pos, std::size_t len) -> std::optional<int> {
    int v = 0;
    for (std::size_t i = 0; i < len; ++i) {
      const char c = name[pos + i];
      if (c < '0' || c > '9') return std::nullopt;
      v = v * 10 + (c - '0');
    }
    return v;
  };
  const auto y = parse_digits(9, 4);
  const auto m = parse_digits(14, 2);
  const auto d = parse_digits(17, 2);
  if (!y || !m || !d || *m < 1 || *m > 12 || *d < 1 || *d > 31) return std::nullopt;
  return days_from_civil(*y, static_cast<unsigned>(*m), static_cast<unsigned>(*d));
}

}  // namespace

ParsedUserAgent parse_user_agent(std::string_view ua) {
  ParsedUserAgent out{"Unknown", "Unknown"};
  if (ua.empty()) return out;

  if (contains_ci(ua, "MicroMessenger")) out.browser = "WeChat";
  else if (contains_ci(ua, "QQBrowser") || contains_ci(ua, " QQ/")) out.browser = "QQ";
  else if (contains_ci(ua, "Edg/") || contains_ci(ua, "EdgA/") || contains_ci(ua, "EdgiOS/")) {
    out.browser = "Edge";
  } else if (contains_ci(ua, "OPR/") || contains_ci(ua, "Opera")) {
    out.browser = "Opera";
  } else if (contains_ci(ua, "Electron/")) {
    out.browser = "Electron";
  } else if (contains_ci(ua, "Firefox/") || contains_ci(ua, "FxiOS/")) {
    out.browser = "Firefox";
  } else if (contains_ci(ua, "Chrome/") || contains_ci(ua, "CriOS/")) {
    out.browser = "Chrome";
  } else if (contains_ci(ua, "Safari/")) {
    out.browser = "Safari";
  } else if (contains_ci(ua, "curl/")) {
    out.browser = "curl";
  } else if (contains_ci(ua, "python")) {
    out.browser = "Python";
  } else if (contains_ci(ua, "node")) {
    out.browser = "Node";
  }

  if (contains_ci(ua, "Android")) out.os = "Android";
  else if (contains_ci(ua, "iPhone") || contains_ci(ua, "iPad") || contains_ci(ua, "iPod")) {
    out.os = "iOS";
  } else if (contains_ci(ua, "Windows")) {
    out.os = "Windows";
  } else if (contains_ci(ua, "CrOS")) {
    out.os = "ChromeOS";
  } else if (contains_ci(ua, "Mac OS X") || contains_ci(ua, "Macintosh")) {
    out.os = "macOS";
  } else if (contains_ci(ua, "Linux")) {
    out.os = "Linux";
  }
  return out;
}

std::string format_utc8_date(std::int64_t unix_ms) {
  const auto date = civil_from_days(utc8_day_number(unix_ms));
  char buf[32];
  std::snprintf(buf, sizeof(buf), "%04lld-%02u-%02u",
                static_cast<long long>(date.year), date.month, date.day);
  return std::string(buf);
}

std::string format_utc8_iso(std::int64_t unix_ms) {
  const std::int64_t shifted = unix_ms + kUtc8OffsetMs;
  const std::int64_t day = utc8_day_number(unix_ms);
  const auto date = civil_from_days(day);
  std::int64_t rem = shifted - day * kMsPerDay;
  if (rem < 0) rem += kMsPerDay;
  const unsigned hour = static_cast<unsigned>(rem / 3600000LL);
  rem %= 3600000LL;
  const unsigned minute = static_cast<unsigned>(rem / 60000LL);
  rem %= 60000LL;
  const unsigned second = static_cast<unsigned>(rem / 1000LL);
  const unsigned millis = static_cast<unsigned>(rem % 1000LL);
  char buf[48];
  std::snprintf(buf, sizeof(buf), "%04lld-%02u-%02uT%02u:%02u:%02u.%03u+08:00",
                static_cast<long long>(date.year), date.month, date.day, hour, minute, second,
                millis);
  return std::string(buf);
}

ActivityLog::ActivityLog(Config config) : config_(std::move(config)) {
  if (config_.max_queue == 0) config_.max_queue = 65536;
  if (config_.recent_limit == 0) config_.recent_limit = 500;
  if (config_.aggregation_window_ms == 0) config_.aggregation_window_ms = 60000;
  enabled_ = !config_.directory.empty() || !config_.write_files;
  if (!enabled_) return;
  if (config_.write_files) {
    std::error_code ec;
    std::filesystem::create_directories(config_.directory, ec);
    if (ec) {
      enabled_ = false;
      return;
    }
  }
  worker_ = std::thread([this] { worker_loop(); });
}

ActivityLog::~ActivityLog() {
  if (!enabled_) return;
  {
    std::lock_guard lock(queue_mutex_);
    stopping_ = true;
  }
  queue_cv_.notify_one();
  if (worker_.joinable()) worker_.join();
}

void ActivityLog::record(Event event) {
  if (!enabled_) return;
  if (event.ts_ms <= 0) event.ts_ms = now_unix_ms();
  bool notify = false;
  {
    std::lock_guard lock(queue_mutex_);
    if (stopping_) return;
    if (queue_.size() >= config_.max_queue) {
      dropped_events_.fetch_add(1, std::memory_order_relaxed);
      return;
    }
    const bool was_empty = queue_.empty();
    queue_.push_back(std::move(event));
    notify = was_empty || queue_.size() >= 256;
  }
  if (notify) queue_cv_.notify_one();
}

void ActivityLog::flush(bool flush_aggregations) {
  if (!enabled_) return;
  std::unique_lock lock(queue_mutex_);
  if (stopping_) return;
  const auto target = ++flush_requested_;
  if (flush_aggregations) flush_aggregations_requested_ = true;
  queue_cv_.notify_one();
  flush_cv_.wait(lock, [&] { return flush_completed_ >= target || stopping_; });
}

std::vector<std::string> ActivityLog::recent(std::size_t limit, std::string_view account_filter,
                                             std::string_view event_filter) const {
  std::vector<std::string> out;
  if (!enabled_ || limit == 0) return out;
  std::lock_guard lock(recent_mutex_);
  out.reserve(std::min(limit, recent_.size()));
  for (auto it = recent_.rbegin(); it != recent_.rend() && out.size() < limit; ++it) {
    if (!account_filter.empty() && it->account != account_filter) continue;
    if (!event_filter.empty() && it->event != event_filter) continue;
    out.push_back(it->line);
  }
  return out;
}

namespace {
std::optional<std::int64_t> extract_line_ts(std::string_view line) {
  const auto pos = line.find("\"ts\":");
  if (pos == std::string_view::npos) return std::nullopt;
  std::size_t i = pos + 5;
  while (i < line.size() && line[i] == ' ') ++i;
  std::int64_t value{};
  const auto [end, ec] = std::from_chars(line.data() + i, line.data() + line.size(), value);
  if (ec != std::errc{}) return std::nullopt;
  return value;
}

std::string_view extract_line_string(std::string_view line, std::string_view key_prefix) {
  const auto pos = line.find(key_prefix);
  if (pos == std::string_view::npos) return {};
  const std::size_t start = pos + key_prefix.size();
  for (std::size_t i = start; i < line.size(); ++i) {
    if (line[i] == '\\') {
      ++i;
      continue;
    }
    if (line[i] == '"') {
      return line.substr(start, i - start);
    }
  }
  return {};
}

bool valid_date_str(std::string_view s) {
  if (s.size() != 10 || s[4] != '-' || s[7] != '-') return false;
  for (std::size_t i = 0; i < 10; ++i) {
    if (i == 4 || i == 7) continue;
    if (s[i] < '0' || s[i] > '9') return false;
  }
  return true;
}

struct ParsedCursor {
  int pass{1};
  std::string date;
  std::uint64_t offset{};
  bool valid{};
};

ParsedCursor parse_scan_cursor(std::string_view raw) {
  ParsedCursor c;
  if (raw.empty()) return c;
  if (raw.starts_with("p1:")) {
    c.pass = 1;
    raw.remove_prefix(3);
  } else if (raw.starts_with("p2:")) {
    c.pass = 2;
    raw.remove_prefix(3);
  }
  const auto colon = raw.find(':');
  if (colon == std::string_view::npos) return c;
  const auto d = raw.substr(0, colon);
  const auto off_sv = raw.substr(colon + 1);
  if (!valid_date_str(d) || off_sv.empty()) return c;
  std::uint64_t off{};
  const auto [end, ec] = std::from_chars(off_sv.data(), off_sv.data() + off_sv.size(), off);
  if (ec != std::errc{} || end != off_sv.data() + off_sv.size()) return c;
  c.date = std::string(d);
  c.offset = off;
  c.valid = true;
  return c;
}

struct SliceScanStats {
  std::size_t scanned_files{};
  std::size_t scanned_lines{};
  std::uint64_t slice_bytes{};
  std::uint64_t cumulative_bytes{};
  std::uint64_t total_bytes{};
  std::string next_cursor;
  bool stopped_early{};
  bool budget_reached{};
};

template <typename OnLine>
SliceScanStats scan_reverse_slice(const std::filesystem::path& dir,
                                  const std::vector<std::string>& selected_dates,
                                  const ParsedCursor& cursor, std::size_t max_slice_bytes,
                                  OnLine&& on_line) {
  SliceScanStats st;
  if (selected_dates.empty()) return st;

  std::vector<std::uint64_t> sizes(selected_dates.size(), 0);
  for (std::size_t i = 0; i < selected_dates.size(); ++i) {
    std::error_code ec;
    const auto sz = std::filesystem::file_size(dir / ("activity-" + selected_dates[i] + ".jsonl"), ec);
    if (!ec) {
      sizes[i] = sz;
      st.total_bytes += sz;
    }
  }
  if (st.total_bytes == 0) return st;

  std::size_t start_idx = 0;
  std::uint64_t start_remaining = sizes[0];
  std::uint64_t bytes_before = 0;
  if (cursor.valid) {
    bool found = false;
    for (std::size_t i = 0; i < selected_dates.size(); ++i) {
      if (selected_dates[i] == cursor.date) {
        start_idx = i;
        start_remaining = std::min<std::uint64_t>(cursor.offset, sizes[i]);
        bytes_before += sizes[i] - start_remaining;
        found = true;
        break;
      }
      if (selected_dates[i] < cursor.date) {
        start_idx = i;
        start_remaining = sizes[i];
        found = true;
        break;
      }
      bytes_before += sizes[i];
    }
    if (!found) {
      st.cumulative_bytes = st.total_bytes;
      return st;
    }
  }

  constexpr std::size_t kMaxChunkBytes = 256u * 1024u;
  const std::size_t budget = std::max<std::size_t>(256u, max_slice_bytes);
  const std::size_t chunk_bytes = std::min<std::size_t>(kMaxChunkBytes, budget);
  std::string buffer(chunk_bytes, '\0');

  for (std::size_t idx = start_idx; idx < selected_dates.size(); ++idx) {
    const auto& d = selected_dates[idx];
    std::uint64_t remaining = (idx == start_idx) ? start_remaining : sizes[idx];
    if (remaining == 0) continue;

    std::ifstream in(dir / ("activity-" + d + ".jsonl"), std::ios::binary);
    if (!in.is_open()) continue;
    ++st.scanned_files;

    std::string carry;
    while (remaining > 0) {
      const std::size_t to_read =
          static_cast<std::size_t>(std::min<std::uint64_t>(remaining, chunk_bytes));
      const std::uint64_t chunk_base = remaining - to_read;
      remaining = chunk_base;
      in.seekg(static_cast<std::streamoff>(chunk_base), std::ios::beg);
      in.read(buffer.data(), static_cast<std::streamsize>(to_read));
      const auto got = static_cast<std::size_t>(in.gcount());
      if (got == 0) break;
      st.slice_bytes += got;

      std::string chunk;
      chunk.reserve(got + carry.size());
      chunk.append(buffer.data(), got);
      chunk.append(carry);
      carry.clear();

      std::size_t line_end = chunk.size();
      while (line_end > 0) {
        const auto nl = chunk.rfind('\n', line_end - 1);
        if (nl == std::string::npos) {
          if (remaining > 0) {
            carry = chunk.substr(0, line_end);
            break;
          }
          std::string_view sv(chunk.data(), line_end);
          if (!sv.empty() && sv.back() == '\r') sv.remove_suffix(1);
          if (!sv.empty()) {
            ++st.scanned_lines;
            if (on_line(sv)) {
              st.stopped_early = true;
              const std::uint64_t resume_off = chunk_base + line_end;
              st.next_cursor = d + ":" + std::to_string(resume_off);
              st.cumulative_bytes = std::min(st.total_bytes, bytes_before + st.slice_bytes);
              return st;
            }
          }
          break;
        }
        std::string_view sv(chunk.data() + nl + 1, line_end - (nl + 1));
        if (!sv.empty() && sv.back() == '\r') sv.remove_suffix(1);
        if (!sv.empty()) {
          ++st.scanned_lines;
          if (on_line(sv)) {
            st.stopped_early = true;
            // Line was NOT accepted (or hit limit); resume cleanly right at its end so next slice starts with it.
            const std::uint64_t resume_off = chunk_base + line_end;
            st.next_cursor = d + ":" + std::to_string(resume_off);
            st.cumulative_bytes = std::min(st.total_bytes, bytes_before + st.slice_bytes);
            return st;
          }
        }
        line_end = nl;
      }

      const std::uint64_t resume_off = chunk_base + carry.size();
      const bool made_progress =
          idx > start_idx || remaining == 0 || resume_off < start_remaining;
      if (st.slice_bytes >= budget && made_progress) {
        st.budget_reached = true;
        if (resume_off > 0) {
          st.next_cursor = d + ":" + std::to_string(resume_off);
        } else if (idx + 1 < selected_dates.size()) {
          for (std::size_t j = idx + 1; j < selected_dates.size(); ++j) {
            if (sizes[j] > 0) {
              st.next_cursor = selected_dates[j] + ":" + std::to_string(sizes[j]);
              break;
            }
          }
        }
        st.cumulative_bytes =
            std::min(st.total_bytes, bytes_before + st.slice_bytes -
                                         std::min<std::uint64_t>(st.slice_bytes, carry.size()));
        return st;
      }
    }
  }

  st.cumulative_bytes = st.total_bytes;
  return st;
}
}  // namespace

std::vector<std::string> ActivityLog::available_dates() const {
  std::vector<std::string> dates;
  if (!enabled_ || !config_.write_files || config_.directory.empty()) return dates;
  std::error_code ec;
  for (const auto& entry : std::filesystem::directory_iterator(config_.directory, ec)) {
    if (ec || !entry.is_regular_file(ec)) continue;
    const auto name = entry.path().filename().string();
    if (parse_log_filename_day(name)) {
      dates.push_back(name.substr(9, 10));
    }
  }
  std::sort(dates.begin(), dates.end(), std::greater<>{});
  return dates;
}

ActivityLog::QueryResult ActivityLog::query(const Query& filter) const {
  QueryResult result;
  if (!enabled_) return result;
  const std::size_t limit = std::clamp<std::size_t>(filter.limit ? filter.limit : 150, 1, 500);
  result.available_dates = available_dates();
  const auto parsed_cursor = parse_scan_cursor(filter.cursor);

  const std::string date_from = valid_date_str(filter.date_from) ? filter.date_from : std::string{};
  const std::string date_to = valid_date_str(filter.date_to) ? filter.date_to : std::string{};
  std::unordered_set<std::string> event_set;
  for (const auto& ev : filter.events) {
    if (!ev.empty()) event_set.insert(ev);
  }
  const std::string account_needle =
      filter.account.empty() ? std::string{} : ("\"account\":\"" + filter.account + "\"");

  auto matches_line = [&](std::string_view line, std::int64_t& out_ts) -> bool {
    if (line.size() < 16 || line.front() != '{') return false;
    if (!account_needle.empty() && line.find(account_needle) == std::string_view::npos) {
      return false;
    }
    if (!filter.ip.empty() && line.find(filter.ip) == std::string_view::npos) {
      return false;
    }
    const auto ts = extract_line_ts(line);
    if (!ts) return false;
    out_ts = *ts;
    if (filter.before_ts_ms > 0 && *ts >= filter.before_ts_ms) return false;
    if (filter.since_ms > 0 && *ts < filter.since_ms) return false;
    if (filter.until_ms > 0 && *ts > filter.until_ms) return false;
    if (!date_from.empty() || !date_to.empty()) {
      const auto d = format_utc8_date(*ts);
      if (!date_from.empty() && d < date_from) return false;
      if (!date_to.empty() && d > date_to) return false;
    }
    if (!event_set.empty()) {
      const auto ev = extract_line_string(line, "\"event\":\"");
      if (ev.empty() || !event_set.contains(std::string(ev))) return false;
    }
    if (!filter.ip.empty()) {
      const auto ip = extract_line_string(line, "\"ip\":\"");
      if (ip.find(filter.ip) == std::string_view::npos) return false;
    }
    if (!filter.query.empty() && !contains_ci(line, filter.query)) return false;
    return true;
  };

  std::set<std::pair<std::int64_t, std::size_t>> seen;
  std::hash<std::string_view> hasher;
  auto push_match = [&](std::int64_t ts, std::string_view line) -> bool {
    if (!seen.emplace(ts, hasher(line)).second) return false;
    if (result.entries.size() >= limit) {
      result.has_more = true;
      return true;
    }
    result.entries.emplace_back(line);
    return false;
  };

  // 1. Select all matching date files (newest first, no arbitrary 3-day cutoff when searching).
  std::vector<std::string> selected_dates;
  if (config_.write_files && !config_.directory.empty()) {
    for (const auto& d : result.available_dates) {
      if (!date_from.empty() && d < date_from) continue;
      if (!date_to.empty() && d > date_to) continue;
      selected_dates.push_back(d);
    }
  }

  // 2. When no disk files exist (memory-only mode or pre-first-flush), scan the in-memory ring.
  if (selected_dates.empty()) {
    if (!parsed_cursor.valid) {
      std::vector<std::string> recent_snapshot;
      {
        std::lock_guard lock(recent_mutex_);
        recent_snapshot.reserve(recent_.size());
        for (auto it = recent_.rbegin(); it != recent_.rend(); ++it) {
          recent_snapshot.push_back(it->line);
        }
      }
      for (const auto& line : recent_snapshot) {
        std::int64_t ts{};
        if (matches_line(line, ts)) {
          if (push_match(ts, line)) break;
        }
      }
    }
    result.done = true;
    return result;
  }

  // 3. Resumable reverse-chunked scan (64 MiB default per HTTP slice, unlimited across slices).
  // Disk files contain every emitted line; scanning disk directly guarantees zero cross-slice overlap.
  const auto st = scan_reverse_slice(
      config_.directory, selected_dates, parsed_cursor,
      filter.max_scan_bytes ? filter.max_scan_bytes : (64u * 1024u * 1024u),
      [&](std::string_view sv) -> bool {
        std::int64_t ts{};
        if (matches_line(sv, ts)) {
          return push_match(ts, sv);
        }
        return false;
      });
  result.scanned_files = st.scanned_files;
  result.scanned_lines = st.scanned_lines;
  result.scanned_bytes = st.cumulative_bytes;
  result.total_bytes = st.total_bytes;
  result.next_cursor = st.next_cursor;
  result.truncated = st.budget_reached && !st.next_cursor.empty();
  result.has_more = result.has_more || !st.next_cursor.empty();
  result.done = st.next_cursor.empty();
  return result;
}

ActivityLog::ForensicResult ActivityLog::forensic_account(
    std::string_view account_pub, std::string_view account_name, std::string_view raw_from,
    std::string_view raw_to, std::string_view raw_cursor,
    const std::vector<std::string>& known_ips, std::size_t max_scan_bytes) const {
  ForensicResult result;
  if (!enabled_ || account_pub.empty()) return result;
  const auto dates = available_dates();
  const std::string date_from = valid_date_str(raw_from) ? std::string(raw_from) : std::string{};
  const std::string date_to = valid_date_str(raw_to) ? std::string(raw_to) : std::string{};
  const std::string acc_needle = "\"account\":\"" + std::string(account_pub) + "\"";
  const auto parsed_cursor = parse_scan_cursor(raw_cursor);
  const std::size_t slice_budget = max_scan_bytes ? max_scan_bytes : (64u * 1024u * 1024u);

  struct Key {
    std::string ip;
    std::string browser;
    std::string os;
    auto operator<=>(const Key&) const = default;
  };
  std::map<Key, ForensicIpDevice> by_dev;
  std::unordered_set<std::string> touched_ips(known_ips.begin(), known_ips.end());
  std::vector<std::pair<std::int64_t, std::string>> auth_lines;
  std::set<std::pair<std::int64_t, std::size_t>> target_seen;
  std::set<std::pair<std::int64_t, std::size_t>> auth_seen;
  std::map<std::string, std::map<std::string, std::string>> linked_map;
  std::hash<std::string_view> hasher;

  auto ingest_target = [&](std::string_view line) {
    if (line.size() < 16 || line.front() != '{') return;
    if (line.find(acc_needle) == std::string_view::npos) return;
    const auto ts = extract_line_ts(line);
    if (!ts) return;
    if (!date_from.empty() || !date_to.empty()) {
      const auto d = format_utc8_date(*ts);
      if (!date_from.empty() && d < date_from) return;
      if (!date_to.empty() && d > date_to) return;
    }
    if (!target_seen.emplace(*ts, hasher(line)).second) return;
    const std::string ip(extract_line_string(line, "\"ip\":\""));
    const std::string browser(extract_line_string(line, "\"browser\":\""));
    const std::string os(extract_line_string(line, "\"os\":\""));
    const std::string ev(extract_line_string(line, "\"event\":\""));
    if (!ip.empty()) touched_ips.insert(ip);
    Key key{ip, browser, os};
    auto& dev = by_dev[key];
    if (dev.count == 0) {
      dev.ip = ip;
      dev.browser = browser;
      dev.os = os;
      dev.first_ts_ms = *ts;
      dev.last_ts_ms = *ts;
    } else {
      dev.first_ts_ms = std::min(dev.first_ts_ms, *ts);
      dev.last_ts_ms = std::max(dev.last_ts_ms, *ts);
    }
    ++dev.count;
    if (!ev.empty()) {
      ++dev.events[ev];
      if (ev == "reset_password" || ev == "account_login" || ev == "account_login_failed" ||
          ev == "shop_buy" || ev == "npc" || ev == "register") {
        dev.has_sensitive = true;
      }
      if (ev == "reset_password" || ev == "account_login" || ev == "account_login_failed" ||
          ev == "register") {
        if (auth_seen.emplace(*ts, hasher(line)).second) {
          auth_lines.emplace_back(*ts, std::string(line));
        }
      }
    }
  };

  auto inspect_ip_line = [&](std::string_view sv) {
    if (sv.size() < 16 || sv.front() != '{') return;
    const auto ip_sv = extract_line_string(sv, "\"ip\":\"");
    if (ip_sv.empty()) return;
    const std::string ip(ip_sv);
    if (!touched_ips.contains(ip)) return;
    const auto ev = extract_line_string(sv, "\"event\":\"");
    const auto acc = extract_line_string(sv, "\"account\":\"");
    const auto nm = extract_line_string(sv, "\"name\":\"");
    if (!acc.empty() && acc != account_pub &&
        (account_name.empty() || !contains_ci(nm, account_name) || nm.size() != account_name.size())) {
      auto& bucket = linked_map[ip];
      if (bucket.size() < 40) {
        auto& slot = bucket[std::string(acc)];
        if (slot.empty() && !nm.empty()) slot = std::string(nm);
      }
    }
    if (ev == "reset_password" || ev == "account_login" || ev == "account_login_failed" ||
        ev == "register") {
      if (const auto ts = extract_line_ts(sv)) {
        if (auth_seen.emplace(*ts, hasher(sv)).second) {
          auth_lines.emplace_back(*ts, std::string(sv));
        }
      }
    }
  };

  std::vector<std::string> selected_dates;
  for (const auto& d : dates) {
    if (!date_from.empty() && d < date_from) continue;
    if (!date_to.empty() && d > date_to) continue;
    selected_dates.push_back(d);
  }

  std::uint64_t single_pass_total = 0;
  if (config_.write_files && !config_.directory.empty()) {
    for (const auto& d : selected_dates) {
      std::error_code ec;
      const auto sz = std::filesystem::file_size(config_.directory / ("activity-" + d + ".jsonl"), ec);
      if (!ec) single_pass_total += sz;
    }
  }
  result.total_bytes = single_pass_total * 2;

  const bool run_pass1 = !parsed_cursor.valid || parsed_cursor.pass == 1;
  bool enter_pass2 = parsed_cursor.valid && parsed_cursor.pass == 2;
  ParsedCursor p2_cursor = enter_pass2 ? parsed_cursor : ParsedCursor{};

  const bool has_disk_files =
      config_.write_files && !config_.directory.empty() && !selected_dates.empty();

  if (run_pass1) {
    if (has_disk_files) {
      const auto st1 = scan_reverse_slice(
          config_.directory, selected_dates, parsed_cursor, slice_budget,
          [&](std::string_view sv) -> bool {
            if (sv.find(acc_needle) != std::string_view::npos) ingest_target(sv);
            return false;
          });
      result.scanned_files += st1.scanned_files;
      result.scanned_lines += st1.scanned_lines;
      result.scanned_bytes = st1.cumulative_bytes;
      if (!st1.next_cursor.empty()) {
        result.next_cursor = "p1:" + st1.next_cursor;
        result.truncated = true;
        result.done = false;
      } else if (!touched_ips.empty()) {
        if (!parsed_cursor.valid && single_pass_total * 2 <= slice_budget) {
          // Small log fits in one slice: run pass 2 immediately for 1-roundtrip completion.
          enter_pass2 = true;
          p2_cursor = ParsedCursor{};
        } else {
          // Hand off pass 2 to the next slice so every HTTP request stays snappy.
          for (const auto& d : selected_dates) {
            std::error_code ec;
            const auto sz =
                std::filesystem::file_size(config_.directory / ("activity-" + d + ".jsonl"), ec);
            if (!ec && sz > 0) {
              result.next_cursor = "p2:" + d + ":" + std::to_string(sz);
              result.truncated = true;
              result.done = false;
              break;
            }
          }
        }
      } else {
        result.scanned_bytes = result.total_bytes;
        result.done = true;
      }
    } else {
      {
        std::lock_guard lock(recent_mutex_);
        for (const auto& entry : recent_) ingest_target(entry.line);
      }
      if (!touched_ips.empty()) {
        std::lock_guard lock(recent_mutex_);
        for (const auto& entry : recent_) inspect_ip_line(entry.line);
      }
      result.done = true;
    }
  }

  if (enter_pass2 && !touched_ips.empty() && has_disk_files) {
    const auto st2 = scan_reverse_slice(
        config_.directory, selected_dates, p2_cursor, slice_budget,
        [&](std::string_view sv) -> bool {
          inspect_ip_line(sv);
          return false;
        });
    result.scanned_files += st2.scanned_files;
    result.scanned_lines += st2.scanned_lines;
    result.scanned_bytes = single_pass_total + st2.cumulative_bytes;
    if (!st2.next_cursor.empty()) {
      result.next_cursor = "p2:" + st2.next_cursor;
      result.truncated = true;
      result.done = false;
    } else {
      result.next_cursor.clear();
      result.truncated = false;
      result.done = true;
    }
  }

  for (const auto& [ip, accs] : linked_map) {
    auto& out = result.linked_accounts[ip];
    out.reserve(accs.size());
    for (const auto& [pub, nm] : accs) out.emplace_back(pub, nm);
    std::sort(out.begin(), out.end(), [](const auto& a, const auto& b) {
      if (a.second != b.second) return a.second < b.second;
      return a.first < b.first;
    });
  }

  result.ip_devices.reserve(by_dev.size());
  for (auto& [_, dev] : by_dev) result.ip_devices.push_back(std::move(dev));
  std::sort(result.ip_devices.begin(), result.ip_devices.end(),
            [](const ForensicIpDevice& a, const ForensicIpDevice& b) {
              if (a.count != b.count) return a.count > b.count;
              return a.last_ts_ms > b.last_ts_ms;
            });

  std::sort(auth_lines.begin(), auth_lines.end(),
            [](const auto& a, const auto& b) { return a.first > b.first; });
  if (auth_lines.size() > 60) auth_lines.resize(60);
  result.auth_events.reserve(auth_lines.size());
  for (auto& [_, ln] : auth_lines) result.auth_events.push_back(std::move(ln));
  return result;
}

ActivityLog::SuspectsResult ActivityLog::suspect_ips(
    std::string_view raw_from, std::string_view raw_to, std::string_view raw_cursor,
    const std::vector<std::string>& known_hot_ips, std::size_t max_scan_bytes) const {
  SuspectsResult result;
  if (!enabled_) return result;
  result.available_dates = available_dates();
  const std::string date_from = valid_date_str(raw_from) ? std::string(raw_from) : std::string{};
  const std::string date_to = valid_date_str(raw_to) ? std::string(raw_to) : std::string{};
  const auto parsed_cursor = parse_scan_cursor(raw_cursor);
  const std::size_t slice_budget = max_scan_bytes ? max_scan_bytes : (64u * 1024u * 1024u);

  struct Acc {
    std::uint64_t failed{};
    std::uint64_t throttled{};
    std::uint64_t resets{};
    std::uint64_t logins{};
    std::int64_t last_ts{};
    std::set<std::string> targets;
    std::map<std::string, std::string> linked;
  };
  std::map<std::string, Acc> by_ip;
  std::set<std::pair<std::int64_t, std::size_t>> seen_lines;
  std::hash<std::string_view> hasher;

  auto ingest = [&](std::string_view sv) {
    if (sv.size() < 16 || sv.front() != '{') return;
    const bool maybe_auth =
        sv.find("\"account_login_failed\"") != std::string_view::npos ||
        sv.find("\"reset_password\"") != std::string_view::npos ||
        sv.find("\"account_login\"") != std::string_view::npos;
    if (!maybe_auth) return;
    const auto ts = extract_line_ts(sv);
    if (!ts) return;
    if (!date_from.empty() || !date_to.empty()) {
      const auto d = format_utc8_date(*ts);
      if (!date_from.empty() && d < date_from) return;
      if (!date_to.empty() && d > date_to) return;
    }
    if (!seen_lines.emplace(*ts, hasher(sv)).second) return;
    const std::string ip(extract_line_string(sv, "\"ip\":\""));
    if (ip.empty()) return;
    const auto ev = extract_line_string(sv, "\"event\":\"");
    auto& a = by_ip[ip];
    a.last_ts = std::max(a.last_ts, *ts);
    const std::string nm(extract_line_string(sv, "\"name\":\""));
    const std::string acc(extract_line_string(sv, "\"account\":\""));
    if (ev == "account_login_failed") {
      ++a.failed;
      if (sv.find("\"status\":429") != std::string_view::npos) ++a.throttled;
      if (!nm.empty() && a.targets.size() < 30) a.targets.insert(nm);
    } else if (ev == "reset_password") {
      ++a.resets;
      if (!nm.empty() && a.targets.size() < 30) a.targets.insert(nm);
    } else if (ev == "account_login") {
      ++a.logins;
    }
    if (!acc.empty() && a.linked.size() < 30) {
      auto& slot = a.linked[acc];
      if (slot.empty() && !nm.empty()) slot = nm;
    }
  };

  std::vector<std::string> selected_dates;
  for (const auto& d : result.available_dates) {
    if (!date_from.empty() && d < date_from) continue;
    if (!date_to.empty() && d > date_to) continue;
    selected_dates.push_back(d);
    if (date_from.empty() && date_to.empty() && selected_dates.size() >= 7) break;
  }

  std::uint64_t single_pass_total = 0;
  if (config_.write_files && !config_.directory.empty()) {
    for (const auto& d : selected_dates) {
      std::error_code ec;
      const auto sz = std::filesystem::file_size(config_.directory / ("activity-" + d + ".jsonl"), ec);
      if (!ec) single_pass_total += sz;
    }
  }
  result.total_bytes = single_pass_total * 2;

  const bool run_pass1 = !parsed_cursor.valid || parsed_cursor.pass == 1;
  bool enter_pass2 = parsed_cursor.valid && parsed_cursor.pass == 2;
  ParsedCursor p2_cursor = enter_pass2 ? parsed_cursor : ParsedCursor{};
  std::unordered_set<std::string> hot_ips(known_hot_ips.begin(), known_hot_ips.end());

  const bool has_disk_files =
      config_.write_files && !config_.directory.empty() && !selected_dates.empty();

  if (run_pass1) {
    if (has_disk_files) {
      const auto st1 = scan_reverse_slice(
          config_.directory, selected_dates, parsed_cursor, slice_budget,
          [&](std::string_view sv) -> bool {
            ingest(sv);
            return false;
          });
      result.scanned_files += st1.scanned_files;
      result.scanned_lines += st1.scanned_lines;
      result.scanned_bytes = st1.cumulative_bytes;
      for (const auto& [ip, a] : by_ip) {
        if (a.failed >= 3 || a.resets >= 1) hot_ips.insert(ip);
      }
      if (!st1.next_cursor.empty()) {
        result.next_cursor = "p1:" + st1.next_cursor;
        result.truncated = true;
        result.done = false;
      } else if (!hot_ips.empty()) {
        if (!parsed_cursor.valid && single_pass_total * 2 <= slice_budget) {
          enter_pass2 = true;
          p2_cursor = ParsedCursor{};
        } else {
          for (const auto& d : selected_dates) {
            std::error_code ec;
            const auto sz =
                std::filesystem::file_size(config_.directory / ("activity-" + d + ".jsonl"), ec);
            if (!ec && sz > 0) {
              result.next_cursor = "p2:" + d + ":" + std::to_string(sz);
              result.truncated = true;
              result.done = false;
              break;
            }
          }
        }
      } else {
        result.scanned_bytes = result.total_bytes;
        result.done = true;
      }
    } else {
      std::lock_guard lock(recent_mutex_);
      for (const auto& entry : recent_) ingest(entry.line);
      result.done = true;
    }
  }

  if (enter_pass2 && !hot_ips.empty() && has_disk_files) {
    const auto st2 = scan_reverse_slice(
        config_.directory, selected_dates, p2_cursor, slice_budget,
        [&](std::string_view sv) -> bool {
          const auto ip_sv = extract_line_string(sv, "\"ip\":\"");
          if (ip_sv.empty()) return false;
          const std::string ip(ip_sv);
          if (!hot_ips.contains(ip)) return false;
          const auto acc = extract_line_string(sv, "\"account\":\"");
          if (acc.empty()) return false;
          auto& linked = by_ip[ip].linked;
          if (linked.size() < 30) {
            auto& slot = linked[std::string(acc)];
            if (slot.empty()) {
              const auto nm = extract_line_string(sv, "\"name\":\"");
              if (!nm.empty()) slot = std::string(nm);
            }
          }
          return false;
        });
    result.scanned_files += st2.scanned_files;
    result.scanned_lines += st2.scanned_lines;
    result.scanned_bytes = single_pass_total + st2.cumulative_bytes;
    if (!st2.next_cursor.empty()) {
      result.next_cursor = "p2:" + st2.next_cursor;
      result.truncated = true;
      result.done = false;
    } else {
      result.next_cursor.clear();
      result.truncated = false;
      result.done = true;
    }
  }

  for (auto& [ip, a] : by_ip) {
    if (a.failed == 0 && a.resets == 0 && a.linked.empty()) continue;
    SuspectIpEntry entry;
    entry.ip = ip;
    entry.failed_logins = a.failed;
    entry.throttled_logins = a.throttled;
    entry.password_resets = a.resets;
    entry.account_logins = a.logins;
    entry.last_ts_ms = a.last_ts;
    entry.target_names.assign(a.targets.begin(), a.targets.end());
    for (const auto& [pub, nm] : a.linked) entry.linked_accounts.emplace_back(pub, nm);
    result.ips.push_back(std::move(entry));
  }
  std::sort(result.ips.begin(), result.ips.end(),
            [](const SuspectIpEntry& a, const SuspectIpEntry& b) {
              if (a.failed_logins != b.failed_logins) return a.failed_logins > b.failed_logins;
              if (a.password_resets != b.password_resets) return a.password_resets > b.password_resets;
              if (a.linked_accounts.size() != b.linked_accounts.size()) {
                return a.linked_accounts.size() > b.linked_accounts.size();
              }
              return a.last_ts_ms > b.last_ts_ms;
            });
  if (result.ips.size() > 100) result.ips.resize(100);
  return result;
}

ActivityLog::Stats ActivityLog::stats() const {
  Stats s;
  s.enabled = enabled_;
  s.written_lines = written_lines_.load(std::memory_order_relaxed);
  s.aggregated_events = aggregated_events_.load(std::memory_order_relaxed);
  s.dropped_events = dropped_events_.load(std::memory_order_relaxed);
  s.retention_days = config_.retention_days;
  s.window_ms = config_.aggregation_window_ms;
  s.directory = config_.directory.string();
  {
    std::lock_guard lock(queue_mutex_);
    s.queued = queue_.size();
  }
  {
    std::lock_guard lock(recent_mutex_);
    s.active_file = active_file_name_;
  }
  return s;
}

void ActivityLog::worker_loop() {
  std::deque<Event> batch;
  std::int64_t last_flush_check_ms = now_unix_ms();
  for (;;) {
    bool do_flush = false;
    bool flush_aggs = false;
    std::uint64_t flush_target = 0;
    bool stopping = false;
    {
      std::unique_lock lock(queue_mutex_);
      queue_cv_.wait_for(lock, std::chrono::milliseconds(200), [&] {
        return !queue_.empty() || stopping_ || flush_requested_ > flush_completed_;
      });
      batch.swap(queue_);
      stopping = stopping_;
      if (flush_requested_ > flush_completed_) {
        do_flush = true;
        flush_target = flush_requested_;
        flush_aggs = flush_aggregations_requested_;
        flush_aggregations_requested_ = false;
      }
    }
    std::int64_t latest_ts = now_unix_ms();
    for (auto& ev : batch) {
      if (ev.ts_ms > latest_ts) latest_ts = ev.ts_ms;
      process_event(std::move(ev));
    }
    batch.clear();

    const std::int64_t now_ms = std::max(latest_ts, now_unix_ms());
    if (stopping || (do_flush && flush_aggs)) {
      flush_expired_aggregations(now_ms, true);
      last_flush_check_ms = now_ms;
    } else if (now_ms - last_flush_check_ms >= 500 ||
               craft_buckets_.size() > 8192 || km_buckets_.size() > 4096 ||
               pickup_buckets_.size() > 4096 || equipment_buckets_.size() > 4096 ||
               talents_buckets_.size() > 4096) {
      flush_expired_aggregations(now_ms, false);
      last_flush_check_ms = now_ms;
    }
    if (file_.is_open()) {
      file_.flush();
    }
    if (do_flush) {
      std::lock_guard lock(queue_mutex_);
      flush_completed_ = std::max(flush_completed_, flush_target);
      flush_cv_.notify_all();
    }
    if (stopping) {
      // Drain any events pushed right before stopping_ became true.
      std::deque<Event> tail;
      {
        std::lock_guard lock(queue_mutex_);
        tail.swap(queue_);
      }
      for (auto& ev : tail) process_event(std::move(ev));
      flush_expired_aggregations(now_unix_ms(), true);
      if (file_.is_open()) {
        file_.flush();
        file_.close();
      }
      std::lock_guard lock(queue_mutex_);
      flush_completed_ = flush_requested_;
      flush_cv_.notify_all();
      return;
    }
  }
}

void ActivityLog::process_event(Event&& ev) {
  if (ev.kind == Kind::craft && !ev.force_immediate && ev.rarity < 7) {
    CraftKey key{ev.account, ev.item_type, ev.rarity};
    auto [it, inserted] = craft_buckets_.try_emplace(key);
    auto& agg = it->second;
    if (inserted) {
      agg.first_ts_ms = ev.ts_ms;
    } else if (ev.ts_ms - agg.first_ts_ms >= static_cast<std::int64_t>(config_.aggregation_window_ms)) {
      emit_craft_bucket(key, agg);
      agg = CraftAgg{};
      agg.first_ts_ms = ev.ts_ms;
    }
    agg.last_ts_ms = ev.ts_ms;
    if (!ev.name.empty()) agg.name = ev.name;
    if (!ev.ip.empty()) agg.ip = ev.ip;
    if (!ev.ua.empty()) agg.ua = ev.ua;
    if (!ev.map.empty()) agg.map = ev.map;
    agg.attempts += std::max<std::uint64_t>(1, ev.attempts);
    agg.successes += ev.successes;
    agg.consumed += ev.consumed;
    agg.produced += ev.produced;
    aggregated_events_.fetch_add(1, std::memory_order_relaxed);
    return;
  }

  if (ev.kind == Kind::km && !ev.force_immediate && ev.rarity < 7) {
    AccountMapKey key{ev.account, ev.map};
    auto [it, inserted] = km_buckets_.try_emplace(key);
    auto& agg = it->second;
    if (inserted) {
      agg.first_ts_ms = ev.ts_ms;
    } else if (ev.ts_ms - agg.first_ts_ms >= static_cast<std::int64_t>(config_.aggregation_window_ms) ||
               agg.mobs.size() >= 64) {
      emit_km_bucket(key, agg);
      agg = KmAgg{};
      agg.first_ts_ms = ev.ts_ms;
    }
    agg.last_ts_ms = ev.ts_ms;
    if (!ev.name.empty()) agg.name = ev.name;
    if (!ev.ip.empty()) agg.ip = ev.ip;
    if (!ev.ua.empty()) agg.ua = ev.ua;
    const auto inc = std::max<std::uint64_t>(1, ev.count);
    agg.total_kills += inc;
    agg.total_xp += ev.xp;
    agg.mobs[{ev.item_type, ev.rarity}] += inc;
    aggregated_events_.fetch_add(1, std::memory_order_relaxed);
    return;
  }

  if (ev.kind == Kind::pickup && !ev.force_immediate && ev.rarity < 7) {
    AccountMapKey key{ev.account, ev.map};
    auto [it, inserted] = pickup_buckets_.try_emplace(key);
    auto& agg = it->second;
    if (inserted) {
      agg.first_ts_ms = ev.ts_ms;
    } else if (ev.ts_ms - agg.first_ts_ms >= static_cast<std::int64_t>(config_.aggregation_window_ms) ||
               agg.items.size() >= 64) {
      emit_pickup_bucket(key, agg);
      agg = PickupAgg{};
      agg.first_ts_ms = ev.ts_ms;
    }
    agg.last_ts_ms = ev.ts_ms;
    if (!ev.name.empty()) agg.name = ev.name;
    if (!ev.ip.empty()) agg.ip = ev.ip;
    if (!ev.ua.empty()) agg.ua = ev.ua;
    const auto inc = std::max<std::uint64_t>(1, ev.count);
    agg.total_stacks += 1;
    agg.total_count += inc;
    agg.items[{ev.item_type, ev.rarity}] += inc;
    aggregated_events_.fetch_add(1, std::memory_order_relaxed);
    return;
  }

  if (ev.kind == Kind::equipment && !ev.force_immediate) {
    AccountMapKey key{ev.account, ev.map};
    auto [it, inserted] = equipment_buckets_.try_emplace(key);
    auto& agg = it->second;
    if (inserted) {
      agg.first_ts_ms = ev.ts_ms;
    } else if (ev.ts_ms - agg.first_ts_ms >=
               static_cast<std::int64_t>(config_.aggregation_window_ms)) {
      emit_equipment_bucket(key, agg);
      agg = EquipmentAgg{};
      agg.first_ts_ms = ev.ts_ms;
    }
    agg.last_ts_ms = ev.ts_ms;
    if (!ev.name.empty()) agg.name = ev.name;
    if (!ev.ip.empty()) agg.ip = ev.ip;
    if (!ev.ua.empty()) agg.ua = ev.ua;
    agg.changes += 1;
    agg.ops[ev.item_type] += 1;
    agg.last_op = ev.item_type;
    agg.last_items = ev.count;
    if (ev.rarity >= 0) agg.last_loadout = ev.rarity;
    aggregated_events_.fetch_add(1, std::memory_order_relaxed);
    return;
  }

  if (ev.kind == Kind::talents && !ev.force_immediate) {
    AccountMapKey key{ev.account, ev.map};
    auto [it, inserted] = talents_buckets_.try_emplace(key);
    auto& agg = it->second;
    if (inserted) {
      agg.first_ts_ms = ev.ts_ms;
    } else if (ev.ts_ms - agg.first_ts_ms >=
               static_cast<std::int64_t>(config_.aggregation_window_ms)) {
      emit_talents_bucket(key, agg);
      agg = TalentsAgg{};
      agg.first_ts_ms = ev.ts_ms;
    }
    agg.last_ts_ms = ev.ts_ms;
    if (!ev.name.empty()) agg.name = ev.name;
    if (!ev.ip.empty()) agg.ip = ev.ip;
    if (!ev.ua.empty()) agg.ua = ev.ua;
    agg.changes += 1;
    if (ev.detail_json == "reset") ++agg.reset_count;
    else if (ev.detail_json == "refund") ++agg.refund_count;
    else ++agg.buy_count;
    agg.last_action = ev.detail_json.empty() ? "buy" : ev.detail_json;
    agg.last_talent = ev.rarity;
    aggregated_events_.fetch_add(1, std::memory_order_relaxed);
    return;
  }

  // Discrete event OR Super+ craft/km/pickup written immediately.
  if (ev.detail_json.empty()) {
    if (ev.kind == Kind::craft) {
      ev.detail_json = "{\"petalType\":" + std::to_string(ev.item_type) +
                       ",\"rarity\":" + std::to_string(ev.rarity) +
                       ",\"attempts\":" + std::to_string(std::max<std::uint64_t>(1, ev.attempts)) +
                       ",\"successes\":" + std::to_string(ev.successes) +
                       ",\"consumed\":" + std::to_string(ev.consumed) +
                       ",\"produced\":" + std::to_string(ev.produced) + "}";
    } else if (ev.kind == Kind::km) {
      ev.detail_json = "{\"mobType\":" + std::to_string(ev.item_type) +
                       ",\"rarity\":" + std::to_string(ev.rarity) +
                       ",\"xp\":" + std::to_string(ev.xp) + "}";
    } else if (ev.kind == Kind::pickup) {
      ev.detail_json = "{\"petalType\":" + std::to_string(ev.item_type) +
                       ",\"rarity\":" + std::to_string(ev.rarity) +
                       ",\"count\":" + std::to_string(std::max<std::uint64_t>(1, ev.count)) + "}";
    } else {
      ev.detail_json = "{}";
    }
  }
  emit_line(ev.ts_ms, ev.event.empty() ? "event" : ev.event, ev.account, ev.name, ev.ip, ev.ua,
            ev.map, ev.detail_json);
}

void ActivityLog::flush_expired_aggregations(std::int64_t now_ms, bool force_all) {
  const auto window = static_cast<std::int64_t>(config_.aggregation_window_ms);
  const bool craft_overflow = craft_buckets_.size() > 8192;
  for (auto it = craft_buckets_.begin(); it != craft_buckets_.end();) {
    if (force_all || craft_overflow || now_ms - it->second.first_ts_ms >= window) {
      emit_craft_bucket(it->first, it->second);
      it = craft_buckets_.erase(it);
    } else {
      ++it;
    }
  }
  const bool km_overflow = km_buckets_.size() > 4096;
  for (auto it = km_buckets_.begin(); it != km_buckets_.end();) {
    if (force_all || km_overflow || now_ms - it->second.first_ts_ms >= window) {
      emit_km_bucket(it->first, it->second);
      it = km_buckets_.erase(it);
    } else {
      ++it;
    }
  }
  const bool pickup_overflow = pickup_buckets_.size() > 4096;
  for (auto it = pickup_buckets_.begin(); it != pickup_buckets_.end();) {
    if (force_all || pickup_overflow || now_ms - it->second.first_ts_ms >= window) {
      emit_pickup_bucket(it->first, it->second);
      it = pickup_buckets_.erase(it);
    } else {
      ++it;
    }
  }
  const bool equip_overflow = equipment_buckets_.size() > 4096;
  for (auto it = equipment_buckets_.begin(); it != equipment_buckets_.end();) {
    if (force_all || equip_overflow || now_ms - it->second.first_ts_ms >= window) {
      emit_equipment_bucket(it->first, it->second);
      it = equipment_buckets_.erase(it);
    } else {
      ++it;
    }
  }
  const bool talents_overflow = talents_buckets_.size() > 4096;
  for (auto it = talents_buckets_.begin(); it != talents_buckets_.end();) {
    if (force_all || talents_overflow || now_ms - it->second.first_ts_ms >= window) {
      emit_talents_bucket(it->first, it->second);
      it = talents_buckets_.erase(it);
    } else {
      ++it;
    }
  }
}

void ActivityLog::emit_craft_bucket(const CraftKey& key, const CraftAgg& agg) {
  const auto span_ms = std::max<std::int64_t>(0, agg.last_ts_ms - agg.first_ts_ms);
  std::string detail =
      "{\"petalType\":" + std::to_string(key.type) +
      ",\"rarity\":" + std::to_string(key.rarity) +
      ",\"attempts\":" + std::to_string(agg.attempts) +
      ",\"successes\":" + std::to_string(agg.successes) +
      ",\"consumed\":" + std::to_string(agg.consumed) +
      ",\"produced\":" + std::to_string(agg.produced) +
      ",\"firstTs\":" + std::to_string(agg.first_ts_ms) +
      ",\"windowMs\":" + std::to_string(span_ms) + "}";
  emit_line(agg.last_ts_ms, "craft_agg", key.account, agg.name, agg.ip, agg.ua, agg.map, detail,
            false);
}

void ActivityLog::emit_km_bucket(const AccountMapKey& key, const KmAgg& agg) {
  const auto span_ms = std::max<std::int64_t>(0, agg.last_ts_ms - agg.first_ts_ms);
  std::string detail =
      "{\"kills\":" + std::to_string(agg.total_kills) +
      ",\"xp\":" + std::to_string(agg.total_xp) +
      ",\"firstTs\":" + std::to_string(agg.first_ts_ms) +
      ",\"windowMs\":" + std::to_string(span_ms) + ",\"mobs\":{";
  bool first = true;
  for (const auto& [mob_key, cnt] : agg.mobs) {
    if (!first) detail += ',';
    first = false;
    detail += '"' + std::to_string(mob_key.first) + ':' + std::to_string(mob_key.second) +
              "\":" + std::to_string(cnt);
  }
  detail += "}}";
  emit_line(agg.last_ts_ms, "km_agg", key.account, agg.name, agg.ip, agg.ua, key.map, detail,
            false);
}

void ActivityLog::emit_pickup_bucket(const AccountMapKey& key, const PickupAgg& agg) {
  const auto span_ms = std::max<std::int64_t>(0, agg.last_ts_ms - agg.first_ts_ms);
  std::string detail =
      "{\"stacks\":" + std::to_string(agg.total_stacks) +
      ",\"totalCount\":" + std::to_string(agg.total_count) +
      ",\"firstTs\":" + std::to_string(agg.first_ts_ms) +
      ",\"windowMs\":" + std::to_string(span_ms) + ",\"items\":{";
  bool first = true;
  for (const auto& [item_key, cnt] : agg.items) {
    if (!first) detail += ',';
    first = false;
    detail += '"' + std::to_string(item_key.first) + ':' + std::to_string(item_key.second) +
              "\":" + std::to_string(cnt);
  }
  detail += "}}";
  emit_line(agg.last_ts_ms, "pickup_agg", key.account, agg.name, agg.ip, agg.ua, key.map, detail,
            false);
}

void ActivityLog::emit_equipment_bucket(const AccountMapKey& key, const EquipmentAgg& agg) {
  const auto span_ms = std::max<std::int64_t>(0, agg.last_ts_ms - agg.first_ts_ms);
  std::string detail =
      "{\"changes\":" + std::to_string(agg.changes) +
      ",\"lastOp\":" + std::to_string(agg.last_op) +
      ",\"lastItems\":" + std::to_string(agg.last_items) +
      (agg.last_loadout >= 0 ? ",\"lastLoadout\":" + std::to_string(agg.last_loadout)
                             : std::string{}) +
      ",\"firstTs\":" + std::to_string(agg.first_ts_ms) +
      ",\"windowMs\":" + std::to_string(span_ms) + ",\"ops\":{";
  bool first = true;
  for (const auto& [op, cnt] : agg.ops) {
    if (!first) detail += ',';
    first = false;
    detail += '"' + std::to_string(op) + "\":" + std::to_string(cnt);
  }
  detail += "}}";
  emit_line(agg.last_ts_ms, "equipment_agg", key.account, agg.name, agg.ip, agg.ua, key.map, detail,
            false);
}

void ActivityLog::emit_talents_bucket(const AccountMapKey& key, const TalentsAgg& agg) {
  const auto span_ms = std::max<std::int64_t>(0, agg.last_ts_ms - agg.first_ts_ms);
  std::string detail =
      "{\"changes\":" + std::to_string(agg.changes) +
      ",\"buy\":" + std::to_string(agg.buy_count) +
      ",\"refund\":" + std::to_string(agg.refund_count) +
      ",\"reset\":" + std::to_string(agg.reset_count) +
      ",\"lastAction\":" + quote_json(agg.last_action) +
      ",\"lastTalent\":" +
      (agg.last_talent >= 0 ? std::to_string(agg.last_talent) : std::string("null")) +
      ",\"firstTs\":" + std::to_string(agg.first_ts_ms) +
      ",\"windowMs\":" + std::to_string(span_ms) + "}";
  emit_line(agg.last_ts_ms, "talents_agg", key.account, agg.name, agg.ip, agg.ua, key.map, detail,
            false);
}

void ActivityLog::emit_line(std::int64_t ts_ms, std::string_view event_name,
                            std::string_view account, std::string_view name, std::string_view ip,
                            std::string_view ua, std::string_view map,
                            std::string_view detail_json, bool include_raw_ua) {
  const auto clean_ua = sanitize_ua(ua);
  const auto parsed = parse_user_agent(clean_ua);
  const auto iso = format_utc8_iso(ts_ms);
  const auto date_str = format_utc8_date(ts_ms);
  std::string line;
  line.reserve(256 + detail_json.size() + (include_raw_ua ? clean_ua.size() : 0));
  line += "{\"ts\":";
  line += std::to_string(ts_ms);
  line += ",\"iso\":";
  line += quote_json(iso);
  line += ",\"event\":";
  line += quote_json(event_name);
  line += ",\"account\":";
  line += quote_json(account);
  line += ",\"name\":";
  line += quote_json(name);
  line += ",\"ip\":";
  line += quote_json(ip);
  line += ",\"browser\":";
  line += quote_json(parsed.browser);
  line += ",\"os\":";
  line += quote_json(parsed.os);
  if (include_raw_ua && !clean_ua.empty()) {
    line += ",\"ua\":";
    line += quote_json(clean_ua);
  }
  if (!map.empty()) {
    line += ",\"map\":";
    line += quote_json(map);
  }
  line += ",\"detail\":";
  line += detail_json.empty() ? "{}" : detail_json;
  line += '}';

  if (config_.write_files) {
    ensure_file_for_date(date_str, utc8_day_number(ts_ms));
    if (file_.is_open()) {
      file_ << line << '\n';
    }
  }
  written_lines_.fetch_add(1, std::memory_order_relaxed);
  {
    std::lock_guard lock(recent_mutex_);
    if (recent_.size() >= config_.recent_limit) recent_.pop_front();
    recent_.push_back({ts_ms, std::string(account), std::string(event_name), std::move(line)});
  }
}

void ActivityLog::ensure_file_for_date(const std::string& date_str, std::int64_t current_day) {
  if (open_date_ == date_str && file_.is_open()) return;
  if (file_.is_open()) {
    file_.flush();
    file_.close();
  }
  open_date_ = date_str;
  const std::string filename = "activity-" + date_str + ".jsonl";
  const auto full_path = config_.directory / filename;
  file_.open(full_path, std::ios::out | std::ios::app | std::ios::binary);
  {
    std::lock_guard lock(recent_mutex_);
    active_file_name_ = filename;
  }
  prune_old_files(current_day);
}

void ActivityLog::prune_old_files(std::int64_t current_day) {
  if (!config_.write_files || config_.retention_days == 0) return;
  std::error_code ec;
  const std::int64_t cutoff = current_day - static_cast<std::int64_t>(config_.retention_days);
  for (const auto& entry : std::filesystem::directory_iterator(config_.directory, ec)) {
    if (ec) break;
    if (!entry.is_regular_file(ec)) continue;
    const auto name = entry.path().filename().string();
    const auto day = parse_log_filename_day(name);
    if (day && *day < cutoff) {
      std::filesystem::remove(entry.path(), ec);
    }
  }
}

}  // namespace florr::core
