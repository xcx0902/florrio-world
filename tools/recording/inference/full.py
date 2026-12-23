"""Infer exact-mask full layouts using delimited recording samples, never code IDs."""

from collections import Counter, defaultdict
from itertools import permutations
from math import isfinite
from struct import Struct


MIN_HANDLES = 8
MIN_DISTINCT = 4
MAX_WIDTH = 128
_FLOAT = Struct('<f')
_U32 = Struct('<I')
_U16 = Struct('<H')
_TYPES = dict(radius='f', radius_flags='B', x='f', y='f', position_0='f',
              position_1='f', parent='I', angle='H')


def _offsets():
    # The two coordinates are initially exchangeable. No build's axis order is
    # used here; independent sparse values below must resolve that symmetry.
    for names in permutations(('position_0', 'position_1', 'parent', 'angle')):
        if names.index('position_0') > names.index('position_1'):
            continue
        offsets, start = {}, 0
        for name in names:
            offsets[name] = start
            start += 2 if name == 'angle' else 4
        yield offsets


_TRANSFORMS = tuple(_offsets())


def _axis_votes(rows, tracks, first, second):
    votes = Counter()
    for handle, data in rows:
        track = tracks.get(handle, {})
        a, b = _FLOAT.unpack_from(data, first)[0], _FLOAT.unpack_from(data, second)[0]
        xs, ys = track.get('position_x'), track.get('position_y')
        if not xs or not ys:
            continue

        def distance(x, y):
            return max(min(abs(x - v) for v in xs), min(abs(y - v) for v in ys))

        xy, yx = distance(a, b), distance(b, a)
        if min(xy, yx) < 64 and abs(xy - yx) > 64:
            votes['xy' if xy < yx else 'yx'] += 1
    return dict(votes)


def _angle_votes(rows, tracks, positions):
    # At most eight early u16 measurements per handle. Compare across the
    # wrap at zero and count at most one agreement for each handle/offset.
    votes = Counter()
    for handle, data in rows:
        angles = tracks.get(handle, {}).get('angle', ())
        if not angles:
            continue
        for off in positions:
            value = _U16.unpack_from(data, off)[0]
            if any(abs((value - a + 32768) % 65536 - 32768) <= 512 for a in angles[:8]):
                votes[off] += 1
    return dict(votes)


