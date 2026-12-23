"""Infer command layouts from bounded logical sections, never from target IDs."""

from collections import Counter, defaultdict
from math import tau

from ..commands import _read_world_footer
from ..entities import read_value
from ..protocol import DecodeError, Reader
from ..versions import BUILDS


_INPUT = ('varuint', 'f', 'f', 'B', 'f')
_CRAFT = ('varuint', 'varuint', 'descriptor')
_RESULT = ('B', 'descriptor', 'varuint', 'varuint')
_FLASH = ('packed_bool', 'I', 'B')
_SPATIAL = ('B', 'f', 'f', 'I', 'f', 'f')
_FLAGGED_TEXT = ('B', 'B', 'string', 'string', 'string')
_NAMED = {'input', 'renderer_scale', 'renderer_state', 'select_loadout', 'swap_equipment',
          'combat_number', 'hit_flash', 'pickup_notice', 'lightning_arc'}


def _catalog(spec, side):
    roles = defaultdict(set)
    for build in BUILDS.values():
        if build.build_hash == spec.build_hash:
            continue
        for name, types in getattr(build, side + '_payloads').items():
            # The oldest archive describes a truncated byte, not the wire width.
            shape = _INPUT if name == 'input' and types == ('B', *_INPUT[1:]) else types
            roles[shape].add(name)
        for types in getattr(build, 'unnamed_' + side + '_payloads').values():
            roles[types].add(None)
    # Anonymous strings stay redacted by the recording reader. A valid UTF-8
    # boundary alone is not sufficient evidence of the message's business role.
    for size in (1, 2, 3):
        roles[('string',) * size].add(None)
        if side == 'client':
            roles[('string',) * size + ('d',)].add(None)
    if side == 'client':
        roles[_FLAGGED_TEXT].add(None)
    else:
        roles[('I',)].add(None)
        roles[_FLASH].add('hit_flash')
        roles[_SPATIAL].add(None)
        roles[('B', 'f', 'f', 'f', 'f')].add(None)
        roles[('f', 'f', 'B', 'f', 'f')].add(None)
    return roles


def _field(reader, kind):
    if kind == 'blob':
        size = reader.varuint()
        if size > len(reader.data) - reader.offset:
            raise DecodeError('truncated blob')
        reader.offset += size
        return None
    if kind == 'optional_u16':
        present = reader.number('B') & 1
        if present:
            reader.take(2)
        return present
    value = read_value(reader, kind)
    if kind == 'descriptor':
        if value['type'] > 255 or value.get('rarity', 0) > 9:
            raise DecodeError('implausible descriptor')
    if kind == 'string':
        if not value.isprintable():
            raise DecodeError('not a text field')
        return None
    return value


def _plausible(side, shape, values):
    if shape == _INPUT:
        buttons, angle, distance, _, zoom = values
        return buttons <= 0xffff and abs(angle) <= tau and 0 <= distance < 1e7 and 0 < zoom < 100
    if shape == ('f',):
        return .001 <= values[0] <= 100
    if shape == ('I', 'B', 'f'):
        return values[0] & 0x7fff and 1e-8 < abs(values[2]) < 1e15
    if shape == ('I', 'B'):
        return values[0] & 0x7fff
    if shape == _FLASH:
        return values[1] & 0x7fff
    if shape.count('f') == 4:
        return all(abs(value) < 1e7 and (not value or abs(value) > 1e-10)
                   for kind, value in zip(shape, values) if kind == 'f')
    if shape == _RESULT:
        return values[0] <= 1 and values[1]['type']
    if shape == ('descriptor', 'varuint'):
        return values[0]['type'] and values[1] > 0
    if shape == ('blob', 'B', 'varuint', 'd'):
        return values[1] <= 1 and 1e9 < values[3] < 1e10
    if shape == _FLAGGED_TEXT:
        return max(values[:2]) <= 1
    if side == 'client' and 'descriptor' in shape:
        return all(value < 20 for kind, value in zip(shape, values) if kind == 'B')
    return True


def _read_shape(reader, shape):
    values, bit = [], 0
    for kind in shape:
        if kind == 'packed_bool':
            if not bit:
                byte = reader.number('B')
            values.append(bool(byte & (1 << bit)))
            bit = (bit + 1) & 7
        else:
            bit = 0
            values.append(_field(reader, kind))
    return values


