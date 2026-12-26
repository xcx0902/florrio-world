#!/usr/bin/env python3
"""Merge wiki-derived behavior records into data/behaviors/behaviors.json.

Inputs (evidence, committed):
  data/behaviors/raw/mobs.json
  data/behaviors/raw/petals.json

Output (runtime source of truth): data/behaviors/behaviors.json

The merge is deliberately mechanical: raw records state *what* the wiki says,
this script maps that onto the engine vocabulary (MobAbilityKind / PetalAbility)
and supplies engine parameters (speeds, intervals, counts) that are
LOCAL-CHOICE. Every engine parameter is marked in `engine` so a later
calibration pass can find it. Unknown values stay absent; the runtime uses
documented defaults.
"""

from __future__ import annotations

import argparse
import json
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
CATALOG = ROOT / "data" / "catalog" / "catalog.json"
RAW = ROOT / "data" / "behaviors" / "raw"
OUTPUT = ROOT / "data" / "behaviors" / "behaviors.json"

RARITIES = [
    "common",
    "unusual",
    "rare",
    "epic",
    "legendary",
    "mythic",
    "ultra",
    "super",
    "eternal",
    "unique",
]

# Attack kinds that become a MobAbility. `contact` is implicit body damage and
# is not emitted as a separate ability.
ATTACK_ABILITIES = {
    "missile",
    "curved_missile",
    "homing_missile",
    "shotgun_missile",
    "poison_missile",
    "pea",
    "pollen",
    "pearl",
    "dandelion_missile",
    "lightning_chain",
    "lightning_contact",
    "laser",
    "poison_contact",
    "poison_aura",
    "radiation_aura",
    "web_trail",
    "electric_web_trail",
    "lifesteal",
    "swallow",
    "psionic",
    "summon",
    "undead_revive",
    "explode_on_death",
    "dash",
}

# Default cadence (seconds) for periodic attacks. LOCAL-CHOICE: the wiki rarely
# states server intervals; these keep the families distinguishable.
ABILITY_INTERVAL = {
    "missile": 1.6,
    "curved_missile": 1.6,
    "homing_missile": 1.8,
    "shotgun_missile": 2.2,
    "poison_missile": 5.0,
    "pea": 2.0,
    "pollen": 3.0,
    "pearl": 4.0,
    "dandelion_missile": 2.5,
    "lightning_chain": 2.2,
    "lightning_contact": 1.2,
    "laser": 2.4,
    "poison_aura": 0.5,
    "radiation_aura": 0.5,
    "web_trail": 2.5,
    "electric_web_trail": 2.5,
    "psionic": 6.0,
    "undead_revive": 0.0,
    "explode_on_death": 0.0,
    "swallow": 1.0,
}

# Rarity gates that the raw records express only through mechanics text.
ABILITY_GATE_KEYS = {
    "web_trail": ("webTrailMinRarity", None),
    "electric_web_trail": ("electricWebMinRarity", "electricWebMinRarity"),
    "swallow": ("swallowMinRarity", None),
    "psionic": ("psionicConnectionMinRarity", "petalSlotDisableMinRarity"),
    "laser": (None, None),
    "summon": (None, None),
}

# Per-mob summon gates and cadence extracted from the mechanic notes.
SUMMON_RULES = {
    "rock": {"minRarity": "super", "interval": 3.0},
    "bubble": {"minRarity": "super", "interval": 2.0},
    "bush": {"minRarity": "super", "interval": 2.0},
    "ant_hole": {"interval": 1.5},
    "fire_ant_burrow": {"interval": 1.0},
    "termite_mound": {"interval": 1.5},
    "queen_ant": {"interval": 3.0},
    "fire_ant_queen": {"interval": 3.0},
    "hornet": {"minRarity": "super", "interval": 5.0, "count": 1},
    "wasp": {"minRarity": "super", "interval": 5.0, "count": 1},
    "wasp_mecha": {"minRarity": "super", "interval": 5.0, "count": 1},
    "beetle_pharaoh": {"minRarity": "super", "interval": 1.0},
    "garbage": {"interval": 10.0},
}

