"""Propose readers from repeated wire boundaries; only sequential replay measures coverage."""

from collections import Counter, defaultdict
from itertools import pairwise
from math import cos, hypot, sin
from statistics import median

from ..commands import command_records
from ..entities import _record_key, read_tags, read_value, walk_records
from ..protocol import DecodeError, Reader
from ..specification import recording_spec
from .full import infer_full, MAX_WIDTH


def _anchors(block, spec, generations):
    """Candidate boundaries, not records. Never scan outside the bounded entity block."""
    indexed = spec.index_delta_end is not None
    final = len(block) - (1 if indexed else 4)
    if final < 0 or (block[final:] != (bytes([spec.header_xor ^ spec.index_delta_end])
                                      if indexed else bytes(4))):
        return
    full_headers = {spec.header_xor ^ spec.full_flag ^ a ^ m ^ e
                    for a in (0, spec.arriving_flag) for m in (0, spec.component_bitmask_flag)
                    for e in (0, spec.extended_header_flag)}
    sparse_headers = {spec.header_xor ^ spec.skip_components_flag ^ e
                      for e in (0, spec.extended_header_flag)}
    bias = 0 if indexed else 4
    reader = Reader(block, build=spec)
    for at in range(final - bias):
        raw = block[at + bias]
        if raw not in full_headers and raw not in sparse_headers:
            continue
        if (raw ^ spec.header_xor) & spec.extended_header_flag and at and block[at-1] != spec.tags['end']:
            continue
        reader.offset = at
        try:
            key = _record_key(reader)
            handle = key['handle']
            if handle is not None and not 0 < handle >> 15 <= generations:
                continue
            flags = key['flags']
            mask = 0
            if flags & spec.full_flag:
                if flags & spec.component_bitmask_flag:
                    mask = reader.raw_u32()
                else:
                    mask = sum(1 << (v-1) for v in read_tags(reader, 30))
                if not 0 < mask < 1 << 30:
                    continue
            elif not 0 < (block[reader.offset] ^ spec.tags['xor_mask']) <= 127:
                continue
            yield at, reader.offset, mask, bool(flags & spec.extended_header_flag), handle
        except (DecodeError, IndexError):
            continue
    yield final, len(block), None, False, None


def _samples(frames, spec):
    generations = max((v >> 15 for f in frames if 'world' in f for v in f['world']['deleted']), default=0)
    groups, spans = defaultdict(list), defaultdict(list)
    tag = spec.tags['xor_mask']
    for frame in frames:
        world = frame.get('world')
        if not world or 'error' in frame:
            continue
        block = frame['logical'][world['entityOffset']:world['entityEndOffset']]
        anchors = _anchors(block, spec, max(64, generations * 2))
        for (at, start, mask, ext, handle), (end, *_) in pairwise(anchors):
            if not 0 < end-start <= 512:
                continue
            if mask:
                groups[mask, ext].append((handle, block[start:end]))
            elif (at == 0 or block[at-1] == tag) and block[end-1] == tag and start+1 < end:
                spans[block[start] ^ tag].append(block[start+1:end-1])
    samples, widths = [], []
    for (mask, ext), rows in sorted(groups.items()):
        counts = Counter(len(data) for _, data in rows)
        width, n = counts.most_common(1)[0]
        if n < 8 or width > MAX_WIDTH or n < .85 * len(rows):
            continue
        # An inner byte can look like another header. Treat the mode as a
        # proposal only, and check a fresh following header on every replay.
        widths.append(dict(mask=mask, extended=ext, byteLength=width, matches=n,
                           otherBoundaries=len(rows)-n))
        samples.extend((mask, ext, data, h) for h, data in rows if len(data) == width)
    return spans, samples, widths


def _candidate(data, field, kind, spec):
    reader = Reader(data, build=spec)
    try:
        value = read_value(reader, kind)
        if kind in ('f', 'd') and not (value == 0 or 1e-5 < abs(value) < 1e11):
            return
        if kind == 'I' and value and not 1 <= value >> 15 <= 4096:
            return
        if (kind.startswith('indexed_') or kind in ('equipment', 'status_labels')) and (
                not value or max(map(int, value)) > 128):
            return
        if kind == 'equipment' and any(v['type'] > 255 or v.get('rarity', 0) > 9 for v in value.values()):
            return
        if kind == 'indexed_string' and not any(v and v.isprintable() for v in value.values()):
            return
        if kind == 'varuint' and reader.offset > 1 and data[reader.offset-1] == 0:
            return
        if reader.offset == len(data):
            return 0, reader.offset
        delta = reader.varuint() ^ spec.tags['xor_mask']
        if 0 < delta <= 128 - field and reader.offset < len(data):
            return field + delta, reader.offset
    except DecodeError:
        pass


