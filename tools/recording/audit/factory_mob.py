"""Measure Factory entities from sanitized, explicit-build recording observations."""

import argparse
from array import array
from bisect import bisect_left, bisect_right
from collections import Counter, defaultdict
import json
import math
from pathlib import Path
import pickle


ROOT = Path(__file__).resolve().parents[3]
FACTORY = {70: 'Mecha Flower', 71: 'Mecha Wasp', 72: 'Mecha Spider',
           74: 'Mecha Crab', 75: 'Assembler', 76: 'Barrel'}
STRIDE = 15
TICK, X, Y, ANGLE, HEALTH, STATE, RADIUS, ATTACHED, OWNER, FULL, SEQ, OFFSET, FLAGS, EFFECT, EXPLICIT = range(STRIDE)
TRACK_FIELDS = {
    'x', 'y', 'position_x', 'position_y', 'angle', 'health', 'mob_state', 'radius',
    'attached_source', 'petal_owner', 'mob_flags', 'effect_flags', 'parent',
}


def distribution(values):
    values = sorted(value for value in values if math.isfinite(value))
    if not values:
        return {'samples': 0}
    return dict(samples=len(values), minimum=values[0], maximum=values[-1],
                percentiles={str(p): values[int((len(values) - 1) * p / 100)]
                             for p in (10, 25, 50, 75, 90, 99)})


def identity(row):
    return row['group'], row['epoch'], row['handle']


def provenance(row):
    return {name: row[name] for name in (
        'group', 'epoch', 'tick', 'sequence', 'connection', 'relativeMs', 'offset',
        'endOffset', 'boundary') if name in row}


def valid_full(row):
    fields = row.get('namedFields', {})
    descriptor = row.get('mob') or row.get('petal')
    if descriptor and (not 0 <= descriptor['rarity'] <= 9 or
                       not 0 <= descriptor['type'] <= 255):
        return False
    return all(math.isfinite(fields.get(name, 0)) for name in ('x', 'y', 'radius')) and (
        0 <= fields.get('radius', 0) < 100000)


def extract(path):
    """Merge absolute fields by shard/epoch/tick, never by socket arrival time."""
    meta, clocks, refs, players, census = {}, {}, {}, set(), {}
    full_rows, rejected, views = 0, 0, []
    for line in path.open():
        row = json.loads(line)
        key = identity(row)
        n = row.get('namedFields', {})
        if row['handle'] == 32776 and 'monotonic_milliseconds' in n:
            clock_key = key[:2] + (row['tick'],)
            clocks[clock_key] = n['monotonic_milliseconds'] / 1000
            refs[clock_key] = provenance(row)
        if 'equipment' in n:
            players.add(key)
        if 'view_follow' in n:
            views.append(provenance(row) | {'follow': n['view_follow']})
            if n['view_follow']:
                players.add(key[:2] + (n['view_follow'],))
        if 'componentMask' not in row:
            continue
        full_rows += 1
        if not valid_full(row):
            rejected += 1
            continue
        mob = row.get('mob')
        if mob:
            group = row['group'], mob['type'], mob['rarity']
            count = census.setdefault(group, dict(handles=set(), radii=set(), layers=set()))
            count['handles'].add(key)
            count['radii'].add(row['radius'])
            count['layers'].add(n.get('render_layer'))
        if (mob or 'projectile_type' in n or 'web_flags' in n
                or row.get('petal', {}).get('type') == 98):
            if key not in meta:
                meta[key] = row
            meta[key]['lastSeenFullTick'] = max(row['tick'], meta[key].get('lastSeenFullTick', 0))
    relevant = set(meta) | players
    updates = defaultdict(list)
    for line in path.open():
        row = json.loads(line)
        key = identity(row)
        if key not in relevant or ('componentMask' in row and not valid_full(row)):
            continue
        fields = {name: value for name, value in row.get('namedFields', {}).items()
                  if name in TRACK_FIELDS}
        if not fields:
            continue
        fields.update({'position_x': fields.pop('x')} if 'x' in fields else {})
        fields.update({'position_y': fields.pop('y')} if 'y' in fields else {})
        updates[key].append((row['tick'], row['sequence'], row['offset'],
                             'componentMask' in row, fields))
    tracks = {}
    for key, rows in updates.items():
        state = dict(position_x=math.nan, position_y=math.nan, angle=0, health=255,
                     mob_state=0, radius=0, attached_source=0, petal_owner=0,
                     full=-1000000, mob_flags=0, effect_flags=0)
        track = array('d')
        for tick, sequence, offset, full, n in sorted(rows):
            state.update(n)
            if full:
                state['full'] = tick
            if not math.isfinite(state['position_x'] + state['position_y']):
                continue
            values = (tick, state['position_x'], state['position_y'], state['angle'],
                      state['health'], state['mob_state'], state['radius'],
                      state['attached_source'], state['petal_owner'], state['full'],
                      sequence, offset, state['mob_flags'], state['effect_flags'],
                      int('position_x' in n or 'position_y' in n))
            if track and track[-STRIDE] == tick:
                track[-STRIDE:] = array('d', values)
            else:
                track.extend(values)
        tracks[key] = track
    return dict(meta=meta, clocks=clocks, refs=refs, tracks=tracks, players=players,
                census=census, views=views, fullRows=full_rows, rejectedFullRows=rejected)


