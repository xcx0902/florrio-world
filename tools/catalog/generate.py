#!/usr/bin/env python3
"""Generate the current-build petal/mob content catalog.

The catalog is a deterministic projection of the frozen client exports.  It
keeps each rarity's sparse wire object verbatim under ``raw`` and adds only
mechanically derived display values under ``derived``.  It never invents a
server algorithm. Simulation defaults are local choices except where linked
recording evidence supplies measured radii; Rock ranges and summon ratios keep
their explicit inference boundaries in docs/protocol/evidence/ant-hell-radii.json.
The separate summon-buff variant applies a documented local balance adjustment
to derived summon attributes while retaining the original raw evidence.

Usage:
  python3 tools/catalog/generate.py            # write World catalogs and registry
  python3 tools/catalog/generate.py --check    # fail when the file is stale
  python3 tools/catalog/generate.py --self-test
"""
from __future__ import annotations

import argparse
import copy
import hashlib
import json
import re
import sys
from pathlib import Path
from typing import Any

ROOT = Path(__file__).resolve().parents[2]
CLIENT_BUILD = json.loads((ROOT / "data/client.json").read_text())["build"]
REFERENCE = ROOT / "reference" / CLIENT_BUILD[:8]
PETALS_SOURCE = REFERENCE / "exports" / "petals.jsonl"
MOBS_SOURCE = REFERENCE / "exports" / "mobs.jsonl"
CANDIDATES_SOURCE = REFERENCE / "analysis" / "catalog-candidates.json"
OUTPUT = ROOT / "data" / "catalog" / "catalog.json"
SUMMON_BUFF_OUTPUT = ROOT / "data" / "catalog" / "summon-buff.json"
RIFT_OUTPUT = ROOT / "data" / "catalog" / "rift.json"
RIFT_EXPORTS = ROOT / "data" / "catalog" / "rift-exports"
REGISTRY_OUTPUT = ROOT / "server" / "world" / "catalog_registry.hpp"

EXPECTED_PETALS = 118
EXPECTED_MOBS = 83
EXPECTED_EXPORTED_MOBS = 73
EXPECTED_RARITIES = 10
MOB_IDS = [value for value in range(1, 85) if value != 57]
EXCLUDED_NAME_KEYS = [
    {"key": "dummy", "name": "Target Dummy", "reason": "debug target dummy, not a gameplay mob"}
]

# Mob IDs 13..83 that _Util_GetMobs omits.  They are registry entries whose
# display names survive in the Wasm text pool; they are kept as explicit
# name-only catalog rows instead of being renumbered or silently dropped.
MOB_GAPS: dict[int, dict[str, Any]] = {
    13: {"sid": "centipede_body", "name": "Centipede", "role": "segment", "parentId": 12},
    15: {"sid": "centipede_evil_body", "name": "Centipede", "role": "segment", "parentId": 14},
    17: {"sid": "centipede_desert_body", "name": "Centipede", "role": "segment", "parentId": 16},
    35: {"sid": "leech_body", "name": "Leech", "role": "segment", "parentId": 34},
    60: {"sid": "centipede_hel_body", "name": "Centipede", "role": "segment", "parentId": 59},
    62: {"sid": "trader", "name": "Trader", "role": "npc"},
    64: {"sid": "oracle", "name": "Oracle", "role": "npc"},
    66: {"sid": "titan", "name": "Titan", "role": "boss"},
    69: {"sid": "worm_guts", "name": "Worm guts", "role": "segment", "parentId": 68},
    84: {"sid": "crystal", "name": "Crystal", "role": "object"},
}

RARITIES = [
    {"id": 0, "key": "common", "name": "Common"},
    {"id": 1, "key": "unusual", "name": "Unusual"},
    {"id": 2, "key": "rare", "name": "Rare"},
    {"id": 3, "key": "epic", "name": "Epic"},
    {"id": 4, "key": "legendary", "name": "Legendary"},
    {"id": 5, "key": "mythic", "name": "Mythic"},
    {"id": 6, "key": "ultra", "name": "Ultra"},
    {"id": 7, "key": "super", "name": "Super"},
    {"id": 8, "key": "eternal", "name": "Eternal"},
    {"id": 9, "key": "unique", "name": "Unique"},
]