# Segment families: head sid -> body sid. Body entities follow their leader.
SEGMENTS = {
    "centipede": ("centipede_body", 10),
    "centipede_evil": ("centipede_evil_body", 10),
    "centipede_desert": ("centipede_desert_body", 10),
    "centipede_hel": ("centipede_hel_body", 10),
    "leech": ("leech_body", 11),  # Ocean-2: head + ten bodies, 30 complete groups
}

# Mechanics numeric fields copied into the runtime `mechanics` map. Keys are
# raw mechanic names, values are runtime names.
MOB_MECHANIC_COPY = {
    "massiveSegmentChance": "massiveSegmentChance",
    "massiveSegmentMax": "massiveSegmentMax",
    "petalCountCommon": "petalCountCommon",
    "petalCountPerRarity": "petalCountPerRarity",
    "petalCountMax": "petalCountMax",
    "corruptionRadius": "corruptionRadius",
    "corruptionDurationSeconds": "corruptionDurationSeconds",
    "teleportRange": "teleportRange",
    "teleportPredictionSeconds": "teleportPredictionSeconds",
    "teleportWindupSeconds": "teleportWindupSeconds",
    "missileFanRadians": "missileFanRadians",
    "missileFanJitterRadians": "missileFanJitterRadians",
    "psionicConnection": "psionicConnection",
    "psionicRadius": "psionicRadius",
    "lifespanSeconds": "lifespanSeconds",
    "idlePulseMinSeconds": "idlePulseMinSeconds",
    "idlePulseMaxSeconds": "idlePulseMaxSeconds",
    "idleTurnRate": "idleTurnRate",
    "summonRadius": "summonRadius",
    "summonBurrowSeconds": "summonBurrowSeconds",
    "shellLingerSeconds": "shellLingerSeconds",
    "tombMummyChance": "tombMummyChance",
    "idlePulsePower": "idlePulsePower",
    "standoffIncludesRadii": "standoffIncludesRadii",
    "standoffRadiusScale": "standoffRadiusScale",
    "strafeSpeed": "strafeSpeed",
    "strafeSwitchSeconds": "strafeSwitchSeconds",
    "idleSpinSpeed": "idleSpinSpeed",
    "spinSpeed": "spinSpeed",
    "pursuitTurnRate": "pursuitTurnRate",
    "turnCosineSpeed": "turnCosineSpeed",
    "idleContinuousSine": "idleContinuousSine",
    "reverseAtWall": "reverseAtWall",
    "surfaceMinSeconds": "surfaceMinSeconds",
    "surfaceMaxSeconds": "surfaceMaxSeconds",
    "segmentBurrowDelaySeconds": "segmentBurrowDelaySeconds",
    "retreatSpeed": "retreatSpeed",
    "maxSpawnedSoldiers": "maxSpawnedSoldiers",
    "triggerRadius": "triggerRadius",
    "triggeredRadiusScale": "triggeredRadiusScale",
    "soldierReleaseInterval": "soldierReleaseInterval",
    "diggerSpawnChance": "diggerSpawnChance",
    "sightAggroMinRarity": "sightAggroMinRarity",
    "highRarityChaseSpeed": "highRarityChaseSpeed",
    "aggroRadiusRarityScale": "aggroRadiusRarityScale",
    "holeHomeSurfaceDistance": "holeHomeSurfaceDistance",
    "holeHomeStopDistance": "holeHomeStopDistance",
    "homeReturnSpeed": "homeReturnSpeed",
    "babyReleaseStart": "babyReleaseStart",
    "babyReleaseEnd": "babyReleaseEnd",
    "workerReleaseStart": "workerReleaseStart",
    "workerReleaseEnd": "workerReleaseEnd",
    "soldierReleaseStart": "soldierReleaseStart",
    "soldierReleaseEnd": "soldierReleaseEnd",
    "lowerRarityAntChance": "lowerRarityAntChance",
    "diggerSpawnChancePercent": "diggerSpawnChancePercent",
    "missileLaunchSpeed": "missileLaunchSpeed",
    "missileAcceleration": "missileAcceleration",
    "firstAttackDelay": "firstAttackDelay",
    "missileSpeedResponse": "missileSpeedResponse",
    "missilePredictionSpeed": "missilePredictionSpeed",
    "missileWindupSeconds": "missileWindupSeconds",
    "missileWindupBrakeResponse": "missileWindupBrakeResponse",
    "missileHoldSeconds": "missileHoldSeconds",
    "missileIntervalRarity0": "missileIntervalRarity0",
    "missileIntervalRarity1": "missileIntervalRarity1",
    "missileIntervalRarity2": "missileIntervalRarity2",
    "missileRangeIncludesRadii": "missileRangeIncludesRadii",
    "missileIntervalRarity6": "missileIntervalRarity6",
    "missileIntervalRarity7": "missileIntervalRarity7",
    "missileIntervalRarity8": "missileIntervalRarity8",
    "missileIntervalRarity9": "missileIntervalRarity9",

    "invulnerable": "invulnerable",
    "immuneMobEffects": "immuneMobEffects",
    "immovable": "immovable",
    "noContactDamage": "noContactDamage",
    "chaseSpeed": "chaseSpeed",
    "minimumChaseSpeed": "minimumChaseSpeed",
    "healthSpeedExponent": "healthSpeedExponent",
    "carryChaseSpeed": "carryChaseSpeed",
    "carryTurnRate": "carryTurnRate",
    "garbagePickupRadiusScale": "garbagePickupRadiusScale",
    "homeLeashDistance": "homeLeashDistance",
    "homeStopDistance": "homeStopDistance",
    "flySpawnIntervalSeconds": "flySpawnIntervalSeconds",
    "maxConcurrentFlies": "maxConcurrentFlies",
    "maxTotalFlies": "maxTotalFlies",
    "deathFlyChance": "deathFlyChance",
    "summonChaseSpeed": "summonChaseSpeed",
    "summonWanderSpeed": "summonWanderSpeed",
    "idleSpeed": "idleSpeed",
    "idleSpeedAmplitude": "idleSpeedAmplitude",
    "idleSpeedFrequency": "idleSpeedFrequency",
    "aggroRadius": "aggroRadius",
    "aggroRadiusPerRadius": "aggroRadiusPerRadius",
    "aggroIncludesTargetRadius": "aggroIncludesTargetRadius",
    "aggroRetentionScale": "aggroRetentionScale",
    "aggroMemorySeconds": "aggroMemorySeconds",
    "movementResponse": "movementResponse",
    "faceMovementDrive": "faceMovementDrive",
    "idleSineAmplitude": "idleSineAmplitude",
    "idleSineFrequency": "idleSineFrequency",
    "idleCurveTurn": "idleCurveTurn",
    "wanderPauseChance": "wanderPauseChance",
    "wanderMinSeconds": "wanderMinSeconds",
    "wanderMaxSeconds": "wanderMaxSeconds",
    "ownerFollowDistance": "ownerFollowDistance",
    "standoff": "standoff",
    "sineAmplitude": "sineAmplitude",
    "sineFrequency": "sineFrequency",
    "curveTurn": "curveTurn",
    "idleSpeedScale": "idleSpeedScale",
    "dashSeconds": "dashSeconds",
    "dashWindupSeconds": "dashWindupSeconds",
    "dashWindupSpeed": "dashWindupSpeed",
    "dashRecoverySeconds": "dashRecoverySeconds",
    "dashInterval": "dashInterval",
    "dashSpeedScale": "dashSpeedScale",
    "surfaceSeconds": "surfaceSeconds",
    "burrowSeconds": "burrowSeconds",
    "teleportInterval": "teleportInterval",
    "aggroRadiusScale": "aggroRadiusScale",
    "speedScale": "speedScale",
    "fleeBelow": "fleeBelow",
    "maxSummons": "maxSummons",
    "evasion": "evasion",
    "rockEjectSpeed": "rockEjectSpeed",
    "segmentCatchupMargin": "segmentCatchupMargin",
    "eggHatchSeconds": "eggHatchSeconds",
    "eggLayPauseSeconds": "eggLayPauseSeconds",
    "holeLeashDistance": "holeLeashDistance",
    "soldierSummonCap": "soldierSummonCap",
    "summonerFollowDistance": "summonerFollowDistance",
    "missileRecoil": "missileRecoil",
    "fastFireIntervalScale": "fastFireIntervalScale",
    "initialBabyAnts": "initialBabyAnts",
    "initialWorkerAnts": "initialWorkerAnts",
    "initialSoldierAnts": "initialSoldierAnts",
    "totalBabyAnts": "totalBabyAnts",
    "totalWorkerAnts": "totalWorkerAnts",
    "totalSoldierAnts": "totalSoldierAnts",
    "totalQueenAnts": "totalQueenAnts",
    "queenReleaseHealthRatio": "queenReleaseHealthRatio",
    "queenAnts": "queenAnts",
    "queenSpawnHealthPercent": "queenSpawnHealthPercent",
    "specialWindupSeconds": "specialWindupSeconds",
    "specialSpinRadiansPerSecond": "specialSpinRadiansPerSecond",
    "specialRecoilVariation": "specialRecoilVariation",
    "specialRecoil": "specialRecoil",
    "specialIntervalMaxSeconds": "specialIntervalMaxSeconds",
    "summonWindupSeconds": "summonWindupSeconds",
    "specialSpinSeconds": "specialSpinSeconds",
    "specialIntervalSeconds": "specialIntervalSeconds",
    "spinOrbitRadius": "spinOrbitRadius",
    "spinMissilesPerVolley": "spinMissilesPerVolley",
    "specialSpinTurns": "specialSpinTurns",
    "giantWebRadius": "giantWebRadius",
    "giantWebLifetime": "giantWebLifetime",
    "webTrailIntervalSeconds": "webTrailIntervalSeconds",
    "webRadiusScale": "webRadiusScale",
    "pollenIntervalSeconds": "pollenIntervalSeconds",
    "missileCount": "missileCount",
    "superSpinMissileVolleys": "superSpinMissileVolleys",
    "retainTargetUntilDeath": "retainTargetUntilDeath",
    "neverLeavesPassive": "neverLeavesPassive",
    "defensiveHealthFraction": "defensiveHealthFraction",
    "regenPercentMaxHealthPerSecond": "regenPercentMaxHealthPerSecond",
    "fleeSpeed": "fleeSpeed",
    "shieldRegenDelay": "shieldRegenDelay",
    "shieldRegenPerSecond": "shieldRegenPerSecond",
    "dashImpulseSpeed": "dashImpulseSpeed",
    "dashDrag": "dashDrag",
    "dashSpeed": "dashSpeed",
    "dashRange": "dashRange",
    "strafeSpeedScale": "strafeSpeedScale",
    "retreatSpeedScale": "retreatSpeedScale",
    "peaBurstSpacingSeconds": "peaBurstSpacingSeconds",
    "peaLaunchSpeed": "peaLaunchSpeed",
    "peaSpeedResponse": "peaSpeedResponse",
    "missileCurveAmplitude": "missileCurveAmplitude",
    "missileCurveFrequency": "missileCurveFrequency",
    "missileReloadDelay": "missileReloadDelay",
    "lifestealTickIntervalSeconds": "lifestealTickIntervalSeconds",
    "lightningChainRadius": "lightningChainRadius",
    "lightningContactInterval": "lightningContactInterval",
    "aggroRadiusRarity1": "aggroRadiusRarity1",
    "aggroRadiusRarity2": "aggroRadiusRarity2",
    "aggroRadiusRarity3": "aggroRadiusRarity3",
    "aggroRadiusRarity4": "aggroRadiusRarity4",
    "aggroRadiusRarity5": "aggroRadiusRarity5",
    "aggroRadiusRarity6": "aggroRadiusRarity6",
    "missileIntervalRarity3": "missileIntervalRarity3",
    "missileIntervalRarity4": "missileIntervalRarity4",
    "missileIntervalRarity5": "missileIntervalRarity5",
    "cogwheelPetalRadius": "cogwheelPetalRadius",
    "cogwheelOrbitRadiusPerRadius": "cogwheelOrbitRadiusPerRadius",
    "cogwheelOrbitOffset": "cogwheelOrbitOffset",
    "cogwheelStepRadians": "cogwheelStepRadians",
    "cogwheelStepSeconds": "cogwheelStepSeconds",
    "laserBaseRange": "laserBaseRange",
    "laserRangePerRadius": "laserRangePerRadius",
}