def samples(track):
    for offset in range(0, len(track), STRIDE):
        yield track[offset:offset + STRIDE]


def velocities(data):
    result = defaultdict(list)
    for key, track in data['tracks'].items():
        mob = data['meta'].get(key, {}).get('mob')
        if not mob:
            continue
        previous = None
        for row in samples(track):
            if previous is not None:
                t0 = data['clocks'].get(key[:2] + (int(previous[TICK]),))
                t1 = data['clocks'].get(key[:2] + (int(row[TICK]),))
                if (t0 is not None and t1 is not None and row[TICK] == previous[TICK] + 1
                        and .005 <= t1 - t0 <= .1 and row[FULL] == previous[FULL]
                        and row[STATE] == previous[STATE] and row[HEALTH] > 0
                        and row[EXPLICIT] and previous[EXPLICIT]):
                    speed = math.hypot(row[X] - previous[X], row[Y] - previous[Y]) / (t1 - t0)
                    if speed < 10000:
                        result[key].append(dict(
                            tick=int(row[TICK]), speed=speed, state=int(row[STATE]),
                            health=row[HEALTH], fullTick=int(row[FULL]),
                            sequence=int(row[SEQ]), offset=int(row[OFFSET]),
                            vx=(row[X] - previous[X]) / (t1 - t0),
                            vy=(row[Y] - previous[Y]) / (t1 - t0),
                            omega=((row[ANGLE] - previous[ANGLE] + 32768) % 65536 - 32768)
                            * math.tau / 65536 / (t1 - t0)))
            previous = row
    return result


def reference(data, key, row):
    return dict(group=key[0], epoch=key[1], handle=key[2], tick=int(row[TICK]),
                sequence=int(row[SEQ]), offset=int(row[OFFSET]),
                serverTime=data['clocks'].get(key[:2] + (int(row[TICK]),)))