# Boundary-validated full entity records in both Ant-Hell and Garden. These
# display radii stay constant across the rarities actually observed; see
# docs/protocol/evidence/garden-recording-audit.json and sewers-petal-radii.json.
# Observed Sewers rarities retain a constant per-kind radius. Applying that
# radius to unobserved tiers remains an extrapolation; the evidence lists tiers.
# Unobserved petals retain their local fallback until a full record proves it.
PETAL_RADIUS = {
    "ant_egg": 14.0,
    "basic": 10.0,
    "basil": 13.0,
    "battery": 10.0,
    "beetle_egg": 16.0,
    "bone": 14.0,
    "bubble": 12.0,
    "bulb": 5.0,
    "bur": 9.0,
    "cactus": 15.0,
    "clay": 5.0,
    "clover": 10.0,
    "cog": 13.0,
    "coin": 13.0,
    "compass": 14.0,
    "corn": 17.0,
    "cotton": 14.0,
    "dahlia": 7.0,
    "default": 16.0,
    "dust": 7.0,
    "electric_web": 10.0,
    "fang": 10.0,
    "faster": 7.0,
    "glass": 13.0,
    "golden_leaf": 10.0,
    "honey": 10.0,
    "iris": 6.0,
    "laser": 15.0,
    "leaf": 10.0,
    "lentil": 10.0,
    "light": 7.0,
    "lightning": 20.0,
    "lotus": 12.0,
    "magic_bubble": 12.0,
    "magic_leaf": 10.0,
    "magic_missile": 10.0,
    "magnet": 16.0,
    "mecha_missile": 11.0,
    "missile": 10.0,
    "nazar": 10.0,
    "orange": 12.0,
    "orb": 9.0,
    "peas": 7.0,
    "pincer": 10.0,
    "poo": 13.0,
    "powder": 10.0,
    "rice": 5.0,
    "rock": 14.0,
    "root": 10.0,
    "rose": 10.0,
    "rubber": 12.0,
    "sand": 5.0,
    "shell": 12.0,
    "shovel": 10.0,
    "soil": 10.0,
    "sponge": 12.0,
    "stinger": 7.0,
    "starfish": 15.0,
    "stick": 25.0,
    "talisman": 10.0,
    "totem": 13.0,
    "triangle": 10.0,
    "uranium": 12.0,
    "web": 10.0,
    "wing": 15.0,
    "yin_yang": 12.0,
    "yucca": 10.0,
}
# Ant-Hell wire measurements (including the Garden portion of the recording).
# Desert independently records wild Beetle Common40 through Ultra320.
# Player summons use a separate rarity curve; see recording/summon-sizes.md.
MOB_RADIUS = {"default": 30.0, "rock": 37.5, "ladybug": 33.5, "bee": 25.0, "ant_baby": 17.5,
              "ant_worker": 20.0, "ant_soldier": 20.0, "ant_queen": 40.0,
              "ant_hole": 40.0, "beetle": 40.0, "centipede": 38.5,
              "centipede_body": 38.5, "centipede_evil": 38.5, "centipede_evil_body": 38.5,
              "spider": 17.0, "ant_egg": 30.0,
              # Ant-Hell-3 and Jungle-2.
              "fire_ant_baby": 17.5, "fire_ant_worker": 20.0, "fire_ant_queen": 40.0,
              "fire_ant_egg": 30.0, "termite_egg": 30.0, "ladybug_dark": 33.5,
              # Garden-AntHole, Garden-3 and Garden-SuperHornet.
              "digger": 50.0,
              # Hel and Crafting. Each Centipede segment has its own size.
              "beetle_hel": 40.0, "spider_hel": 17.0, "wasp_hel": 30.0, "gambler": 25.0,
              "centipede_hel": 41.25, "centipede_hel_body": 41.25,
              # Ocean / Ocean-2 / Jungle boundary-checked full records.
              "shell": 40.0, "starfish": 32.0, "crab": 35.0, "jellyfish": 50.0,
              # Ocean-3: equal head/body hitboxes with 20-unit Common linked
              # spacing (0.8 times their radius sum).
              "leech": 12.5, "leech_body": 12.5, "bubble": 62.5, "sponge": 62.5,
              "mantis": 40.0, "leafbug": 50.0, "leafbug_shiny": 50.0,
              "firefly": 25.0, "firefly_magic": 25.0,
              "termite_baby": 17.5, "termite_worker": 20.0, "termite_soldier": 20.0,
              "termite_overmind": 90.0, "termite_mound": 40.0, "oracle": 70.0,
              "bush": 60.0,
              # Sewers boundary-checked full records; see sewers-mob-audit.json.
              # Fly rendering is fixed by descriptor rarity, not wire radius;
              # original f6385's body arc independently confirms common 14.
              "fly": 14.0, "roach": 30.0, "moth": 15.0,
              "silverfish": 30.0, "garbage": 40.0,
              # Desert boundary-checked full records; see desert-mob-audit.json.
              "cactus": 50.0, "scorpion": 40.0,
              "fire_ant_soldier": 20.0, "fire_ant_burrow": 20.0,
              "sandstorm": 62.5, "beetle_nazar": 40.0,
              # Pyramid supersedes Desert's 35-unit Centipede. Crystal records Super 520.
              "centipede_desert": 38.5, "centipede_desert_body": 38.5,
              "beetle_mummy": 40.0, "beetle_pharaoh": 40.0, "tomb": 40.0, "crystal": 40.0,
              # Factory boundary-checked full records; see factory-mob-audit.json.
              # Its Garden intro also updates Ladybug, Centipede and Dandelion sizes.
              "dandelion": 31.8,
              "mecha_flower": 25.0, "wasp_mecha": 30.0, "spider_mecha": 17.0, "crab_mecha": 35.0,
              "assembler": 40.0, "barrel": 32.6}
