#include "store/guests.hpp"
#include "store/transient.hpp"

#include "store/account_queries.hpp"
#include "store/sqlite.hpp"
#include "core/rng.hpp"
#include "core/text.hpp"

#include <algorithm>
#include <map>

namespace florr::store {
SocialSettings Guests::social_settings(const std::string& token) const {
  std::lock_guard lock(mutex_);
  if (memory_) {
    const auto* account = memory_->find(token);
    return account ? account->social : SocialSettings{false, false, false, false, false, false, true};
  }
  SocialSettings result;
  Statement query(db_,
                  "SELECT auto_join_squads,receive_squad_invites,local_chat,whispers,"
                  "squad_chat,guild_chat,super_craft_chat FROM social_settings WHERE account=?1",
                  token);
  if (query.step() == SQLITE_ROW) {
    result.auto_join_squads = sqlite3_column_int(query.value, 0) != 0;
    result.receive_squad_invites = sqlite3_column_int(query.value, 1) != 0;
    result.local_chat = sqlite3_column_int(query.value, 2) != 0;
    result.whispers = sqlite3_column_int(query.value, 3) != 0;
    result.squad_chat = sqlite3_column_int(query.value, 4) != 0;
    result.guild_chat = sqlite3_column_int(query.value, 5) != 0;
    result.super_craft_chat = sqlite3_column_int(query.value, 6) != 0;
  }
  return result;
}

bool Guests::save_social_settings(const std::string& token, const SocialSettings& settings) {
  std::lock_guard lock(mutex_);
  if (memory_) {
    if (auto* account = memory_->find(token)) {
      account->social = {false, false, false, false, false, false, settings.super_craft_chat};
      return true;
    }
    return false;
  }
  Transaction transaction(db_);
  if (!has_profile(db_, token)) {
    return false;
  }
  run(db_,
      "INSERT INTO social_settings(account,auto_join_squads,receive_squad_invites,"
      "local_chat,whispers,squad_chat,guild_chat,super_craft_chat) VALUES(?1,?2,?3,?4,?5,?6,?7,?8) "
      "ON CONFLICT(account) DO UPDATE SET "
      "auto_join_squads=excluded.auto_join_squads,"
      "receive_squad_invites=excluded.receive_squad_invites,"
      "local_chat=excluded.local_chat,whispers=excluded.whispers,"
      "squad_chat=excluded.squad_chat,guild_chat=excluded.guild_chat,"
      "super_craft_chat=excluded.super_craft_chat",
      token, settings.auto_join_squads, settings.receive_squad_invites, settings.local_chat,
      settings.whispers, settings.squad_chat, settings.guild_chat, settings.super_craft_chat);
  transaction.commit();
  return true;
}

namespace {
constexpr auto guild_tag_query =
    "SELECT g.tag FROM guild_members m JOIN guilds g ON g.id=m.guild_id WHERE m.account=?1";

std::string member_guild(sqlite3* db, const std::string& account) {
  Statement query(db, "SELECT guild_id FROM guild_members WHERE account=?1", account);
  return query.step() == SQLITE_ROW ? column_text(query.value, 0) : std::string{};
}

struct GuildReader {
  sqlite3* db;
  Statement query{db, "SELECT id,name,tag,motd,leader FROM guilds WHERE id=?1"};
  Statement members{db, "SELECT p.account,p.name,p.experience FROM guild_members m "
                        "JOIN profiles p ON p.account=m.account WHERE m.guild_id=?1 "
                        "ORDER BY p.name COLLATE NOCASE,p.name,p.account"};
  explicit GuildReader(sqlite3* database) : db(database) {}