# Petal engine parameters. `count`, `speed`, `lifetime`, `bounces` etc. are
# LOCAL-CHOICE unless the wiki states them; the catalog supplies damage/health.
PETAL_PARAMS = {
    # MEASURED: Factory's straight-flight fits are exactly 600 units/s after
    # launch; the native client keeps the launch-facing direction fixed.
    "missile": {"count": 1, "speed": 600, "lifetime": 1.5, "aimRange": 1000, "aimCone": 0.85,
                "launchImpulse": 2000, "damageMultiplier": 0.2},
    "magic_missile": {"count": 1, "speed": 520, "lifetime": 1.8, "aimRange": 1000,
                      "aimCone": 0.85, "damageMultiplier": 0.2},
    # MEASURED: .004 units/ms^2 thrust with .992/ms retention yields 500
    # units/s at a fixed step. Initial launch impulses remain rounded fits.
    "mecha_missile": {"count": 1, "speed": 500, "lifetime": 3, "homingRange": 520,
                      "launchImpulse": 1000, "acceleration": 4000, "damageMultiplier": 0.2},
    "pollen": {"groundLifetime": 5},
    "peas": {"count": 4, "speed": 440, "lifetime": 1.4},
    "blueberries": {"count": 4, "speed": 440, "lifetime": 1.4},
    "grapes": {"count": 4, "speed": 440, "lifetime": 1.4},
    "carrot": {"count": 1, "speed": 600, "lifetime": 4.0, "launchImpulse": 2000, "bounces": 20},
    "pearl": {"count": 1, "speed": 420, "lifetime": 1.2, "bounces": 1},
    "sand": {"count": 4, "speed": 430, "lifetime": 1.3},
    "corn": {"count": 1, "speed": 430, "lifetime": 1.3},
    "stinger": {"count": 1, "speed": 460, "lifetime": 1.3},
    "web": {"launchImpulse": 2200, "settleSpeed": 10},
    "electric_web": {"launchImpulse": 2200, "settleSpeed": 10},
    "rose": {"searchRadius": 240},
    "dahlia": {"searchRadius": 240},
    "jelly": {"knockback": 300},
    # MEASURED-FIT: Sewers' nine Mythic Bubble bursts, units/second per Bubble.
    "bubble": {"propelSpeed": 1400},
    # LOCAL-CHOICE: Magic Bubble shares the impulse family; not in this capture.
    "magic_bubble": {"propelSpeed": 1400},
    "ant_egg": {"count": 4},
    "beetle_egg": {"count": 1},
    "stick": {"count": 4},
    "magic_stick": {"count": 1, "maxSummons": 20},
    "pharaoh_crown": {"count": 1},
    "square": {"count": 1},
    "sacrifice": {"count": 1},
    "champion_crown": {"count": 1},
    # LOCAL-FIT: Desert-2 first-life health/distance window; see desert2-deployment.md.
    "uranium": {"radius": 750, "tickScale": 1.0, "launchImpulse": 2200},
    "leaf": {"radius": 220, "healPerSecond": 3},
    "starfish": {"radius": 240, "healPerSecond": 6.8},
    "monstera": {"radius": 260, "healPerSecond": 6.8, "launchImpulse": 2200},
    "totem": {"radius": 220, "healPerSecond": 1},
    # MEASURED-FIT: Sewers-Battery, nearest target surface / subsequent surface gap.
    "battery": {"range": 600, "chainRange": 300},
    "yucca": {"radius": 220, "healPerSecond": 6.8},
    "bulb": {"radius": 300},
    "honey": {"radius": 2200, "launchImpulse": 2200},
    "poo": {"radius": 220},
    "ankh": {"radius": 26},
    "mark": {"radius": 26},
    "pincer": {"slowFactor": 0.5, "slowSeconds": 0.75, "poisonSeconds": 3},
    "privet": {"poisonSeconds": 3},
    "bur": {"armorDebuff": 4, "armorDebuffSeconds": 3},
    "iris": {"poisonSeconds": 3},
    "heavy": {"slowFactor": 1.0},
    # MEASURED visual geometry from cf6185d2 f2748: the native beam path is
    # 600 units long, starting 12.5 from the petal centre. LOCAL-CHOICE: the
    # unresolved collision half-width uses the native outer stroke's 2.5.
    "laser": {"radius": 600, "beamLength": 600, "beamOffset": 12.5, "beamHalfWidth": 2.5},
    # MEASURED: Factory's owner-linked Clay radius changes, preceding flower interval.
    "clay": {"radiusPerTravelUnit": 0.025, "maximumRadius": 30},
    "mjolnir": {"bounces": 0},
}