def attack_observations(data):
    launches, mounts, web_births = defaultdict(list), [], defaultdict(list)
    web_lifetimes, web_radii, barrel_openings = [], [], []
    web_owner_states, web_owner_ages, owner_tracks = Counter(), [], {}
    stationary = defaultdict(list)
    for key, meta in data['meta'].items():
        fields = meta['namedFields']
        rows = list(samples(data['tracks'].get(key, ())))
        mob = meta.get('mob', {})
        if mob.get('type') in (75, 76) and rows:
            stationary[mob['type']].append(max(
                math.hypot(row[X] - rows[0][X], row[Y] - rows[0][Y]) for row in rows))
        if mob.get('type') == 76:
            for a, b in zip(rows, rows[1:]):
                if not int(a[FLAGS]) & 2 and int(b[FLAGS]) & 2:
                    barrel_openings.append(reference(data, key, b) | dict(
                        rarity=mob['rarity'], firstObservedDamage=a[HEALTH] == 255 > b[HEALTH],
                        effectFlags=int(b[EFFECT])))
        if fields.get('projectile_type') == 11:
            for a, b in zip(rows, rows[1:]):
                if a[ATTACHED] and not b[ATTACHED]:
                    source = key[:2] + (int(a[ATTACHED]),)
                    owner = data['meta'].get(source, {}).get('mob', {})
                    if owner.get('type') != 71:
                        continue
                    item = reference(data, key, b) | dict(
                        source=source[2], rarity=owner['rarity'])
                    if item['serverTime'] is not None:
                        launches[source].append(item)
                        t0 = data['clocks'].get(key[:2] + (int(rows[0][TICK]),))
                        if meta.get('flags', 0) & 1 and t0 is not None:
                            mounts.append(item | {'mountedSeconds': item['serverTime'] - t0})
        if fields.get('web_flags') == 2:
            source = key[:2] + (int(fields.get('petal_owner', 0)),)
            source_meta = data['meta'].get(source, {})
            source_mob = source_meta.get('mob', {})
            if source_mob.get('type') != 72:
                continue
            web_radii.append(dict(rarity=source_mob['rarity'], radius=meta['radius'],
                                  sourceRadius=source_meta['radius'],
                                  ratio=meta['radius'] / source_meta['radius']))
            if meta.get('flags', 0) & 1:
                born = data['clocks'].get(key[:2] + (meta['tick'],))
                if born is not None:
                    if source not in owner_tracks:
                        source_rows = list(samples(data['tracks'].get(source, ())))
                        owner_tracks[source] = ([r[TICK] for r in source_rows], source_rows)
                    ticks, source_rows = owner_tracks[source]
                    index = bisect_right(ticks, meta['tick']) - 1
                    if index >= 0:
                        web_owner_states[int(source_rows[index][STATE])] += 1
                        web_owner_ages.append(meta['tick'] - ticks[index])
                    web_births[source].append(dict(
                        time=born, tick=meta['tick'], handle=key[2],
                        rarity=source_mob['rarity'], reference=provenance(meta)))
                    dead = next((r for r in rows if r[HEALTH] == 0), None)
                    if dead is not None:
                        end = data['clocks'].get(key[:2] + (int(dead[TICK]),))
                        if end is not None and 9 < end - born < 11:
                            web_lifetimes.append(end - born)
    intervals, cadence = defaultdict(list), defaultdict(list)
    launch_examples = []
    for source, shots in launches.items():
        shots.sort(key=lambda row: row['serverTime'])
        for a, b in zip(shots, shots[1:]):
            delta = b['serverTime'] - a['serverTime']
            if .5 < delta < 10:
                intervals[b['rarity']].append(delta)
                if len(launch_examples) < 8:
                    launch_examples.append(dict(previous=a, current=b, seconds=delta))
    web_examples = []
    for source, births in web_births.items():
        births.sort(key=lambda row: row['time'])
        for a, b in zip(births, births[1:]):
            delta = b['time'] - a['time']
            if .3 < delta < 1.5:
                cadence[b['rarity']].append(delta)
                if len(web_examples) < 6:
                    web_examples.append(dict(source=source[2], previous=a, current=b, seconds=delta))
    return dict(
        mechaWasp=dict(
            nativeProjectileType=11, detachments=sum(map(len, launches.values())),
            releaseIntervals=[dict(rarity=r, **distribution(v)) for r, v in sorted(intervals.items())],
            freshMountToRelease=[dict(rarity=r, **distribution(
                x['mountedSeconds'] for x in mounts if x['rarity'] == r))
                for r in sorted({x['rarity'] for x in mounts})],
            examples=launch_examples,
            limitation='Intervals include visibility gaps and attack postponement; lower repeated-fire '
                       'cohorts, not all quantiles, inform cadence fits.'),
        mechaSpider=dict(
            nativeWebFlags=2,
            birthOwnerStates=dict(sorted(web_owner_states.items())),
            birthOwnerStateAgeTicks=distribution(web_owner_ages),
            birthIntervals=[dict(rarity=r, **distribution(v)) for r, v in sorted(cadence.items())],
            liveSeconds=distribution(web_lifetimes),
            radiusRatios=distribution(row['ratio'] for row in web_radii),
            radii=sorted({(r['rarity'], r['radius'], r['sourceRadius']) for r in web_radii}),
            examples=web_examples,
            limitation='Births require the native arriving flag. Health-zero is the alive boundary; '
                       'later deletion/fading does not extend the lifetime.'),
        barrel=dict(openFlag=2, openings=barrel_openings,
                    limitation='First damaging hit is inferred from normalized health transitions; '
                               'no damage amount or poison radius is inferred.'),
        stationary=[dict(type=kind, maximumObservedTravel=distribution(values))
                    for kind, values in sorted(stationary.items())])