def camel_to_snake(value: str) -> str:
    value = value.replace("/", "_")
    value = re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", value)
    value = re.sub(r"(?<=[A-Z])(?=[A-Z][a-z])", "_", value)
    return value.lower()


def attribute_key(tooltip_name: str) -> str:
    for prefix in ("Petal/Attribute/", "Mob/Attribute/"):
        if tooltip_name.startswith(prefix):
            return camel_to_snake(tooltip_name[len(prefix):])
    return camel_to_snake(tooltip_name)


def parse_tooltip(raw_rarity: dict[str, Any]) -> dict[str, Any]:
    attributes: dict[str, Any] = {}
    for entry in raw_rarity.get("tooltip", []):
        if not isinstance(entry, list) or not entry:
            continue
        key = attribute_key(str(entry[0]))
        values = entry[1:]
        if not values:
            attributes[key] = True
        elif len(values) == 1:
            attributes[key] = values[0]
        else:
            attributes[key] = values
    return attributes


def first_number(attributes: dict[str, Any], key: str) -> float | int | None:
    value = attributes.get(key)
    if isinstance(value, bool):
        return None
    if isinstance(value, (int, float)):
        return value
    if isinstance(value, list) and value and isinstance(value[0], (int, float)):
        return value[0]
    return None


def first_pair(attributes: dict[str, Any], key: str) -> list[float] | None:
    value = attributes.get(key)
    if isinstance(value, list) and len(value) >= 2 and all(
        isinstance(v, (int, float)) and not isinstance(v, bool) for v in value[:2]
    ):
        return [value[0], value[1]]
    return None