def _infer_type(field, rows, spec):
    # Prefer a stable end or successor distribution over interpreting random
    # interior bytes as field tags. Equal byte/varuint spans remain raw bytes.
    scores = {}
    sample = rows[::max(1, len(rows)//512)]
    for kind in ('B', 'varuint', 'H', 'f', 'I', 'd', 'indexed_varuint', 'indexed_handles8',
                 'status_labels', 'equipment', 'indexed_string'):
        matches = Counter()
        for data in sample:
            result = _candidate(data, field, kind, spec)
            if result:
                matches[result[0]] += 1
        n = matches.total()
        if n < .90 * len(sample):
            continue
        score = (n + sum(v for _, v in matches.most_common(4)) + matches[0]) / len(sample)
        if kind in ('f', 'd', 'status_labels', 'equipment', 'indexed_string') and len(set(sample)) >= 8:
            score += .1
        scores[kind] = score
    if not scores:
        return None
    best = max(scores, key=scores.get)
    if scores[best] < 1.8:
        return None
    if best == 'H' and scores.get('varuint', 0) >= scores[best] - .05:
        return 'varuint'
    if best in ('I', 'f') and all(data[:4] == bytes(4) for data in rows):
        return 'bytes4'
    return best


def _sparse_types(spans, spec):
    types, report = {}, {}
    for field in range(1, 129):
        rows = spans.get(field, ())
        if len(rows) < 8:
            continue
        kind = _infer_type(field, rows, spec)
        report[str(field)] = dict(samples=len(rows), type=kind)
        if not kind:
            continue
        types[str(field)] = kind
        for data in rows:
            following = _candidate(data, field, kind, spec)
            if following and following[0]:
                spans[following[0]].append(data[following[1]:])
    return types, report


def _movement(frames, spec):
    inputs = {}
    for f in frames:
        if 'reliable' not in f or f['direction'] != 'client-to-server':
            continue
        section = f['reliable']
        records = command_records(bytes.fromhex(section['bodyHex']), spec, f['direction'])
        if records['complete']:
            for row in records['records']:
                if row['commandName'] == 'input' and row['values'][2] > 0:
                    inputs[f['connection'], section['epoch'], row['sequence']] = row['values'][1]
    return inputs


def _roles(frames, spec):
    """Separate a single camera track from the population of moving entities."""
    clocks, pairs, angles = defaultdict(list), defaultdict(dict), Counter()
    inputs = _movement(frames, spec)
    for f in frames:
        w = f.get('world')
        if not w or 'error' in f:
            continue
        context = f['connection'], w['epoch']
        for row in walk_records(f['logical'], build=spec):
            if 'error' in row or 'fields' not in row:
                continue
            identity = row.get('entityIndex', row['handle'])
            fields = {int(k): v for k, v in row['fields'].items()}
            for k, v in fields.items():
                if spec.field_types[k] == 'd' and f.get('wallTimeMs') is not None:
                    clocks[k].append((v, f['wallTimeMs'], context, w['tick']))
            coords = tuple(k for k in fields if spec.field_types[k] == 'f')
            if len(coords) != 2:
                continue
            pairs[coords][(*context, w['tick'], identity)] = (
                *(fields[k] for k in coords), inputs.get((*context, w['ack'])))
            for k in fields:
                if spec.field_types[k] == 'H':
                    angles[coords, k] += 1
    roles, evidence = {}, {}
    for k, times in clocks.items():
        if len(times) < 20:
            continue
        if all(abs(v - t/1000) < 60 for v, t, _, _ in times):
            roles['unix_seconds'] = k
        else:
            clocks_by_tick = defaultdict(dict)
            for v, t, context, tick in times:
                clocks_by_tick[context][tick] = (v, t)
            rates = []
            for track in clocks_by_tick.values():
                ticks = sorted(track)
                if len(ticks) < 10:
                    continue
                start, end = track[ticks[0]], track[ticks[-1]]
                if end[1] - start[1] >= 10000:
                    rates.append((end[0] - start[0]) / (end[1] - start[1]))
                    if any(track[a][0] >= track[b][0] for a, b in pairwise(ticks)):
                        rates.append(0)
            if rates and all(.8 < rate < 1.2 for rate in rates):
                roles['monotonic_milliseconds'] = k
    camera, population = [], []
    for pair, rows in pairs.items():
        count = len({key[-1] for key in rows})
        if len(rows) >= 40 and count == 1:
            camera.append(pair)
        if len(rows) >= 100 and count >= 10:
            population.append(pair)
    if len(camera) != 1:
        return roles, evidence
    cam = camera[0]
    last, votes = {}, []
    for (conn, epoch, tick, _), (a, b, theta) in sorted(pairs[cam].items()):
        prev = last.get((conn, epoch))
        last[conn, epoch] = tick, a, b
        if not prev or theta is None or not 0 < tick - prev[0] <= 12:
            continue
        da, db = a-prev[1], b-prev[2]
        distance = hypot(da, db)
        if 1 < distance < 500:
            votes.append(((da*cos(theta)+db*sin(theta))/distance,
                          (db*cos(theta)+da*sin(theta))/distance))
    evidence.update(cameraCandidates=cam, motionSamples=len(votes))
    if len(votes) < 40:
        return roles, evidence
    xy, yx = (median(v) for v in zip(*votes))
    evidence['motionCosines'] = [round(xy, 3), round(yx, 3)]
    if max(xy, yx) < .6 or abs(xy-yx) < .3:
        return roles, evidence
    roles['camera_x'], roles['camera_y'] = cam if xy > yx else cam[::-1]
    if len(population) == 1:
        pos = population[0]
        distances = []
        for key, (a, b, _) in pairs[pos].items():
            view = pairs[cam].get((*key[:3], next(iter(pairs[cam]))[-1]))
            if view:
                distances.append((hypot(a-view[0], b-view[1]), hypot(a-view[1], b-view[0])))
        if len(distances) >= 100:
            same, swapped = (median(v) for v in zip(*distances))
            evidence['cameraDistances'] = [round(same, 2), round(swapped, 2)]
            if min(same, swapped) * 2 < max(same, swapped):
                roles['position_x'], roles['position_y'] = pos if (xy > yx) == (same < swapped) else pos[::-1]
                candidates = [k for (pair, k), n in angles.items() if pair == pos and n >= 100]
                if len(candidates) == 1:
                    roles['angle'] = candidates[0]
    return roles, evidence


def _tracks(frames, spec):
    """Only use corroborated identities and samples from fully closed blocks."""
    tracks = defaultdict(lambda: defaultdict(list))
    tables, full, links, owners = defaultdict(dict), {}, defaultdict(set), defaultdict(set)
    for f in frames:
        if 'world' not in f or 'error' in f:
            continue
        table = tables[f['connection'], f['world']['epoch']]
        rows = list(walk_records(f['logical'], build=spec, identities=table))
        if rows and 'error' in rows[-1]:
            continue
        for row in rows:
            handle = row['handle']
            if 'fields' not in row:
                full[handle] = row['componentMask']
                continue
            for k, v in row['fields'].items():
                owners[int(k)].add(row.get('entityIndex', handle))
                if spec.field_types[int(k)] == 'indexed_handles8':
                    links[int(k)].update(x for x in v.values() if x)
            if handle is not None:
                for name, value in row.get('namedFields', {}).items():
                    if name in ('position_x', 'position_y', 'angle') and len(tracks[handle][name]) < 8:
                        tracks[handle][name].append(value)
    # A slot array references full entities with a shared mask. Social
    # indices can look identical but their values need not be entity handles.
    roles = {}
    slots = [k for k, values in links.items() if len(values) >= 8 and len(owners[k]) >= 2
             and len(values & full.keys()) >= len(values) * .9
             and len({full[h] for h in values if h in full}) == 1]
    if len(slots) == 1:
        slot = slots[0]
        roles['slot_petals'] = slot
        recharge = [k for k in owners if spec.field_types[k] == 'varuint'
                    and owners[k] == owners[slot]]
        if len(recharge) == 1:
            roles['slot_recharge'] = recharge[0]
    for kind in ('equipment', 'status_labels'):
        candidates = [k for k in owners if spec.field_types[k] == kind]
        if len(candidates) == 1:
            roles[kind] = candidates[0]
    return tracks, roles, set(owners)


def infer_entities(frames, raw):
    spec = recording_spec(raw)
    spans, samples, widths = _samples(frames, spec)
    types, details = _sparse_types(spans, spec)
    patch = dict(unnamedFieldTypes=types)
    full, _ = infer_full(samples, {}, spec)
    spec = recording_spec(raw | patch | full)
    roles, evidence = _roles(frames, spec)
    patch['entityFields'] = {name: dict(id=k, type=types.pop(str(k))) for name, k in roles.items()}
    tracks, linked, seen = _tracks(frames, recording_spec(raw | patch | full))
    for name, k in linked.items():
        patch['entityFields'][name] = dict(id=k, type=types.pop(str(k)))
        roles[name] = k
    for key, kind in list(types.items()):
        if int(key) not in seen:
            del types[key]
        elif kind == 'indexed_handles8':
            types[key] = 'indexed_u32'
    for key, entry in details.items():
        if int(key) not in seen:
            entry['status'] = 'unresolved'
        else:
            entry['status'] = 'named' if int(key) in roles.values() else 'anonymous'
            entry['type'] = types.get(key, entry['type'])
    full, report = infer_full(samples, tracks, spec)
    return patch | full, dict(sparse=details, roles=roles, evidence=evidence,
                              proposedWidths=widths, full=report)