def aggro_observations(data):
    players = {key: {int(r[TICK]): r for r in samples(data['tracks'].get(key, ()))}
               for key in data['players']}
    result = defaultdict(list)
    for key, meta in data['meta'].items():
        mob = meta.get('mob', {})
        if mob.get('type') not in (70, 71, 72, 74):
            continue
        rows = list(samples(data['tracks'].get(key, ())))
        for a, b in zip(rows, rows[1:]):
            t, previous = int(b[TICK]), int(a[TICK])
            if (t != previous + 1 or int(a[STATE]) & 1 or not int(b[STATE]) & 1
                    or a[HEALTH] != 255 or b[HEALTH] != 255 or a[FULL] != b[FULL]
                    or t - b[FULL] > 300):
                continue
            candidates = []
            for player, history in players.items():
                if player[:2] != key[:2] or t not in history or previous not in history:
                    continue
                x, y = history[previous], history[t]
                if y[HEALTH] <= 0 or x[FULL] != y[FULL]:
                    continue
                before = math.hypot(a[X] - x[X], a[Y] - x[Y])
                after = math.hypot(b[X] - y[X], b[Y] - y[Y])
                if 0 < before - after < 80:
                    candidates.append((after, before, player[2]))
            if candidates:
                after, before, player = min(candidates)
                result[mob['type'], mob['rarity']].append(
                    reference(data, key, b) |
                    dict(before=before, after=after, followedPlayer=player))
    return dict(
        definition='Healthy 0-to-1 state changes on adjacent ticks with approaching followed-player '
                   'coordinates on both ticks; unchanged full-record epoch, last full within300 ticks.',
        candidates=[dict(type=kind, rarity=rarity, samples=len(rows),
                         upperCandidates=sorted(rows, key=lambda row: row['after'], reverse=True)[:8])
                    for (kind, rarity), rows in sorted(result.items())],
        limitation='These are candidate center-distance brackets, not identified target/range constants. '
                   'Other players, summons, non-Mecha mobs and partially recovered player positions '
                   'can explain outliers. The maximum or a percentile must not be used blindly.')


def cog_observations(data):
    owners = defaultdict(list)
    for key, meta in data['meta'].items():
        if meta.get('petal', {}).get('type') != 98:
            continue
        owner = key[:2] + (meta['namedFields'].get('petal_owner', 0),)
        if data['meta'].get(owner, {}).get('mob', {}).get('type') == 70:
            owners[owner].append(key)
    counts, ring_excess, intervals, steps = defaultdict(Counter), defaultdict(list), defaultdict(list), defaultdict(list)
    examples = []
    for owner, petals in owners.items():
        rarity = data['meta'][owner]['mob']['rarity']
        expected = min(10, 5 + rarity)
        snapshots = defaultdict(dict)
        for key in petals:
            for row in samples(data['tracks'].get(key, ())):
                if row[HEALTH] > 0 and row[EXPLICIT]:
                    snapshots[int(row[TICK])][key[2]] = row
        anchor = max(petals, key=lambda k: len(data['tracks'].get(k, ())))[2]
        run, runs = [], []
        for tick, points in sorted(snapshots.items()):
            counts[rarity][len(points)] += 1
            if len(points) != expected or anchor not in points:
                continue
            time = data['clocks'].get(owner[:2] + (tick,))
            if time is None:
                continue
            x = sum(r[X] for r in points.values()) / expected
            y = sum(r[Y] for r in points.values()) / expected
            radii = [math.hypot(r[X] - x, r[Y] - y) for r in points.values()]
            radius = sum(radii) / expected
            cv = math.sqrt(sum((r - radius) ** 2 for r in radii) / expected) / max(1, radius)
            if cv < .01:
                ring_excess[rarity].append(radius - data['meta'][owner]['radius'])
            point = points[anchor]
            phase = math.atan2(point[Y] - y, point[X] - x)
            if run and tick != run[-1][0] + 1:
                runs.append(run)
                run = []
            if run:
                phase = run[-1][2] + (phase - run[-1][2] + math.pi) % math.tau - math.pi
            run.append((tick, time, phase, point))
        runs.append(run)
        for run in runs:
            if len(run) < 45:
                continue
            rates = [(b[2] - a[2]) / (b[1] - a[1])
                     for a, b in zip(run, run[1:])]
            peaks = [i for i in range(1, len(rates) - 1)
                     if rates[i] > 3 and rates[i] > rates[i - 1] and rates[i] >= rates[i + 1]]
            chosen = []
            for i in sorted(peaks, key=lambda i: rates[i], reverse=True):
                if all(abs(i - j) >= 10 for j in chosen):
                    chosen.append(i)
            for i, j in zip(sorted(chosen), sorted(chosen)[1:]):
                delta = run[j][1] - run[i][1]
                if .5 < delta < 1:
                    intervals[rarity].append(delta)
                    steps[rarity].append(run[j][2] - run[i][2])
                    if len(examples) < 8:
                        examples.append(dict(source=owner[2], rarity=rarity,
                            previous=reference(data, owner[:2] + (anchor,), run[i][3]),
                            current=reference(data, owner[:2] + (anchor,), run[j][3]),
                            seconds=delta, radians=run[j][2] - run[i][2]))
    return dict(
        nativePetalType=98, linkedPetals=sum(map(len, owners.values())), linkedFlowers=len(owners),
        petalRadii=sorted({data['meta'][key]['radius'] for petals in owners.values() for key in petals}),
        simultaneousCounts=[dict(rarity=r, histogram=dict(sorted(v.items())))
                            for r, v in sorted(counts.items())],
        nearCircularRingRadiusMinusBody=[dict(rarity=r, **distribution(v))
                                        for r, v in sorted(ring_excess.items())],
        stepIntervals=[dict(rarity=r, **distribution(v)) for r, v in sorted(intervals.items())],
        stepAngles=[dict(rarity=r, **distribution(v)) for r, v in sorted(steps.items())],
        examples=examples,
        method='Complete live rings, centroid removes owner translation. RadiusCV<1% for geometry. '
               'Unwrapped anchor phase velocity local maxima >3 rad/s, ten-tick peak separation; '
               '0.5..1s consecutive peak intervals. No multiple ticks of one burst counted as steps.',
        limitation='bodyRadius+100, one-radian steps every0.8s are reconstruction fits. '
                   'The reused petal spring response is not independently recovered for Mecha Flower; '
                   'collisions, spring overshoot and incomplete rings broaden geometry.')


