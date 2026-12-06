#!/usr/bin/env python3
"""Audit Garden-3 Hornet recoil, native tail missiles and firing phases.

Only geometry/status records are retained; account and reliable-message bodies
are never emitted. Reuses the frozen, checked recording decoder.


Frozen 2026-12-04 recording audit; other client builds are rejected.
"""

import argparse
import bisect
from collections import Counter, defaultdict
import hashlib
import json
import math
from pathlib import Path
import struct
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))

from tools.recording.analyze import read_events
from tools.recording.audit.support import dec04_frames as decoded_frames
from tools.recording.audit.ecology import is_sparse
from tools.recording.entities import _following_header, scan_records, sparse_record
from tools.recording.audit.hornet_bee import distribution
from tools.recording.protocol import DecodeError
from tools.recording.versions import DEC04


def extract_checked(name):
    """Keep only complete sparse records outside established record spans.

    A source/attachment handle can occur near the end of another record and
    accidentally parse through the following record. Following-header checks
    alone cannot reject that case, so all known full spans are reserved before
    searching and each accepted sparse span is reserved before the next anchor.
    """
    root = ROOT/"data/local/recording"/name
    states, frames, full_rows, missing_clock = {}, [], [], []
    counts = Counter()
    diagnostics = Counter({key: 0 for key in (
        "acceptedFullRecords", "acceptedCompleteSparseRecords",
        "duplicateEstablishedRecordAnchorsSkipped", "fullInteriorAnchorsRejected",
        "sparseInteriorAnchorsRejected", "overlappingFullCandidatesRejected",
        "incompleteSparseCandidatesRejected", "invalidSparseOrFollowingBoundaryRejected",
        "overlappingSparseCandidatesRejected", "conflictingGeometryFields",
        "framesWithoutExplicitClockUpdate")})
    for frame in decoded_frames(read_events(root), build=DEC04):
        if "world" not in frame:
            continue
        connection, world = frame["connection"], frame["world"]
        counts[connection] += 1
        state = states.setdefault((connection, world["epoch"]), {"entities": {}, "camera": {}})
        entities, camera = state["entities"], state["camera"]
        data = frame["logical"][:world["entityEndOffset"]]
        updates, locators, starts, visited = {}, {}, {world["entityOffset"]}, set()
        for handle in world["deleted"]:
            entities.pop(handle, None)
        full = [row for row in scan_records(frame["logical"], build=DEC04)[1]
                if row.get("followingBoundaryChecked")]
        spans, span_kinds = [], {}

        def overlaps(start, end):
            index = bisect.bisect_left(spans, (start, -1))
            return ((index > 0 and spans[index-1][1] > start) or
                    (index < len(spans) and spans[index][0] < end))

        for row in full:
            if overlaps(row["offset"], row["endOffset"]):
                diagnostics["overlappingFullCandidatesRejected"] += 1
                continue
            bisect.insort(spans, (row["offset"], row["endOffset"]))
            span_kinds[row["offset"]] = "full"
            diagnostics["acceptedFullRecords"] += 1
            entities[row["handle"]] = row.copy()
            updates[row["handle"]] = {"full": True}
            locators[row["handle"]] = [dict(kind="full", offset=row["offset"],
                                            endOffset=row["endOffset"])]
            starts.add(row["endOffset"])
            full_rows.append(dict(sequence=frame["sequence"], connection=connection,
                epoch=world["epoch"], tick=world["tick"], wallTimeMs=frame.get("wallTimeMs"),
                relativeMs=frame.get("relativeMs"), **row))

        def relevant(entity):
            return (entity.get("mob", {}).get("type") in (4, 11) or
                    entity.get("projectile", {}).get("type") == 2)

        handles = {handle for handle, entity in entities.items() if relevant(entity)}
        if camera.get("follow"):
            handles.add(camera["follow"])
        for handle in sorted(handles):
            needle = handle.to_bytes(4, "little")
            offset = data.find(needle, world["entityOffset"])
            while offset >= 0:
                starts.add(offset)
                offset = data.find(needle, offset+4)
        clock_seen = False
        for start in sorted(starts):
            offset = start
            while offset+5 <= len(data) and offset not in visited:
                visited.add(offset)
                if overlaps(offset, offset+1):
                    index = bisect.bisect_right(spans, (offset, len(data)+1))-1
                    span_start = spans[index][0]
                    label = ("duplicateEstablishedRecordAnchorsSkipped" if span_start == offset else
                             span_kinds[span_start]+"InteriorAnchorsRejected")
                    diagnostics[label] += 1
                    break
                if not struct.unpack_from("<I", data, offset)[0] or not is_sparse(data[offset+4], DEC04):
                    break
                try:
                    row = sparse_record(data, offset, build=DEC04)
                    if row.get("error"):
                        diagnostics["incompleteSparseCandidatesRejected"] += 1
                        break
                    _following_header(data, row["endOffset"], DEC04)
                except DecodeError:
                    diagnostics["invalidSparseOrFollowingBoundaryRejected"] += 1
                    break
                if overlaps(offset, row["endOffset"]):
                    diagnostics["overlappingSparseCandidatesRejected"] += 1
                    break
                bisect.insort(spans, (offset, row["endOffset"]))
                span_kinds[offset] = "sparse"
                diagnostics["acceptedCompleteSparseRecords"] += 1
                fields, handle = row["fields"], row["handle"]
                for key, axis in (("62", "x"), ("68", "y"), ("67", "follow"),
                                  ("85", "clock"), ("83", "unix")):
                    if key in fields:
                        camera[axis] = fields[key]
                clock_seen |= "85" in fields
                if handle == camera.get("follow"):
                    for key, axis in (("29", "px"), ("31", "py")):
                        if key in fields:
                            camera[axis] = fields[key]
                if handle in entities:
                    entity = entities[handle]
                    previous = updates.get(handle, {})
                    diagnostics["conflictingGeometryFields"] += sum(
                        key in previous and previous[key] != fields[key]
                        for key in ("29", "31", "32") if key in fields)
                    updates.setdefault(handle, {}).update(fields)
                    locators.setdefault(handle, []).append(dict(kind="sparse", offset=offset,
                        endOffset=row["endOffset"], fields=list(fields)))
                    for key, axis in (("29", "x"), ("31", "y"), ("32", "angle"),
                                      ("35", "mobState"), ("43", "petalOwner"),
                                      ("44", "attachedSource"), ("11", "health")):
                        if key in fields:
                            entity[axis] = fields[key]
                offset = row["endOffset"]
        if not clock_seen:
            diagnostics["framesWithoutExplicitClockUpdate"] += 1
            missing_clock.append(dict(connection=connection, sequence=frame["sequence"],
                                      epoch=world["epoch"], tick=world["tick"]))
        frames.append(dict(sequence=frame["sequence"], connection=connection,
            epoch=world["epoch"], tick=world["tick"], wallTimeMs=frame.get("wallTimeMs"),
            relativeMs=frame.get("relativeMs"), camera=camera.copy(), deleted=world["deleted"],
            entities=[{key: value for key, value in entity.items() if key in (
                "handle", "mob", "projectile", "x", "y", "angle", "radius", "mobState",
                "petalOwner", "attachedSource", "healthBytes", "health", "styleBytes")} |
                {"updates": updates.get(handle, {}), "updateRecords": locators.get(handle, [])}
                for handle, entity in entities.items() if relevant(entity)]))
    return dict(name=name, counts=dict(counts), frames=frames, full=full_rows,
                extractionDiagnostics=dict(diagnostics), missingClockEvidence=missing_clock)


