#!/usr/bin/env python3
"""Compile the frozen embedded World maps without changing the source assets.

The generic Tiled importer owns GID/shape/dependency validation. This module
adds the frozen build's typed objects, route evidence and runtime projection.
"""

import argparse
from collections import Counter
import importlib.util
import json
import math
from pathlib import Path
import re
import sys


HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
SPEC = importlib.util.spec_from_file_location("world_tiled_geometry", HERE / "import.py")
TILED = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(TILED)
ENABLED = {"training_grounds", "garden", "desert", "ocean", "jungle", "ant_hell",
           "sewers", "factory", "crystal_room", "hel"}
DYNAMIC = {"pyramid", "br/pyramid"}
ENABLED_DYNAMIC = {"pyramid"}
RARITIES = ["common", "unusual", "rare", "epic", "legendary", "mythic", "ultra",
            "super", "eternal", "unique"]
KNOWN_OBJECTS = {"", "rect", "collision", "shortcut", "spawn_mobs", "checkpoint", "warp",
                 "warp_destination", "respawn_area", "disable_petals", "rift_location",
                 "spawn_drops", "override_overlay", "dev_flower"}
KNOWN_PROPERTIES = {
    "spawn_mobs": {"mobs", "density", "difficulty", "max_rarity", "force_rarity", "team",
                   "extra_spawn_delay"},
    "checkpoint": {"level"}, "warp": {"map", "warp_point", "sub_area"},
    "warp_destination": set(), "respawn_area": {"faction"}, "shortcut": set(),
    "disable_petals": set(), "rift_location": set(),
    "spawn_drops": {"type", "density", "max_interval", "min_interval", "once"},
    "override_overlay": {"overlay"},
}
NUMBER = re.compile(r"[+-]?(?:\d+(?:\.\d*)?|\.\d+)(?:[eE][+-]?\d+)?\Z")


def props(value):
    return {p["name"]: p["value"] for p in value.get("properties", [])}


def numeric(value, label, default=None):
    if value is None:
        if default is None:
            raise ValueError(f"{label}: missing numeric field")
        return default
    if isinstance(value, str):
        value = value.strip()
        if not NUMBER.fullmatch(value):
            raise ValueError(f"{label}: invalid numeric string {value!r}")
        value = float(value)
    return TILED.number(value, label)


def rarity(value, label):
    if value is None:
        return None
    if isinstance(value, str) and value in RARITIES:
        return RARITIES.index(value)
    value = numeric(value, label)
    if value != int(value) or not 0 <= value < len(RARITIES):
        raise ValueError(f"{label}: rarity must be a slot 0..9 or a current rarity sid")
    return int(value)


def polygon(shape):
    kind = shape["kind"]
    if kind == "ellipse":
        # A circumscribed polygon prevents missed collisions. The exact ellipse
        # remains in objects/shape; this approximation is an engineering choice.
        c, u, v = shape["center"], shape["u"], shape["v"]
        scale = 1 / math.cos(math.pi / 64)
        return [[c[i] + scale * (u[i] * math.cos(a * math.tau / 64) +
                                v[i] * math.sin(a * math.tau / 64)) for i in range(2)]
                for a in range(64)]
    if kind == "tile":
        return shape["corners"]
    return shape.get("points", [])


def shape_bounds(shape):
    points = polygon(shape)
    if not points:
        raise ValueError("shape has no points")
    xs, ys = zip(*points)
    return {"minX": min(xs), "minY": min(ys), "maxX": max(xs), "maxY": max(ys)}