def load_catalog() -> dict:
    return json.loads(CATALOG.read_text())


def load_raw(kind: str) -> dict:
    records: dict[str, dict] = {}
    path = RAW / f"{kind}.json"
    for record in json.loads(path.read_text()):
        sid = record["sid"]
        if sid in records:
            raise SystemExit(f"duplicate {kind} record: {sid}")
        records[sid] = record
    return records


def clean(value):
    """Drop None / empty values so the emitted file stays dense."""
    if isinstance(value, dict):
        return {k: clean(v) for k, v in value.items() if v is not None and v != [] and v != {}}
    if isinstance(value, list):
        return [clean(v) for v in value if v is not None]
    return value


def mechanic_number(record: dict, *keys: str):
    mechanics = record.get("mechanics") or {}
    for key in keys:
        value = mechanics.get(key)
        if isinstance(value, (int, float)):
            return value
    return None


def rarity_max(mapping) -> str | None:
    if not isinstance(mapping, dict):
        return None
    for rarity in reversed(RARITIES):
        if rarity in mapping:
            return rarity
    return None


def mob_abilities(record: dict, sid: str) -> list[dict]:
    abilities: list[dict] = []
    mechanics = record.get("mechanics") or {}
    for kind in record.get("attackKinds") or []:
        if kind not in ATTACK_ABILITIES or kind in ("contact", "summon"):
            continue
        ability: dict = {"kind": kind}
        interval = mechanic_number(record, f"{kind}IntervalSeconds", "missileIntervalSeconds")
        if interval is None:
            interval = ABILITY_INTERVAL.get(kind)
        if interval:
            ability["interval"] = interval
        for field in ("speed", "radius", "range", "duration"):
            value = mechanic_number(record, f"{kind}{field[0].upper()}{field[1:]}")
            if value is not None:
                ability[field] = value
        gate_key, alternate = ABILITY_GATE_KEYS.get(kind, (None, None))
        for key in (gate_key, alternate):
            if key and mechanics.get(key):
                ability["minRarity"] = mechanics[key]
                break
        if kind in ("poison_missile", "poison_aura", "poison_contact"):
            ability["poison"] = True
        if kind in ("homing_missile",):
            ability["homing"] = True
        if kind == "shotgun_missile":
            ability["count"] = int(mechanic_number(record, "missilesPerVolley") or 5)
        if kind == "lavender":
            pass
        if kind == "pea":
            ability["count"] = int(mechanic_number(record, "peaVolleyCount") or 3)
        if kind == "lightning_chain":
            bounces = rarity_max(mechanics.get("lightningBouncesByRarity"))
            del bounces  # damage/bounces come from catalog attributes at runtime
        if kind == "undead_revive":
            seconds = mechanics.get("reviveSecondsByRarity")
            if isinstance(seconds, dict):
                ability["duration"] = max(float(v) for v in seconds.values())
        if kind == "explode_on_death":
            ability["radius"] = 120
            ability["damage"] = 0
        if kind == "psionic":
            ability["interval"] = 6.0
        if kind == "poison_aura":
            ability["interval"] = 0.5
        if kind == "radiation_aura":
            ability["interval"] = 0.5
        if kind == "swallow":
            ability["interval"] = 1.0
        if kind == "pollen":
            ability["interval"] = 4.0
        if kind == "pearl":
            ability.setdefault("interval", 4.0)
        if kind == "laser":
            ability["interval"] = 2.4
        abilities.append(ability)

    for spawn in record.get("spawns") or []:
        rule = SUMMON_RULES.get(sid, {})
        ability = {
            "kind": "summon",
            "summon": spawn["mob"],
            "trigger": spawn.get("trigger", "periodic"),
            "count": int(spawn.get("count") or rule.get("count") or 1),
        }
        interval = spawn.get("intervalSeconds") or rule.get("interval")
        if interval:
            ability["interval"] = float(interval)
        if rule.get("minRarity"):
            ability["minRarity"] = rule["minRarity"]
        if spawn.get("trigger") == "on_death":
            ability["count"] = int(spawn.get("count") or 1)
        if sid == "garbage":
            ability["maxSummons"] = 6
        if sid in ("ant_hole", "termite_mound"):
            ability["maxSummons"] = int(mechanic_number(record, "totalSoldierAnts") or 40)
        abilities.append(ability)

    # Some mechanics express an ability that the attackKinds list missed.
    if mechanics.get("swallows") and not any(a["kind"] == "swallow" for a in abilities):
        abilities.append({"kind": "swallow", "minRarity": "super", "interval": 1.0})
    return abilities


