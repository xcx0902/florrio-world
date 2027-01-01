#include "store/guests.hpp"
#include "legacy_pickups.hpp"
#include "core/hash.hpp"
#include "wire/player_settings.hpp"

#include <array>
#include <atomic>
#include <barrier>
#include <chrono>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <thread>
#include <utility>
#include <vector>

namespace {
void require(bool condition, const char* message) {
  if (!condition) throw std::runtime_error(message);
}
struct TemporaryDirectory {
  std::filesystem::path path = std::filesystem::temp_directory_path() /
      ("world-social-store-" +
       std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
  TemporaryDirectory() { std::filesystem::create_directory(path); }
  ~TemporaryDirectory() { std::error_code ignored; std::filesystem::remove_all(path, ignored); }
};
void execute(const std::filesystem::path& path, const char* sql) {
  sqlite3* db{};
  require(sqlite3_open(path.string().c_str(), &db) == SQLITE_OK, "Cannot open fixture database");
  const auto rc = sqlite3_exec(db, sql, nullptr, nullptr, nullptr);
  const auto error = std::string(sqlite3_errmsg(db));
  sqlite3_close(db);
  if (rc != SQLITE_OK) throw std::runtime_error(error);
}
std::int64_t scalar(const std::filesystem::path& path, const char* sql) {
  sqlite3* db{};
  require(sqlite3_open(path.string().c_str(), &db) == SQLITE_OK, "Cannot inspect fixture database");
  sqlite3_stmt* statement{};
  require(sqlite3_prepare_v2(db, sql, -1, &statement, nullptr) == SQLITE_OK, "Invalid inspection");
  require(sqlite3_step(statement) == SQLITE_ROW, "Missing inspection result");
  const auto result = sqlite3_column_int64(statement, 0);
  sqlite3_finalize(statement);
  sqlite3_close(db);
  return result;
}
std::string named(florr::store::Guests& guests, const std::string& name) {
  const auto account = guests.identify("").token;
  require(guests.set_name(account, name).committed, "Name fixture did not commit");
  return account;
}
void publish_guild_tags(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  const auto leader = named(guests, "TagLeader");
  const auto member = named(guests, "TagMember");
  const auto solo = named(guests, "TagSolo");
  require(guests.create_guild(leader, "PublishedTags", "PT").committed &&
              guests.invite_guild(leader, member).committed &&
              guests.accept_guild(member).committed,
          "Cannot create guild tag batch fixture");

  const std::array accounts{leader};
  const std::array tag_accounts{member, solo, member, leader};
  const auto profiles = guests.publish_profiles(accounts, tag_accounts);
  require(profiles.size() == 3 && profiles.at(leader).guild &&
              profiles.at(leader).guild->members.size() == 2 &&
              profiles.at(leader).guild_tag() == "PT" &&
              !profiles.at(member).guild && profiles.at(member).guild_tag() == "PT" &&
              !profiles.at(solo).guild && profiles.at(solo).guild_tag().empty(),
          "Tag-only reads must include empty tags without loading guild rosters");

  require(guests.leave_guild(member).committed, "Cannot change membership for the next batch");
  require(guests.publish_profiles(accounts, tag_accounts).at(member).guild_tag().empty(),
          "Tag-only reads must reflect current guild membership");
  require(guests.create_guild(solo, "OtherTags", "OT").committed &&
              guests.invite_guild(solo, member).committed && guests.accept_guild(member).committed,
          "Cannot create a second roster");
  const auto batch = guests.publish_profiles(std::array{leader, solo, member});
  require(batch.at(leader).guild->members.size() == 1 && batch.at(leader).guild_tag() == "PT" &&
              batch.at(solo).guild_tag() == "OT" && batch.at(solo).guild->members.size() == 2 &&
              batch.at(member).guild == batch.at(solo).guild,
          "Batch guild queries must reset between rosters and share only within each guild");
}
void social_settings_persistence(const std::filesystem::path& path) {
  using florr::store::SocialSettings;
  const SocialSettings defaults;
  const SocialSettings enabled{true, true, true, true, true, true, true};
  const SocialSettings disabled{false, false, false, false, false, false, false};
  const SocialSettings mixed{true, false, true, false, true, false, false};
  std::string first, second;
  {
    florr::store::Guests guests(path);
    first = named(guests, "SettingsA"); second = named(guests, "SettingsB");
    require(!defaults.auto_join_squads && defaults.receive_squad_invites && defaults.local_chat &&
            defaults.whispers && defaults.squad_chat && defaults.guild_chat &&
            defaults.super_craft_chat &&
            guests.social_settings(first) == defaults && guests.social_settings("missing") == defaults,
            "Absent social settings return the configured defaults");
    require(!guests.save_social_settings("missing", enabled) &&
            scalar(path, "SELECT count(*) FROM social_settings") == 0,
            "Unknown profiles cannot create social settings");
    const auto version = guests.profile_version(first);
    require(guests.save_social_settings(first, disabled) &&
            guests.social_settings(first) == disabled &&
            guests.save_social_settings(first, enabled) &&
            guests.social_settings(first) == enabled &&
            guests.save_social_settings(first, mixed) &&
            guests.save_social_settings(first, mixed) &&
            guests.social_settings(first) == mixed && guests.social_settings(second) == defaults &&
            guests.profile_version(first) == version &&
            scalar(path, "SELECT count(*) FROM social_settings") == 1,
            "Social preferences update every flag, remain account specific and accept retries");
    require(guests.save_social_settings(second, disabled), "Second settings fixture persists");
  }
  {
    florr::store::Guests guests(path);
    require(guests.social_settings(first) == mixed && guests.social_settings(second) == disabled,
            "All six social preferences survive restart");
    const auto third = named(guests, "Defaults");
    execute(path, "INSERT INTO social_settings(account) SELECT account FROM profiles WHERE name='Defaults'");
    require(guests.social_settings(third) == defaults,
            "SQLite defaults agree with absent social preferences");
    for (const auto* column : {"auto_join_squads", "receive_squad_invites", "local_chat", "whispers",
                               "squad_chat", "guild_chat", "super_craft_chat"}) {
      const auto sql = std::string("UPDATE social_settings SET ") + column + "=2";
      bool rejected{};
      try { execute(path, sql.c_str()); } catch (const std::runtime_error&) { rejected = true; }
      require(rejected && guests.social_settings(first) == mixed,
              "Every social setting column rejects values outside the boolean domain");
    }
    require(scalar(path, "SELECT count(*) FROM pragma_foreign_key_check") == 0,
            "Persisted social settings retain valid account references");
  }
}
void social_settings_wire() {
  using florr::wire::PlayerSettings;
  using florr::wire::Reader;
  using florr::wire::Writer;
  using Flag = std::optional<bool> PlayerSettings::*;
  const std::array<std::pair<std::uint32_t, Flag>, 7> flags{{
      {6, &PlayerSettings::auto_join_squads}, {8, &PlayerSettings::receive_squad_invites},
      {14, &PlayerSettings::local_chat}, {15, &PlayerSettings::whispers},
      {18, &PlayerSettings::auto_save}, {24, &PlayerSettings::squad_chat},
      {25, &PlayerSettings::guild_chat}}};
  const auto decode = [](const std::vector<std::uint8_t>& command) {
    Reader reader(command);
    require(reader.varuint() == florr::wire::protocol::server_command::settings,
            "Settings writer uses the original command opcode");
    return florr::wire::parse_player_settings(reader.take(reader.remaining()));
  };
  for (const bool enabled : {false, true}) {
    PlayerSettings input;
    input.loadouts.push_back({0, {}, 0});
    for (const auto& [tag, flag] : flags) input.*flag = enabled;
    const auto command = florr::wire::player_settings_command(input);
    const auto decoded = decode(command);
    require(decoded.loadouts.size() == 1 && decoded.loadouts[0].index == 0 &&
            decoded.loadouts[0].zoom == 0,
            "Social settings share their envelope with the original saved-loadout field");
    for (const auto& [tag, flag] : flags) {
      require((decoded.*flag).has_value() && *(decoded.*flag) == enabled,
              "Both enabled and disabled settings survive their native wire roundtrip");
    }
    Reader envelope(command);
    (void)envelope.varuint();
    Reader fields(envelope.take(envelope.varuint()));
    std::uint32_t tag{};
    std::vector<std::uint32_t> tags;
    for (;;) {
      const auto delta = fields.varuint() xor florr::wire::protocol::tags::xor_mask;
      if (!delta) break;
      tag += delta;
      tags.push_back(tag);
      Reader value(fields.take(fields.varuint()));
      if (tag != 2) {
        require(value.remaining() == 1 && value.u8() == (enabled ? 1 : 0),
                "Each native boolean setting occupies a one-byte bounded blob");
      }
    }
    require(tags == std::vector<std::uint32_t>{2, 6, 8, 14, 15, 18, 24, 25} &&
            fields.empty() && envelope.empty(),
            "Settings writer emits increasing cumulative tags and exact envelope boundaries");
  }
  const auto empty = decode(florr::wire::player_settings_command({}));
  for (const auto& [tag, flag] : flags) {
    require(!(empty.*flag).has_value(), "An omitted flag remains absent rather than becoming false");
  }
  PlayerSettings sparse;
  sparse.local_chat = false; sparse.guild_chat = true;
  const auto decoded = decode(florr::wire::player_settings_command(sparse));
  require(decoded.local_chat == false && decoded.guild_chat == true && !decoded.auto_join_squads &&
          !decoded.receive_squad_invites && !decoded.whispers && !decoded.auto_save && !decoded.squad_chat,
          "Sparse changes preserve absence while explicitly encoding a disabled flag");
  const auto payload = [](const Writer& fields) {
    return Writer{}.varuint(static_cast<std::uint32_t>(fields.bytes.size())).append(fields.bytes).bytes;
  };
  const auto rejects = [](const std::vector<std::uint8_t>& bytes) {
    try { (void)florr::wire::parse_player_settings(bytes); }
    catch (const std::runtime_error&) { return true; }
    return false;
  };
  for (const auto& [tag, flag] : flags) {
    for (const auto& blob : {std::vector<std::uint8_t>{}, std::vector<std::uint8_t>{2},
                            std::vector<std::uint8_t>{0, 1}}) {
      const auto fields = Writer{}.varuint(tag xor florr::wire::protocol::tags::xor_mask)
          .varuint(static_cast<std::uint32_t>(blob.size())).append(blob)
          .varuint(florr::wire::protocol::tags::end);
      require(rejects(payload(fields)),
              "Known boolean settings reject missing bytes, invalid values and trailing bytes");
    }
  }
  const auto known_after_unknown = Writer{}.varuint(5u xor florr::wire::protocol::tags::xor_mask)
      .varuint(3).u8(255).u8(255).u8(255)
      .varuint(1u xor florr::wire::protocol::tags::xor_mask).varuint(1).u8(0)
      .varuint(8u xor florr::wire::protocol::tags::xor_mask).varuint(1).u8(1)
      .varuint(florr::wire::protocol::tags::end);
  const auto skipped = florr::wire::parse_player_settings(payload(known_after_unknown));
  require(skipped.auto_join_squads == false && skipped.local_chat == true && !skipped.guild_chat,
          "Unknown length-bounded settings preserve subsequent cumulative tag boundaries");
  auto trailing_envelope = payload(known_after_unknown);
  trailing_envelope.push_back(0);
  require(rejects(trailing_envelope) &&
          rejects(Writer{}.varuint(10).u8(florr::wire::protocol::tags::end).bytes) &&
          rejects(payload(Writer{}.varuint(florr::wire::protocol::tags::end).u8(0))),
          "Settings reject oversized envelopes and bytes beyond either terminator");
}
void guild_lifecycle(const std::filesystem::path& path) {
  std::string leader, member, third, id;
  {
    florr::store::Guests guests(path);
    leader = named(guests, "Leader"); member = named(guests, "Member");
    third = named(guests, "Third");
    const auto unnamed = guests.identify("").token;
    require(!guests.create_guild(unnamed, "Flowers", "FL").committed,
            "Unnamed profiles cannot create a guild");
    require(!guests.create_guild(leader, "bad name", "FL").committed &&
            !guests.create_guild(leader, "Flowers", "F!").committed,
            "Guild names and tags validate before writing");
    require(guests.create_guild(leader, "Flowers", "FL").committed,
            "Leader creates the initial membership atomically");
    auto guild = guests.guild(leader);
    require(guild && guild->leader == leader && guild->members.size() == 1,
            "New guild has exactly one member and one leader");
    id = guild->id;
    require(!guests.create_guild(leader, "Another", "AA").committed &&
            !guests.create_guild(third, "Other", "fl").committed,
            "A member cannot create a second guild; tags are case insensitive");
    require(guests.account_by_name("mEmBeR") == member &&
            guests.account_by_public_id(florr::core::sha256_hex("passkey-user/1:" + member)) == member &&
            !guests.account_by_public_id(member),
            "Target lookups accept public IDs and names but never bearer IDs as public IDs");
    require(!guests.invite_guild(member, third).committed &&
            !guests.invite_guild(leader, leader).committed &&
            !guests.invite_guild(leader, unnamed).committed,
            "Only leaders invite a different named profile");
    require(guests.invite_guild(leader, member).committed && guests.guild_invite(member) &&
            !guests.invite_guild(leader, member).committed,
            "An invitation is readable and cannot be overwritten before expiry");
    require(!guests.accept_guild(third).committed, "Uninvited players cannot join");
    require(guests.accept_guild(member).committed && !guests.guild_invite(member) &&
            !guests.accept_guild(member).committed && guests.guild(member)->members.size() == 2,
            "Accept consumes its invitation and never inserts duplicate membership");
    require(!guests.leave_guild(leader).committed &&
            !guests.set_guild_motd(member, "not allowed").committed &&
            !guests.kick_guild(member, leader).committed &&
            !guests.transfer_guild(member, leader).committed,
            "Leader departure and all member administrative requests are rejected");
    require(!guests.kick_guild(leader, leader).committed &&
            !guests.kick_guild(leader, third).committed &&
            !guests.transfer_guild(leader, third).committed,
            "Cannot kick self or manage members of another guild");
    require(guests.set_guild_motd(leader, "欢迎 🌸").committed &&
            !guests.set_guild_motd(leader, std::string(257, 'x')).committed &&
            !guests.set_guild_motd(leader, std::string("bad\0text", 8)).committed &&
            !guests.set_guild_motd(leader, std::string("\xed\xa0\x80", 3)).committed,
            "MOTD accepts Chinese and emoji, rejects excess length, NUL and invalid UTF-8");
    require(guests.invite_guild(leader, third).committed, "Pending invite persists through restart");
    require(guests.set_blocked(member, leader, true).committed &&
            guests.set_blocked(member, leader, true).committed &&
            !guests.set_blocked(member, member, true).committed &&
            !guests.set_blocked(member, "missing", true).committed &&
            guests.blocked_accounts(member).size() == 1,
            "Block list validates identities and retries do not duplicate entries");
  }
  {
    florr::store::Guests guests(path);
    const auto guild = guests.guild(member);
    require(guild && guild->id == id && guild->leader == leader && guild->name == "Flowers" &&
            guild->tag == "FL" && guild->motd == "欢迎 🌸" && guild->members.size() == 2 &&
            guests.guild_invite(third)->id == id &&
            guests.blocked_accounts(member) == std::vector<std::string>{leader},
            "Guild, members, MOTD, pending invitations and blocks survive restart");
    require(guests.accept_guild(third).committed && guests.kick_guild(leader, third).committed &&
            !guests.guild(third), "Leader kick removes exactly its target");
    require(guests.transfer_guild(leader, member).committed &&
            guests.guild(leader)->leader == member &&
            !guests.transfer_guild(leader, third).committed &&
            guests.leave_guild(leader).committed,
            "Transfer atomically moves leadership and former leader may leave");
    require(guests.invite_guild(member, third).committed &&
            guests.leave_guild(member).committed && !guests.guild(member) &&
            !guests.guild_invite(third) && !guests.accept_guild(third).committed,
            "Last member departure dissolves the guild and invalidates all invitations");
    require(guests.set_blocked(member, leader, false).committed &&
            !guests.set_blocked(member, leader, false).committed &&
            guests.set_blocked(member, third, true).committed &&
            guests.clear_blocks(member) == 1 && guests.clear_blocks(member) == 0,
            "Unblock, missing-target feedback and clear counts remain durable");
    require(scalar(path, "PRAGMA user_version") == 57 &&
                scalar(path, "SELECT count(*) FROM schema_migrations") == 57 &&
                scalar(path, "SELECT count(*) FROM pragma_foreign_key_check") == 0,
            "Schema migration and relational invariants hold");
  }
}
void invitation_expiry(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  const auto leader = named(guests, "Owner"); const auto member = named(guests, "Guest");
  require(guests.create_guild(leader, "Expiry", "EX").committed &&
          guests.invite_guild(leader, member).committed, "Expiry fixture");
  execute(path, "UPDATE guild_invites SET expires_at=0");
  require(!guests.guild_invite(member) &&
          guests.accept_guild(member).error == florr::store::SocialError::guild_invite_expired &&
          !guests.guild(member),
          "Expired invitations never grant membership");
  require(guests.invite_guild(leader, member).committed && guests.accept_guild(member).committed,
          "An expired invite may be replaced by a valid new invite");
}
void tag_and_membership_races(const std::filesystem::path& path) {
  florr::store::Guests first(path), second(path);
  const auto a = named(first, "RaceA"); const auto b = named(first, "RaceB");
  const auto target = named(first, "RaceTarget");
  std::barrier start(2);
  bool created_a{}, created_b{};
  std::exception_ptr error_a, error_b;
  std::thread one([&] { try { start.arrive_and_wait(); created_a =
      first.create_guild(a, "GuildA", "RA").committed; } catch (...) { error_a = std::current_exception(); } });
  std::thread two([&] { try { start.arrive_and_wait(); created_b =
      second.create_guild(b, "GuildB", "ra").committed; } catch (...) { error_b = std::current_exception(); } });
  one.join(); two.join();
  if (error_a) std::rethrow_exception(error_a); if (error_b) std::rethrow_exception(error_b);
  require(created_a != created_b, "Concurrent duplicate tags commit exactly one guild");
  const auto other = created_a ? b : a;
  require(first.create_guild(other, "Another", "RB").committed, "Second race guild");
  std::barrier invite_start(2);
  bool invited_a{}, invited_b{};
  one = std::thread([&] { try { invite_start.arrive_and_wait(); invited_a =
      first.invite_guild(a, target).committed; } catch (...) { error_a = std::current_exception(); } });
  two = std::thread([&] { try { invite_start.arrive_and_wait(); invited_b =
      second.invite_guild(b, target).committed; } catch (...) { error_b = std::current_exception(); } });
  one.join(); two.join();
  if (error_a) std::rethrow_exception(error_a); if (error_b) std::rethrow_exception(error_b);
  require(invited_a != invited_b, "Concurrent invitations have one winner");
  std::barrier accept_start(2);
  bool accepted_a{}, accepted_b{};
  one = std::thread([&] { try { accept_start.arrive_and_wait(); accepted_a =
      first.accept_guild(target).committed; } catch (...) { error_a = std::current_exception(); } });
  two = std::thread([&] { try { accept_start.arrive_and_wait(); accepted_b =
      second.accept_guild(target).committed; } catch (...) { error_b = std::current_exception(); } });
  one.join(); two.join();
  if (error_a) std::rethrow_exception(error_a);
  if (error_b) std::rethrow_exception(error_b);
  require(accepted_a != accepted_b && first.guild(target)->id == first.guild(invited_a ? a : b)->id &&
          scalar(path, "SELECT count(*) FROM guild_members WHERE account IN "
                       "(SELECT account FROM profiles WHERE name='RaceTarget')") == 1,
          "Competing invitations have one winner and acceptance grants a single membership");
}
void upgrade_eleven(const std::filesystem::path& path) {
  std::string account;
  {
    florr::store::Guests guests(path);
    account = named(guests, "Preserved");
  }
  execute(path, legacy_pickups);
  execute(
      path,
      "ALTER TABLE profiles DROP COLUMN stars; ALTER TABLE profiles DROP COLUMN last_stars_day;"
      "ALTER TABLE world_settings DROP COLUMN daily_login_stars;"
      "ALTER TABLE world_settings DROP COLUMN shop_super_count;ALTER TABLE world_settings DROP COLUMN shop_legendary_count;ALTER TABLE world_settings DROP COLUMN shop_mythic_count;ALTER TABLE world_settings DROP COLUMN shop_ultra_count;ALTER TABLE world_settings DROP COLUMN shop_refresh_seconds;"
      "ALTER TABLE world_settings DROP COLUMN unique_fixed_cooldowns;ALTER TABLE world_settings DROP COLUMN cancel_mark_confinement;"
      "DROP TABLE locked_shop_offers; DROP TABLE locked_shops; DROP TABLE shop_offers; DROP TABLE shop_rotation;"
      "ALTER TABLE profiles DROP COLUMN equipment_slots;"
      "ALTER TABLE world_progress DROP COLUMN selected_map;"
      "DROP TABLE bug_replies; DROP TABLE bug_rewards; DROP TABLE bug_reward_pool; DROP TABLE bug_reports;"
      "DROP TABLE spawn_area_overrides; DROP TABLE super_spawn_cooldowns; DROP TABLE world_settings; DROP TABLE starter_grant; DROP TABLE starter_grant_config;"
      "ALTER TABLE guests DROP COLUMN is_admin;"
      "DROP TABLE account_passwords; DROP TABLE account_bonus;"
      "ALTER TABLE player_settings DROP COLUMN auto_activate_bonus;"
      "DROP TABLE social_settings; DROP TABLE blocked_accounts; DROP TABLE guild_invites; "
      "DROP TABLE IF EXISTS guild_squad_blacklist; DROP TABLE IF EXISTS guild_squad_whitelist; DROP TABLE IF EXISTS guild_squad_policies; "
      "DROP TABLE IF EXISTS guild_affiliations; "
      "DROP TABLE IF EXISTS guild_officers; DROP TABLE guild_members; DROP TABLE guilds; "
      "DROP TABLE hel_confinement; DELETE FROM schema_migrations WHERE version>=12; PRAGMA user_version=11;");
  florr::store::Guests upgraded(path);
  require(upgraded.name(account) == "Preserved" && upgraded.inventory(account).size() == 2 &&
              upgraded.social_settings(account) == florr::store::SocialSettings{} &&
              upgraded.save_social_settings(account, {true, false, true, false, true, false}) &&
              upgraded.create_guild(account, "Preserved", "UP").committed &&
              scalar(path, "PRAGMA user_version") == 57 &&
              scalar(path, "SELECT count(*) FROM schema_migrations WHERE version<=11") == 11,
          "Schema 11 migration preserves existing identity, progress and historical checksums");
}
void upgrade_twelve(const std::filesystem::path& path, bool has_social_settings) {
  const florr::store::SocialSettings mixed{true, false, true, false, true, false};
  std::string account, member, guild_id;
  std::uint64_t profile_version{};
  {
    florr::store::Guests guests(path);
    account = named(guests, "Keeper");
    member = named(guests, "Member");
    guests.record_mob_defeat(account, "before-settings-migration", 1, 0, 12345);
    require(guests.create_guild(account, "Preserved", "UP").committed &&
                guests.invite_guild(account, member).committed &&
                guests.accept_guild(member).committed &&
                guests.set_guild_motd(account, "Saved announcement").committed &&
                guests.set_blocked(account, member, true).committed,
            "Cannot prepare the schema 12 social data");
    guild_id = guests.guild(account)->id;
    profile_version = guests.profile_version(account);
    if (has_social_settings) require(guests.save_social_settings(account, mixed),
                                    "Cannot prepare existing schema 12 preferences");
  }
  // Both schema 12 variants existed: the deployed guild-only migration and a
  // later build which appended social_settings without advancing user_version.
  if (!has_social_settings) execute(path, "DROP TABLE social_settings");
  else execute(path, "ALTER TABLE social_settings DROP COLUMN super_craft_chat");
  const std::string checksum = has_social_settings
      ? "c307e5ef5168f20d2a7217c17ac2fdc00ddef593acc3d25d44494cb4ead9ea02"
      : "a53fdb847bd2916634a5e73f69cc3adf33adab1d288a75f93a1eb3de2b9ddfd7";
  execute(path, legacy_pickups);
  execute(
      path,
      ("ALTER TABLE profiles DROP COLUMN stars; ALTER TABLE profiles DROP COLUMN last_stars_day;"
       "ALTER TABLE world_settings DROP COLUMN daily_login_stars;"
       "ALTER TABLE world_settings DROP COLUMN shop_super_count;ALTER TABLE world_settings DROP COLUMN shop_legendary_count;ALTER TABLE world_settings DROP COLUMN shop_mythic_count;ALTER TABLE world_settings DROP COLUMN shop_ultra_count;ALTER TABLE world_settings DROP COLUMN shop_refresh_seconds;"
       "ALTER TABLE world_settings DROP COLUMN unique_fixed_cooldowns;ALTER TABLE world_settings DROP COLUMN cancel_mark_confinement;"
       "DROP TABLE locked_shop_offers; DROP TABLE locked_shops; DROP TABLE shop_offers; DROP TABLE shop_rotation;"
       "ALTER TABLE profiles DROP COLUMN equipment_slots;"
       "ALTER TABLE world_progress DROP COLUMN selected_map;"
       "DROP TABLE bug_replies; DROP TABLE bug_rewards; DROP TABLE bug_reward_pool; DROP TABLE bug_reports;"
       "DROP TABLE spawn_area_overrides; DROP TABLE super_spawn_cooldowns; DROP TABLE world_settings; DROP TABLE starter_grant; DROP TABLE starter_grant_config;"
       "ALTER TABLE guests DROP COLUMN is_admin;"
       "DROP TABLE account_passwords; DROP TABLE account_bonus;"
       "ALTER TABLE player_settings DROP COLUMN auto_activate_bonus;"
       "DROP TABLE IF EXISTS guild_squad_blacklist; DROP TABLE IF EXISTS guild_squad_whitelist; DROP TABLE IF EXISTS guild_squad_policies; "
       "DROP TABLE IF EXISTS guild_affiliations; "
       "DROP TABLE hel_confinement; DELETE FROM schema_migrations WHERE version>=13; PRAGMA user_version=12; "
       "UPDATE schema_migrations SET checksum='" +
       checksum + "' WHERE version=12;")
          .c_str());
  {
    florr::store::Guests upgraded(path);
    require(upgraded.social_settings(account) ==
                (has_social_settings ? mixed : florr::store::SocialSettings{}),
            "Schema 12 upgrades must create missing preferences and preserve existing preferences");
    const auto guild = upgraded.guild(account);
    require(upgraded.identify(account).restored && upgraded.name(account) == "Keeper" &&
                upgraded.experience(account) == 12345 &&
                upgraded.profile_version(account) == profile_version &&
                upgraded.inventory(account).size() == 2 && upgraded.equipment(account).size() == 5 &&
                guild && guild->id == guild_id && guild->leader == account &&
                guild->members.size() == 2 && guild->motd == "Saved announcement" &&
                upgraded.blocked_accounts(account) == std::vector<std::string>{member},
            "Preferences migration must preserve account progress and existing social data");
    require(
        scalar(path, "PRAGMA user_version") == 57 &&
            scalar(path, "SELECT count(*) FROM schema_migrations WHERE version=13") == 1 &&
            scalar(path, ("SELECT count(*) FROM schema_migrations WHERE version=12 AND checksum='" +
                          checksum + "'")
                             .c_str()) == 1 &&
            upgraded.save_social_settings(account, mixed),
        "Preferences migration must append one version without rewriting migration history");
  }
  florr::store::Guests reopened(path);
  require(reopened.social_settings(account) == mixed &&
              scalar(path, "SELECT count(*) FROM schema_migrations WHERE version=13") == 1 &&
              scalar(path, "SELECT count(*) FROM pragma_foreign_key_check") == 0,
          "Migrated preferences must survive an idempotent restart");
}
void guild_officers_and_capacity(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  const auto leader = named(guests, "CapLeader");
  require(guests.create_guild(leader, "CapacityGuild", "CG").committed, "Create guild");
  std::vector<std::string> members;
  for (int i = 0; i < 199; ++i) {
    const auto m = named(guests, "CapMem" + std::to_string(i));
    require(guests.invite_guild(leader, m).committed && guests.accept_guild(m).committed,
            "Guild must accept up to 200 total members");
    members.push_back(m);
  }
  require(guests.guild(leader)->members.size() == 200, "Guild must hold 200 members");
  const auto overflow = named(guests, "CapOverflow");
  require(guests.invite_guild(leader, overflow).error == florr::store::SocialError::guild_full,
          "201st member invite must fail with guild_full");

  // Promote 10 officers; 11th must fail with officer_limit_reached.
  for (int i = 0; i < 10; ++i) {
    require(guests.set_guild_officer(leader, members[i], true).committed,
            "Leader must be able to promote up to 10 officers");
  }
  require(guests.set_guild_officer(leader, members[0], true).error ==
              florr::store::SocialError::already_officer,
          "Promoting an existing officer must return already_officer");
  require(guests.set_guild_officer(leader, members[10], true).error ==
              florr::store::SocialError::officer_limit_reached,
          "11th officer must be rejected with officer_limit_reached");
  require(guests.set_guild_officer(members[0], members[10], true).error ==
              florr::store::SocialError::must_be_leader,
          "Officers cannot promote other members");

  // Officer can update MOTD, kick regular member, and invite once below 200;
  // cannot kick leader or another officer.
  require(guests.set_guild_motd(members[0], "By Officer").committed &&
              guests.guild(leader)->motd == "By Officer",
          "Officer must be able to update guild MOTD");
  require(guests.kick_guild(members[0], leader).error ==
              florr::store::SocialError::cannot_kick_officer_or_leader &&
          guests.kick_guild(members[0], members[1]).error ==
              florr::store::SocialError::cannot_kick_officer_or_leader,
          "Officer cannot kick leader or another officer");
  require(guests.kick_guild(members[0], members[198]).committed &&
              guests.invite_guild(members[0], overflow).committed &&
              guests.accept_guild(overflow).committed,
          "Officer must be able to kick regular members and invite new ones");

  // Leader can demote, kick an officer, and transfer leadership to an officer (clearing officer flag).
  require(guests.set_guild_officer(leader, members[9], false).committed &&
              guests.set_guild_officer(leader, members[9], false).error ==
                  florr::store::SocialError::not_officer,
          "Leader must be able to demote an officer");
  require(guests.kick_guild(leader, members[8]).committed,
          "Leader must be able to kick an officer");
  require(guests.leave_guild(members[7]).committed,
          "Officer must be able to leave the guild directly");
  require(guests.transfer_guild(leader, members[0]).committed,
          "Leader must be able to transfer leadership to an officer");
  {
    const auto g = guests.guild(members[0]);
    require(g && g->leader == members[0], "New leader must own the guild");
    std::size_t officer_count{};
    for (const auto& entry : g->members) {
      if (entry.account == members[0]) require(!entry.officer, "New leader must not also be officer");
      if (entry.officer) ++officer_count;
    }
    require(officer_count == 6, "Remaining 6 officers must persist after demote/kick/leave/transfer");
  }
  require(scalar(path, "SELECT count(*) FROM pragma_foreign_key_check") == 0,
          "Guild officer rows must satisfy all foreign key constraints");
}

void guild_squad_blacklist_and_batch_migration(const std::filesystem::path& path) {
  std::string main_lead, tomo_lead, ix_lead, occ_lead, ext_lead, solo;
  {
    florr::store::Guests guests(path);
    main_lead = named(guests, "MainLead");
    tomo_lead = named(guests, "TomoLead");
    ix_lead = named(guests, "IxLead");
    occ_lead = named(guests, "OccLead");
    ext_lead = named(guests, "ExtLead");
    solo = named(guests, "SoloPlayer");
    require(guests.create_guild(main_lead, "MainGuild", "MN").committed &&
                guests.create_guild(tomo_lead, "TomoGuild", "Tomo").committed &&
                guests.create_guild(ix_lead, "IxGuild", "IX").committed &&
                guests.create_guild(occ_lead, "OccGuild", "Occ").committed &&
                guests.create_guild(ext_lead, "ExtGuild", "EX").committed,
            "Create alliance & external guilds");
    require(guests.merge_guilds(main_lead, tomo_lead).committed &&
                guests.merge_guilds(main_lead, ix_lead).committed &&
                guests.merge_guilds(main_lead, occ_lead).committed,
            "Affiliate sub-guilds under MainGuild");
    // Preserve an existing v53 whitelist row across v53 -> v54 upgrade.
    require(guests.update_guild_squad_whitelist(tomo_lead, "MN", true, false).committed,
            "Seed v53 whitelist row on Tomo");
  }
  // Simulate a v53 database before migration 54.
  execute(
      path,
      "DROP TABLE IF EXISTS guild_squad_blacklist;"
      "CREATE TABLE guild_squad_policies_v53("
      "guild_id TEXT PRIMARY KEY REFERENCES guilds(id) ON DELETE CASCADE,"
      "policy INTEGER NOT NULL DEFAULT 0 CHECK(policy IN(0,1,2)));"
      "INSERT INTO guild_squad_policies_v53 SELECT guild_id,policy FROM guild_squad_policies;"
      "DROP TABLE guild_squad_policies;"
      "ALTER TABLE guild_squad_policies_v53 RENAME TO guild_squad_policies;"
      "DELETE FROM schema_migrations WHERE version>=54; PRAGMA user_version=53;");
  {
    florr::store::Guests guests(path);
    require(scalar(path, "PRAGMA user_version") == 57 &&
                scalar(path, "SELECT count(*) FROM pragma_foreign_key_check") == 0,
            "Schema v53 -> v54 migration must succeed cleanly");
    const auto tomo_before = guests.guild(tomo_lead);
    require(tomo_before && tomo_before->squad_policy == florr::store::GuildSquadPolicy::whitelist &&
                tomo_before->squad_whitelist_ids.size() == 1,
            "Migration 54 must preserve existing guild_squad_policies and whitelist rows");

    // Sub-guild leader must be blocked from batch-configuring alliance or other sub-guilds.
    const auto denied = guests.update_guild_squad_list(
        tomo_lead, florr::store::GuildSquadListKind::blacklist, {"IX"}, true, false,
        florr::store::GuildSquadScope::alliance);
    require(!denied.committed && denied.error == florr::store::SocialError::main_guild_required,
            "Sub-guild leader must not batch-configure alliance squad policies");

    // Main guild leader batch-blocks IX across entire alliance: MN, Tomo, Occ updated; IX auto-skipped!
    const auto batch = guests.update_guild_squad_list(
        main_lead, florr::store::GuildSquadListKind::blacklist, {"IX"}, true, false,
        florr::store::GuildSquadScope::alliance);
    require(batch.committed && batch.affected_guild_labels.size() == 3 &&
                batch.skipped_self_labels.size() == 1 &&
                batch.affected_leader_accounts.size() == 2,
            "Alliance batch block IX must update MN/Tomo/Occ and auto-skip IX itself");
    // IX cannot invite MN, Tomo, or Occ; Tomo/Occ/Ext/Solo CAN invite MN; MN CAN still invite IX!
    require(!guests.guild_allows_incoming_squad(main_lead, ix_lead) &&
                !guests.guild_allows_incoming_squad(tomo_lead, ix_lead) &&
                !guests.guild_allows_incoming_squad(occ_lead, ix_lead) &&
                guests.guild_allows_incoming_squad(main_lead, tomo_lead) &&
                guests.guild_allows_incoming_squad(main_lead, ext_lead) &&
                guests.guild_allows_incoming_squad(main_lead, solo) &&
                guests.guild_allows_incoming_squad(ix_lead, main_lead),
            "Blacklist mode must block only IX while allowing others, guildless players, and outbound");

    // Single-target self-block must still be rejected cleanly.
    const auto self_err = guests.update_guild_squad_list(
        main_lead, florr::store::GuildSquadListKind::blacklist, {"IX"}, true, false,
        florr::store::GuildSquadScope::selected, {"IX"});
    require(!self_err.committed &&
                self_err.error == florr::store::SocialError::cannot_whitelist_own_guild,
            "Explicitly targeting only IX to block IX must return cannot_whitelist_own_guild");

    // Selected sub-guilds batch policy & overview.
    const auto sel = guests.set_guild_squad_policy(
        main_lead, florr::store::GuildSquadPolicy::outbound_only,
        florr::store::GuildSquadScope::selected, {"Tomo", "Occ"});
    require(sel.committed && sel.affected_guild_labels.size() == 2,
            "Selected batch policy must update Tomo and Occ");
    const auto ov = guests.guild_squad_overview(main_lead, florr::store::GuildSquadScope::alliance);
    require(ov.ok && ov.entries.size() == 4 &&
                ov.entries[0].policy == florr::store::GuildSquadPolicy::blacklist &&
                ov.entries[0].blacklist_labels.size() == 1,
            "Alliance overview must report all 4 guilds and their rules");
  }
  florr::store::Guests reopened(path);
  require(!reopened.guild_allows_incoming_squad(main_lead, ix_lead) &&
              reopened.guild(main_lead)->squad_policy == florr::store::GuildSquadPolicy::blacklist &&
              reopened.guild(tomo_lead)->squad_policy == florr::store::GuildSquadPolicy::outbound_only &&
              scalar(path, "SELECT count(*) FROM pragma_foreign_key_check") == 0,
          "Blacklist and batch policies must persist across SQLite reopen");
}
}
int main() {
  try {
    TemporaryDirectory temporary;
    publish_guild_tags(temporary.path / "publish-guild-tags.sqlite");
    social_settings_persistence(temporary.path / "settings.sqlite");
    social_settings_wire();
    upgrade_twelve(temporary.path / "upgrade-twelve.sqlite", false);
    upgrade_twelve(temporary.path / "upgrade-twelve-existing-settings.sqlite", true);
    guild_lifecycle(temporary.path / "lifecycle.sqlite");
    invitation_expiry(temporary.path / "expiry.sqlite");
    tag_and_membership_races(temporary.path / "race.sqlite");
    upgrade_eleven(temporary.path / "upgrade.sqlite");
    guild_officers_and_capacity(temporary.path / "officers-capacity.sqlite");
    guild_squad_blacklist_and_batch_migration(temporary.path / "squad-blacklist.sqlite");
    std::cout << "Social store tests passed\n";
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