def geometry_observations(data, catalog):
    scales = (1, 1.2, 1.5, 1.9, 3, 5, 8)
    bases, examples = defaultdict(list), defaultdict(list)
    for key, meta in data['meta'].items():
        mob = meta.get('mob')
        if not mob or not 0 <= mob['rarity'] < len(scales):
            continue
        owned = bool(meta['namedFields'].get('mob_flags', 0) & 1)
        scale = scales[mob['rarity']]
        if owned:
            scale = scale ** (1 / 3)
        group = mob['type'], owned
        bases[group].append(meta['radius'] / scale)
        if len(examples[group]) < 4:
            examples[group].append(provenance(meta) | dict(
                handle=key[2], rarity=mob['rarity'], radius=meta['radius'],
                owner=meta['namedFields'].get('petal_owner')))
    return dict(
        method='First boundary-checked full per handle; divide wild radii by observed rarity '
               'scales1/1.2/1.5/1.9/3/5/8. Native owned flag1 uses the existing cube-root summon '
               'scale for a consistency check, not an independently recovered formula.',
        rows=[dict(type=kind, owned=owned,
                   normalizedBaseRadius=distribution(values),
                   catalogSimulation=catalog[kind]['simulation'],
                   examples=examples[kind, owned])
              for (kind, owned), values in sorted(bases.items())])


def dandelion_seed_observations(data):
    scales = (1, 1.2, 1.5, 1.9, 3, 5, 8)
    rows, owners, examples = defaultdict(list), defaultdict(set), defaultdict(list)
    for key, meta in data['meta'].items():
        fields = meta['namedFields']
        source = fields.get('attached_source', 0)
        source_meta = data['meta'].get(key[:2] + (source,), {})
        mob = source_meta.get('mob', {})
        if fields.get('projectile_type') != 1 or mob.get('type') != 36:
            continue
        rarity = mob['rarity']
        if not 0 <= rarity < len(scales):
            continue
        radius = fields['radius']
        distance = math.hypot(fields['x'], fields['y'])
        rows[rarity].append((radius / scales[rarity], distance / scales[rarity]))
        owners[rarity].add(source)
        if len(examples[rarity]) < 4:
            examples[rarity].append(provenance(meta) | dict(
                handle=key[2], source=source, sourceRadius=source_meta['radius'],
                radius=radius, attachmentDistance=distance))
    return dict(
        method='First boundary-checked attached full per seed handle with a matched type36 source. '
               'Divide seed geometry by wild rarity scale independently of the resized plant body.',
        rows=[dict(rarity=rarity, handles=len(values), sources=len(owners[rarity]),
                   normalizedSeedRadius=distribution(v[0] for v in values),
                   normalizedAttachmentDistance=distribution(v[1] for v in values),
                   examples=examples[rarity])
              for rarity, values in sorted(rows.items())])