def mob_record(record: dict, sid: str) -> dict:
    mechanics = record.get("mechanics") or {}
    result = {
        "aggro": record.get("aggro", "passive"),
        "aggroMinRarity": record.get("aggroMinRarity"),
        "idle": record.get("idle", "stationary"),
        "pursuit": record.get("pursuit", "none"),
        "speedClass": record.get("speedClass") or "moderate",
        "abilities": mob_abilities(record, sid),
        "defenses": record.get("defenseKinds") or [],
        "family": record.get("family"),
        "summary": record.get("summary"),
        "notes": record.get("notes"),
        "evidence": record.get("evidence") or [],
        "unknowns": record.get("unknowns") or [],
    }
    runtime_mechanics = {}
    for key, target in MOB_MECHANIC_COPY.items():
        value = mechanics.get(key)
        if isinstance(value, (int, float)):
            runtime_mechanics[target] = int(value) if isinstance(value, bool) else value
    # Family-specific numbers the engine reads directly.
    for source, target in (
        ("missilesPerVolley", "volley"),
        ("teleportIntervalSeconds", "teleportInterval"),
        ("speedsUpTo", "speedScale"),
    ):
        value = mechanics.get(source)
        if isinstance(value, (int, float)):
            runtime_mechanics[target] = value
    if sid == "silverfish":
        result["carry"] = {"mobSid": "garbage", "fleeSeconds": 4.0, "seekRadius": 320}
    if sid in SEGMENTS:
        body, count = SEGMENTS[sid]
        result["segments"] = {"bodySid": body, "count": count}
    # Orbiting-attacker families (wiki: the Mecha Flower spins 5-10 Cogwheels).
    if sid == "mecha_flower":
        runtime_mechanics.setdefault("cogwheelPetalRadius", 13.0)
        runtime_mechanics.setdefault("cogwheelOrbitRadiusPerRadius", 1.0)
        runtime_mechanics.setdefault("cogwheelOrbitOffset", 100.0)
        runtime_mechanics.setdefault("cogwheelStepRadians", 1.0)
        runtime_mechanics.setdefault("cogwheelStepSeconds", 0.8)
    if runtime_mechanics:
        result["mechanics"] = runtime_mechanics
    return clean(result)


