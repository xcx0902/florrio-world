#include "store/guests.hpp"
#include "store/transient.hpp"
#include "store/operations.hpp"
#include "store/sqlite.hpp"

#include "core/hash.hpp"

#include <algorithm>
#include <condition_variable>
#include <iterator>
#include <thread>

namespace florr::store {
namespace {
// Append in version order. The exact SQL text is part of the stored checksum.
constexpr const char* migrations[] = {
    // Version 1
    "CREATE TABLE IF NOT EXISTS guests("
    "token TEXT PRIMARY KEY, created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP);",
    // Version 2
    "CREATE TABLE profiles("
    "account TEXT PRIMARY KEY REFERENCES guests(token),"
    "version INTEGER NOT NULL DEFAULT 0 CHECK(typeof(version)='integer' AND version>=0));"
    "INSERT INTO profiles(account) SELECT token FROM guests;"
    "CREATE TABLE inventory("
    "account TEXT NOT NULL REFERENCES guests(token),"
    "type INTEGER NOT NULL CHECK(type BETWEEN 1 AND 65535),"
    "rarity INTEGER NOT NULL CHECK(rarity BETWEEN 0 AND 9),"
    "count INTEGER NOT NULL CHECK(typeof(count)='integer' AND count>=0),"
    "PRIMARY KEY(account,type,rarity));"
    "CREATE TABLE pickup_operations("
    "id INTEGER PRIMARY KEY, drop_key TEXT NOT NULL UNIQUE,"
    "account TEXT NOT NULL REFERENCES guests(token),"
    "fingerprint TEXT NOT NULL, rules_version TEXT NOT NULL,"
    "type INTEGER NOT NULL, rarity INTEGER NOT NULL,"
    "quantity INTEGER NOT NULL CHECK(typeof(quantity)='integer' AND quantity>0),"
    "profile_version INTEGER NOT NULL CHECK(typeof(profile_version)='integer' AND profile_version>0),"
    "balance_after INTEGER NOT NULL CHECK(typeof(balance_after)='integer' AND balance_after>=0),"
    "committed_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP, UNIQUE(account,drop_key));"
    "CREATE TRIGGER pickup_operations_immutable_update BEFORE UPDATE ON pickup_operations "
    "BEGIN SELECT RAISE(ABORT,'Immutable pickup operation'); END;"
    "CREATE TRIGGER pickup_operations_immutable_delete BEFORE DELETE ON pickup_operations "
    "BEGIN SELECT RAISE(ABORT,'Immutable pickup operation'); END;"
    "CREATE TABLE pickup_outbox("
    "operation_id INTEGER PRIMARY KEY REFERENCES pickup_operations(id),"
    "delivered INTEGER NOT NULL DEFAULT 0 CHECK(delivered IN(0,1)));"
    "CREATE TABLE schema_migrations("
    "version INTEGER PRIMARY KEY, checksum TEXT NOT NULL,"
    "applied_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP);",
    // Version 3
    "ALTER TABLE profiles ADD COLUMN starter_granted INTEGER NOT NULL DEFAULT 0 "
    "CHECK(starter_granted IN(0,1));"
    "CREATE TABLE equipment("
    "account TEXT NOT NULL REFERENCES guests(token),"
    "slot INTEGER NOT NULL CHECK(slot BETWEEN 0 AND 19),"
    "type INTEGER NOT NULL CHECK(type BETWEEN 1 AND 65535),"
    "rarity INTEGER NOT NULL CHECK(rarity BETWEEN 0 AND 9),"
    "PRIMARY KEY(account,slot));",

    // Version 4
    "CREATE TABLE economy_operations("
    "account TEXT NOT NULL REFERENCES guests(token), operation_key TEXT NOT NULL,"
    "fingerprint TEXT NOT NULL, version INTEGER NOT NULL, success INTEGER NOT NULL,"
    "produced INTEGER NOT NULL, consumed INTEGER NOT NULL, error TEXT NOT NULL,"
    "committed_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP, PRIMARY KEY(account,operation_key));",

    // Version 5
    "CREATE TABLE mob_defeats("
    "account TEXT NOT NULL REFERENCES profiles(account),"
    "type INTEGER NOT NULL CHECK(type BETWEEN 1 AND 84 AND type<>57),"
    "rarity INTEGER NOT NULL CHECK(rarity BETWEEN 0 AND 9),"
    "count INTEGER NOT NULL CHECK(count BETWEEN 1 AND 4294967295),"
    "PRIMARY KEY(account,type,rarity));",

    // Version 6
    "ALTER TABLE profiles ADD COLUMN experience INTEGER NOT NULL DEFAULT 0 CHECK(experience>=0);"
    "CREATE TABLE mob_defeat_events("
    "key TEXT PRIMARY KEY, account TEXT NOT NULL REFERENCES profiles(account)) WITHOUT ROWID;",

    // The original dialog states 3~13 chars from [A-Za-z0-9_-], at least three
    // alphanumeric chars and no consecutive _- pair. A nickname is permanent and
    // unique; SQLite NOCASE is sufficient because the accepted alphabet is ASCII.
    // Version 7
    "ALTER TABLE profiles ADD COLUMN name TEXT;"
    "CREATE UNIQUE INDEX profiles_name_unique ON profiles(name COLLATE NOCASE) "
    "WHERE name IS NOT NULL;",

    // Version 8
    "CREATE TABLE world_progress("
    "account TEXT PRIMARY KEY REFERENCES guests(token), map_id TEXT NOT NULL,"
    "checkpoint_map TEXT NOT NULL, checkpoint_id TEXT NOT NULL, tier INTEGER NOT NULL,"
    "last_touched INTEGER NOT NULL CHECK(last_touched>=0),"
    "death_count INTEGER NOT NULL CHECK(death_count>=0), eligible INTEGER NOT NULL CHECK(eligible IN(0,1)));",

    // Version 9
    "CREATE TABLE talents("
    "account TEXT NOT NULL REFERENCES profiles(account), id INTEGER NOT NULL,"
    "PRIMARY KEY(account,id));",

    // Version 10
    "CREATE TABLE visited_maps("
    "account TEXT NOT NULL REFERENCES profiles(account), map_id TEXT NOT NULL,"
    "PRIMARY KEY(account,map_id));"
    // Existing World accounts began in Garden before visit history existed.
    "INSERT OR IGNORE INTO visited_maps(account,map_id) SELECT account,'garden' FROM world_progress;"
    "INSERT OR IGNORE INTO visited_maps(account,map_id) "
    "SELECT account,map_id FROM world_progress WHERE length(map_id)>0;"
    "INSERT OR IGNORE INTO visited_maps(account,map_id) "
    "SELECT account,checkpoint_map FROM world_progress WHERE length(checkpoint_map)>0;"
    "CREATE TABLE player_settings("
    "account TEXT PRIMARY KEY REFERENCES profiles(account),"
    "auto_save INTEGER NOT NULL DEFAULT 1 CHECK(auto_save IN(0,1)),"
    "selected_loadout INTEGER CHECK(selected_loadout BETWEEN 0 AND 19));"
    "CREATE TABLE saved_loadouts("
    "account TEXT NOT NULL REFERENCES profiles(account),"
    "loadout_index INTEGER NOT NULL CHECK(loadout_index BETWEEN 0 AND 19),"
    "zoom REAL NOT NULL CHECK(zoom>=0), PRIMARY KEY(account,loadout_index));"
    "CREATE TABLE saved_loadout_equipment("
    "account TEXT NOT NULL, loadout_index INTEGER NOT NULL,"
    "slot INTEGER NOT NULL CHECK(slot BETWEEN 0 AND 19),"
    "type INTEGER NOT NULL CHECK(type BETWEEN 1 AND 118),"
    "rarity INTEGER NOT NULL CHECK(rarity BETWEEN 0 AND 9),"
    "PRIMARY KEY(account,loadout_index,slot),"
    "FOREIGN KEY(account,loadout_index) REFERENCES saved_loadouts(account,loadout_index) "
    "ON DELETE CASCADE);",

    // Version 11
    "CREATE TABLE passkeys("
    "credential_id TEXT PRIMARY KEY, account TEXT NOT NULL REFERENCES profiles(account),"
    "public_key TEXT NOT NULL, user_handle TEXT NOT NULL,"
    "algorithm INTEGER NOT NULL CHECK(algorithm IN(-7,-257)),"
    "sign_count INTEGER NOT NULL DEFAULT 0 CHECK(sign_count BETWEEN 0 AND 4294967295));"
    "CREATE INDEX passkeys_account ON passkeys(account);",

    // Version 12
    "CREATE TABLE guilds("
    "id TEXT PRIMARY KEY, name TEXT NOT NULL, tag TEXT NOT NULL COLLATE NOCASE UNIQUE,"
    "motd TEXT NOT NULL DEFAULT '', leader TEXT NOT NULL,"
    "FOREIGN KEY(id,leader) REFERENCES guild_members(guild_id,account) "
    "DEFERRABLE INITIALLY DEFERRED);"
    "CREATE TABLE guild_members("
    "account TEXT PRIMARY KEY REFERENCES profiles(account),"
    "guild_id TEXT NOT NULL REFERENCES guilds(id) ON DELETE CASCADE,"
    "UNIQUE(guild_id,account));"
    "CREATE INDEX guild_members_guild ON guild_members(guild_id);"
    "CREATE TABLE guild_invites("
    "account TEXT PRIMARY KEY REFERENCES profiles(account),"
    "guild_id TEXT NOT NULL REFERENCES guilds(id) ON DELETE CASCADE,"
    "expires_at INTEGER NOT NULL CHECK(typeof(expires_at)='integer'));"
    "CREATE TABLE blocked_accounts("
    "account TEXT NOT NULL REFERENCES profiles(account),"
    "target TEXT NOT NULL REFERENCES profiles(account), CHECK(account<>target),"
    "PRIMARY KEY(account,target));",

    // The original schema 12 deployment predates social preferences. Some later
    // schema 12 databases already have this table; retain their saved flags while
    // adding it for the deployed guild-only variant. Never rewrite prior checksums.
    // Version 13
    "CREATE TABLE IF NOT EXISTS social_settings("
    "account TEXT PRIMARY KEY REFERENCES profiles(account),"
    "auto_join_squads INTEGER NOT NULL DEFAULT 0 CHECK(auto_join_squads IN(0,1)),"
    "receive_squad_invites INTEGER NOT NULL DEFAULT 1 CHECK(receive_squad_invites IN(0,1)),"
    "local_chat INTEGER NOT NULL DEFAULT 1 CHECK(local_chat IN(0,1)),"
    "whispers INTEGER NOT NULL DEFAULT 1 CHECK(whispers IN(0,1)),"
    "squad_chat INTEGER NOT NULL DEFAULT 1 CHECK(squad_chat IN(0,1)),"
    "guild_chat INTEGER NOT NULL DEFAULT 1 CHECK(guild_chat IN(0,1)));",

    // Version 14
    "ALTER TABLE player_settings ADD COLUMN auto_activate_bonus INTEGER NOT NULL DEFAULT 1 "
    "CHECK(auto_activate_bonus IN(0,1));"
    "CREATE TABLE account_bonus("
    "account TEXT PRIMARY KEY REFERENCES profiles(account),"
    "activated_at REAL NOT NULL CHECK(activated_at>=0),"
    "streak INTEGER NOT NULL CHECK(typeof(streak)='integer' AND streak BETWEEN 1 AND 7));",

    // Version 15
    "CREATE TABLE account_passwords("
    "account TEXT PRIMARY KEY REFERENCES profiles(account),"
    "scheme TEXT NOT NULL CHECK(scheme='scrypt/1'),"
    "salt TEXT NOT NULL CHECK(length(salt)=32),"
    "digest TEXT NOT NULL CHECK(length(digest)=64));",

    // Version 16
    "ALTER TABLE guests ADD COLUMN is_admin INTEGER NOT NULL DEFAULT 0 CHECK(is_admin IN(0,1));"
    "CREATE TABLE starter_grant("
    "type INTEGER NOT NULL CHECK(type BETWEEN 1 AND 118),"
    "rarity INTEGER NOT NULL CHECK(rarity BETWEEN 0 AND 9),"
    "count INTEGER NOT NULL CHECK(typeof(count)='integer' AND count BETWEEN 1 AND 4294967295),"
    "PRIMARY KEY(type,rarity));"
    "INSERT INTO starter_grant(type,rarity,count) VALUES(1,0,5),(5,0,1);"
    "CREATE TABLE starter_grant_config("
    "id INTEGER PRIMARY KEY CHECK(id=1),"
    "version INTEGER NOT NULL CHECK(typeof(version)='integer' AND version>=0));"
    "INSERT INTO starter_grant_config(id,version) VALUES(1,0);",

    // Version 17
    "CREATE TABLE world_settings("
    "id INTEGER PRIMARY KEY CHECK(id=1),"
    "version INTEGER NOT NULL CHECK(typeof(version)='integer' AND version>=0),"
    "allow_guests INTEGER NOT NULL CHECK(allow_guests IN(0,1)));"
    "INSERT INTO world_settings(id,version,allow_guests) VALUES(1,0,1);",

    // Version 18
    "ALTER TABLE world_settings ADD COLUMN base_drop_multiplier INTEGER NOT NULL DEFAULT 1 "
    "CHECK(typeof(base_drop_multiplier)='integer' AND base_drop_multiplier BETWEEN 1 AND 4294967295);",

    // Version 19
    "CREATE TABLE bug_reports("
    "id INTEGER PRIMARY KEY AUTOINCREMENT,"
    "account TEXT NOT NULL REFERENCES profiles(account),"
    "username TEXT NOT NULL,title TEXT NOT NULL,description TEXT NOT NULL,"
    "status TEXT NOT NULL DEFAULT 'open' CHECK(status IN ('open','in-progress','resolved','closed')),"
    "version INTEGER NOT NULL DEFAULT 0 CHECK(typeof(version)='integer' AND version>=0),"
    "created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,"
    "updated_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP);"
    "CREATE INDEX bug_reports_status ON bug_reports(status,id);",

    // Version 20
    "CREATE TABLE bug_replies("
    "id INTEGER PRIMARY KEY AUTOINCREMENT,"
    "bug_id INTEGER NOT NULL REFERENCES bug_reports(id) ON DELETE CASCADE,"
    "account TEXT NOT NULL REFERENCES profiles(account),"
    "username TEXT NOT NULL,content TEXT NOT NULL,"
    "created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP);"
    "CREATE INDEX bug_replies_bug ON bug_replies(bug_id,id);",

    // Version 21
    "CREATE TABLE bug_reward_pool("
    "type INTEGER NOT NULL CHECK(type BETWEEN 1 AND 118),"
    "rarity INTEGER NOT NULL CHECK(rarity BETWEEN 0 AND 9),PRIMARY KEY(type,rarity));"
    // Keep receipts after report deletion; report IDs are never reused.
    "CREATE TABLE bug_rewards("
    "bug_id INTEGER PRIMARY KEY,"
    "account TEXT NOT NULL REFERENCES profiles(account),"
    "administrator TEXT NOT NULL REFERENCES profiles(account),"
    "type INTEGER NOT NULL CHECK(type BETWEEN 1 AND 118),"
    "rarity INTEGER NOT NULL CHECK(rarity BETWEEN 0 AND 9),"
    "granted_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP);"
    "CREATE TRIGGER bug_rewards_immutable_update BEFORE UPDATE ON bug_rewards "
    "BEGIN SELECT RAISE(ABORT,'Immutable bug reward'); END;"
    "CREATE TRIGGER bug_rewards_immutable_delete BEFORE DELETE ON bug_rewards "
    "BEGIN SELECT RAISE(ABORT,'Immutable bug reward'); END;",

    // Historical delivered rows never re-enter the queue. Only backfill pending claims.
    // Version 22
    "ALTER TABLE pickup_outbox ADD COLUMN account TEXT;"
    "ALTER TABLE pickup_outbox ADD COLUMN profile_version INTEGER;"
    "UPDATE pickup_outbox SET (account,profile_version)=(SELECT account,profile_version FROM pickup_operations "
    "WHERE id=operation_id) WHERE delivered=0;"
    "CREATE INDEX pickup_pending_account ON pickup_outbox(account,profile_version) WHERE delivered=0;",

    // Version 23
    "CREATE TABLE IF NOT EXISTS player_setting_fields("
    "account TEXT NOT NULL REFERENCES profiles(account),"
    "tag INTEGER NOT NULL CHECK(tag BETWEEN 1 AND 255 AND tag<>2),"
    "value BLOB NOT NULL CHECK(typeof(value)='blob' AND length(value)<=4096),"
    "PRIMARY KEY(account,tag));",

    // Version 24
    "ALTER TABLE world_progress ADD COLUMN selected_map TEXT NOT NULL DEFAULT '';"
    "UPDATE world_progress SET selected_map=CASE "
    "WHEN map_id IN('garden','desert','ocean','jungle','hel') THEN map_id ELSE 'garden' END;",

    // Version 25: layout width can temporarily exceed refunded talent capacity.
    "ALTER TABLE profiles ADD COLUMN equipment_slots INTEGER NOT NULL DEFAULT 5 "
    "CHECK(typeof(equipment_slots)='integer' AND equipment_slots BETWEEN 5 AND 10);"
    "UPDATE profiles SET equipment_slots=5+(SELECT count(*) FROM talents "
    "WHERE talents.account=profiles.account AND id BETWEEN 7 AND 11);",

    // Version 26
    "ALTER TABLE world_settings ADD COLUMN squad_level_limit INTEGER NOT NULL DEFAULT 20 "
    "CHECK(typeof(squad_level_limit)='integer' AND squad_level_limit BETWEEN 0 AND 4294967295);",

    // Version 27: Titan ownership is independent of all granted inventory.
    "CREATE TABLE IF NOT EXISTS npc_accounts("
    "account TEXT PRIMARY KEY REFERENCES profiles(account),"
    "trade_ready_at REAL NOT NULL DEFAULT 0 CHECK(trade_ready_at>=0),"
    "oracle_ready_at REAL NOT NULL DEFAULT 0 CHECK(oracle_ready_at>=0),"
    "crystal_debt INTEGER NOT NULL DEFAULT 0 CHECK(crystal_debt>=0),"
    "crystal_updated_at REAL NOT NULL DEFAULT 0 CHECK(crystal_updated_at>=0));"
    "CREATE TABLE IF NOT EXISTS forged_uniques("
    "type INTEGER PRIMARY KEY CHECK(type BETWEEN 1 AND 118),"
    "owner TEXT NOT NULL REFERENCES profiles(account),"
    "forged_at REAL NOT NULL CHECK(forged_at>=0),"
    "ready_at REAL NOT NULL CHECK(ready_at>=forged_at),"
    "forge_count INTEGER NOT NULL CHECK(forge_count>0));"
    "CREATE INDEX IF NOT EXISTS forged_uniques_owner ON forged_uniques(owner);"
    "CREATE TABLE IF NOT EXISTS npc_operation_results("
    "account TEXT NOT NULL REFERENCES profiles(account),operation_key TEXT NOT NULL,"
    "displaced_account TEXT NOT NULL,experience_gained INTEGER NOT NULL DEFAULT 0,"
    "PRIMARY KEY(account,operation_key));",

    // Version 28
    "ALTER TABLE world_settings ADD COLUMN initial_level INTEGER NOT NULL DEFAULT 0 "
    "CHECK(typeof(initial_level)='integer' AND initial_level BETWEEN 0 AND 200);",

    // Version 29: bounds in seconds for future Titan forges.
    "ALTER TABLE world_settings ADD COLUMN forge_min_seconds INTEGER NOT NULL DEFAULT 3600 "
    "CHECK(typeof(forge_min_seconds)='integer' AND forge_min_seconds>=0);"
    "ALTER TABLE world_settings ADD COLUMN forge_max_seconds INTEGER NOT NULL DEFAULT 1209600 "
    "CHECK(typeof(forge_max_seconds)='integer' AND forge_max_seconds BETWEEN forge_min_seconds AND 4294967295);",
    // Version 30
    "ALTER TABLE world_settings ADD COLUMN super_spawn_cooldown_seconds INTEGER NOT NULL DEFAULT 900 "
    "CHECK(typeof(super_spawn_cooldown_seconds)='integer' AND super_spawn_cooldown_seconds BETWEEN 0 AND 4294967295);"
    "CREATE TABLE super_spawn_cooldowns("
    "type INTEGER PRIMARY KEY CHECK(type BETWEEN 1 AND 4294967295),"
    "seconds INTEGER NOT NULL CHECK(typeof(seconds)='integer' AND seconds BETWEEN 0 AND 4294967295));",

    // Version 31: replay keys and unacknowledged notices live in the host.
    // Drop the referencing outbox first. Inventory and progress are already committed.
    "DROP TABLE IF EXISTS pickup_outbox;"
    "DROP TABLE IF EXISTS pickup_operations;"
    "DROP TABLE IF EXISTS mob_defeat_events;"
    "DROP TABLE IF EXISTS npc_operation_results;"
    "DROP TABLE IF EXISTS economy_operations;",

    // Version 32: zero means unrestricted; INT64_MAX means permanent.
    "CREATE TABLE IF NOT EXISTS account_bans("
    "account TEXT PRIMARY KEY REFERENCES guests(token),"
    "ban_until INTEGER NOT NULL CHECK(typeof(ban_until)='integer' AND ban_until>=0),"
    "version INTEGER NOT NULL CHECK(typeof(version)='integer' AND version>0));",
    // Version 33: retain the previous population targets as editable defaults.
    "ALTER TABLE world_settings ADD COLUMN area_per_mob INTEGER NOT NULL DEFAULT 1000000 "
    "CHECK(typeof(area_per_mob)='integer' AND area_per_mob BETWEEN 1 AND 4294967295);"
    "CREATE TABLE spawn_area_overrides("
    "map_id TEXT PRIMARY KEY CHECK(length(map_id) BETWEEN 1 AND 64),"
    "area_per_mob INTEGER NOT NULL CHECK(typeof(area_per_mob)='integer' AND area_per_mob BETWEEN 1 AND 4294967295));"
    "INSERT INTO spawn_area_overrides VALUES('garden',1100000),('jungle',1050000),('pyramid',700000);",

    // Version 34: Stars and once-per-UTC+8-day login gifts.
    "ALTER TABLE profiles ADD COLUMN stars INTEGER NOT NULL DEFAULT 0 "
    "CHECK(typeof(stars)='integer' AND stars BETWEEN 0 AND 4294967295);"
    "ALTER TABLE profiles ADD COLUMN last_stars_day INTEGER NOT NULL DEFAULT -1 "
    "CHECK(typeof(last_stars_day)='integer' AND last_stars_day>=-1);"
    "ALTER TABLE world_settings ADD COLUMN daily_login_stars INTEGER NOT NULL DEFAULT 0 "
    "CHECK(typeof(daily_login_stars)='integer' AND daily_login_stars BETWEEN 0 AND 4294967295);"
    "CREATE TABLE shop_rotation(id INTEGER PRIMARY KEY CHECK(id=1),"
    "rotation INTEGER NOT NULL CHECK(rotation>=0));"
    "CREATE TABLE shop_offers(slot INTEGER PRIMARY KEY CHECK(slot BETWEEN 0 AND 9),"
    "type INTEGER NOT NULL CHECK(type BETWEEN 1 AND 118),"
    "rarity INTEGER NOT NULL CHECK(rarity BETWEEN 4 AND 7),"
    "discount INTEGER NOT NULL CHECK(discount BETWEEN 0 AND 3));"
    "CREATE TABLE locked_shops(account TEXT PRIMARY KEY REFERENCES profiles(account),"
    "rotation INTEGER NOT NULL CHECK(rotation>=0));"
    "CREATE TABLE locked_shop_offers(account TEXT NOT NULL REFERENCES locked_shops(account) ON DELETE CASCADE,"
    "slot INTEGER NOT NULL CHECK(slot BETWEEN 0 AND 9),"
    "type INTEGER NOT NULL CHECK(type BETWEEN 1 AND 118),"
    "rarity INTEGER NOT NULL CHECK(rarity BETWEEN 4 AND 7),"
    "discount INTEGER NOT NULL CHECK(discount BETWEEN 0 AND 3),PRIMARY KEY(account,slot));",
    // Version 35: Mark confinement continues through reconnects and host restarts.
    "CREATE TABLE hel_confinement("
    "account TEXT PRIMARY KEY REFERENCES profiles(account),"
    "until REAL NOT NULL CHECK(until>=0));",
    // Version 36 is reserved for saves from the retired unconditional cleanup.
    // Upgrading older saves must preserve their active Mark deadlines.
    "SELECT 1;",
    // Version 37: Administrators may opt out of Mark confinement.
    "ALTER TABLE world_settings ADD COLUMN cancel_mark_confinement INTEGER NOT NULL DEFAULT 0 "
    "CHECK(cancel_mark_confinement IN (0,1));",
    // Version 38: Rift Crown ownership is independent of granted inventory.
    "CREATE TABLE IF NOT EXISTS rift_rewards("
    "receipt TEXT PRIMARY KEY,account TEXT NOT NULL REFERENCES guests(token),"
    "type INTEGER NOT NULL,rarity INTEGER NOT NULL,"
    "redeemed_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP);"
    "CREATE TABLE IF NOT EXISTS rift_crown_leases("
    "receipt TEXT PRIMARY KEY REFERENCES rift_rewards(receipt),"
    "account TEXT NOT NULL REFERENCES guests(token),expires_at REAL NOT NULL);"
    "INSERT INTO forged_uniques(type,owner,forged_at,ready_at,forge_count) "
    "SELECT 118,account,MAX(0,expires_at-10800),MAX(0,expires_at-10800),1 "
    "FROM rift_crown_leases ORDER BY expires_at DESC,receipt DESC LIMIT 1;"
    "UPDATE inventory SET count=MAX(0,count-(SELECT COUNT(*) FROM rift_crown_leases l "
    "WHERE l.account=inventory.account)) WHERE type=118 AND rarity=9;"
    "DELETE FROM equipment AS e WHERE type=118 AND rarity=9 AND "
    "(SELECT COUNT(*) FROM equipment other WHERE other.account=e.account AND "
    "other.type=118 AND other.rarity=9 AND other.slot<=e.slot)>"
    "(COALESCE((SELECT count FROM inventory i WHERE i.account=e.account AND "
    "i.type=118 AND i.rarity=9),0)+(SELECT COUNT(*) FROM forged_uniques f "
    "WHERE f.type=118 AND f.owner=e.account));"
    "UPDATE profiles SET version=version+1 WHERE account IN "
    "(SELECT account FROM rift_crown_leases);"
    "DROP TABLE rift_crown_leases;",

    // Version 39 is reserved for the retired fixed Mjolnir cooldown.
    "SELECT 1;",
    // Versions 40-41 retain compatibility with saves from the guide branch.
    "CREATE TABLE IF NOT EXISTS protected_uniques("
    "account TEXT NOT NULL REFERENCES profiles(account),"
    "type INTEGER NOT NULL CHECK(type BETWEEN 1 AND 118),"
    "count INTEGER NOT NULL CHECK(typeof(count)='integer' AND count>0),"
    "PRIMARY KEY(account,type));"
    "CREATE INDEX IF NOT EXISTS protected_uniques_type ON protected_uniques(type);",
    "CREATE TABLE IF NOT EXISTS crown_unique_owners("
    "type INTEGER PRIMARY KEY CHECK(type IN(104,118)),"
    "account TEXT NOT NULL REFERENCES profiles(account));",

    // Version 42: Crown ownership uses the forge ledger; overrides use existing settings.
    "ALTER TABLE world_settings ADD COLUMN unique_fixed_cooldowns TEXT NOT NULL DEFAULT '[]';"
    "INSERT INTO forged_uniques(type,owner,forged_at,ready_at,forge_count) "
    "SELECT o.type,o.account,0,0,1 FROM crown_unique_owners o WHERE o.type=104 AND "
    "COALESCE((SELECT i.count FROM inventory i WHERE i.account=o.account AND i.type=o.type "
    "AND i.rarity=9),0)>COALESCE((SELECT p.count FROM protected_uniques p "
    "WHERE p.account=o.account AND p.type=o.type),0) "
    "ON CONFLICT(type) DO NOTHING;"
    "UPDATE inventory SET count=count-1 WHERE type=104 AND rarity=9 AND "
    "count>COALESCE((SELECT count FROM protected_uniques WHERE account=inventory.account "
    "AND type=104),0) AND "
    "account=(SELECT account FROM crown_unique_owners WHERE type=104) AND "
    "account=(SELECT owner FROM forged_uniques WHERE type=104);"
    "DROP TABLE crown_unique_owners;"
    "DROP TABLE protected_uniques;",

    // Version 43: allow players to opt out of Super craft chat broadcasts.
    "ALTER TABLE social_settings ADD COLUMN super_craft_chat INTEGER NOT NULL DEFAULT 1 "
    "CHECK(super_craft_chat IN(0,1));",

    // Version 44: persist administrative audit logs and undo snapshots.
    "CREATE TABLE IF NOT EXISTS admin_audit_logs("
    "id INTEGER PRIMARY KEY AUTOINCREMENT,"
    "created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,"
    "actor TEXT NOT NULL REFERENCES profiles(account),"
    "actor_name TEXT NOT NULL DEFAULT '',"
    "action TEXT NOT NULL,"
    "summary TEXT NOT NULL,"
    "target_id TEXT NOT NULL DEFAULT '',"
    "target_name TEXT NOT NULL DEFAULT '',"
    "undoable INTEGER NOT NULL DEFAULT 0 CHECK(undoable IN(0,1)),"
    "undo_payload TEXT NOT NULL DEFAULT '',"
    "undone_at TEXT,"
    "undone_by TEXT NOT NULL DEFAULT '',"
    "undone_by_name TEXT NOT NULL DEFAULT '');"
    "CREATE INDEX IF NOT EXISTS admin_audit_logs_created ON admin_audit_logs(id DESC);",

    // Version 45: configurable native shop mix and refresh schedule.
    "ALTER TABLE world_settings ADD COLUMN shop_legendary_count INTEGER NOT NULL DEFAULT 2 "
    "CHECK(typeof(shop_legendary_count)='integer' AND shop_legendary_count BETWEEN 0 AND 10);"
    "ALTER TABLE world_settings ADD COLUMN shop_mythic_count INTEGER NOT NULL DEFAULT 3 "
    "CHECK(typeof(shop_mythic_count)='integer' AND shop_mythic_count BETWEEN 0 AND 10);"
    "ALTER TABLE world_settings ADD COLUMN shop_ultra_count INTEGER NOT NULL DEFAULT 3 "
    "CHECK(typeof(shop_ultra_count)='integer' AND shop_ultra_count BETWEEN 0 AND 10);"
    "ALTER TABLE world_settings ADD COLUMN shop_super_count INTEGER NOT NULL DEFAULT 2 "
    "CHECK(typeof(shop_super_count)='integer' AND shop_super_count BETWEEN 0 AND 10 "
    "AND shop_legendary_count+shop_mythic_count+shop_ultra_count+shop_super_count=10);"
    "ALTER TABLE world_settings ADD COLUMN shop_refresh_seconds INTEGER NOT NULL DEFAULT 72000 "
    "CHECK(typeof(shop_refresh_seconds)='integer' AND shop_refresh_seconds BETWEEN 1 AND 4294967295);"
    "ALTER TABLE shop_rotation ADD COLUMN refreshed_at REAL NOT NULL DEFAULT 0 CHECK(refreshed_at>=0);"
    "UPDATE shop_rotation SET refreshed_at=rotation*72000;",

    // Version 46: rotate credentials without rewriting profile and audit identities.
    "CREATE TABLE IF NOT EXISTS account_tokens("
    "account TEXT PRIMARY KEY REFERENCES profiles(account),"
    "token TEXT NOT NULL UNIQUE CHECK(length(token)=64));",

    // Version 47: remove the 200-level CHECK ceiling on world_settings.initial_level.
    "CREATE TABLE world_settings_new("
    "id INTEGER PRIMARY KEY CHECK(id=1),"
    "version INTEGER NOT NULL CHECK(typeof(version)='integer' AND version>=0),"
    "allow_guests INTEGER NOT NULL CHECK(allow_guests IN(0,1)),"
    "base_drop_multiplier INTEGER NOT NULL DEFAULT 1 "
    "CHECK(typeof(base_drop_multiplier)='integer' AND base_drop_multiplier BETWEEN 1 AND 4294967295),"
    "squad_level_limit INTEGER NOT NULL DEFAULT 20 "
    "CHECK(typeof(squad_level_limit)='integer' AND squad_level_limit BETWEEN 0 AND 4294967295),"
    "initial_level INTEGER NOT NULL DEFAULT 0 "
    "CHECK(typeof(initial_level)='integer' AND initial_level BETWEEN 0 AND 4294967295),"
    "forge_min_seconds INTEGER NOT NULL DEFAULT 3600 "
    "CHECK(typeof(forge_min_seconds)='integer' AND forge_min_seconds>=0),"
    "forge_max_seconds INTEGER NOT NULL DEFAULT 1209600 "
    "CHECK(typeof(forge_max_seconds)='integer' AND forge_max_seconds BETWEEN forge_min_seconds AND 4294967295),"
    "super_spawn_cooldown_seconds INTEGER NOT NULL DEFAULT 900 "
    "CHECK(typeof(super_spawn_cooldown_seconds)='integer' AND super_spawn_cooldown_seconds BETWEEN 0 AND 4294967295),"
    "area_per_mob INTEGER NOT NULL DEFAULT 1000000 "
    "CHECK(typeof(area_per_mob)='integer' AND area_per_mob BETWEEN 1 AND 4294967295),"
    "daily_login_stars INTEGER NOT NULL DEFAULT 0 "
    "CHECK(typeof(daily_login_stars)='integer' AND daily_login_stars BETWEEN 0 AND 4294967295),"
    "cancel_mark_confinement INTEGER NOT NULL DEFAULT 0 "
    "CHECK(cancel_mark_confinement IN (0,1)),"
    "unique_fixed_cooldowns TEXT NOT NULL DEFAULT '[]',"
    "shop_legendary_count INTEGER NOT NULL DEFAULT 2 "
    "CHECK(typeof(shop_legendary_count)='integer' AND shop_legendary_count BETWEEN 0 AND 10),"
    "shop_mythic_count INTEGER NOT NULL DEFAULT 3 "
    "CHECK(typeof(shop_mythic_count)='integer' AND shop_mythic_count BETWEEN 0 AND 10),"
    "shop_ultra_count INTEGER NOT NULL DEFAULT 3 "
    "CHECK(typeof(shop_ultra_count)='integer' AND shop_ultra_count BETWEEN 0 AND 10),"
    "shop_super_count INTEGER NOT NULL DEFAULT 2 "
    "CHECK(typeof(shop_super_count)='integer' AND shop_super_count BETWEEN 0 AND 10 "
    "AND shop_legendary_count+shop_mythic_count+shop_ultra_count+shop_super_count=10),"
    "shop_refresh_seconds INTEGER NOT NULL DEFAULT 72000 "
    "CHECK(typeof(shop_refresh_seconds)='integer' AND shop_refresh_seconds BETWEEN 1 AND 4294967295));"
    "INSERT INTO world_settings_new("
    "id,version,allow_guests,base_drop_multiplier,squad_level_limit,initial_level,"
    "forge_min_seconds,forge_max_seconds,super_spawn_cooldown_seconds,area_per_mob,"
    "daily_login_stars,cancel_mark_confinement,unique_fixed_cooldowns,"
    "shop_legendary_count,shop_mythic_count,shop_ultra_count,shop_super_count,shop_refresh_seconds) "
    "SELECT id,version,allow_guests,base_drop_multiplier,squad_level_limit,initial_level,"
    "forge_min_seconds,forge_max_seconds,super_spawn_cooldown_seconds,area_per_mob,"
    "daily_login_stars,cancel_mark_confinement,unique_fixed_cooldowns,"
    "shop_legendary_count,shop_mythic_count,shop_ultra_count,shop_super_count,shop_refresh_seconds "
    "FROM world_settings;"
    "DROP TABLE world_settings;"
    "ALTER TABLE world_settings_new RENAME TO world_settings;",

    // Version 48: per-account talent presets (slots 0..4) and extended UI preferences.
    "CREATE TABLE IF NOT EXISTS talent_presets("
    "account TEXT NOT NULL REFERENCES profiles(account) ON DELETE CASCADE,"
    "slot INTEGER NOT NULL CHECK(typeof(slot)='integer' AND slot BETWEEN 0 AND 4),"
    "talents TEXT NOT NULL,"
    "PRIMARY KEY(account,slot));"
    "CREATE TABLE IF NOT EXISTS player_ui_preferences("
    "account TEXT PRIMARY KEY REFERENCES profiles(account) ON DELETE CASCADE,"
    "auto_switch_talents INTEGER NOT NULL DEFAULT 0 CHECK(auto_switch_talents IN(0,1)),"
    "hide_low_rarity_drops INTEGER NOT NULL DEFAULT 0 CHECK(hide_low_rarity_drops IN(0,1)),"
    "active_talent_preset INTEGER NOT NULL DEFAULT -1 "
    "CHECK(typeof(active_talent_preset)='integer' AND active_talent_preset BETWEEN -1 AND 4));",

    // Version 49: support guild officers (up to 10 per guild) alongside expanded 200-member guilds.
    "CREATE TABLE IF NOT EXISTS guild_officers("
    "account TEXT PRIMARY KEY REFERENCES profiles(account),"
    "guild_id TEXT NOT NULL REFERENCES guilds(id) ON DELETE CASCADE,"
    "FOREIGN KEY(guild_id,account) REFERENCES guild_members(guild_id,account) ON DELETE CASCADE);"
    "CREATE INDEX IF NOT EXISTS guild_officers_guild ON guild_officers(guild_id);",

    // Version 50: live-tunable gameplay & physics parameters editable from Admin Console,
    // optional persisted progression overrides (level_cap, tp_multiplier), and expand talent
    // presets / active preset slot range to cover all 20 native loadouts (0..19).
    "ALTER TABLE world_settings ADD COLUMN gameplay_tuning TEXT NOT NULL DEFAULT '{}';"
    "ALTER TABLE world_settings ADD COLUMN level_cap INTEGER "
    "CHECK(level_cap IS NULL OR (typeof(level_cap)='integer' AND level_cap BETWEEN 1 AND 320));"
    "ALTER TABLE world_settings ADD COLUMN tp_multiplier INTEGER "
    "CHECK(tp_multiplier IS NULL OR (typeof(tp_multiplier)='integer' AND tp_multiplier BETWEEN 1 AND 1000));"
    "CREATE TABLE talent_presets_new("
    "account TEXT NOT NULL REFERENCES profiles(account) ON DELETE CASCADE,"
    "slot INTEGER NOT NULL CHECK(typeof(slot)='integer' AND slot BETWEEN 0 AND 19),"
    "talents TEXT NOT NULL,"
    "PRIMARY KEY(account,slot));"
    "INSERT INTO talent_presets_new(account,slot,talents) "
    "SELECT account,slot,talents FROM talent_presets;"
    "DROP TABLE talent_presets;"
    "ALTER TABLE talent_presets_new RENAME TO talent_presets;"
    "CREATE TABLE player_ui_preferences_new("
    "account TEXT PRIMARY KEY REFERENCES profiles(account) ON DELETE CASCADE,"
    "auto_switch_talents INTEGER NOT NULL DEFAULT 0 CHECK(auto_switch_talents IN(0,1)),"
    "hide_low_rarity_drops INTEGER NOT NULL DEFAULT 0 CHECK(hide_low_rarity_drops IN(0,1)),"
    "active_talent_preset INTEGER NOT NULL DEFAULT -1 "
    "CHECK(typeof(active_talent_preset)='integer' AND active_talent_preset BETWEEN -1 AND 19));"
    "INSERT INTO player_ui_preferences_new("
    "account,auto_switch_talents,hide_low_rarity_drops,active_talent_preset) "
    "SELECT account,auto_switch_talents,hide_low_rarity_drops,active_talent_preset "
    "FROM player_ui_preferences;"
    "DROP TABLE player_ui_preferences;"
    "ALTER TABLE player_ui_preferences_new RENAME TO player_ui_preferences;",

    // Version 51: repair npc_accounts.crystal_debt rows left above experience/21 after
    // level downgrades so affected players' Crystal energy resumes recharging normally.
    "UPDATE npc_accounts "
    "SET crystal_debt=MAX(0,COALESCE((SELECT experience FROM profiles WHERE profiles.account=npc_accounts.account),0)/21) "
    "WHERE crystal_debt>MAX(0,COALESCE((SELECT experience FROM profiles WHERE profiles.account=npc_accounts.account),0)/21);",

    // Version 52: add guild_affiliations table to support non-destructive affiliated sub-guilds.
    "CREATE TABLE IF NOT EXISTS guild_affiliations("
    "guild_id TEXT PRIMARY KEY REFERENCES guilds(id) ON DELETE CASCADE,"
    "parent_guild_id TEXT NOT NULL REFERENCES guilds(id) ON DELETE CASCADE,"
    "CHECK(guild_id<>parent_guild_id));"
    "CREATE INDEX IF NOT EXISTS guild_affiliations_parent ON guild_affiliations(parent_guild_id);",

    // Version 53: add per-guild cross-guild squad policy (open / outbound_only / whitelist)
    // and whitelist table so guild leaders can restrict who can initiate squad invites to them.
    "CREATE TABLE IF NOT EXISTS guild_squad_policies("
    "guild_id TEXT PRIMARY KEY REFERENCES guilds(id) ON DELETE CASCADE,"
    "policy INTEGER NOT NULL DEFAULT 0 CHECK(policy IN(0,1,2)));"
    "CREATE TABLE IF NOT EXISTS guild_squad_whitelist("
    "guild_id TEXT NOT NULL REFERENCES guilds(id) ON DELETE CASCADE,"
    "allowed_guild_id TEXT NOT NULL REFERENCES guilds(id) ON DELETE CASCADE,"
    "PRIMARY KEY(guild_id,allowed_guild_id),"
    "CHECK(guild_id<>allowed_guild_id));"
    "CREATE INDEX IF NOT EXISTS guild_squad_whitelist_allowed "
    "ON guild_squad_whitelist(allowed_guild_id);",

    // Version 54: add guild squad blacklist mode (policy=3) and guild_squad_blacklist table.
    "CREATE TABLE IF NOT EXISTS guild_squad_policies_new("
    "guild_id TEXT PRIMARY KEY REFERENCES guilds(id) ON DELETE CASCADE,"
    "policy INTEGER NOT NULL DEFAULT 0 CHECK(policy IN(0,1,2,3)));"
    "INSERT INTO guild_squad_policies_new(guild_id,policy) "
    "SELECT guild_id,policy FROM guild_squad_policies;"
    "DROP TABLE guild_squad_policies;"
    "ALTER TABLE guild_squad_policies_new RENAME TO guild_squad_policies;"
    "CREATE TABLE IF NOT EXISTS guild_squad_blacklist("
    "guild_id TEXT NOT NULL REFERENCES guilds(id) ON DELETE CASCADE,"
    "blocked_guild_id TEXT NOT NULL REFERENCES guilds(id) ON DELETE CASCADE,"
    "PRIMARY KEY(guild_id,blocked_guild_id),"
    "CHECK(guild_id<>blocked_guild_id));"
    "CREATE INDEX IF NOT EXISTS guild_squad_blacklist_blocked "
    "ON guild_squad_blacklist(blocked_guild_id);",

    // Version 55: widen shop_offers & locked_shop_offers discount CHECK to allow
    // custom 1%..99% discounts encoded as 101..199 alongside vanilla codes 0..3.
    "CREATE TABLE shop_offers_new(slot INTEGER PRIMARY KEY CHECK(slot BETWEEN 0 AND 9),"
    "type INTEGER NOT NULL CHECK(type BETWEEN 1 AND 118),"
    "rarity INTEGER NOT NULL CHECK(rarity BETWEEN 4 AND 7),"
    "discount INTEGER NOT NULL CHECK((discount BETWEEN 0 AND 3) OR (discount BETWEEN 101 AND 199)));"
    "INSERT INTO shop_offers_new(slot,type,rarity,discount) "
    "SELECT slot,type,rarity,discount FROM shop_offers;"
    "DROP TABLE shop_offers;"
    "ALTER TABLE shop_offers_new RENAME TO shop_offers;"
    "CREATE TABLE locked_shop_offers_new("
    "account TEXT NOT NULL REFERENCES locked_shops(account) ON DELETE CASCADE,"
    "slot INTEGER NOT NULL CHECK(slot BETWEEN 0 AND 9),"
    "type INTEGER NOT NULL CHECK(type BETWEEN 1 AND 118),"
    "rarity INTEGER NOT NULL CHECK(rarity BETWEEN 4 AND 7),"
    "discount INTEGER NOT NULL CHECK((discount BETWEEN 0 AND 3) OR (discount BETWEEN 101 AND 199)),"
    "PRIMARY KEY(account,slot));"
    "INSERT INTO locked_shop_offers_new(account,slot,type,rarity,discount) "
    "SELECT account,slot,type,rarity,discount FROM locked_shop_offers;"
    "DROP TABLE locked_shop_offers;"
    "ALTER TABLE locked_shop_offers_new RENAME TO locked_shop_offers;",

    // Version 56: incremental (keyframe + delta) automatic profile snapshots for admin inspection & undoable rollback.
    "CREATE TABLE IF NOT EXISTS profile_snapshots("
    "id INTEGER PRIMARY KEY AUTOINCREMENT,"
    "account TEXT NOT NULL REFERENCES guests(token) ON DELETE CASCADE,"
    "created_at_ms INTEGER NOT NULL,"
    "reason TEXT NOT NULL,"
    "summary TEXT NOT NULL DEFAULT '',"
    "experience INTEGER NOT NULL CHECK(experience>=0),"
    "stars INTEGER NOT NULL CHECK(stars>=0),"
    "equipment_slots INTEGER NOT NULL CHECK(equipment_slots>=5),"
    "profile_version INTEGER NOT NULL,"
    "base_snapshot_id INTEGER,"
    "total_petals INTEGER NOT NULL DEFAULT 0,"
    "unique_stacks INTEGER NOT NULL DEFAULT 0,"
    "high_rarity_petals INTEGER NOT NULL DEFAULT 0,"
    "talent_count INTEGER NOT NULL DEFAULT 0,"
    "inventory_blob TEXT NOT NULL,"
    "talents_blob TEXT,"
    "equipment_blob TEXT);"
    "CREATE INDEX IF NOT EXISTS profile_snapshots_account_time "
    "ON profile_snapshots(account,created_at_ms DESC,id DESC);",

    // Version 57: widen shop_offers and locked_shop_offers rarity CHECK from 4..7 to 0..9
    // so admins can list Common..Unique petals in the live shop.
    "CREATE TABLE shop_offers_new(slot INTEGER PRIMARY KEY CHECK(slot BETWEEN 0 AND 9),"
    "type INTEGER NOT NULL CHECK(type BETWEEN 1 AND 118),"
    "rarity INTEGER NOT NULL CHECK(rarity BETWEEN 0 AND 9),"
    "discount INTEGER NOT NULL CHECK((discount BETWEEN 0 AND 3) OR (discount BETWEEN 101 AND 199)));"
    "INSERT INTO shop_offers_new(slot,type,rarity,discount) "
    "SELECT slot,type,rarity,discount FROM shop_offers;"
    "DROP TABLE shop_offers;"
    "ALTER TABLE shop_offers_new RENAME TO shop_offers;"
    "CREATE TABLE locked_shop_offers_new("
    "account TEXT NOT NULL REFERENCES locked_shops(account) ON DELETE CASCADE,"
    "slot INTEGER NOT NULL CHECK(slot BETWEEN 0 AND 9),"
    "type INTEGER NOT NULL CHECK(type BETWEEN 1 AND 118),"
    "rarity INTEGER NOT NULL CHECK(rarity BETWEEN 0 AND 9),"
    "discount INTEGER NOT NULL CHECK((discount BETWEEN 0 AND 3) OR (discount BETWEEN 101 AND 199)),"
    "PRIMARY KEY(account,slot));"
    "INSERT INTO locked_shop_offers_new(account,slot,type,rarity,discount) "
    "SELECT account,slot,type,rarity,discount FROM locked_shop_offers;"
    "DROP TABLE locked_shop_offers;"
    "ALTER TABLE locked_shop_offers_new RENAME TO locked_shop_offers;",

    // Version 58: widen shop rotation rarity counts from 4 (Legendary..Super) to all 10
    // rarities (Common..Unique), preserving the 10-slot total CHECK attached to shop_super_count.
    "CREATE TABLE world_settings_new("
    "id INTEGER PRIMARY KEY CHECK(id=1),"
    "version INTEGER NOT NULL CHECK(typeof(version)='integer' AND version>=0),"
    "allow_guests INTEGER NOT NULL CHECK(allow_guests IN(0,1)),"
    "base_drop_multiplier INTEGER NOT NULL DEFAULT 1 "
    "CHECK(typeof(base_drop_multiplier)='integer' AND base_drop_multiplier BETWEEN 1 AND 4294967295),"
    "squad_level_limit INTEGER NOT NULL DEFAULT 20 "
    "CHECK(typeof(squad_level_limit)='integer' AND squad_level_limit BETWEEN 0 AND 4294967295),"
    "initial_level INTEGER NOT NULL DEFAULT 0 "
    "CHECK(typeof(initial_level)='integer' AND initial_level BETWEEN 0 AND 4294967295),"
    "forge_min_seconds INTEGER NOT NULL DEFAULT 3600 "
    "CHECK(typeof(forge_min_seconds)='integer' AND forge_min_seconds>=0),"
    "forge_max_seconds INTEGER NOT NULL DEFAULT 1209600 "
    "CHECK(typeof(forge_max_seconds)='integer' AND forge_max_seconds BETWEEN forge_min_seconds AND 4294967295),"
    "super_spawn_cooldown_seconds INTEGER NOT NULL DEFAULT 900 "
    "CHECK(typeof(super_spawn_cooldown_seconds)='integer' AND super_spawn_cooldown_seconds BETWEEN 0 AND 4294967295),"
    "area_per_mob INTEGER NOT NULL DEFAULT 1000000 "
    "CHECK(typeof(area_per_mob)='integer' AND area_per_mob BETWEEN 1 AND 4294967295),"
    "daily_login_stars INTEGER NOT NULL DEFAULT 0 "
    "CHECK(typeof(daily_login_stars)='integer' AND daily_login_stars BETWEEN 0 AND 4294967295),"
    "cancel_mark_confinement INTEGER NOT NULL DEFAULT 0 "
    "CHECK(cancel_mark_confinement IN (0,1)),"
    "unique_fixed_cooldowns TEXT NOT NULL DEFAULT '[]',"
    "shop_common_count INTEGER NOT NULL DEFAULT 0 "
    "CHECK(typeof(shop_common_count)='integer' AND shop_common_count BETWEEN 0 AND 10),"
    "shop_unusual_count INTEGER NOT NULL DEFAULT 0 "
    "CHECK(typeof(shop_unusual_count)='integer' AND shop_unusual_count BETWEEN 0 AND 10),"
    "shop_rare_count INTEGER NOT NULL DEFAULT 0 "
    "CHECK(typeof(shop_rare_count)='integer' AND shop_rare_count BETWEEN 0 AND 10),"
    "shop_epic_count INTEGER NOT NULL DEFAULT 0 "
    "CHECK(typeof(shop_epic_count)='integer' AND shop_epic_count BETWEEN 0 AND 10),"
    "shop_legendary_count INTEGER NOT NULL DEFAULT 2 "
    "CHECK(typeof(shop_legendary_count)='integer' AND shop_legendary_count BETWEEN 0 AND 10),"
    "shop_mythic_count INTEGER NOT NULL DEFAULT 3 "
    "CHECK(typeof(shop_mythic_count)='integer' AND shop_mythic_count BETWEEN 0 AND 10),"
    "shop_ultra_count INTEGER NOT NULL DEFAULT 3 "
    "CHECK(typeof(shop_ultra_count)='integer' AND shop_ultra_count BETWEEN 0 AND 10),"
    "shop_super_count INTEGER NOT NULL DEFAULT 2 "
    "CHECK(typeof(shop_super_count)='integer' AND shop_super_count BETWEEN 0 AND 10 "
    "AND shop_common_count+shop_unusual_count+shop_rare_count+shop_epic_count+"
    "shop_legendary_count+shop_mythic_count+shop_ultra_count+shop_super_count+"
    "shop_eternal_count+shop_unique_count=10),"
    "shop_eternal_count INTEGER NOT NULL DEFAULT 0 "
    "CHECK(typeof(shop_eternal_count)='integer' AND shop_eternal_count BETWEEN 0 AND 10),"
    "shop_unique_count INTEGER NOT NULL DEFAULT 0 "
    "CHECK(typeof(shop_unique_count)='integer' AND shop_unique_count BETWEEN 0 AND 10),"
    "shop_refresh_seconds INTEGER NOT NULL DEFAULT 72000 "
    "CHECK(typeof(shop_refresh_seconds)='integer' AND shop_refresh_seconds BETWEEN 1 AND 4294967295),"
    "gameplay_tuning TEXT NOT NULL DEFAULT '{}',"
    "level_cap INTEGER "
    "CHECK(level_cap IS NULL OR (typeof(level_cap)='integer' AND level_cap BETWEEN 1 AND 320)),"
    "tp_multiplier INTEGER "
    "CHECK(tp_multiplier IS NULL OR (typeof(tp_multiplier)='integer' AND tp_multiplier BETWEEN 1 AND 1000)));"
    "INSERT INTO world_settings_new("
    "id,version,allow_guests,base_drop_multiplier,squad_level_limit,initial_level,"
    "forge_min_seconds,forge_max_seconds,super_spawn_cooldown_seconds,area_per_mob,"
    "daily_login_stars,cancel_mark_confinement,unique_fixed_cooldowns,"
    "shop_legendary_count,shop_mythic_count,shop_ultra_count,shop_super_count,"
    "shop_refresh_seconds,gameplay_tuning,level_cap,tp_multiplier) "
    "SELECT id,version,allow_guests,base_drop_multiplier,squad_level_limit,initial_level,"
    "forge_min_seconds,forge_max_seconds,super_spawn_cooldown_seconds,area_per_mob,"
    "daily_login_stars,cancel_mark_confinement,unique_fixed_cooldowns,"
    "shop_legendary_count,shop_mythic_count,shop_ultra_count,shop_super_count,"
    "shop_refresh_seconds,gameplay_tuning,level_cap,tp_multiplier "
    "FROM world_settings;"
    "DROP TABLE world_settings;"
    "ALTER TABLE world_settings_new RENAME TO world_settings;",
    // Version 59
    "CREATE TABLE IF NOT EXISTS suggestions("
    "id INTEGER PRIMARY KEY AUTOINCREMENT,"
    "account TEXT NOT NULL REFERENCES profiles(account),"
    "username TEXT NOT NULL,"
    "title TEXT NOT NULL,"
    "description TEXT NOT NULL,"
    "category TEXT NOT NULL DEFAULT 'other' CHECK(category IN ('gameplay','economy','ui','events','other')),"
    "status TEXT NOT NULL DEFAULT 'pending' CHECK(status IN ('pending','accepted','planned','shipped','rejected','merged')),"
    "admin_note TEXT NOT NULL DEFAULT '',"
    "merged_into INTEGER REFERENCES suggestions(id) ON DELETE SET NULL,"
    "version INTEGER NOT NULL DEFAULT 0 CHECK(typeof(version)='integer' AND version>=0),"
    "created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,"
    "updated_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP);"
    "CREATE INDEX IF NOT EXISTS suggestions_status ON suggestions(status,id);"
    "CREATE TABLE IF NOT EXISTS suggestion_votes("
    "suggestion_id INTEGER NOT NULL REFERENCES suggestions(id) ON DELETE CASCADE,"
    "account TEXT NOT NULL REFERENCES profiles(account),"
    "created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,"
    "weight INTEGER NOT NULL DEFAULT 1 CHECK(typeof(weight)='integer' AND weight>=1),"
    "PRIMARY KEY(suggestion_id,account));"
    "CREATE INDEX IF NOT EXISTS suggestion_votes_account ON suggestion_votes(account);"
    "CREATE TABLE IF NOT EXISTS suggestion_rewards("
    "suggestion_id INTEGER PRIMARY KEY,"
    "account TEXT NOT NULL REFERENCES profiles(account),"
    "administrator TEXT NOT NULL REFERENCES profiles(account),"
    "type INTEGER NOT NULL CHECK(type BETWEEN 1 AND 118),"
    "rarity INTEGER NOT NULL CHECK(rarity BETWEEN 0 AND 9),"
    "granted_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP);"
    "CREATE TRIGGER IF NOT EXISTS suggestion_rewards_immutable_update BEFORE UPDATE ON suggestion_rewards BEGIN SELECT RAISE(ABORT,'Immutable suggestion reward'); END;"
    "CREATE TRIGGER IF NOT EXISTS suggestion_rewards_immutable_delete BEFORE DELETE ON suggestion_rewards BEGIN SELECT RAISE(ABORT,'Immutable suggestion reward'); END;",
};
constexpr int latest_schema = static_cast<int>(std::size(migrations));

int schema_version(sqlite3* db) {
  Statement version(db, "PRAGMA user_version");
  version.step();
  const int schema = sqlite3_column_int(version.value, 0);
  if (schema > latest_schema) {
    throw std::runtime_error("Unsupported guest database schema");
  }
  return schema;
}

void record_migration(sqlite3* db, int version, std::string_view sql) {
  run(db, "INSERT INTO schema_migrations(version,checksum) VALUES(?1,?2)", version,
      core::sha256_hex(sql));
}

void configure_connection(sqlite3* db, int cache_mib) {
  // These settings are connection-local. Negative cache_size is in KiB,
  // independent of the page size of an existing save.
  execute(db, "PRAGMA synchronous=NORMAL; PRAGMA foreign_keys=ON;");
  execute(db, ("PRAGMA cache_size=-" + std::to_string(cache_mib * 1024)).c_str());
}

std::shared_ptr<OperationCache> operations_for(sqlite3* db) {
  const auto* file = sqlite3_db_filename(db, "main");
  if (!file || !*file) return std::make_shared<OperationCache>();

  // Independently opened connections to the same save must arbitrate claims
  // together. Closing the last connection ends the lifetime of its replay keys.
  static std::mutex mutex;
  static std::map<std::filesystem::path, std::weak_ptr<OperationCache>> caches;
  const auto path = std::filesystem::canonical(file);
  std::lock_guard lock(mutex);
  std::erase_if(caches, [](const auto& entry) { return entry.second.expired(); });
  auto& slot = caches[path];
  if (auto existing = slot.lock()) return existing;
  auto cache = std::make_shared<OperationCache>();
  slot = cache;
  return cache;
}

void migrate(sqlite3* db) {
  // Check before changing journal mode, then recheck under the write lock in
  // case a second process migrated the database in the meantime.
  schema_version(db);
  execute(db, "PRAGMA journal_mode=WAL;");
  configure_connection(db, 32);
  Transaction migration(db);
  const auto schema = schema_version(db);
  for (int version = std::max(1, schema + 1); version <= latest_schema; ++version) {
    execute(db, migrations[version - 1]);
    // The checksum table first exists in v2, which also records v1.
    if (version == 1) {
      continue;
    }
    if (version == 2) {
      record_migration(db, 1, migrations[0]);
    }
    record_migration(db, version, migrations[version - 1]);
    execute(db, ("PRAGMA user_version=" + std::to_string(version)).c_str());
  }
  migration.commit();
}
}  // namespace

// SQLite's default WAL hook runs the checkpoint inside the commit that crosses
// 1000 pages. Move the checkpoint and its syncs off the committing thread.
class Guests::WalCheckpointer {
 public:
  explicit WalCheckpointer(sqlite3* writer) {
    sqlite3* reader{};
    const int rc = sqlite3_open_v2(sqlite3_db_filename(writer, "main"), &reader,
                                   SQLITE_OPEN_READWRITE, nullptr);
    connection_.reset(reader);
    check(rc, reader);
    execute(reader, "PRAGMA main.schema_version;");
    configure_connection(reader, 4);
    worker_ = std::jthread([this] {
      std::unique_lock lock(mutex_);
      for (;;) {
        changed_.wait(lock, [this] { return pending_ || stopping_; });
        if (stopping_) return;
        pending_ = false;
        lock.unlock();
        // PASSIVE never waits for readers. Later commits retrigger a partial
        // or busy checkpoint without holding the Guests mutex or retrying here.
        sqlite3_wal_checkpoint_v2(connection_.get(), "main", SQLITE_CHECKPOINT_PASSIVE,
                                  nullptr, nullptr);
        lock.lock();
      }
    });
    attach(writer);
  }