def health(entity):
    return entity.get("health", entity.get("healthBytes", [255])[0])


def native_travel(seconds):
    return .125 * (1 - .992 ** (seconds * 1000))


def stamp(frame):
    return {key: frame[key] for key in
            ("connection", "sequence", "epoch", "tick", "relativeMs", "wallTimeMs")}


def analyze(data):
    # These are parallel resume streams for the SAME world session. Their ticks
    # interleave, rather than forming five repeated observations of each tick.
    frames = sorted((frame for frame in data["frames"] if frame["epoch"] == 1),
                    key=lambda frame: (frame["tick"], frame["sequence"]))
    assert len({frame["tick"] for frame in frames}) == len(frames)
    by_tick = {frame["tick"]: frame for frame in frames}
    entities = {frame["tick"]: {row["handle"]: row for row in frame["entities"]}
                for frame in frames}
    histories = defaultdict(list)
    for frame in frames:
        for entity in frame["entities"]:
            if entity.get("projectile", {}).get("type") == 2:
                histories[entity["handle"]].append((frame, entity))
    first_full = {}
    for row in sorted(data["full"], key=lambda row: (row["epoch"], row["tick"])):
        if row["epoch"] == 1 and row.get("projectile", {}).get("type") == 2:
            first_full.setdefault(row["handle"], row)
    releases = {}
    for handle, history in histories.items():
        attached_seen = False
        for frame, row in history:
            if row.get("attachedSource"):
                attached_seen = True
            if attached_seen and row["updates"].get("44") == 0:
                releases[handle] = frame, row
                break

    short_births, recoil_rows, phase_rows, deaths = [], [], [], []
    shots_by_owner = defaultdict(list)
    rate = -1000 * math.log(.992)
    for handle, (frame, missile) in releases.items():
        tick, owner_handle = frame["tick"], missile["petalOwner"]
        owner = entities[tick].get(owner_handle)
        if owner:
            shots_by_owner[owner_handle].append((frame, owner, handle))
        death = next(((later, row) for later, row in histories[handle]
                      if later["tick"] >= tick and row["updates"].get("11") == 0), None)
        if death:
            later, row = death
            deaths.append(stamp(later) | dict(handle=handle, owner=owner_handle,
                releaseTick=tick, seconds=(later["camera"]["clock"] - frame["camera"]["clock"])/1000,
                x=row["x"], y=row["y"], cameraDistance=math.hypot(
                    row["x"]-later["camera"]["x"], row["y"]-later["camera"]["y"]),
                deathRecords=[value for value in row["updateRecords"] if "11" in value.get("fields", [])]))
        if not owner:
            continue
        angle = missile["angle"] * math.tau / 65536
        unit = math.cos(angle), math.sin(angle)
        rear = lambda row: abs(math.remainder(row["angle"]*math.tau/65536-angle-math.pi,
                                               math.tau)) < .001
        if rear(owner):
            lock, end = tick, tick
            for candidate in range(tick-1, tick-30, -1):
                row = entities.get(candidate, {}).get(owner_handle)
                if not row or not rear(row):
                    break
                lock = candidate
            for candidate in range(tick+1, tick+30):
                row = entities.get(candidate, {}).get(owner_handle)
                if not row:
                    break
                end = candidate
                if not rear(row):
                    break
            if tick < end < tick+29:
                phase_rows.append(stamp(frame) | dict(owner=owner_handle, missile=handle,
                    releaseRecords=[value for value in missile["updateRecords"] if "44" in value.get("fields", [])],
                    rarity=owner["mob"]["rarity"], lockTick=lock, trackingResumedTick=end,
                    windupSeconds=(frame["camera"]["clock"]-by_tick[lock]["camera"]["clock"])/1000,
                    recoverySeconds=(by_tick[end]["camera"]["clock"]-frame["camera"]["clock"])/1000,
                    wholeRearFacingSeconds=(by_tick[end]["camera"]["clock"]-
                                            by_tick[lock]["camera"]["clock"])/1000))
        cases = [(candidate, by_tick.get(candidate), entities.get(candidate, {}).get(owner_handle))
                 for candidate in range(tick-2, tick+3)]
        if not all(later and row and health(row) == 255 for _, later, row in cases):
            continue
        if any(row["angle"] != owner["angle"] for _, later, row in cases[1:]):
            continue
        steps = []
        for (old_tick, old_frame, old), (new_tick, new_frame, new) in zip(cases, cases[1:]):
            seconds = (new_frame["camera"]["clock"] - old_frame["camera"]["clock"])/1000
            steps.append((seconds, (new["x"]-old["x"], new["y"]-old["y"])))
        previous_seconds, previous_delta = steps[0]
        baseline = [delta/native_travel(previous_seconds)*.992**(previous_seconds*1000)
                    for delta in previous_delta]
        seconds0, delta0 = steps[1]
        jump = [delta/native_travel(seconds0)-velocity for delta, velocity in zip(delta0, baseline)]
        seconds1, delta1 = steps[2]
        next_jump = [delta/native_travel(seconds1)*math.exp(rate*seconds0)-velocity
                     for delta, velocity in zip(delta1, baseline)]
        cross = jump[0]*unit[1]-jump[1]*unit[0]
        if abs(cross) > .25 or math.dist(jump, next_jump) > .25:
            continue
        magnitude = math.hypot(*jump)
        if not 350 < magnitude < 550:
            continue
        row = stamp(frame) | dict(owner=owner_handle, missile=handle,
            releaseRecords=[value for value in missile["updateRecords"] if "44" in value.get("fields", [])],
            ownerRecords=owner["updateRecords"],
            rarity=owner["mob"]["rarity"], impulse=jump, impulseMagnitude=magnitude,
            oppositeShotProjection=-sum(a*b for a, b in zip(jump, unit)),
            perpendicularImpulse=cross, independentNextIntervalImpulse=next_jump)
        # Infer decay rate from the two following displacements independently
        # of the fixed .992 kernel used for the impulse estimate above.
        (dt1, dxy1), (dt2, dxy2) = steps[2:4]
        d1, d2 = (-sum(delta[i]*unit[i] for i in range(2)) for delta in (dxy1, dxy2))
        if d1 > 0 and d2 > 0:
            ratio, lo, hi = d2/d1, .01, 20.0
            for _ in range(50):
                middle = (lo+hi)/2
                predicted = math.exp(-middle*dt1)*math.expm1(-middle*dt2)/math.expm1(-middle*dt1)
                if predicted > ratio:
                    lo = middle
                else:
                    hi = middle
            row["fittedDecayPerSecond"] = (lo+hi)/2
        missile_cases = [entities.get(candidate, {}).get(handle) for candidate in range(tick, tick+3)]
        if all(value and health(value) == 255 for value in missile_cases):
            boosts = []
            elapsed = seconds0
            for index in range(2):
                before, after = missile_cases[index:index+2]
                duration = (by_tick[tick+index+1]["camera"]["clock"]-
                            by_tick[tick+index]["camera"]["clock"])/1000
                delta = after["x"]-before["x"], after["y"]-before["y"]
                along = sum(delta[j]*unit[j] for j in range(2))
                if abs(delta[0]*unit[1]-delta[1]*unit[0]) > .1:
                    break
                boosts.append((along-600*duration)/native_travel(duration)*math.exp(rate*elapsed))
                elapsed += duration
            if len(boosts) == 2 and abs(boosts[0]-boosts[1]) < 10:
                row["initialMissileExcessSpeed"] = boosts[0]
                row["independentNextIntervalExcessSpeed"] = boosts[1]
        recoil_rows.append(row)

    for handle, birth in first_full.items():
        owner = entities[birth["tick"]].get(birth["petalOwner"])
        radius = owner["radius"] if owner else birth["radius"]*30/11
        if abs(birth["x"]+radius*2/3) > .02 or birth["y"] != 0:
            continue
        extension = next(((frame, row) for frame, row in histories[handle]
                          if row.get("attachedSource") and row["x"] < birth["x"]-.1), None)
        previous_release = max(((frame, row) for frame, row in releases.values()
                                if row["petalOwner"] == birth["petalOwner"] and
                                frame["tick"] < birth["tick"]),
                               key=lambda value: value[0]["tick"], default=None)
        row = {key: birth[key] for key in ("connection", "sequence", "epoch", "tick", "offset",
                                          "endOffset", "handle", "petalOwner", "radius", "x", "y",
                                          "angle", "projectile", "attachedSource", "componentMask")}
        row["ownerRadius"] = radius
        if extension:
            frame, value = extension
            row.update(extension=stamp(frame) | dict(localX=value["x"], radius=value["radius"],
                    records=[record for record in value["updateRecords"] if
                             record["kind"] == "full" or "29" in record.get("fields", [])]),
                extensionDeltaTicks=frame["tick"]-birth["tick"],
                extensionSeconds=(frame["camera"]["clock"]-by_tick[birth["tick"]]["camera"]["clock"])/1000)
        if previous_release:
            row.update(previousReleaseTick=previous_release[0]["tick"],
                reloadSeconds=(by_tick[birth["tick"]]["camera"]["clock"]-
                               previous_release[0]["camera"]["clock"])/1000)
        short_births.append(row)
    intervals = []
    for owner_handle, shots in shots_by_owner.items():
        shots.sort(key=lambda value: value[0]["tick"])
        for (before, _, first), (after, owner, second) in zip(shots, shots[1:]):
            seconds = (after["camera"]["clock"]-before["camera"]["clock"])/1000
            if seconds < 4:
                intervals.append(dict(owner=owner_handle, rarity=owner["mob"]["rarity"],
                    fromMissile=first, toMissile=second, fromTick=before["tick"],
                    toTick=after["tick"], seconds=seconds))
    by_rarity = {}
    for rarity in range(6):
        recoils = [row for row in recoil_rows if row["rarity"] == rarity]
        phases = [row for row in phase_rows if row["rarity"] == rarity]
        by_rarity[str(rarity)] = dict(
            recoilImpulse=distribution([row["impulseMagnitude"] for row in recoils]),
            missileInitialExcessSpeed=distribution([row["initialMissileExcessSpeed"] for row in recoils
                                                    if "initialMissileExcessSpeed" in row]),
            releaseIntervalSeconds=distribution([row["seconds"] for row in intervals if row["rarity"] == rarity]),
            **{name: distribution([row[name] for row in phases]) for name in
               ("windupSeconds", "recoverySeconds", "wholeRearFacingSeconds")})
    return dict(connections=data["counts"], extractionDiagnostics=data["extractionDiagnostics"],
        missingClockEvidence=data["missingClockEvidence"], sameSessionEpoch=1,
        mergedSnapshots=len(frames), mergedTickRange=[frames[0]["tick"], frames[-1]["tick"]],
        lateEpoch0FramesExcluded=sum(frame["epoch"] != 1 for frame in data["frames"]),
        nativeMissileHandles=len(histories), releases=len(releases), byRarity=by_rarity,
        nativeMissileDrag=dict(retentionPerMillisecond=.992, integratedFactorSeconds=.125,
            cruiseSpeed=600, initialExcessSpeed=1400, initialSpeed=2000,
            independentlyFittedDecayPerSecond=distribution([row["fittedDecayPerSecond"] for row in recoil_rows
                                                             if "fittedDecayPerSecond" in row])),
        tailEmergence=dict(shortBirths=len(short_births),
            extensionDeltaTicks=dict(Counter(row["extensionDeltaTicks"] for row in short_births
                                             if "extensionDeltaTicks" in row)),
            reloadSeconds=distribution([row["reloadSeconds"] for row in short_births
                                        if "reloadSeconds" in row and row["reloadSeconds"] < .75]),
            reloadGapsExcluded=[dict(handle=row["handle"], seconds=row["reloadSeconds"])
                                for row in short_births if row.get("reloadSeconds", 0) >= .75]),
        explicitDeathSeconds=distribution([row["seconds"] for row in deaths]),
        lifetimeClusterSeconds=distribution([row["seconds"] for row in deaths if row["seconds"] >= 2.95]),
        shortBirthEvidence=short_births, recoilEvidence=recoil_rows, shotPhaseEvidence=phase_rows,
        interShotEvidence=intervals, explicitDeathEvidence=deaths)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    path = ROOT/"data/local/recording/Garden-3/events.ndjson"
    report = dict(schema="world.garden3-hornet-audit/1", clientBuild=DEC04.build_hash,
        recording="Garden-3", eventsSha256=hashlib.sha256(path.read_bytes()).hexdigest(),
        method=["Frozen DEC04 codec for all five independently decoded physical resume streams.",
            "Known checked full schemas; only complete sparse layouts with validated following headers.",
            "All known full and accepted sparse spans exclude internal source/attachment handle anchors.",
            "Candidate anchors are processed in byte order; no credential payload output.",
            "Epoch1 same-session streams merged by unique server tick, not receive sequence or video time.",
            "Server field85 milliseconds; coordinates and angles stay in protocol world units.",
            "Recoil requires health255, fixed locked rear heading and independently agreeing post-shot impulses.",
            "A tail birth at -2/3 owner radius, rather than mere first appearance, identifies fresh reloads."],
        limitations=["Known full/sparse layouts do not establish completeness of the scene.",
            "Epoch0 contains 303 late old snapshots and is excluded from merged motion inference.",
            "Per-socket view_follow67 and flower29/31 can be stale across resumes; no aggression/prediction fit uses them here.",
            "Common–Rare recoil400 is tightly measured; Epic+ recoil400..480 varies and its exact selection law is unresolved.",
            "The exact original server implementation of the fitted drag integration is unavailable.",
            "Explicit death before three seconds can be a hit; disappearance alone is not used as TTL evidence.",
            "Nine delayed tail extensions include visibility/state gaps; do not infer a variable extension animation from them.",
            "Ultra+ firing periods and Super special skills were not isolated by Garden-3."],
        **analyze(extract_checked("Garden-3")))
    encoded = json.dumps(report, ensure_ascii=False, indent=2)+"\n"
    if args.output:
        args.output.write_text(encoded)
    else:
        print(encoded, end="")


if __name__ == "__main__":
    main()
