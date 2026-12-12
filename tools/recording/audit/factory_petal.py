#!/usr/bin/env python3
"""Audit Factory's equipped petals using the sanitized Factory wire export.

The export is produced by factory_wire.py. Descriptor/owner/geometry validation
is deliberately repeated here: a plausible full-record boundary alone does not
prove that bytes inside an unsupported compound layout describe an entity.
"""

import argparse
from collections import Counter, defaultdict
import hashlib
import json
import math
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.entities import RARITIES

BUILD = "cf6185d2dc13ee53eb001bc77cf608c2106c6e61"
LIVES = (
    ("page:35854:garden", 1, 11051944, 0, 85000),
    ("page:35854:factory", 1, 11048873, 85000, 432972),
    ("page:35854:factory", 1, 13507653, 432972, 1478026),
    ("page:35854:factory", 1, 11412291, 1478026, math.inf),
)
PROVENANCE = ("sequence", "connection", "relativeMs", "group", "epoch", "tick",
              "handle", "offset", "endOffset")
SAFE_ATTRIBUTES = frozenset((
    "armor", "interval", "movement_speed", "max_mob_rarity_index",
    "extra_vision", "charges", "bounces", "radius", "duration", "controls",
    "health", "mob_health", "heal_per_second", "spawn_no_rarity", "max_mob_rarity",
))
COMMANDS = frozenset((
    "select_loadout", "equip_from_inventory", "unequip_to_inventory", "swap_equipment",
))


def rows(path):
    with path.open() as stream:
        for line in stream:
            yield json.loads(line)


def stamp(row):
    return {key: row[key] for key in PROVENANCE if key in row}


def group_for_connection(connection):
    socket = int(connection.rsplit(".", 1)[1])
    return "page:35854:factory" if 38 <= socket <= 42 else "page:35854:garden"


def followed_owner(row):
    return next((owner for group, epoch, owner, start, end in LIVES
                 if row.get("group") == group and row.get("epoch") == epoch and
                 start <= row["relativeMs"] < end), None)


def valid_full_petal(row, catalog):
    descriptor = row.get("petal", {})
    fields = row.get("namedFields", {})
    return (
        row.get("followingBoundaryChecked") and
        descriptor.get("type") in catalog and
        isinstance(descriptor.get("rarity"), int) and
        0 <= descriptor["rarity"] < len(RARITIES) and
        row.get("parent") == 32779 and
        0 < row.get("radius", 0) < 150 and
        math.isfinite(row.get("x", math.inf) + row.get("y", math.inf)) and
        abs(row.get("x", math.inf)) < 100000 and
        abs(row.get("y", math.inf)) < 100000 and
        fields.get("petal_owner") == followed_owner(row)
    )


def equipment_usage(frames):
    equipment = [{"type": 0} for _ in range(20)]
    seen, observed, presets = set(), {}, []
    counts = Counter()
    for frame in rows(frames):
        if frame.get("buildHash") != BUILD or frame.get("direction") != "client-to-server":
            continue
        group = group_for_connection(frame["connection"])
        for command in frame.get("reliable", {}).get("records", ()):
            name, values = command.get("commandName"), command.get("values", [])
            identity = group, command.get("sequence"), name, json.dumps(values, sort_keys=True)
            if name not in COMMANDS or "error" in command or identity in seen:
                continue
            seen.add(identity)
            if name == "select_loadout" and len(values) == 21:
                equipment = values[1:].copy()
            elif name == "equip_from_inventory" and len(values) == 2 and 0 <= values[0] < 20:
                equipment[values[0]] = values[1]
            elif name == "unequip_to_inventory" and len(values) == 2 and 0 <= values[0] < 20:
                equipment[values[0]] = {"type": 0}
            elif (name == "swap_equipment" and len(values) == 4 and
                  0 <= values[0] < 20 and 0 <= values[2] < 20):
                equipment[values[0]], equipment[values[2]] = values[3], values[1]
            else:
                continue
            counts[name] += 1
            witness = stamp(frame) | {
                "group": group, "command": name, "commandSequence": command["sequence"],
                "values": values,
            }
            if name == "select_loadout":
                presets.append(witness | {"activeEquipment": equipment[:10].copy()})
            for slot, descriptor in enumerate(equipment[:10]):
                if descriptor.get("type"):
                    key = descriptor["type"], descriptor["rarity"]
                    observed.setdefault(key, witness | {"slot": slot})
    return observed, dict(counts), presets