  void attach(sqlite3* writer) { sqlite3_wal_hook(writer, on_commit, this); }

  ~WalCheckpointer() {
    {
      std::lock_guard lock(mutex_);
      stopping_ = true;
    }
    changed_.notify_one();
    // worker_ joins before the connection and synchronization objects go away.
  }

 private:
  static int on_commit(void* context, sqlite3*, const char*, int pages) {
    if (pages >= 1000) {
      auto& self = *static_cast<WalCheckpointer*>(context);
      std::lock_guard lock(self.mutex_);
      self.pending_ = true;
      self.changed_.notify_one();
    }
    return SQLITE_OK;
  }

  std::unique_ptr<sqlite3, decltype(&sqlite3_close)> connection_{nullptr, sqlite3_close};
  std::mutex mutex_;
  std::condition_variable changed_;
  bool pending_{}, stopping_{};
  std::jthread worker_;
};

Guests::Guests(core::Progression progression)
    : progression_(std::make_shared<SharedProgression>(progression.level_cap,
                                                       progression.tp_multiplier)) {
  if (!progression.level_cap || progression.level_cap > core::Progression::max_level ||
      !progression.tp_multiplier || progression.tp_multiplier > core::Progression::max_multiplier) {
    throw std::invalid_argument("Invalid progression limits");
  }
}

Guests::Guests(const std::filesystem::path& path, bool transient, core::Progression progression)
    : Guests(progression) {
  if (transient) {
    operations_ = std::make_shared<OperationCache>();
    memory_ = std::make_unique<TransientStore>();
    return;
  }
  if (path.has_parent_path()) {
    std::filesystem::create_directories(path.parent_path());
  }
  try {
    check(sqlite3_open_v2(path.string().c_str(), &db_,
                          SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | SQLITE_OPEN_FULLMUTEX,
                          nullptr),
          db_);
    check(sqlite3_busy_timeout(db_, 250), db_);
    migrate(db_);
    operations_ = operations_for(db_);
    if (operations_) {
      std::lock_guard cache_lock(operations_->settings_mutex);
      ++operations_->settings_invalidation_epoch;
      operations_->base_settings.reset();
    }
    const auto persisted = world_settings(false);
    if (persisted.level_cap) {
      progression_->level_cap.store(*persisted.level_cap, std::memory_order_relaxed);
    }
    if (persisted.tp_multiplier) {
      progression_->tp_multiplier.store(*persisted.tp_multiplier, std::memory_order_relaxed);
    }
    squad_level_limit_.store(persisted.squad_level_limit, std::memory_order_relaxed);
    if (const auto* file = sqlite3_db_filename(db_, "main"); file && *file) {
      checkpointer_ = std::make_unique<WalCheckpointer>(db_);
    }
  } catch (...) {
    sqlite3_close(db_);
    db_ = nullptr;
    throw;
  }
}

Guests& Guests::simulation_store() {
  std::lock_guard lock(mutex_);
  // Private in-memory databases cannot be reopened by filename.
  if (!checkpointer_) return *this;
  if (!simulation_) {
    simulation_ = open_reward_writer();
  }
  return *simulation_;
}

std::unique_ptr<Guests> Guests::open_reward_writer() {
  if (!checkpointer_) return {};
  // The owner already migrated this file and enabled WAL. Keep account
  // workers' mutex and 250 ms busy handler out of the world callback path.
  auto store = std::unique_ptr<Guests>(new Guests(progression()));
  store->progression_ = progression_;
  store->operations_ = operations_;
  const auto rc = sqlite3_open_v2(sqlite3_db_filename(db_, "main"), &store->db_,
                                  SQLITE_OPEN_READWRITE | SQLITE_OPEN_FULLMUTEX, nullptr);
  check(rc, store->db_);
  configure_connection(store->db_, 16);
  check(sqlite3_busy_timeout(store->db_, 0), store->db_);
  checkpointer_->attach(store->db_);
  return store;
}

std::unique_ptr<Guests> Guests::open_account_store() {
  auto store = open_reward_writer();
  if (store) check(sqlite3_busy_timeout(store->db_, 250), store->db_);
  return store;
}

void Guests::enable_nonblocking_writes() {
  if (memory_) return;
  check(sqlite3_busy_timeout(db_, 0), db_);
  nonblocking_writes_ = true;
}

Guests::WriteLock Guests::background_write_access() {
  return WriteLock(operations_->writer);
}

Guests::WriteLock Guests::try_write_access() {
  if (memory_) return background_write_access();
  if (!nonblocking_writes_) return background_write_access();
  WriteLock admission(operations_->writer, std::try_to_lock);
  if (!admission) return {};
  std::unique_lock lock(mutex_, std::try_to_lock);
  if (!lock) return {};
  // The admission lock covers all host writers. Also check for an external
  // WAL writer before accepting a frame. Each store operation still owns its
  // own transaction and publishes its replay key only after COMMIT.
  try {
    Transaction probe(db_);
  } catch (const WriterBusy&) {
    return {};
  }
  return admission;
}

Guests::~Guests() {
  if (db_) sqlite3_close(db_);
}

}  // namespace florr::store