def _members(train, held, tracks, spec, report, minimal):
    width = len(train[0][1])
    if width < 14:
        return []
    rows = train + held
    columns = {}
    for offset in range(width - 3):
        values = [_FLOAT.unpack_from(data, offset)[0] for _, data in rows]
        if all(isfinite(v) and (v == 0 or 1e-3 <= abs(v) < 1e5) for v in values):
            columns[offset] = values
    axes = {offset for offset, values in columns.items() if len(set(values[:len(train)])) >= 3
            and len(set(values[len(train):])) >= 2}
    transforms = []
    # All reviewed minimal layouts consist of a 5-byte radius component,
    # followed by a 14-byte transform. Compound masks may interleave other
    # components before, between or after these two parts.
    for start in ([5] if minimal else range(width - 13)):
        for template in _TRANSFORMS:
            if any(start + template[name] not in axes for name in ('position_0', 'position_1')):
                continue
            at = start + template['parent']
            parents = [spec.decode_u32(_U32.unpack_from(data, at)[0]) for _, data in rows]
            # World references usually point to a shared first-generation
            # handle. Do not infer an identity from constant zero padding.
            parent, count = Counter(parents[:len(train)]).most_common(1)[0]
            if (not (32768 <= parent < 65536 or parent in tracks)
                    or count * 2 < len(train) or parents[len(train):].count(parent) * 2 < len(held)
                    or any(0 < p < 32768 for p in parents)):
                continue
            transforms.append({name: start + off for name, off in template.items()})
    report['transformCandidates'] = len(transforms)
    if not transforms:
        return []
    positions = sorted({candidate['angle'] for candidate in transforms})
    if len(positions) > 1:
        train_votes = _angle_votes(train, tracks, positions)
        held_votes = _angle_votes(held, tracks, positions)
        if train_votes or held_votes:
            report.update(angleVotes=train_votes, heldOutAngleVotes=held_votes)
            for off in positions:
                others = set(positions) - {off}
                if (train_votes.get(off, 0) >= max(5, 2 * max(train_votes.get(i, 0) for i in others))
                        and held_votes.get(off, 0) >= max(3, 2 * max(held_votes.get(i, 0) for i in others))):
                    transforms = [d for d in transforms if d['angle'] == off]
                    break
    # A two-byte angle could sit on either edge of a transform without
    # changing the other offsets. Export only the intersection of candidates.
    offsets = {name: offset for name, offset in transforms[0].items()
               if all(candidate[name] == offset for candidate in transforms)}
    if not {'position_0', 'position_1'} <= offsets.keys():
        return []
    first, second = offsets['position_0'], offsets['position_1']
    train_votes = _axis_votes(train, tracks, first, second)
    held_votes = _axis_votes(held, tracks, first, second)
    report.update(axisVotes=train_votes, heldOutAxisVotes=held_votes)
    for order in ('xy', 'yx'):
        if (len(train_votes) == len(held_votes) == 1 and train_votes.get(order, 0) >= 3
                and held_votes.get(order, 0) >= 2):
            offsets[order[0]] = offsets.pop('position_0')
            offsets[order[1]] = offsets.pop('position_1')

    # A radius component can precede or follow the transform.
    start = min(min(candidate.values()) for candidate in transforms)
    end = max(min(candidate.values()) for candidate in transforms) + 14
    radii = []
    for off, values in columns.items():
        if off + 4 > start and off < end:
            continue
        if (all(0.1 <= v <= 10000 for v in values)
                and len(set(values[:len(train)])) <= max(2, len(train) // 2)
                and set(values[len(train):]).intersection(values[:len(train)])):
            radii.append(off)
    report['radiusCandidates'] = len(radii)
    if len(radii) == 1:
        radius = radii[0]
        offsets['radius'] = radius
        # Never assign a neighbouring opaque byte to flags by proximity alone.
        if minimal and radius in (0, 1):
            offsets['radius_flags'] = 4 if radius == 0 else 0
    return [dict(name=name, offset=off, type=_TYPES[name])
            for name, off in sorted(offsets.items(), key=lambda item: item[1])]


def infer_full(samples, tracks, spec):
    """Return exact observed masks only, withholding variable and low-support spans."""
    groups = defaultdict(list)
    for mask, extended, data, handle in samples:
        if 0 < mask < (1 << 30) and handle:
            groups[mask, extended].append((handle, data))
    readers, summaries, geometry = [], [], []
    for (mask, extended), rows in sorted(groups.items()):
        lengths = Counter(len(data) for _, data in rows)
        unique = {}
        for handle, data in rows:
            unique.setdefault(handle, data)
        distinct = len(set(unique.values()))
        summary = dict(mask=mask, extended=extended, samples=len(rows), handles=len(unique),
                       distinctPayloads=distinct, widths=dict(lengths.most_common(8)))
        summaries.append(summary)
        if len(lengths) != 1:
            summary['reason'] = 'variable-width'
            continue
        width = next(iter(lengths))
        if not 0 < width <= MAX_WIDTH:
            summary['reason'] = 'unsupported-width'
            continue
        if len(unique) < MIN_HANDLES or distinct < MIN_DISTINCT:
            summary['reason'] = 'insufficient-diversity'
            continue
        split = len(unique) - len(unique) // 4
        examples = list(unique.items())
        train, held = examples[:split], examples[split:]
        summary['heldOutHandles'] = len(held)
        minimal = mask.bit_count() == 2 and width == 19
        members = _members(train, held, tracks, spec, summary, minimal)
        summary['members'] = [m['name'] for m in members]
        if members:
            readers.append(dict(mask=mask, extended=extended, byteLength=width, members=members))
        if not extended and minimal and len(members) == 6 and 'x' in summary['members']:
            geometry.append((mask, members))
    patch = dict(fullMaskReaders=readers)
    if len(geometry) == 1:
        mask, members = geometry[0]
        ids = [i + 1 for i in range(30) if mask & (1 << i)]
        patch['entityComponents'] = dict(radius=ids[0], transform=ids[1])
        patch['fullGeometry'] = dict(
            layout=spec.build_hash[:8], components=ids, componentMask=mask, acceptedMasks=[mask],
            members=[dict(name=m['name'], type=m['type']) for m in members])
    return patch, dict(minHandles=MIN_HANDLES, minDistinctPayloads=MIN_DISTINCT,
                       acceptedMasks=len(readers), masks=summaries)