def distribution(values):
    values = sorted(values)
    if not values:
        return {"count": 0}
    return {"count": len(values), "min": values[0],
            "median": values[len(values) // 2],
            "p05": values[int((len(values) - 1) * .05)],
            "p95": values[int((len(values) - 1) * .95)],
            "max": values[-1]}


def collect(entities, catalog):
    full, witnesses = {}, defaultdict(list)
    clock, clock_stamps = {}, {}
    for row in rows(entities):
        if row.get("buildHash") != BUILD:
            continue
        fields = row.get("namedFields", {})
        time = fields.get("monotonic_milliseconds")
        if (row["handle"] == 32776 and isinstance(time, (float, int)) and
                math.isfinite(time) and time > 0):
            key = row["group"], row["epoch"], row["tick"]
            clock[key] = time
            clock_stamps[key] = stamp(row)
        if valid_full_petal(row, catalog):
            key = row["group"], row["epoch"], row["handle"]
            descriptor = row["petal"]
            full[key] = descriptor["type"], descriptor["rarity"], fields["petal_owner"]
            witnesses[key].append(row)
    owners = {(group, epoch, owner) for group, epoch, owner, _, _ in LIVES}
    history = defaultdict(dict)
    conflicts = 0
    for row in rows(entities):
        key = row["group"], row["epoch"], row["handle"]
        if key not in full and key not in owners:
            continue
        fields = row.get("namedFields", {})
        if row.get("petal") and not valid_full_petal(row, catalog):
            continue
        aliases = {"position_x": "x", "position_y": "y"}
        selected = {aliases.get(name, name): value for name, value in fields.items()
                    if name in ("x", "y", "position_x", "position_y", "radius", "angle",
                                "petal_flags", "health", "render_flags")}
        if not selected:
            continue
        if any(not math.isfinite(value) or abs(value) > 100000
               for name, value in selected.items() if name in ("x", "y", "radius")):
            continue
        state = history[key].setdefault(row["tick"], {"record": stamp(row)})
        conflicts += any(name in state and state[name] != value for name, value in selected.items())
        state.update(selected)
    for key, changes in history.items():
        previous = {}
        for tick in sorted(changes):
            change = changes[tick]
            previous = previous | {k: v for k, v in change.items() if k != "record"}
            changes[tick] = previous | {"record": change["record"]}
    return full, witnesses, history, clock, clock_stamps, conflicts


def motion_report(full, history, clock):
    by_type = defaultdict(list)
    examples = defaultdict(list)
    straight = defaultdict(list)
    for key, descriptor in full.items():
        kind, rarity, _ = descriptor
        if kind not in (9, 20, 95, 107, 110):
            continue
        changes = history[key]
        for tick, after in changes.items():
            before = changes.get(tick - 1)
            ca = clock.get((key[0], key[1], tick))
            cb = clock.get((key[0], key[1], tick - 1))
            if not before or ca is None or cb is None or not .015 < (ca-cb)/1000 < .06:
                continue
            if not all(k in before and k in after for k in ("x", "y")):
                continue
            speed = math.hypot(after["x"] - before["x"], after["y"] - before["y"]) * 1000/(ca-cb)
            if (speed > 600 and kind in (9, 95) and
                    before.get("health", 0) > 0 and after.get("health", 0) > 0):
                by_type[kind].append(speed)
                if len(examples[kind]) < 3:
                    examples[kind].append({"before": before, "after": after, "speed": speed,
                                           "rarity": rarity})
        if kind in (9, 95):
            ordered = sorted(changes)
            for index in range(1, len(ordered)):
                tick = ordered[index]
                previous_tick = ordered[index - 1]
                if tick != previous_tick + 1:
                    continue
                current, previous = changes[tick], changes[previous_tick]
                if (current.get("health", 0) <= 0 or previous.get("health", 0) <= 0 or
                        current.get("angle") != previous.get("angle") or
                        not all(name in current and name in previous for name in ("x", "y"))):
                    continue
                ca = clock.get((key[0], key[1], tick))
                cb = clock.get((key[0], key[1], previous_tick))
                if ca is None or cb is None or not .015 < (ca - cb) / 1000 < .06:
                    continue
                speed = math.hypot(current["x"] - previous["x"],
                                   current["y"] - previous["y"]) * 1000 / (ca - cb)
                if (kind == 9 and 595 <= speed <= 605) or (kind == 95 and 495 <= speed <= 505):
                    straight[kind].append(speed)
    result = {}
    for kind in sorted(set(by_type) | set(straight)):
        result[str(kind)] = {
            "intervalSpeed": distribution(by_type[kind]),
            "straightFlightSpeed": distribution(straight[kind]),
            "examples": examples[kind],
        }
    return result


def exponential_fit(samples, retention):
    """Fit position = intercept + cruise*t + transient*retention^(1000*t)."""
    origin = samples[0][2]
    times = [(row[2] - origin) / 1000 for row in samples]
    decays = [retention ** (1000 * t) for t in times]
    mean_t, mean_e = sum(times) / len(times), sum(decays) / len(decays)
    ts, es = [t - mean_t for t in times], [e - mean_e for e in decays]
    tt, ee, te = sum(t*t for t in ts), sum(e*e for e in es), sum(t*e for t, e in zip(ts, es))
    determinant = tt * ee - te * te
    if abs(determinant) < 1e-12:
        return None
    axes, error = [], 0
    for name in ("x", "y"):
        values = [row[1][name] for row in samples]
        mean = sum(values) / len(values)
        tp = sum(t*(p-mean) for t, p in zip(ts, values))
        ep = sum(e*(p-mean) for e, p in zip(es, values))
        velocity = (tp * ee - ep * te) / determinant
        transient = (ep * tt - tp * te) / determinant
        intercept = mean - velocity * mean_t - transient * mean_e
        axes.append((intercept, velocity, transient))
        error += sum((p - intercept - velocity*t - transient*e)**2
                     for p, t, e in zip(values, times, decays))
    return {"retentionPerMillisecond": retention,
            "cruiseVelocity": [axis[1] for axis in axes],
            "cruiseSpeed": math.hypot(*(axis[1] for axis in axes)),
            "spatialRmse": math.sqrt(error / len(samples))}


def longest_straight_run(key, changes, clock):
    longest, current = [], []
    for tick in sorted(changes):
        state = changes[tick]
        time = clock.get((*key[:2], tick))
        valid = (time is not None and state.get("health", 0) > 0 and
                 all(name in state for name in ("x", "y", "angle")))
        continuous = (valid and current and tick == current[-1][0] + 1 and
                      state["angle"] == current[-1][1]["angle"] and
                      15 < time - current[-1][2] < 60)
        if not continuous:
            if len(current) > len(longest):
                longest = current
            current = []
        if valid:
            current.append((tick, state, time))
    return current if len(current) > len(longest) else longest


def missile_physics_report(full, history, clock):
    fits, candidates, examples = [], Counter(), []
    acceleration, perpendicular, thrust_examples = [], [], []
    ttl = defaultdict(list)
    for key, descriptor in full.items():
        kind, _, owner = descriptor
        if kind not in (9, 95):
            continue
        changes = history[key]
        if kind == 9:
            run = longest_straight_run(key, changes, clock)
            if len(run) >= 15 and run[-1][2] - run[0][2] >= 500:
                alternatives = [exponential_fit(run, retention)
                                for retention in (.990, .991, .992, .993, .994, .995)]
                alternatives = [fit for fit in alternatives if fit]
                if alternatives:
                    best = min(alternatives, key=lambda fit: fit["spatialRmse"])
                    candidates[str(best["retentionPerMillisecond"])] += 1
                    fit = next(fit for fit in alternatives
                               if fit["retentionPerMillisecond"] == .992)
                    if fit["spatialRmse"] < .01 and abs(fit["cruiseSpeed"] - 600) < 1:
                        fits.append(fit)
                        if len(examples) < 3:
                            examples.append(fit | {
                                "first": run[0][1], "last": run[-1][1],
                                "firstClockMs": run[0][2], "lastClockMs": run[-1][2],
                                "sampleCount": len(run),
                            })
        flower = history.get((*key[:2], owner), {})
        for tick, state in changes.items():
            states = [changes.get(tick-i) for i in range(3)]
            times = [clock.get((*key[:2], tick-i)) for i in range(3)]
            if (any(not row for row in states) or None in times or
                    not all(row.get("health", 0) > 0 and
                            all(name in row for name in ("x", "y", "angle")) for row in states)):
                continue
            milliseconds = [times[i] - times[i+1] for i in range(2)]
            if not all(15 < dt < 60 for dt in milliseconds):
                continue
            positions = [complex(row["x"], row["y"]) for row in states]
            displacement = [positions[i] - positions[i+1] for i in range(2)]
            velocity = [displacement[i] / (125 * (1 - .992 ** milliseconds[i]))
                        for i in range(2)]
            speed = abs(displacement[0]) * 1000 / milliseconds[0]
            prior_speed = abs(displacement[1]) * 1000 / milliseconds[1]
            if (kind == 95 and speed > 400 and
                    all(row["angle"] == state["angle"] for row in states)):
                thrust = (velocity[0] - velocity[1] * .992 ** milliseconds[1]) / milliseconds[0]
                angle = state["angle"] * math.tau / 65536
                heading = complex(math.cos(angle), math.sin(angle))
                local = thrust / heading
                acceleration.append(local.real)
                perpendicular.append(local.imag)
                if len(thrust_examples) < 3 and abs(local.real - .004) < .000005:
                    thrust_examples.append({"states": list(reversed(states)),
                                            "clockMs": list(reversed(times)),
                                            "alongUnitsPerMsSquared": local.real,
                                            "perpendicularUnitsPerMsSquared": local.imag})
            # A speed jump followed by a stable flight direction locates release,
            # unlike the first full descriptor, which may arrive well into orbit.
            post = changes.get(tick+1)
            owner_state = flower.get(tick-1)
            if (not post or not owner_state or
                    not all(name in owner_state for name in ("x", "y")) or
                    speed < (850 if kind == 9 else 650) or
                    prior_speed > (700 if kind == 9 else 600)):
                continue
            expected_angle = state["angle"] if kind == 9 else post.get("angle")
            if any(changes.get(tick+i, {}).get("angle") != expected_angle for i in range(1, 8)):
                continue
            if kind == 95:
                next_displacement = complex(post["x"] - state["x"], post["y"] - state["y"])
                if not next_displacement or abs(next_displacement / abs(next_displacement) -
                                                displacement[0] / abs(displacement[0])) > .002:
                    continue
                radial = positions[1] - complex(owner_state["x"], owner_state["y"])
                if not radial:
                    continue
                impulse = ((velocity[0] - velocity[1] * .992 ** milliseconds[1]) * 1000 /
                           (radial / abs(radial)))
                if not 500 < impulse.real < 1500 or abs(impulse.imag) > 300:
                    continue
            dead = next((end for end in range(tick+1, tick+220)
                         if changes.get(end, {}).get("health") == 0), None)
            if (dead is None or any(end not in changes for end in range(tick, dead+1)) or
                    changes[dead-1].get("health") != 255):
                continue
            dead_time, alive_time = (clock.get((*key[:2], end)) for end in (dead, dead-1))
            if dead_time is None or alive_time is None:
                continue
            ttl[kind].append({
                "lastAliveSecondsAfterRelease": (alive_time - times[0]) / 1000,
                "firstZeroSecondsAfterRelease": (dead_time - times[0]) / 1000,
                "release": state, "lastAlive": changes[dead-1], "firstZero": changes[dead],
            })
    return {
        "ordinaryMissile": {
            "model": "position = intercept + cruise*t + transient*0.992^(1000*t)",
            "candidateRetentionBestFitCounts": dict(sorted(candidates.items())),
            "acceptedStraightRuns": len(fits),
            "acceptance": "longest fixed-angle positive-health run per handle, >=15 states, >=0.5s, RMSE<.01 and abs(cruise-600)<1",
            "fittedCruiseSpeed": distribution([fit["cruiseSpeed"] for fit in fits]),
            "spatialRmse": distribution([fit["spatialRmse"] for fit in fits]),
            "examples": examples,
        },
        "mechaMissile": {
            "model": "v += heading*0.004*dtMs; position += v*125*(1-0.992^dtMs); v *= 0.992^dtMs",
            "alongThrustUnitsPerMsSquared": distribution(acceleration),
            "perpendicularThrustUnitsPerMsSquared": distribution(perpendicular),
            "constantStepCruiseSpeed": 500,
            "examples": thrust_examples,
            "limitation": "Straight legs establish thrust and damping; target selection and homing force direction remain local.",
        },
        "ttl": {
            str(kind): {
                "runtimeSeconds": 1.5 if kind == 9 else 3,
                "candidateCount": len(ttl[kind]),
                "upperEnvelopeWitnesses": sorted(ttl[kind], key=lambda row:
                    row["firstZeroSecondsAfterRelease"], reverse=True)[:8],
                "limitation": "Collision may end flight early. Only contiguous paths ending in255->0 are retained; timeout is inferred from their upper envelope.",
            } for kind in (9, 95)
        },
        "launchImpulse": {
            "ordinaryMissileUnitsPerSecond": 2000,
            "mechaMissileUnitsPerSecond": 1000,
            "status": "rounded local fits; exact launch-force order remains unresolved",
        },
    }


def laser_report(full, history):
    lagged_errors, current_errors, examples = [], [], []
    for key, descriptor in full.items():
        if descriptor[0] != 101:
            continue
        flower = history.get((*key[:2], descriptor[2]), {})
        changes = history[key]
        for tick, after in changes.items():
            before, owner_before, owner_after = (changes.get(tick-1),
                                                 flower.get(tick-1), flower.get(tick))
            if (not before or not owner_before or not owner_after or
                    after.get("health", 0) <= 0 or before.get("health", 0) <= 0 or
                    "angle" not in after or
                    not all("x" in row and "y" in row
                            for row in (after, before, owner_before, owner_after))):
                continue
            observed = after["angle"] * math.tau / 65536
            lagged = math.atan2(before["y"] - owner_before["y"],
                                before["x"] - owner_before["x"])
            current = math.atan2(after["y"] - owner_after["y"],
                                 after["x"] - owner_after["x"])
            error = abs(math.remainder(observed - lagged, math.tau))
            lagged_errors.append(error)
            current_errors.append(abs(math.remainder(observed - current, math.tau)))
            if len(examples) < 3:
                examples.append({"before": before, "after": after, "ownerBefore": owner_before,
                                 "laggedRadialRadians": lagged, "errorRadians": error})
    return {
        "angleModel": "angle[t] = atan2(petal[t-1] - flower[t-1])",
        "laggedRadialErrorRadians": distribution(lagged_errors),
        "currentRadialErrorRadians": distribution(current_errors),
        "examples": examples,
        "nativeBeamLength": 600,
        "nativeEmitterOffset": 12.5,
        "nativeOuterStroke": 5,
        "localCollisionHalfWidth": 2.5,
        "limitation": "Renderer geometry is static evidence; collision width and lightning interval are not measured server constants.",
    }


def clay_report(full, history):
    coefficients, current_interval = [], []
    radii, examples, resets = [], [], []
    for key, descriptor in full.items():
        if descriptor[0] != 110:
            continue
        flower = history.get((key[0], key[1], descriptor[2]), {})
        changes = history[key]
        first = min(changes)
        if changes[first].get("radius") == 5 and len(resets) < 3:
            resets.append(changes[first])
        for tick, after in changes.items():
            radius = after.get("radius")
            if radius is not None:
                radii.append(radius)
            before = changes.get(tick - 1)
            owner = [flower.get(tick - lag) for lag in range(3)]
            if (not before or any(not row or "x" not in row or "y" not in row
                                  for row in owner) or
                    not 5 <= before.get("radius", -1) < radius < 30):
                continue
            old_distance = math.hypot(owner[1]["x"] - owner[2]["x"],
                                      owner[1]["y"] - owner[2]["y"])
            new_distance = math.hypot(owner[0]["x"] - owner[1]["x"],
                                      owner[0]["y"] - owner[1]["y"])
            growth = radius - before["radius"]
            if old_distance > .1:
                coefficients.append(growth / old_distance)
                if len(examples) < 3:
                    examples.append({"before": before, "after": after,
                                     "owner": owner, "precedingDistance": old_distance,
                                     "radiusIncrease": growth})
            if new_distance > .1:
                current_interval.append(growth / new_distance)
    return {
        "observedRadius": distribution(radii),
        "radiusPerPrecedingFlowerTravelUnit": distribution(coefficients),
        "radiusPerCurrentFlowerTravelUnit": distribution(current_interval),
        "formula": "min(30, 5 + 0.025 * cumulative preceding flower movement)",
        "worldUnitsFromBaseToCap": 1000,
        "examples": examples,
        "baseRadiusFullSightings": resets,
        "damageRelationship": "unmeasured; frozen damage is unchanged",
    }


def audit(entities, frames):
    catalog = {p["id"]: p for p in json.loads((ROOT/"data/catalog/catalog.json").read_text())["petals"]}
    usage, commands, presets = equipment_usage(frames)
    full, witnesses, history, clock, clock_stamps, conflicts = collect(entities, catalog)
    observed = defaultdict(list)
    for key, descriptor in full.items():
        observed[descriptor[:2]].extend(witnesses[key])
    petals = []
    for kind, rarity in sorted(usage):
        definition = catalog[kind]
        inherited, attributes = {}, {}
        for tier in definition["rarities"]:
            if tier["rarity"] > rarity:
                break
            derived = tier.get("derived", {})
            inherited.update({k: v for k, v in derived.items()
                              if k in ("reloadMs", "activationMs", "numCopies", "radius", "durationSeconds")})
            if tier["rarity"] == rarity:
                attributes = {k: v for k, v in derived.get("attributes", {}).items()
                              if k in SAFE_ATTRIBUTES}
        sightings = sorted(observed[kind, rarity], key=lambda row: row["relativeMs"])
        radii = [r["radius"] for r in sightings]
        petals.append({
            "type": kind, "sid": definition["sid"], "rarity": rarity, "raritySid": RARITIES[rarity],
            "firstActiveRequest": usage[kind, rarity], "originalClientTiming": inherited,
            "originalClientNonDamageAttributes": attributes,
            "fullObservations": len(sightings), "radius": distribution(radii),
            "firstFullWitness": stamp(sightings[0]) if sightings else None,
            "lastFullWitness": stamp(sightings[-1]) if sightings else None,
        })
    return {
        "schema": "world.factory-petal-audit/1", "buildHash": BUILD,
        "activePetalTypes": len({kind for kind, _ in usage}), "activeTypeRarities": len(usage),
        "reliableEquipmentCommands": commands, "presetSelections": presets,
        "followedLives": [{"group": group, "epoch": epoch, "owner": owner,
                           "startRelativeMs": start, "endRelativeMs": end if math.isfinite(end) else None}
                          for group, epoch, owner, start, end in LIVES],
        "geometryConflicts": conflicts, "petals": petals,
        "motion": motion_report(full, history, clock),
        "missilePhysics": missile_physics_report(full, history, clock),
        "laser": laser_report(full, history),
        "clay": clay_report(full, history),
        "limitations": [
            "Active use is established by reliable commands in slots0..9; reserve-only inventory is excluded.",
            "Reliable requests establish intent; first full sightings provide independent owner/geometry checks.",
            "Life handles follow native view_follow changes; Garden's handle is corroborated by constructed equipment.",
            "Unsupported compound layouts remain unknown; missing full observations do not prove absence.",
            "Full sightings are not spawn/death times; sparse states require a validated full descriptor.",
            "Server monotonic clock, group, epoch and full handles isolate motion intervals across physical sockets.",
            "Damage values, damage multipliers, combat numbers and damage fits are intentionally excluded.",
            "Static timing comes from the project's frozen original-client export; it is not a recording measurement.",
            "No account identifiers, names, authentication or raw reliable-message bytes are retained.",
        ],
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--entities", type=Path, default=Path("/tmp/factory-v4-entities.ndjson"))
    parser.add_argument("--frames", type=Path, default=Path("/tmp/factory-v4-frames.ndjson"))
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    report = audit(args.entities, args.frames)
    source = ROOT/"data/local/recording/Factory/events.ndjson"
    report["recording"] = "data/local/recording/Factory"
    report["eventsSha256"] = hashlib.file_digest(source.open("rb"), "sha256").hexdigest()
    args.output.write_text(json.dumps(report, indent=2) + "\n")
    print(json.dumps({k: report[k] for k in ("activePetalTypes", "activeTypeRarities",
                                           "geometryConflicts")}, indent=2))


if __name__ == "__main__":
    main()