def runtime_attributes(attributes: dict[str, Any]) -> dict[str, Any]:
    """Expose the components of compound tooltips without losing the raw values."""
    result = dict(attributes)
    poison = first_pair(attributes, "poison")
    if poison is not None and poison[1] > 0:
        result.update(poison_total=poison[0], poison_per_second=poison[1],
                      poison_duration_seconds=poison[0] / poison[1])
    missile_poison = first_pair(attributes, "missile_poison")
    if missile_poison is not None and missile_poison[1] > 0:
        result.update(missile_poison_total=missile_poison[0],
                      missile_poison_per_second=missile_poison[1],
                      missile_poison_duration_seconds=missile_poison[0] / missile_poison[1])
    rarity_keys = [entry["key"] for entry in RARITIES]
    maximum = attributes.get("max_mob_rarity")
    if isinstance(maximum, list) and len(maximum) == 2 and maximum[0] == "mr":
        if maximum[1] in rarity_keys:
            result["max_mob_rarity_index"] = rarity_keys.index(maximum[1])
    triangle = attributes.get("damage_plus_per_petal")
    if isinstance(triangle, list) and len(triangle) == 3:
        if all(isinstance(v, (int, float)) for v in triangle[:2]):
            result["triangle_base_damage"], result["triangle_bonus_damage"] = triangle[:2]
        target = triangle[2]
        if isinstance(target, list) and len(target) == 3 and target[2] in rarity_keys:
            result["triangle_boost_rarity_index"] = rarity_keys.index(target[2])
    return result


def petal_derived(raw_rarity: dict[str, Any], sid: str) -> dict[str, Any]:
    attributes = parse_tooltip(raw_rarity)
    derived: dict[str, Any] = {}
    health = first_number(attributes, "health")
    if health is None:
        health = first_number(attributes, "health4")
    damage = first_number(attributes, "damage")
    damage_range = first_pair(attributes, "damage_range")
    heal = first_number(attributes, "heal")
    heal_per_second = first_number(attributes, "heal_per_second")
    duration = first_number(attributes, "duration")
    radius = first_number(attributes, "radius")
    if health is not None:
        derived["health"] = health
    if damage is not None:
        derived["damage"] = damage
    if damage_range is not None:
        derived["damageRange"] = damage_range
    if heal is not None:
        derived["heal"] = heal
    if heal_per_second is not None:
        derived["healPerSecond"] = heal_per_second
    if duration is not None:
        derived["durationSeconds"] = duration
    if radius is not None:
        derived["radius"] = radius
    if "reloadTime" in raw_rarity:
        derived["reloadMs"] = raw_rarity["reloadTime"]
    if "activationTime" in raw_rarity:
        derived["activationMs"] = raw_rarity["activationTime"]
    if "numCopies" in raw_rarity:
        derived["numCopies"] = raw_rarity["numCopies"]
    if "spawnManaCost" in raw_rarity:
        derived["spawnManaCost"] = raw_rarity["spawnManaCost"]
    if attributes:
        derived["attributes"] = runtime_attributes(attributes)
    if health is not None or damage is not None:
        body: dict[str, Any] = {}
        if health is not None:
            body["health"] = health
        if damage is not None:
            body["contact_damage"] = damage
        derived["body"] = body
    return derived


def mob_derived(raw_rarity: dict[str, Any]) -> dict[str, Any]:
    attributes = parse_tooltip(raw_rarity)
    derived: dict[str, Any] = {}
    health = first_number(attributes, "health")
    health_range = first_pair(attributes, "health_range")
    damage = first_number(attributes, "damage")
    damage_range = first_pair(attributes, "damage_range")
    armor = first_number(attributes, "armor")
    if health_range is not None:
        derived["healthMin"] = health_range[0]
        derived["healthMax"] = health_range[1]
        derived["health"] = (health_range[0] + health_range[1]) / 2.0
        derived["healthPolicy"] = "midpoint-of-displayed-range"
    elif health is not None:
        derived["health"] = health
    if damage is not None:
        derived["damage"] = damage
    if damage_range is not None:
        derived["damageRange"] = damage_range
    if armor is not None:
        derived["armor"] = armor
    if "exp" in raw_rarity:
        derived["exp"] = raw_rarity["exp"]
    if attributes:
        derived["attributes"] = runtime_attributes(attributes)
    if "health" in derived or "damage" in derived:
        body: dict[str, Any] = {}
        if "health" in derived:
            body["health"] = derived["health"]
        if "damage" in derived:
            body["contact_damage"] = derived["damage"]
        derived["body"] = body
    return derived


def read_jsonl(path: Path) -> list[dict[str, Any]]:
    records = []
    for line_number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        if not line.strip():
            continue
        try:
            record = json.loads(line)
        except json.JSONDecodeError as error:
            raise SystemExit(f"{path}:{line_number}: {error}") from error
        if not isinstance(record, dict):
            raise SystemExit(f"{path}:{line_number}: record is not an object")
        records.append(record)
    return records