def runtime_object(map_id, layer, obj):
    shape = obj["geometry"]
    bounds = shape_bounds(shape)
    result = {"id": f"{map_id}/{layer['id']}/{obj['id']}", "objectId": obj["id"],
              "layerId": layer["id"], "name": obj.get("name", ""),
              "type": obj["objectType"], "shape": shape,
              "properties": obj.get("properties", []), "bounds": bounds,
              "x": bounds["minX"], "y": bounds["minY"],
              "width": bounds["maxX"] - bounds["minX"],
              "height": bounds["maxY"] - bounds["minY"],
              "center": [(bounds["minX"] + bounds["maxX"]) / 2,
                         (bounds["minY"] + bounds["maxY"]) / 2],
              "points": polygon(shape),
              "visible": obj.get("visible", True) and layer["effective"]["visible"],
              "raw": {k: v for k, v in obj.items() if k != "geometry"}}
    p = props(obj)
    label = result["id"]
    if result["type"] == "spawn_mobs":
        if not isinstance(p.get("mobs"), str) or not p["mobs"].strip():
            raise ValueError(f"{label}.mobs: expected a nonempty string")
        result.update(mobs=p["mobs"], point=shape["kind"] == "point",
                      density=numeric(p.get("density"), label + ".density", 1),
                      difficulty=numeric(p.get("difficulty"), label + ".difficulty", 0),
                      team=numeric(p.get("team"), label + ".team", 0),
                      extraSpawnDelay=numeric(p.get("extra_spawn_delay"),
                                              label + ".extra_spawn_delay", 0),
                      maxRarity=rarity(p.get("max_rarity"), label + ".max_rarity"),
                      forceRarity=rarity(p.get("force_rarity"), label + ".force_rarity"))
        # Keep the recording-calibrated ordinary Factory pool across rebuilds.
        # Original properties/raw remain intact for source provenance.
        # See docs/protocol/desert-factory-spawn-calibration.md.
        if map_id == "factory" and p["mobs"] == \
                "mecha_flower:1;wasp_mecha:4;spider_mecha:4;crab_mecha:2;barrel:0.2;":
            result["mobs"] = "factory"
        if result["density"] < 0 or result["extraSpawnDelay"] < 0:
            raise ValueError(f"{label}: negative density or spawn delay")
        if result["team"] != int(result["team"]):
            raise ValueError(f"{label}.team: expected an integer")
        result["team"] = int(result["team"])
    elif result["type"] == "checkpoint":
        result["level"] = numeric(p.get("level"), label + ".level", 1)
        if result["level"] < 0 or result["level"] != int(result["level"]):
            raise ValueError(f"{label}.level: expected a nonnegative integer")
    elif result["type"] in {"warp", "warp_destination"}:
        result.update(kind=result["type"], map=p.get("map"), warpPoint=p.get("warp_point"))
        if result["type"] == "warp" and (not isinstance(result["map"], str) or
                                           not isinstance(result["warpPoint"], str)):
            raise ValueError(f"{label}: warp requires map and warp_point strings")
        # Warp points use the object origin, including the accumulated layer offset.
        result["x"], result["y"] = shape.get("points", [result["center"]])[0]
    return result


def compile_runtime(map_id, result, compiler, source_path):
    objects, collision, layers, unknowns = [], [], [], []
    tile_definitions = {t["firstgid"]: t["definition"] for t in result["tilesets"]}
    tile_properties = {(first, t["id"]): props(t)
                       for first, definition in tile_definitions.items()
                       for t in definition.get("tiles", [])}

    def visit(entries, parent_id=None, parent_collisions=True):
        for layer in entries:
            properties = props(layer)
            metadata = {k: v for k, v in layer.items() if k not in {"cells", "objects", "layers"}}
            metadata["parentId"] = parent_id
            solid = parent_collisions and properties.get("collisions", True) is not False
            if "cells" in layer:
                metadata["cells"] = []
                for block in layer["cells"]:
                    cells = []
                    for cell in block["nonempty"]:
                        flags = cell["flags"]
                        gid = cell["gid"] | (int(flags["horizontal"]) << 31) | \
                              (int(flags["vertical"]) << 30) | (int(flags["diagonal"]) << 29) | \
                              (int(flags["hex120"]) << 28)
                        cells.append([cell["x"], cell["y"], gid])
                        if not solid or \
                                tile_properties[(cell["firstgid"], cell["localId"])].get("covers_everything") is True:
                            continue
                        for shape in cell["tileCollision"]:
                            points = polygon(shape)
                            if len(points) >= 3:
                                collision.append(points)
                            elif points:
                                unknowns.append({"map": map_id, "layerId": layer["id"],
                                                 "tile": [cell["x"], cell["y"]],
                                                 "uncompiledCollisionShape": shape["kind"]})
                    metadata["cells"].append({k: v for k, v in block.items() if k != "nonempty"} |
                                             {"nonempty": cells})
            layers.append(metadata)
            for obj in layer.get("objects", []):
                typed = runtime_object(map_id, layer, obj)
                objects.append(typed)
                if typed["type"] not in KNOWN_OBJECTS:
                    unknowns.append({"id": typed["id"], "unknownObjectType": typed["type"]})
                for p in typed["properties"]:
                    if p["name"] not in KNOWN_PROPERTIES.get(typed["type"], set()):
                        unknowns.append({"id": typed["id"], "unknownProperty": p["name"],
                                         "type": p["type"], "value": p["value"]})
                if typed["type"] == "collision" or layer.get("name") in {"collision", "collisions"}:
                    if len(typed["points"]) >= 3:
                        collision.append(typed["points"])
            visit(layer.get("layers", []), layer["id"], solid)

    visit(result["layers"])
    groups = {kind: [o for o in objects if o["type"] == kind] for kind in KNOWN_OBJECTS}
    respawns = groups["respawn_area"]
    warps = groups["warp"] + groups["warp_destination"]
    grid = result["metadata"]
    width, height = grid["width"] * grid["tilewidth"], grid["height"] * grid["tileheight"]
    bounds = {"minX": 0, "minY": 0, "maxX": width, "maxY": height}
    spawn = respawns[0]["center"] if respawns else \
            [warps[0]["x"], warps[0]["y"]] if warps else [width / 2, height / 2]
    counts = Counter(o["type"] for o in objects)
    return {"schema": "world.compiled-map/1", "mapId": map_id,
            "source": {"path": source_path, "sha256": result["sourceSha256"],
                       "bytes": compiler.path.stat().st_size, "tiledVersion": result["tiledVersion"]},
            "grid": {"width": grid["width"], "height": grid["height"],
                     "tileWidth": grid["tilewidth"], "tileHeight": grid["tileheight"]},
            "bounds": bounds, "playableRegion": bounds, "spawn": spawn,
            "properties": grid.get("properties", []), "layers": layers, "objects": objects,
            "collision": collision, "spawnAreas": groups["spawn_mobs"],
            "checkpoints": groups["checkpoint"], "warps": warps, "respawnAreas": respawns,
            "shortcuts": groups["shortcut"], "disablePetals": groups["disable_petals"],
            "riftLocations": groups["rift_location"],
            "dependencies": result["dependencies"], "unknowns": unknowns,
            "stats": {"objects": len(objects), "objectTypes": dict(counts),
                      "collisionPolygons": len(collision), "spawnAreas": len(groups["spawn_mobs"]),
                      "checkpoints": len(groups["checkpoint"]), "warps": len(warps)},
            "evidenceBoundary": {"geometry": "frozen TMJ/TSJ transforms",
                                 "coversEverything": "covers_everything tiles do not add collision",
                                 "ellipseCollision": "LOCAL-CHOICE circumscribed 64-gon",
                                 "missingSpawnProperties": "LOCAL-CHOICE density=1,difficulty=0,team=0,delay=0",
                                 "spawnFallback": "LOCAL-CHOICE respawn,warp,center; runtime validates collision"}}


