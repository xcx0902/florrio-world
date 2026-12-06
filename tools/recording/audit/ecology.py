#!/usr/bin/env python3
"""Reproduce local Garden/Jungle encounter weights and partial density censuses.

Uses the existing frozen recording readers. No packet bodies or credentials
are written. First sight is an encounter, not a proven natural spawn event.
"""

import argparse
from collections import Counter, defaultdict
import json
import math
from pathlib import Path
import struct
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))

from tools.recording.analyze import read_events
from tools.recording.audit.support import checked_frames as decoded_frames
from tools.recording.entities import scan_records, sparse_record
from tools.recording.protocol import DecodeError
from tools.recording.audit.scene import file_sha256, records
from tools.recording.versions import BUILD_2026_12_04, LEGACY_BUILD, NOV30, DEC04, get_version


SOURCES = (
    ('Garden', LEGACY_BUILD, 'page:64574.61'),
    ('Jungle', BUILD_2026_12_04, 'page:36285.36'),
)
BODY_TYPES = frozenset((13, 15, 17, 35, 60))
MAP_OBJECT_TYPES = frozenset((57,))
WINDOW_RADIUS = 1000


def contains(points, x, y):
    result = False
    for a, b in zip(points, points[1:] + points[:1]):
        if ((a[1] > y) != (b[1] > y) and
                x < (b[0] - a[0]) * (y - a[1]) / (b[1] - a[1]) + a[0]):
            result = not result
    return result


def is_sparse(header, spec):
    flags = header ^ spec.header_xor
    extended = spec.extended_header_flag
    return not flags & ~(spec.arriving_flag | spec.skip_components_flag |
                         spec.component_bitmask_flag | extended)


def observe_sparse(data, start, spec, state, camera, visited):
    """Walk known boundaries, or an exact previously identified mob handle.

    Known coordinate prefixes remain useful when a later field is unknown,
    just as in petal_motion. Unknown lengths never advance the walk.
    """
    position = start
    while position + 5 <= len(data) and position not in visited:
        visited.add(position)
        if not struct.unpack_from('<I', data, position)[0] or not is_sparse(data[position + 4], spec):
            break
        try:
            row = sparse_record(data, position, build=spec)
        except DecodeError:
            break
        fields = row['fields']
        camera_fields = {str(spec.entity_fields['camera_' + axis][0]): axis for axis in ('x', 'y')}
        coordinates = {str(spec.entity_fields['position_' + axis][0]): axis for axis in ('x', 'y')}
        # Camera fields are used only along a known sequential path. Exact
        # handle searches below are restricted to already identified mob types.
        for key, axis in camera_fields.items():
            if key in fields:
                camera[axis] = fields[key]
        if row['handle'] in state:
            for key, axis in coordinates.items():
                if key in fields:
                    state[row['handle']][axis] = fields[key]
        if 'error' in row:
            break
        position = row['endOffset']


def summarize_census(samples):
    if not samples:
        return dict(samples=0)
    counts = sorted(sample['heads'] for sample in samples)
    mean = sum(counts) / len(counts)
    exposure = sum(sample['mapDensity'] * math.pi * WINDOW_RADIUS ** 2 for sample in samples)
    return dict(
        samples=len(samples), meanHeads=mean,
        headCountPercentiles={str(p): counts[int((len(counts) - 1) * p / 100)]
                              for p in (10, 50, 90)},
        headsPerMillionSquareUnits=mean / (math.pi * WINDOW_RADIUS ** 2) * 1e6,
        fittedAreaPerHeadAtMapDensityOne=exposure / sum(counts) if sum(counts) else None)