def _paths(data, spec, side, tick, shapes):
    """Enumerate whole-section parses. Group equivalent edges before branching."""
    reader = Reader(data, build=spec)
    headers = {}
    edges = {}

    def header(at):
        if at not in headers:
            reader.offset = at
            result = None
            try:
                if tick is None and at == len(data):
                    result = ()
                else:
                    seq = reader.varuint()
                    if tick is not None and not seq:
                        footer = {}
                        _read_world_footer(reader, footer, at)
                        if footer['complete']:
                            result = ()
                    elif tick is None or seq == 1 or abs(seq - tick) <= 8:
                        op = reader.varuint()
                        if op < 128:
                            result = (seq, op, reader.offset)
            except DecodeError:
                pass
            headers[at] = result
        return headers[at]

    def options(at, seq, start):
        if at not in edges:
            ends = defaultdict(set)
            for shape in shapes:
                reader.offset = start
                try:
                    values = _read_shape(reader, shape)
                except DecodeError:
                    continue
                if not _plausible(side, shape, values):
                    continue
                end = reader.offset
                following = header(end)
                if following is None or (tick is None and following and following[0] != seq + 1):
                    continue
                ends[end].add(shape)
            edges[at] = ends
        return edges[at]

    todo = [(0, {}, ())]
    solutions = []
    # A truncated search must not turn a surviving alternative into a winner.
    for _ in range(1024):
        if not todo:
            return solutions
        at, choices, path = todo.pop()
        current = header(at)
        if current is None:
            continue
        if not current:
            if path:
                solutions.append((choices, path))
            continue
        seq, op, start = current
        for end, candidates in options(at, seq, start).items():
            possible = candidates & choices[op] if op in choices else candidates
            if possible:
                todo.append((end, choices | {op: possible}, (*path, (seq, op, start, end))))
    return None


def _sections(frames):
    for frame in frames:
        if 'error' in frame:
            continue
        if 'worldCommands' in frame:
            world = frame['world']
            data = frame['logical'][world['commandOffset']:]
            if data and data[0]:
                yield frame, 'server', data, world['epoch'], world['tick']
        elif 'reliable' in frame:
            section = frame['reliable']
            side = 'client' if frame['direction'] == 'client-to-server' else 'server'
            yield frame, side, bytes.fromhex(section['bodyHex']), section['epoch'], None


def _craft_pairs(samples):
    """The outgoing layout is shared with absorb. Require actual paired descriptors."""
    matches = Counter()
    requests = defaultdict(dict)
    replies = Counter()
    for side, op, connection, epoch, when, descriptor in samples:
        if when is None:
            continue
        key = connection, epoch, descriptor
        if side == 'client':
            requests[key][op] = when
        if side == 'server':
            replies[op] += 1
            for request, sent in requests[key].items():
                if 0 <= when - sent <= 2000:
                    matches[request, op] += 1
    pairs = [(request, reply, count) for (request, reply), count in matches.items()
             if count >= 3 and 2 * count > replies[reply]]
    if len(pairs) == 1:
        return pairs[0]


def _anchors(sections):
    """Propagate only along previously resolved prefixes; wrong paths inside a
    blob must not cast votes against an unrelated opcode that really starts a frame.
    """
    known, observed, candidates = {}, defaultdict(dict), {}
    rejected = {}
    pending = sections
    for _ in range(32):
        retry = []
        for side, data, context, tick, paths in pending:
            possible = [p for p in paths if all(known[side, op] in options
                        for op, options in p[0].items() if (side, op) in known)]
            if not possible:
                continue
            front = set()
            for _, path in possible:
                for seq, op, start, end in path:
                    if (side, op) not in known:
                        front.add((seq, op, start))
                        break
            if not front:
                continue
            retry.append((side, data, context, tick, possible))
            if len(front) != 1:
                continue
            seq, op, start = next(iter(front))
            key = side, op
            alternatives = set.union(*(options[op] for options, _ in possible))
            # A receipt can distinguish reliable messages with sequence zero.
            # Capture timestamps must never turn retransmissions into new votes.
            identity = (*context[:3], seq, tick)
            observed[key].setdefault(identity, set(alternatives)).intersection_update(alternatives)
        for key, samples in observed.items():
            if key in known:
                continue
            votes = Counter(shape for choices in samples.values() for shape in choices)
            # A coincidental parse through an unknown tail can contradict the
            # rest of a large sample. Keep the disagreement visible and never
            # count such a path as a confirmed observation.
            candidates[key] = {shape for shape, n in votes.items() if 100 * n >= 99 * len(samples)}
            if len(candidates[key]) == 1:
                rejected[key] = len(samples) - max(votes.values())
        new = {key: next(iter(types)) for key, types in candidates.items()
               if len(types) == 1 and len(observed[key]) >= 2 and key not in known}
        if not new:
            break
        known.update(new)
        pending = retry
    return known, candidates, rejected