  std::optional<Guild> read(const std::string& id) {
    query.bind(1, id);
    if (query.step() != SQLITE_ROW) {
      check(sqlite3_reset(query.value), db);
      return std::nullopt;
    }
    Guild result{column_text(query.value, 0), column_text(query.value, 1),
                 column_text(query.value, 2), column_text(query.value, 3),
                 column_text(query.value, 4), {}};
    members.bind(1, id);
    while (members.step() == SQLITE_ROW) {
      result.members.push_back({column_text(members.value, 0), column_text(members.value, 1),
                                sqlite3_column_int64(members.value, 2)});
    }
    check(sqlite3_reset(members.value), db);
    check(sqlite3_reset(query.value), db);
    return result;
  }
};

std::optional<Guild> read_guild(sqlite3* db, const std::string& id) {
  if (id.empty()) return std::nullopt;
  return GuildReader(db).read(id);
}

std::optional<std::string> social_name(sqlite3* db, const std::string& account) {
  Statement query(db, "SELECT name FROM profiles WHERE account=?1", account);
  if (query.step() != SQLITE_ROW) {
    return std::nullopt;
  }
  return column_text(query.value, 0);
}

std::int64_t social_now(sqlite3* db) {
  Statement query(db, "SELECT CAST(strftime('%s','now') AS INTEGER)");
  query.step();
  return sqlite3_column_int64(query.value, 0);
}

bool valid_guild_tag(const std::string& tag) {
  return tag.size() >= 2 && tag.size() <= 4 &&
         std::all_of(tag.begin(), tag.end(), [](unsigned char ch) {
           return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9');
         });
}

// Check permissions and the affected membership under the same write lock as the change.
SocialResult as_guild_leader(sqlite3* db, const std::string& actor, auto change,
                             const std::string* required_member = nullptr) {
  Transaction transaction(db);
  const auto guild = read_guild(db, member_guild(db, actor));
  if (!guild) {
    return {false, SocialError::not_in_guild};
  }
  if (guild->leader != actor) {
    return {false, SocialError::must_be_leader};
  }
  if (required_member && member_guild(db, *required_member) != guild->id) {
    return {false, SocialError::target_not_in_guild};
  }
  if (const auto error = change(*guild); error != SocialError::none) {
    return {false, error};
  }
  transaction.commit();
  return {true, {}};
}

SocialError guild_join_error(sqlite3* db, const std::string& actor,
                             SocialError missing = SocialError::unknown_account) {
  const auto name = social_name(db, actor);
  if (!name) {
    return missing;
  }
  if (name->empty()) {
    return SocialError::name_required;
  }
  if (!member_guild(db, actor).empty()) {
    return SocialError::already_in_guild;
  }
  return SocialError::none;
}

void join_guild(sqlite3* db, const std::string& actor, const std::string& id) {
  run(db, "INSERT INTO guild_members(account,guild_id) VALUES(?1,?2)", actor, id);
  run(db, "DELETE FROM guild_invites WHERE account=?1", actor);
}
}  // namespace

std::optional<std::string> Guests::account_by_name(const std::string& value) const {
  std::lock_guard lock(mutex_);
  if (memory_) {
    for (const auto& [token, account] : memory_->accounts) {
      if (account.name == value) return token;
    }
    return {};
  }
  Statement query(db_, "SELECT account FROM profiles WHERE name=?1 COLLATE NOCASE", value);
  if (query.step() != SQLITE_ROW) {
    return std::nullopt;
  }
  return column_text(query.value, 0);
}

std::optional<std::string> Guests::account_by_public_id(const std::string& id) const {
  if (id.size() != 64 || id.find_first_not_of("0123456789abcdef") != std::string::npos) {
    return std::nullopt;
  }
  std::lock_guard lock(mutex_);
  if (memory_) {
    for (const auto& [token, account] : memory_->accounts) {
      if (public_account_id(token) == id) return token;
    }
    return {};
  }
  Statement query(db_, "SELECT account FROM profiles ORDER BY account");
  while (query.step() == SQLITE_ROW) {
    auto account = column_text(query.value, 0);
    if (public_account_id(account) == id) {
      return account;
    }
  }
  return std::nullopt;
}

PublishProfiles Guests::publish_profiles(std::span<const std::string> accounts,
                                        std::span<const std::string> guild_tag_accounts) const {
  PublishProfiles profiles;
  if (accounts.empty() && guild_tag_accounts.empty()) {
    return profiles;
  }
  std::lock_guard lock(mutex_);
  if (memory_) {
    for (const auto& token : accounts) {
      const auto* account = memory_->find(token);
      profiles[token].version = account ? account->version : 0;
    }
    for (const auto& token : guild_tag_accounts) profiles.try_emplace(token);
    return profiles;
  }
  // Hold the WAL read lock once per batch. Release it before world projection
  // or any transfer writes, and share a single roster among guild members.
  Transaction snapshot(db_, Transaction::Mode::read);
  Statement query(db_, "SELECT p.version,m.guild_id,g.tag,g.name FROM profiles p "
                       "LEFT JOIN guild_members m ON m.account=p.account "
                       "LEFT JOIN guild_invites i ON i.account=p.account AND "
                       "i.expires_at>CAST(strftime('%s','now') AS INTEGER) "
                       "LEFT JOIN guilds g ON g.id=i.guild_id WHERE p.account=?1");
  std::map<std::string, std::shared_ptr<const Guild>> guilds;
  std::optional<GuildReader> reader;
  for (const auto& account : accounts) {
    auto& profile = profiles[account];
    query.bind(1, account);
    if (query.step() == SQLITE_ROW) {
      profile.version = static_cast<std::uint64_t>(sqlite3_column_int64(query.value, 0));
      if (const auto id = column_text(query.value, 1); !id.empty()) {
        auto [it, inserted] = guilds.try_emplace(id);
        if (inserted) {
          if (!reader) reader.emplace(db_);
          if (auto guild = reader->read(id)) {
            it->second = std::make_shared<Guild>(std::move(*guild));
          }
        }
        profile.guild = it->second;
      }
      profile.invite_tag = column_text(query.value, 2);
      profile.invite_name = column_text(query.value, 3);
    }
    check(sqlite3_reset(query.value), db_);
  }
  if (!guild_tag_accounts.empty()) {
    Statement tags(db_, guild_tag_query);
    for (const auto& account : guild_tag_accounts) {
      auto [profile, inserted] = profiles.try_emplace(account);
      if (!inserted) continue;
      tags.bind(1, account);
      if (tags.step() == SQLITE_ROW)
        profile->second.standalone_guild_tag = column_text(tags.value, 0);
      check(sqlite3_reset(tags.value), db_);
    }
  }
  snapshot.commit();
  return profiles;
}

std::optional<Guild> Guests::guild(const std::string& token) const {
  if (memory_) return {};
  std::lock_guard lock(mutex_);
  return read_guild(db_, member_guild(db_, token));
}

std::string Guests::guild_tag(const std::string& token) const {
  if (memory_) return {};
  std::lock_guard lock(mutex_);
  Statement query(db_, guild_tag_query, token);
  return query.step() == SQLITE_ROW ? column_text(query.value, 0) : std::string{};
}

std::uint64_t Guests::guild_revision() const {
  std::lock_guard lock(mutex_);
  return guild_revision_;
}

std::optional<Guild> Guests::guild_invite(const std::string& token) const {
  if (memory_) return {};
  std::lock_guard lock(mutex_);
  Statement query(db_,
                  "SELECT guild_id FROM guild_invites WHERE account=?1 AND "
                  "expires_at>CAST(strftime('%s','now') AS INTEGER)",
                  token);
  if (query.step() != SQLITE_ROW) {
    return std::nullopt;
  }
  return read_guild(db_, column_text(query.value, 0));
}

SocialResult Guests::create_guild(const std::string& actor, const std::string& name_value,
                                  const std::string& tag) {
  if (memory_) return {false, SocialError::not_in_guild};
  if (!valid_nickname(name_value)) {
    return {false, SocialError::invalid_guild_name};
  }
  if (!valid_guild_tag(tag)) {
    return {false, SocialError::invalid_guild_tag};
  }
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (const auto error = guild_join_error(db_, actor); error != SocialError::none) {
    return {false, error};
  }
  Statement taken(db_, "SELECT id FROM guilds WHERE tag=?1 COLLATE NOCASE", tag);
  if (taken.step() == SQLITE_ROW) {
    return {false, SocialError::guild_tag_taken};
  }
  const auto id = core::random_token();
  run(db_, "INSERT INTO guilds(id,name,tag,leader) VALUES(?1,?2,?3,?4)", id, name_value, tag,
      actor);
  join_guild(db_, actor, id);
  transaction.commit();
  ++guild_revision_;
  return {true, {}};
}

SocialResult Guests::invite_guild(const std::string& actor, const std::string& target,
                                  std::int64_t lifetime_seconds) {
  if (memory_) return {false, SocialError::not_in_guild};
  if (actor == target) {
    return {false, SocialError::target_self};
  }
  if (lifetime_seconds < 1 || lifetime_seconds > 86400) {
    return {false, SocialError::invalid_invite_lifetime};
  }
  std::lock_guard lock(mutex_);
  return as_guild_leader(db_, actor, [&](const Guild& guild) {
    if (guild.members.size() >= limits::maximum_guild_members) {
      return SocialError::guild_full;
    }
    if (const auto error = guild_join_error(db_, target, SocialError::target_not_found);
        error != SocialError::none) {
      return error;
    }
    const auto now = social_now(db_);
    Statement pending(db_, "SELECT expires_at FROM guild_invites WHERE account=?1", target);
    if (pending.step() == SQLITE_ROW && sqlite3_column_int64(pending.value, 0) > now) {
      return SocialError::pending_guild_invite;
    }
    run(db_,
        "INSERT INTO guild_invites(account,guild_id,expires_at) VALUES(?1,?2,?3) "
        "ON CONFLICT(account) DO UPDATE SET guild_id=excluded.guild_id, "
        "expires_at=excluded.expires_at",
        target, guild.id, now + lifetime_seconds);
    return SocialError::none;
  });
}

SocialResult Guests::accept_guild(const std::string& actor) {
  if (memory_) return {false, SocialError::not_in_guild};
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (const auto error = guild_join_error(db_, actor); error != SocialError::none) {
    return {false, error};
  }
  Statement invite(db_,
                   "SELECT guild_id FROM guild_invites WHERE account=?1 AND "
                   "expires_at>CAST(strftime('%s','now') AS INTEGER)",
                   actor);
  if (invite.step() != SQLITE_ROW) {
    return {false, SocialError::guild_invite_expired};
  }
  const auto current = read_guild(db_, column_text(invite.value, 0));
  if (!current) {
    return {false, SocialError::guild_invite_expired};
  }
  if (current->members.size() >= limits::maximum_guild_members) {
    return {false, SocialError::guild_full};
  }
  join_guild(db_, actor, current->id);
  transaction.commit();
  ++guild_revision_;
  return {true, {}};
}

SocialResult Guests::leave_guild(const std::string& actor) {
  if (memory_) return {false, SocialError::not_in_guild};
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  const auto current = read_guild(db_, member_guild(db_, actor));
  if (!current) {
    return {false, SocialError::not_in_guild};
  }
  if (current->leader == actor) {
    if (current->members.size() != 1) {
      return {false, SocialError::leader_cannot_leave};
    }
    run(db_, "DELETE FROM guilds WHERE id=?1", current->id);
  } else {
    run(db_, "DELETE FROM guild_members WHERE account=?1", actor);
  }
  transaction.commit();
  ++guild_revision_;
  return {true, {}};
}

SocialResult Guests::kick_guild(const std::string& actor, const std::string& target) {
  if (memory_) return {false, SocialError::not_in_guild};
  if (actor == target) {
    return {false, SocialError::guild_cannot_kick_self};
  }
  std::lock_guard lock(mutex_);
  const auto result = as_guild_leader(
      db_, actor,
      [&](const Guild&) {
        run(db_, "DELETE FROM guild_members WHERE account=?1", target);
        return SocialError::none;
      },
      &target);
  if (result.committed) {
    ++guild_revision_;
  }
  return result;
}

SocialResult Guests::transfer_guild(const std::string& actor, const std::string& target) {
  if (memory_) return {false, SocialError::not_in_guild};
  if (actor == target) {
    return {false, SocialError::target_self};
  }
  std::lock_guard lock(mutex_);
  return as_guild_leader(
      db_, actor,
      [&](const Guild& guild) {
        run(db_, "UPDATE guilds SET leader=?1 WHERE id=?2", target, guild.id);
        return SocialError::none;
      },
      &target);
}

SocialResult Guests::set_guild_motd(const std::string& actor, const std::string& text) {
  if (memory_) return {false, SocialError::not_in_guild};
  if (!core::valid_guild_motd(text)) {
    return {false, SocialError::invalid_guild_motd};
  }
  std::lock_guard lock(mutex_);
  return as_guild_leader(db_, actor, [&](const Guild& guild) {
    run(db_, "UPDATE guilds SET motd=?1 WHERE id=?2", text, guild.id);
    return SocialError::none;
  });
}

std::vector<std::string> Guests::blocked_accounts(const std::string& actor) const {
  if (memory_) return {};
  std::lock_guard lock(mutex_);
  Statement query(db_, "SELECT target FROM blocked_accounts WHERE account=?1 ORDER BY target",
                  actor);
  std::vector<std::string> result;
  while (query.step() == SQLITE_ROW) {
    result.push_back(column_text(query.value, 0));
  }
  return result;
}

SocialResult Guests::set_blocked(const std::string& actor, const std::string& target,
                                 bool blocked) {
  if (memory_) return {false, SocialError::unknown_account};
  if (actor == target) {
    return {false, SocialError::target_self};
  }
  std::lock_guard lock(mutex_);
  Transaction transaction(db_);
  if (!social_name(db_, actor)) {
    return {false, SocialError::unknown_account};
  }
  if (!social_name(db_, target)) {
    return {false, SocialError::target_not_found};
  }
  if (blocked) {
    Statement count(db_, "SELECT count(*) FROM blocked_accounts WHERE account=?1 AND target<>?2",
                    actor, target);
    count.step();
    if (sqlite3_column_int64(count.value, 0) >=
        static_cast<std::int64_t>(limits::maximum_social_storage)) {
      return {false, SocialError::block_list_full};
    }
    run(db_,
        "INSERT INTO blocked_accounts(account,target) VALUES(?1,?2) "
        "ON CONFLICT DO NOTHING",
        actor, target);
  } else {
    run(db_, "DELETE FROM blocked_accounts WHERE account=?1 AND target=?2", actor, target);
    if (sqlite3_changes(db_) == 0) {
      return {false, SocialError::blocked_player_not_found};
    }
  }
  transaction.commit();
  return {true, {}};
}

std::size_t Guests::clear_blocks(const std::string& actor) {
  if (memory_) return 0;
  std::lock_guard lock(mutex_);
  run(db_, "DELETE FROM blocked_accounts WHERE account=?1", actor);
  return static_cast<std::size_t>(sqlite3_changes(db_));
}

}  // namespace florr::store