def audit(name, build, connection, catalog):
    biome = name.lower()
    path = ROOT / 'data/local/recording' / name
    map_path = ROOT / f'data/maps/world/{biome}.compiled.json'
    areas = json.loads(map_path.read_text())['spawnAreas']
    polygons = [(area, area['points']) for area in areas if len(area['points']) >= 3]
    pure = [(area, points) for area, points in polygons if area['mobs'] == biome]
    spec = get_version(build)
    if spec not in (NOV30, DEC04):
        raise DecodeError(f'ecology census full schemas are not verified for {spec.snapshot_date}')
    state, camera, first = {}, {}, {}
    epoch = None
    snapshots = 0
    diagnostics = Counter()
    samples = []
    zone_samples = defaultdict(list)
    for frame in decoded_frames(read_events(path), build=build, supported=(NOV30, DEC04)):
        if frame.get('connection') != connection:
            continue
        if frame.get('error'):
            diagnostics[frame['error']] += 1
        if 'world' not in frame:
            continue
        snapshots += 1
        world = frame['world']
        if epoch != world['epoch']:
            state, camera = {}, {}
            epoch = world['epoch']
        for handle in world['deleted']:
            state.pop(handle, None)
        data = frame['logical'][:world['entityEndOffset']]
        full = (list(records(frame)) if build == LEGACY_BUILD else
                scan_records(frame['logical'], build=build)[1])
        starts = {world['entityOffset']}
        for row in full:
            if 'endOffset' in row:
                starts.add(row['endOffset'])
            mob = ({'type': row['type'], 'rarity': row['rarity']} if row.get('kind') == 'mob'
                   else row.get('mob'))
            if not mob or not mob['type']:
                continue
            observed = dict(type=mob['type'], rarity=mob['rarity'], x=row['x'], y=row['y'])
            state[row['handle']] = observed.copy()
            first.setdefault((epoch, row['handle']), dict(
                sequence=frame['sequence'], epoch=epoch, handle=row['handle'], **observed))
        visited = set()
        for start in sorted(starts):
            observe_sparse(data, start, spec, state, camera, visited)
        # Unknown full layouts may interrupt a path. Resume coordinate-prefix
        # observation only at exact handles established by a checked mob full.
        for handle in state:
            needle = handle.to_bytes(4, 'little')
            offset = data.find(needle, world['entityOffset'])
            while offset >= 0:
                observe_sparse(data, offset, spec, state, camera, visited)
                offset = data.find(needle, offset + 4)
        if set(camera) != {'x', 'y'}:
            continue
        x, y = camera['x'], camera['y']
        ring = [(x, y)] + [(x + WINDOW_RADIUS * math.cos(i * math.tau / 16),
                           y + WINDOW_RADIUS * math.sin(i * math.tau / 16)) for i in range(16)]
        zone = next((area for area, points in pure
                     if all(contains(points, px, py) for px, py in ring)), None)
        if not zone:
            continue
        heads = sum(row['type'] not in BODY_TYPES | MAP_OBJECT_TYPES and
                    math.hypot(row['x'] - x, row['y'] - y) < WINDOW_RADIUS
                    for row in state.values())
        sample = dict(sequence=frame['sequence'], epoch=epoch, tick=world['tick'],
                      camera=[x, y], zone=zone['id'], mapDensity=zone['density'], heads=heads)
        samples.append(sample)
        zone_samples[zone['id']].append(sample)
    inventory, pool_inventory = Counter(), Counter()
    witnesses = {}
    for row in first.values():
        sid = catalog.get(row['type'], f"map-object-{row['type']}")
        inventory[sid] += 1
        witnesses.setdefault(sid, row)
        matched = [area for area, points in polygons if contains(points, row['x'], row['y'])]
        if matched and all(area['mobs'] == biome for area in matched):
            pool_inventory[sid] += 1
    return dict(
        recording=str(path.relative_to(ROOT)), clientBuild=build, mainConnection=connection,
        eventsSha256=file_sha256(path / 'events.ndjson'), mapSha256=file_sha256(map_path),
        worldSnapshots=snapshots, diagnostics=dict(diagnostics),
        uniqueEpochHandleInventory=dict(sorted(inventory.items())),
        firstSightInUnmodifiedPoolAreas=dict(sorted(pool_inventory.items())),
        firstFullWitnesses=witnesses,
        densityCensus=summarize_census(samples),
        densityByZone={zone: summarize_census(rows) for zone, rows in sorted(zone_samples.items())},
        censusWitnesses=samples[::max(1, len(samples) // 3)][:3])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    raw = json.loads((ROOT / 'data/catalog/catalog.json').read_text())
    catalog = {row['id']: row['sid'] for row in raw['mobs']}
    report = dict(
        schema='world.recorded-ecology-calibration/1',
        method=[
            'Frozen per-build transport and entity readers; one explicitly selected physical connection per recording.',
            'Distinct (epoch, handle) first full observations; bodies are inventoried separately from heads.',
            'Pool fitting uses first positions inside pure pool polygons, excluding explicit-species zones.',
            'Partial active census applies deletions, checked mob full records and known sparse coordinate prefixes.',
            'Radius-1000 camera windows require their centre and 16 circumference samples inside one pure pool polygon.',
            'Map objects and body segments are excluded from density counts; no authentication or packet payload is retained.'
        ], limitations=[
            'Encounters are affected by movement, combat, summons, visibility and unknown record layouts; they are not official spawn probabilities.',
            'Density is a partial census and a local rounded fit, not an exact complete replay or proof of absence.',
            'Circumference sampling approximates containment; collision holes are not subtracted from the sampled polygon area.',
            'Adjacent frames are correlated; sample counts are coverage, not independent statistical trials.',
            'Periodic Magic Firefly observations must not be fitted as independent ordinary-pool spawns.'
        ], recordings=[audit(*source, catalog) for source in SOURCES])
    args.output.write_text(json.dumps(report, indent=2) + '\n')


if __name__ == '__main__':
    main()