def verify_identity(embedded, manifest, paths):
    expected = {p["path"]: p for p in manifest["files"]}
    for name in paths:
        data = (embedded / name).read_bytes()
        entry = expected.get(name)
        if entry is None or entry["sha256"] != TILED.sha(data) or entry["bytes"] != len(data):
            raise ValueError(f"{name}: frozen embedded identity mismatch")


def compile_snapshot(snapshot, output, overlays=None):
    snapshot, output = snapshot.resolve(), output.resolve()
    embedded = snapshot / "embedded"
    if not embedded.is_dir() or output.is_relative_to(snapshot):
        raise ValueError("expected a frozen snapshot and output outside it")
    output.mkdir(parents=True, exist_ok=True)
    manifest_path = snapshot / "analysis" / "embedded-files.json"
    manifest = json.loads(manifest_path.read_bytes())
    config_path = embedded / "m28n.json"
    names_path = embedded / "i18n/en_US/maps.txt"
    verify_identity(embedded, manifest, ["m28n.json", "i18n/en_US/maps.txt"])
    matrix = json.loads(config_path.read_bytes())["matrix"]
    route_groups = {}
    for route in matrix:
        for name in route["tags"]["dungeon"].split(","):
            route_groups[name] = route["id"]
    names = {line.split("/Name=", 1)[0][5:] for line in names_path.read_text().splitlines()
             if line.startswith("Maps/") and "/Name=" in line}
    source_label = snapshot.name
    results, entries, errors, pending = {}, [], [], []
    for path in sorted((embedded / "maps").rglob("*.tmj")):
        name = path.relative_to(embedded / "maps").with_suffix("").as_posix()
        try:
            compiler = TILED.MapCompiler(embedded, path)
            result = compiler.compile()
            verify_identity(embedded, manifest, [result["source"], *result["dependencies"]])
            compiled = compile_runtime(name, result, compiler,
                                       f"reference/{source_label}/embedded/{result['source']}")
            results[name] = compiled
            artifact = "world/" + name + ".compiled.json"
            data = TILED.encode(compiled)
            destination = output / artifact
            pending.append((destination, data))
            entries.append({"mapId": name, "source": compiled["source"]["path"],
                            "sourceSha256": result["sourceSha256"], "compiled": artifact,
                            "sha256": TILED.sha(data), "bytes": len(data),
                            "status": {"present": True, "routeConfigured": name in route_groups,
                                       "clientNamePresent": name in names, "liveObserved": False,
                                       "implemented": name in ENABLED},
                            "enabled": name in ENABLED, "routeGroup": route_groups.get(name),
                            "counts": compiled["stats"], "dependencies": result["dependencies"],
                            "unknowns": compiled["unknowns"]})
        except (OSError, KeyError, TypeError, ValueError, OverflowError) as error:
            errors.append({"map": name, "error": str(error)})
    graph = []
    for name, compiled in results.items():
        for warp in compiled["warps"]:
            if warp["kind"] != "warp":
                continue
            target = warp["map"]
            matches = [candidate for candidate in results.get(target, {}).get("warps", [])
                       if candidate["name"] == warp["warpPoint"]]
            edge = {"sourceMap": name, "sourceId": warp["objectId"],
                    "sourceObjectId": warp["id"], "sourceName": warp["name"],
                    "targetMap": target, "targetName": warp["warpPoint"],
                    "targetId": matches[0]["objectId"] if len(matches) == 1 else None,
                    "enabled": name in ENABLED and target in ENABLED | ENABLED_DYNAMIC}
            if target in DYNAMIC:
                edge["status"] = ("runtime-generated" if target in ENABLED_DYNAMIC
                                  else "dynamic-map-unresolved")
            elif len(matches) != 1:
                edge["status"] = "unresolved"
                errors.append({"map": name, "id": warp["id"],
                               "error": f"warp target {target}/{warp['warpPoint']} has {len(matches)} matches"})
            else:
                edge["status"] = "resolved"
            graph.append(edge)
    unresolved = [{"mapId": name, "status": ("runtime-generated" if name in ENABLED_DYNAMIC
                                            else "dynamic-map-unresolved"),
                   "routeGroup": route_groups.get(name),
                   "present": False, "routeConfigured": name in route_groups,
                   "clientNamePresent": name in names, "liveObserved": False,
                   "implemented": name in ENABLED_DYNAMIC, "enabled": name in ENABLED_DYNAMIC}
                  for name in sorted(DYNAMIC)]
    index = {"schema": "world.map-index/1", "snapshot": source_label,
             "wasmSha256": manifest["wasmSha256"],
             "embeddedManifestSha256": TILED.sha(manifest_path.read_bytes()),
             "converter": {"id": "world-tiled", "version": 1,
                           "sha256": TILED.sha(Path(__file__).read_bytes()),
                           "geometrySha256": TILED.sha((HERE / "import.py").read_bytes())},
             "routes": matrix, "maps": entries, "staticWarps": graph,
             "dynamicMaps": unresolved, "enabledMaps": sorted(ENABLED | ENABLED_DYNAMIC),
             "evidenceBoundary": "route/name presence is static evidence; liveObserved excludes local fixtures"}
    if len(entries) != 29 or not ENABLED.issubset(results):
        errors.append({"map": None, "error": "frozen snapshot requires all 29 maps and enabled inputs"})
    TILED.publish(output / "report.json", TILED.encode({**index, "errors": errors}))
    if errors:
        raise ValueError(f"{len(errors)} map errors; see {output / 'report.json'}")
    # Do not mutate any published runtime artifact until every map, original
    # dependency and directed reference has passed validation.
    for destination, data in pending:
        destination.parent.mkdir(parents=True, exist_ok=True)
        TILED.publish(destination, data)
    TILED.publish(output / "index.json", TILED.encode(index))
    if overlays:
        overlays.mkdir(parents=True, exist_ok=True)
        for name in sorted(ENABLED):
            compiled = results[name]
            box = compiled["bounds"]
            polygons = "\n".join('<polygon points="' + " ".join(f"{x},{y}" for x, y in p) + '"/>'
                                 for p in compiled["collision"])
            circles = "\n".join(f'<circle cx="{w["x"]}" cy="{w["y"]}" r="100"/>'
                                for w in compiled["warps"])
            svg = f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {box["maxX"]} {box["maxY"]}"><g fill="#d44" fill-opacity=".45">{polygons}</g><g fill="#46f">{circles}</g></svg>\n'
            (overlays / (name + ".svg")).write_text(svg)
    return index


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    selected_build = json.loads((ROOT / "data/client.json").read_text())["build"]
    parser.add_argument("snapshot", type=Path, nargs="?",
                        default=ROOT / "reference" / selected_build[:8])
    parser.add_argument("output", type=Path, nargs="?", default=ROOT / "data/maps")
    parser.add_argument("--overlays", type=Path)
    args = parser.parse_args()
    try:
        index = compile_snapshot(args.snapshot, args.output, args.overlays)
    except (OSError, ValueError, KeyError, TypeError) as error:
        print(error, file=sys.stderr)
        return 1
    print(f"{len(index['maps'])} maps; {len(index['staticWarps'])} directed warps; "
          f"{len(index['enabledMaps'])} maps enabled")
    return 0


if __name__ == "__main__":
    sys.exit(main())
