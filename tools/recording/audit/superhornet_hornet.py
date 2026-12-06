#!/usr/bin/env python3
"""Bounded ordinary Hornet pursuit/recoil evidence from Garden-SuperHornet.

Frozen 2026-12-04 recording audit; other client builds are rejected.
"""

import argparse
import hashlib
import json
import math
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.audit.hornet_bee import angle_error, extract
from tools.recording.versions import DEC04


def audit(data):
    metadata = json.loads((ROOT / "data/local/recording/Garden-SuperHornet/metadata.json").read_text())
    # These are case studies, not a fit of a global hover-distance formula.
    cases = [
        ("near_flower_without_radial_retreat", 13934191, 1148396, 1148501),
        ("follow_flower_after_recoil", 12270262, 1139621, 1139901),
        ("ordinary_tracking_and_firing", 11381718, 1143646, 1143706),
    ]
    result = []
    for name, handle, start, end in cases:
        rows, previous = [], None
        for frame in data["frames"]:
            entity = next((e for e in frame["entities"] if e["handle"] == handle), None)
            if entity is None or not start <= frame["tick"] <= end:
                continue
            camera = frame["camera"]
            if not all(key in camera for key in ("px", "py", "clock")):
                continue
            dx, dy = camera["px"] - entity["x"], camera["py"] - entity["y"]
            distance = math.hypot(dx, dy)
            row = {key: frame[key] for key in ("sequence", "connection", "epoch", "tick")}
            row.update(handle=handle, rarity=entity["mob"]["rarity"],
                       serverClockMs=camera["clock"], followedFlower=camera.get("follow"),
                       healthByte=entity.get("health", entity["healthBytes"][0]),
                       mobState=entity.get("mobState"), x=entity["x"], y=entity["y"],
                       flowerX=camera["px"], flowerY=camera["py"], centerDistance=distance,
                       headErrorDegrees=angle_error(entity["angle"] / 65536 * math.tau, dx, dy))
            if previous and distance:
                old_frame, old_entity = previous
                dt = (camera["clock"] - old_frame["camera"]["clock"]) / 1000
                if .01 < dt < .3 and 0 < frame["tick"] - old_frame["tick"] < 10:
                    vx = (entity["x"] - old_entity["x"]) / dt
                    vy = (entity["y"] - old_entity["y"]) / dt
                    row.update(seconds=dt, radialSpeed=(vx * dx + vy * dy) / distance,
                               tangentialSpeed=(-vx * dy + vy * dx) / distance,
                               meanSpeed=math.hypot(vx, vy))
            row["releasedMissiles"] = [e["handle"] for e in frame["entities"]
                                      if e.get("projectile", {}).get("type") == 2
                                      and e.get("petalOwner") == handle
                                      and e.get("updates", {}).get("44") == 0]
            for video in metadata["videos"].values():
                if video["wallTimeMs"] <= frame["wallTimeMs"] <= video["stoppedAt"]:
                    row.update(video=video["file"],
                               videoWallOffsetSeconds=(frame["wallTimeMs"] - video["wallTimeMs"]) / 1000)
                    break
            rows.append(row)
            previous = frame, entity
        result.append(dict(name=name, owner=handle, samples=rows))
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    recording = ROOT / "data/local/recording/Garden-SuperHornet/events.ndjson"
    report = dict(
        schema="world.garden-superhornet-hornet-audit/1", clientBuild=DEC04.build_hash,
        recording="Garden-SuperHornet", eventsSha256=hashlib.sha256(recording.read_bytes()).hexdigest(),
        method=["Frozen codec, checked full schemas and established-handle sparse updates.",
                "One connection (page:16590.32), server field85 milliseconds, living ordinary Hornets.",
                "Radial speed is positive toward the followed flower; release is explicit field44=0."],
        limitations=["The followed flower is an inferred target, not a server target-handle field.",
                     "Bounded examples establish no fast radial retreat, not an exact global stand-off threshold.",
                     "Some near-target windows have about 50 units/s tangential motion; this is not radial retreat.",
                     "Video wall offsets locate received frames; network/render latency is not removed.",
                     "Super+ Hornet special attacks are outside this calibration."],
        cases=audit(extract("Garden-SuperHornet", "page:16590.32")))
    text = json.dumps(report, indent=2) + "\n"
    if args.output:
        args.output.write_text(text)
    else:
        print(text, end="")


if __name__ == "__main__":
    main()