def infer_commands(frames, spec):
    """Return a recording_spec patch and aggregate-only boundary evidence."""
    catalogs = {side: _catalog(spec, side) for side in ('client', 'server')}
    witnesses = defaultdict(set)
    starts, completed, stops = Counter(), Counter(), Counter()
    sections, samples, raw_bytes = [], [], set()
    for frame, side, data, epoch, tick in _sections(frames):
        try:
            reader = Reader(data)
            reader.varuint()
            first = reader.varuint()
        except DecodeError:
            stops['badHeader'] += 1
            continue
        if first >= 128:
            stops['unsupportedOpcode'] += 1
            continue
        starts[side, first] += 1
        if len(data) > 65536:
            stops['sizeLimit'] += 1
            continue
        paths = _paths(data, spec, side, tick, catalogs[side])
        if not paths:
            stops['searchLimit' if paths is None else 'noCompletePath'] += 1
            continue
        receipt = frame.get('reliable', {}).get('receipt') if tick is None else None
        context = frame.get('connection'), epoch, receipt, frame.get('relativeMs')
        sections.append((side, data, context, tick, paths))

    known, allowed, rejected = _anchors(sections)
    for side, data, context, tick, paths in sections:
        closed = [path for choices, path in paths
                  if all(known.get((side, op)) in options for op, options in choices.items())]
        if len(closed) != 1:
            stops['unresolvedPath'] += 1
            continue
        completed[side, closed[0][0][1]] += 1
        connection, epoch, _, when = context
        for seq, op, start, end in closed[0]:
            key = side, op
            identity = (*context[:3], seq, tick, data[start:end] if tick is not None else None)
            if identity in witnesses[key]:
                continue
            witnesses[key].add(identity)
            shape = known[key]
            if shape[:1] == ('packed_bool',) and shape[1:2] != ('packed_bool',) and data[start] > 1:
                raw_bytes.add(key)
            if shape not in (_CRAFT, _RESULT):
                continue
            reader = Reader(data, start, build=spec)
            descriptor = _read_shape(reader, shape)[shape.index('descriptor')]
            samples.append((side, op, connection, epoch, when,
                            (descriptor['type'], descriptor.get('rarity'))))

    patch, report = {}, {'stops': dict(stops)}
    pair = _craft_pairs(samples)
    for side, catalog in catalogs.items():
        names, payloads, anonymous, evidence = {}, {}, {}, {}
        for direction, op in sorted(starts.keys() | allowed.keys()):
            if direction != side:
                continue
            key = side, op
            possible = allowed.get(key, set())
            count = len(witnesses[key])
            row = dict(starts=starts[key], completeStarts=completed[key], observations=count,
                       candidates=sorted(possible))
            if rejected.get(key):
                row['conflictingSamples'] = rejected[key]
            evidence[str(op)] = row
            if not possible:
                row['status'] = 'conflict' if key in allowed else 'unresolved'
                continue
            if len(possible) > 1:
                row['status'] = 'ambiguous'
                continue
            if count < 2 or completed[key] * 2 < starts[key]:
                row['status'] = 'insufficient'
                continue
            shape = next(iter(possible))
            if key in raw_bytes:
                # A one-bit interpretation would silently discard observed data.
                shape = ('B', *shape[1:])
                row['candidates'] = [shape]
            roles = catalog.get(shape, {None})
            row['roles'] = sorted(role for role in roles if role)
            if len(roles) == 1 and roles <= _NAMED:
                row['name'] = next(iter(roles))
            if pair and ((side == 'server' and op == pair[1] and shape == _RESULT)
                         or (side == 'client' and op == pair[0] and shape == _CRAFT)):
                row['name'] = 'craft' if side == 'client' else 'craft_result'
                row['matchedDescriptors'] = pair[2]
            anonymous[str(op)] = list(shape)
            row['status'] = 'anonymous'
        frequencies = Counter(row.get('name') for row in evidence.values())
        for code, row in evidence.items():
            name = row.get('name')
            if name and frequencies[name] == 1:
                names[name] = int(code)
                payloads[name] = anonymous.pop(code)
                row['status'] = 'named'
            else:
                row.pop('name', None)
        patch[side + 'Commands'] = names
        patch[side + 'Payloads'] = payloads
        patch['unnamed' + side.title() + 'Payloads'] = anonymous
        report[side] = evidence
    return patch, report