SUMMON_ALIAS = {
    "soldier_ant": "ant_soldier",
    "mummy_beetle": "beetle_mummy",
    "soldier_termite": "termite_soldier",
    "worker_ant": "ant_worker",
}


def petal_record(record: dict, sid: str) -> dict:
    ability = record.get("ability") or "passive"
    activation = record.get("activation") or "passive"
    params = dict(PETAL_PARAMS.get(sid, {}))
    record_params = record.get("params") or {}
    # Copy explicit numbers that the engine reads with the same name. Sources
    # remain in each record's notes/evidence (including recording-derived fits).
    for key in (
        "healPerSecond",
        "damageMultiplier",
        "radius",
        "durationSeconds",
        "count",
        "bounces",
        "knockback",
        "propel",
        "slowFactor",
        "searchRadius",
        "attackRangeBonus",
    ):
        if key in record_params and isinstance(record_params[key], (int, float)):
            params.setdefault(key, record_params[key])
    summon = (
        record_params.get("summonMob")
        or record_params.get("summons")
        or record_params.get("summon")
        or record_params.get("spawns")
    )
    if summon:
        summon = SUMMON_ALIAS.get(summon, summon)
    result = {
        "ability": ability,
        "activation": activation,
        "buff": record.get("buff"),
        "summon": summon,
        "params": params,
        "summary": record.get("summary"),
        "notes": record.get("notes"),
        "evidence": record.get("evidence") or [],
        "unknowns": record.get("unknowns") or [],
    }
    return clean(result)