def summarize(data):
    speeds = velocities(data)
    all_speeds, stable = defaultdict(list), defaultdict(list)
    examples = defaultdict(list)
    for key, rows in speeds.items():
        mob = data['meta'][key]['mob']
        group = key[0], mob['type'], mob['rarity']
        for i, row in enumerate(rows):
            all_speeds[group + (row['state'],)].append(row['speed'])
            window = rows[max(0, i - 7):i + 1]
            if (len(window) == 8 and window[-1]['tick'] == window[0]['tick'] + 7
                    and len({(item['state'], item['health'], item['fullTick']) for item in window}) == 1
                    and min(item['speed'] for item in window) > 5
                    and max(item['speed'] for item in window) / min(item['speed'] for item in window) < 1.02
                    and row['tick'] - row['fullTick'] <= 300):
                stable[group + (row['state'],)].append(row['speed'])
                if len(examples[group + (row['state'],)]) < 4:
                    examples[group + (row['state'],)].append(dict(
                        epoch=key[1], handle=key[2], **row))
    catalog = {mob['id']: mob for mob in json.loads(
        (ROOT / 'data/catalog/catalog.json').read_text())['mobs']}
    def census_rows():
        for (group, kind, rarity), value in sorted(data['census'].items()):
            yield dict(group=group, type=kind,
                       mob=FACTORY.get(kind, catalog.get(kind, {}).get('name', str(kind))),
                       rarity=rarity, handles=len(value['handles']),
                       radii=sorted(value['radii']), layers=sorted(value['layers']))
    return dict(
        schema='world.factory-mob-audit/1',
        recording='data/local/recording/Factory',
        eventsSha256='e97b3da6b45f8c85242b7ad2b85c98b7ab37bd144351e86fff906eec6d16e4bd',
        recordedBuild='cf6185d2dc13ee53eb001bc77cf608c2106c6e61',
        recordedWasmSha256='bdb01c53285ef8b3cf8b70556845f896b289772119faecc5dd513df77a838959',
        frozenCatalogBuild='52618cae',
        census=list(census_rows()), clockTicks=len(data['clocks']),
        geometry=geometry_observations(data, catalog),
        dandelionSeeds=dandelion_seed_observations(data),
        observationFullRows=data['fullRows'], rejectedFullRows=data['rejectedFullRows'],
        stableDefinition='eight adjacent server ticks, 5..100ms, unchanged health/state/full tick, '
                         'positive health, explicit position updates, speed>5 units/s, max/min<1.02, '
                         'last full within300 ticks; excludes full-record velocity differences',
        speeds=[dict(group=group, type=kind, rarity=rarity, state=state,
                     **distribution(rows))
                for (group, kind, rarity, state), rows in sorted(all_speeds.items())],
        stableSpeeds=[dict(group=group, type=kind, rarity=rarity, state=state,
                           **distribution(rows), examples=examples[group, kind, rarity, state])
                      for (group, kind, rarity, state), rows in sorted(stable.items())],
        attacks=attack_observations(data),
        aggro=aggro_observations(data),
        cogwheels=cog_observations(data),
        limitations=[
            'Outer transport decoding is complete; entity layouts are partially recovered.',
            'Bounded candidate records are observations, not a complete authoritative replay.',
            'A visibility arrival/deletion is not necessarily a spawn/death.',
            'Mob state and followed-player distance do not uniquely identify target or aggression radius.',
            'Stable motion can still include slows, collision and other players; fits are reconstruction defaults.',
            'No damage amount or updated damage multiplier is measured or copied.',
        ])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--entities', type=Path, default=Path('/tmp/factory-entities.ndjson'))
    parser.add_argument('--cache', type=Path, default=Path('/tmp/factory-mob-tracks.pickle'))
    parser.add_argument('--reuse-cache', action='store_true')
    parser.add_argument('--output', type=Path,
                        default=ROOT / 'docs/protocol/evidence/factory-mob-audit.json')
    args = parser.parse_args()
    if args.reuse_cache:
        with args.cache.open('rb') as stream:
            data = pickle.load(stream)
    else:
        data = extract(args.entities)
        with args.cache.open('wb') as stream:
            pickle.dump(data, stream)
    result = summarize(data)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, indent=2) + '\n')
    print(f"Wrote {args.output}: {len(data['meta'])} entities, {len(data['clocks'])} clock ticks")


if __name__ == '__main__':
    main()