def sha256(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def petal_radius(sid: str) -> float:
    return float(PETAL_RADIUS.get(sid, PETAL_RADIUS["default"]))


def mob_radius(sid: str) -> float:
    return float(MOB_RADIUS.get(sid, MOB_RADIUS["default"]))


def mob_simulation(sid: str) -> dict[str, Any]:
    result = {"radius": mob_radius(sid)}
    if sid == "rock":
        # The sample proves variable radii. These rounded bounds and uniform
        # sampling are a local fit, not measured official distribution endpoints.
        result.update(radiusMin=25.0, radiusMax=50.0)
    if sid in ("bubble", "sponge", "sandstorm"):
        # Both recordings show instance-dependent radii. Rounded endpoints and
        # uniform sampling are a local fit, not the recovered distribution.
        result.update(radiusMin=50.0, radiusMax=75.0)
    if sid == "cactus":
        # Desert Common wire radii span 40.16..59.59. Rounded bounds and
        # uniform sampling are a local fit, not recovered official endpoints.
        result.update(radiusMin=40.0, radiusMax=60.0)
    if sid == "bush":
        # Jungle Common full records span 41.07..79.61; endpoints/distribution
        # remain local. The recording does not establish an HP/size formula.
        result.update(radiusMin=40.0, radiusMax=80.0)
    if sid in ("centipede_hel", "centipede_hel_body"):
        # Tier-normalized wire radii span 27.537..54.926. Bounds are a fit.
        result.update(radiusMin=27.5, radiusMax=55.0)
    return result


def build_catalog(*, rift: bool = False) -> dict[str, Any]:
    petals_source = RIFT_EXPORTS / "petals.jsonl" if rift else PETALS_SOURCE
    mobs_source = RIFT_EXPORTS / "mobs.jsonl" if rift else MOBS_SOURCE
    if rift:
        provenance = json.loads((RIFT_EXPORTS / "provenance.json").read_text())
        if provenance["clientBuild"] != CLIENT_BUILD:
            raise SystemExit("Rift exports do not match the selected client build")
        for entry in provenance["files"]:
            source = RIFT_EXPORTS / entry["path"]
            if sha256(source) != entry["sha256"] or source.stat().st_size != entry["bytes"]:
                raise SystemExit(f"Rift export identity mismatch: {source}")
    petals_raw = read_jsonl(petals_source)
    mobs_raw = read_jsonl(mobs_source)
    candidates = json.loads(CANDIDATES_SOURCE.read_text(encoding="utf-8"))
    candidate_mobs = {entry["key"]: entry for entry in candidates["mobs"]}
    candidate_petals = {entry["key"]: entry for entry in candidates["petals"]}
    petals_lines = {record["id"]: index for index, record in enumerate(petals_raw, 1)}
    mobs_lines = {record["id"]: index for index, record in enumerate(mobs_raw, 1)}

    if len(petals_raw) != EXPECTED_PETALS:
        raise SystemExit(f"expected {EXPECTED_PETALS} petal records, found {len(petals_raw)}")
    if len(mobs_raw) != EXPECTED_EXPORTED_MOBS:
        raise SystemExit(f"expected {EXPECTED_EXPORTED_MOBS} mob records, found {len(mobs_raw)}")

    petal_ids = [record["id"] for record in petals_raw]
    if petal_ids != list(range(1, EXPECTED_PETALS + 1)):
        raise SystemExit("petal ids are not contiguous 1..118")

    mob_by_id: dict[int, dict[str, Any]] = {record["id"]: record for record in mobs_raw}
    missing_mob_ids = [value for value in MOB_IDS if value not in mob_by_id]
    if missing_mob_ids != sorted(MOB_GAPS):
        raise SystemExit(f"unexpected mob id gaps: {missing_mob_ids}")

    petals: list[dict[str, Any]] = []
    for record in petals_raw:
        sid = record["sid"]
        rarities = []
        for rarity, raw_rarity in enumerate(record["rarities"]):
            if not isinstance(raw_rarity, dict):
                raise SystemExit(f"petal {sid} rarity {rarity} is not an object")
            entry: dict[str, Any] = {
                "rarity": rarity,
                "status": "exported" if raw_rarity else "empty",
                "raw": raw_rarity,
            }
            if raw_rarity:
                entry["derived"] = petal_derived(raw_rarity, sid)
            rarities.append(entry)
        petal = {
            "id": record["id"],
            "sid": sid,
            "name": candidate_petals.get(sid, {}).get("name", sid),
            "simulation": {"radius": petal_radius(sid)},
            "evidence": {
                "source": petals_source.relative_to(ROOT).as_posix(),
                "line": petals_lines[record["id"]],
                "sha256": sha256(petals_source),
            },
            "rarities": rarities,
        }
        # Display names come from the catalog-candidate text index, not from the
        # exported JSONL (which has no name field).  Fall back to a title-cased
        # sid only if the text pool has no entry.
        if not candidate_petals.get(sid, {}).get("name") or petal["name"].startswith("{#"):
            petal["name"] = {"mjolnir": "Mjolnir"}.get(sid, sid.replace("_", " ").title())
        for key in ("premiumPrice", "isStackable", "magicVersion", "isPassive", "magicPetal"):
            if key in record:
                petal[key] = record[key]
        petals.append(petal)

    mobs: list[dict[str, Any]] = []
    for mob_id in MOB_IDS:
        record = mob_by_id.get(mob_id)
        if record is None:
            gap = MOB_GAPS[mob_id]
            candidate = candidate_mobs.get(gap["sid"], {})
            mobs.append(
                {
                    "id": mob_id,
                    "sid": gap["sid"],
                    "name": gap["name"],
                    "status": "name-only",
                    "idStatus": "name-order-inferred",
                    "role": gap["role"],
                    **({"parentId": gap["parentId"]} if "parentId" in gap else {}),
                    "simulation": mob_simulation(gap["sid"]),
                    "evidence": {
                        "source": CANDIDATES_SOURCE.relative_to(ROOT).as_posix(),
                        "line": candidate.get("line"),
                        "wasmFileOffset": candidate.get("wasmFileOffset"),
                    },
                    "drops": [],
                    "rarities": [{"rarity": rarity, "status": "missing"} for rarity in range(EXPECTED_RARITIES)],
                }
            )
            continue
        sid = record["sid"]
        candidate = candidate_mobs.get(sid, {})
        rarities = []
        for rarity, raw_rarity in enumerate(record["rarities"]):
            if not isinstance(raw_rarity, dict):
                raise SystemExit(f"mob {sid} rarity {rarity} is not an object")
            entry: dict[str, Any] = {
                "rarity": rarity,
                "status": "exported" if raw_rarity else "empty",
                "raw": raw_rarity,
            }
            if raw_rarity:
                entry["derived"] = mob_derived(raw_rarity)
            rarities.append(entry)
        mobs.append(
            {
                "id": mob_id,
                "sid": sid,
                "name": candidate.get("name") or sid.replace("_", " ").title(),
                "status": "exported",
                "role": "mob",
                "simulation": mob_simulation(sid),
                "evidence": {
                    "source": mobs_source.relative_to(ROOT).as_posix(),
                    "line": mobs_lines[mob_id],
                    "sha256": sha256(mobs_source),
                },
                "drops": record.get("drops", []),
                "rarities": rarities,
            }
        )

    catalog = {
        "schema": "world.content-catalog/1",
        "version": CLIENT_BUILD,
        "clientBuild": CLIENT_BUILD,
        "sources": {
            "petals": {
                "path": petals_source.relative_to(ROOT).as_posix(),
                "sha256": sha256(petals_source),
                "records": len(petals_raw),
                "function": "_Util_GetPetals",
            },
            "mobs": {
                "path": mobs_source.relative_to(ROOT).as_posix(),
                "sha256": sha256(mobs_source),
                "records": len(mobs_raw),
                "function": "_Util_GetMobs",
            },
            "names": {
                "path": CANDIDATES_SOURCE.relative_to(ROOT).as_posix(),
                "sha256": sha256(CANDIDATES_SOURCE),
            },
        },
        "coverage": {
            "petals": {
                "ids": "1..118",
                "records": EXPECTED_PETALS,
                "exported": len(petals_raw),
                "gaps": 0,
            },
            "mobs": {
                "ids": "1..84 except 57",
                "records": EXPECTED_MOBS,
                "exported": len(mobs_raw),
                "gaps": len(MOB_GAPS),
                "gapIds": sorted(MOB_GAPS),
                "excludedNameKeys": EXCLUDED_NAME_KEYS,
            },
            "rarities": len(RARITIES),
        },
        "rarities": RARITIES,
        "localSimulation": {
            "status": "LOCAL-CHOICE",
            "note": (
                "Only ids/sids/names and displayed tooltip/drop values come from the frozen client. "
                "Selected mob radii use recording evidence; fitted and unmeasured values remain "
                "local choices. See docs/catalog.md and docs/protocol/evidence/ant-hell-radii.json."
            ),
        },
        "petals": petals,
        "mobs": mobs,
    }
    if rift:
        catalog["mode"] = "rift"
        catalog["sources"]["extraction"] = {
            "path": (RIFT_EXPORTS / "provenance.json").relative_to(ROOT).as_posix(),
            "sha256": sha256(RIFT_EXPORTS / "provenance.json"),
            "descriptorMode": 1,
        }
    else:
        stick_sources = ("stick", "magic_stick")
        stick_attributes = ("mob_health", "mob_damage")
        catalog["localSimulation"]["stickBuff"] = {
            "petals": list(stick_sources),
            "attributes": list(stick_attributes),
            "multiplier": 2.0,
        }
        catalog["localSimulation"]["jellyBuff"] = {
            "petal": "jelly",
            "reloadMs": 5000,
            "knockbackMultiplier": 3.0,
        }
        catalog["localSimulation"]["markBuff"] = {
            "petal": "mark",
            "lockInHelSeconds": 300,
        }
        for petal in catalog["petals"]:
            if petal["sid"] in stick_sources:
                for rarity in petal["rarities"]:
                    if "derived" not in rarity:
                        continue
                    for attribute in stick_attributes:
                        rarity["derived"]["attributes"][attribute] *= 2
            elif petal["sid"] == "jelly":
                for rarity in petal["rarities"]:
                    derived = rarity.get("derived")
                    if not derived:
                        continue
                    if "reloadMs" in derived:
                        derived["reloadMs"] = 5000
                    if "knockback" in derived["attributes"]:
                        derived["attributes"]["knockback"] *= 3
            elif petal["sid"] == "mark":
                for rarity in petal["rarities"]:
                    derived = rarity.get("derived")
                    if not derived:
                        continue
                    if "lock_in_hel" in derived["attributes"]:
                        derived["attributes"]["lock_in_hel"] = 300
    return catalog


def build_summon_buff_catalog(catalog: dict[str, Any]) -> dict[str, Any]:
    result = copy.deepcopy(catalog)
    result["version"] += "-summon-buff"
    egg_sources = ("beetle_egg", "ant_egg")
    all_sources = ("stick", "magic_stick", "beetle_egg", "ant_egg")
    attributes = ("mob_health", "mob_damage")
    # Stick and Magic Stick already carry their 2.0x adjustment in the base
    # World catalog; do not compound them with the 1.3x Egg summon buff.
    result["localSimulation"]["summonBuff"] = {
        "petals": list(all_sources),
        "attributes": list(attributes),
        "multipliers": {
            "stick": 2.0,
            "magic_stick": 2.0,
            "beetle_egg": 1.3,
            "ant_egg": 1.3,
        },
    }
    for petal in result["petals"]:
        if petal["sid"] not in egg_sources:
            continue
        for rarity in petal["rarities"]:
            if "derived" not in rarity:
                continue
            for attribute in attributes:
                rarity["derived"]["attributes"][attribute] *= 1.3
    return result


def serialized(catalog: dict[str, Any]) -> str:
    return json.dumps(catalog, ensure_ascii=False, indent=2) + "\n"


def registry_header(catalog: dict[str, Any]) -> str:
    lines = [
        "// Generated by tools/catalog/generate.py; do not edit by hand.",
        "#pragma once", "", "#include <array>", "#include <cstdint>",
        "#include <string_view>", "", "namespace florr::world {", "",
        "template <class Kind>", "struct ContentIdentity {", "  Kind kind;",
        "  std::string_view sid;", "  std::uint32_t client_id;", "};", "",
    ]
    for enum, key in (("Petal", "petals"), ("Mob", "mobs"), ("Rarity", "rarities")):
        rows = catalog[key]
        lines.append(f"enum class {enum} : std::uint32_t {{")
        if enum != "Rarity":
            lines.append("  none = 0,")
        for row in rows:
            name = row["key"] if enum == "Rarity" else row["sid"]
            if not re.fullmatch(r"[a-z][a-z0-9_]*", name):
                raise ValueError(f"Invalid enum name: {name}")
            lines.append(f"  {name} = {row['id']},")
        lines.extend(["};", ""])
        registry = enum.lower() + "_registry"
        lines.append(f"inline constexpr std::array<ContentIdentity<{enum}>, {len(rows)}> {registry}{{{{")
        for row in rows:
            name = row["key"] if enum == "Rarity" else row["sid"]
            lines.append(f'    {{{enum}::{name}, "{name}", {row["id"]}}},')
        lines.extend(["}};", ""])
    lines.extend(["}  // namespace florr::world", ""])
    return "\n".join(lines)


def self_test(catalog: dict[str, Any]) -> None:
    assert len(catalog["petals"]) == EXPECTED_PETALS
    assert len(catalog["mobs"]) == EXPECTED_MOBS
    assert [p["id"] for p in catalog["petals"]] == list(range(1, EXPECTED_PETALS + 1))
    assert [m["id"] for m in catalog["mobs"]] == MOB_IDS
    assert all(len(p["rarities"]) == EXPECTED_RARITIES for p in catalog["petals"])
    assert all(len(m["rarities"]) == EXPECTED_RARITIES for m in catalog["mobs"])
    assert len({p["sid"] for p in catalog["petals"]}) == EXPECTED_PETALS
    assert len({m["sid"] for m in catalog["mobs"]}) == EXPECTED_MOBS
    assert catalog["mobs"][-1]["sid"] == "crystal"
    assert sum(1 for m in catalog["mobs"] if m["status"] == "exported") == EXPECTED_EXPORTED_MOBS
    basic = next(p for p in catalog["petals"] if p["sid"] == "basic")
    assert basic["rarities"][0]["derived"]["health"] == 10
    assert basic["rarities"][0]["derived"]["damage"] == 10
    rose = next(p for p in catalog["petals"] if p["sid"] == "rose")
    assert rose["rarities"][0]["derived"]["heal"] == 7.5
    rock = next(m for m in catalog["mobs"] if m["sid"] == "rock")
    assert rock["rarities"][0]["derived"]["healthMin"] == 50
    assert rock["rarities"][0]["derived"]["healthMax"] == 100


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--check", action="store_true", help="verify the committed catalog is current")
    parser.add_argument("--self-test", action="store_true", help="validate catalog invariants")
    parser.add_argument("--rift", action="store_true", help="generate the independent Rift catalog")
    args = parser.parse_args()

    catalog = build_catalog(rift=args.rift)
    self_test(catalog)
    outputs = {RIFT_OUTPUT: serialized(catalog)} if args.rift else {
        OUTPUT: serialized(catalog),
        SUMMON_BUFF_OUTPUT: serialized(build_summon_buff_catalog(catalog)),
        REGISTRY_OUTPUT: registry_header(catalog),
    }
    if args.check:
        for path, text in outputs.items():
            if not path.is_file() or path.read_text(encoding="utf-8") != text:
                print(f"missing or stale catalog output: {path}", file=sys.stderr)
                return 1
            print(f"catalog output is current: {path.relative_to(ROOT)}")
        return 0
    if args.self_test:
        print("catalog self-test passed")
        return 0
    for path, text in outputs.items():
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8", newline="\n")
        print(f"wrote {path.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