def build() -> dict:
    catalog = load_catalog()
    mob_raw = load_raw("mobs")
    petal_raw = load_raw("petals")
    mob_sids = [entry["sid"] for entry in catalog["mobs"]]
    petal_sids = [entry["sid"] for entry in catalog["petals"]]
    missing_mobs = [sid for sid in mob_sids if sid not in mob_raw]
    missing_petals = [sid for sid in petal_sids if sid not in petal_raw]
    extra_mobs = [sid for sid in mob_raw if sid not in mob_sids]
    extra_petals = [sid for sid in petal_raw if sid not in petal_sids]
    if missing_mobs or missing_petals or extra_mobs or extra_petals:
        raise SystemExit(
            "behavior coverage mismatch: "
            f"missing mobs={missing_mobs} missing petals={missing_petals} "
            f"extra mobs={extra_mobs} extra petals={extra_petals}"
        )
    mobs = {sid: mob_record(mob_raw[sid], sid) for sid in mob_sids}
    petals = {sid: petal_record(petal_raw[sid], sid) for sid in petal_sids}
    return {
        "schema": "world.behaviors/1",
        "version": "2026-12-19-hel-recording",
        "sources": {
            "catalog": "data/catalog/catalog.json",
            "raw": "data/behaviors/raw/",
            "wiki": "reference/wiki/en",
        },
        "mobs": mobs,
        "petals": petals,
    }


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--check", action="store_true", help="verify the committed file")
    args = parser.parse_args()
    data = build()
    text = json.dumps(data, indent=1, ensure_ascii=False) + "\n"
    if args.check:
        if not OUTPUT.exists() or OUTPUT.read_text() != text:
            print(f"{OUTPUT} is stale; run tools/behaviors/merge.py", file=sys.stderr)
            return 1
        print(f"{OUTPUT} is up to date")
        return 0
    OUTPUT.write_text(text)
    print(f"wrote {OUTPUT}: {len(data['mobs'])} mobs, {len(data['petals'])} petals")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
