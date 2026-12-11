"""Find command writes and dispatcher branches, then match their payload readers."""

from collections import Counter, defaultdict
from difflib import SequenceMatcher

from .full import _control
from .instructions import calls, immediate, memory_offset, only, section_match, switches
from .signatures import describe, match_roles, rank_roles, separated_choices

READER_PREFIX = {'notice': 130, 'lightning_arc': 186}


def server_cases(body):
    for index, labels, ranges in switches(body):
        if len(labels) < 64 or len(set(labels)) < 16 or body[index-1] != 'i32.sub':
            continue
        base = immediate(body[index-2], 'i32.const')
        if base is None or base < 0:
            continue
        counts = Counter(labels[:-1])
        cases = {opcode: ranges[label] for opcode, label in enumerate(labels[:-1], base)
                 if counts[label] == 1 and label != labels[-1] and label in ranges}
        return cases, ranges.get(labels[-1]), base
    return {}, None, None


def _transition_address(body, value):
    if (len(body) < 5 or body[0] != 'local.get 2' or not body[1].startswith('br_if ')
            or body[3:5] != (f'i32.const {value}', 'i32.store8')):
        return None
    return immediate(body[2], 'i32.const')


def _server_commands(module, dispatcher, catalog):
    body = module.functions.get(dispatcher, ())
    cases, default, base = server_cases(body)
    if not cases:
        return {}, {}, None, None
    branches = {opcode: body[start:end] for opcode, (start, end) in cases.items()}
    if default:
        branches[None] = body[slice(*default)]
    roles = {}
    close = only((key, address) for key, branch in branches.items() if len(branch) == 7
                 and (address := _transition_address(branch, 0)) is not None)
    if close:
        if close[0] is not None or base > 0:
            roles['warp_end'] = close[0] if close[0] is not None else 0
        starts = [(key, branch) for key, branch in branches.items() if 16 < len(branch) <= 40
                  and _transition_address(branch, 1) == close[1]]
        if len(starts) == 1:
            # Zero is the local canonical opcode only when it actually reaches
            # the verified default transition branch.
            key = starts[0][0]
            if key is not None or base > 0:
                roles['warp_start'] = key if key is not None else 0
    positions = {key: describe(branch) for key, branch in branches.items()}
    choice = match_roles({name: row['examples'] for name, row in catalog.items()
                          if name not in ('warp_start', 'warp_end')},
                         positions, cutoff=0.87, margin=0.023)
    if 'profile' in catalog and 'profile' not in choice:
        required = {'version', 'inventory_count', 'progress_bytes', 'tag_xor',
                    'gallery', 'talents', 'visited_maps'}
        profiles = [key for key, branch in branches.items()
                    if key not in choice.values() and required <= _profile(module, branch).keys()]
        if len(profiles) == 1:
            choice['profile'] = profiles[0]
    for name, length in READER_PREFIX.items():
        if name in choice or name not in catalog:
            continue
        samples = [{part: row[part][:length] for part in ('shape', 'detail')}
                   for row in catalog[name]['examples'] if len(row['shape']) >= length]
        candidates = {key: describe(branch[:length]) for key, branch in branches.items()
                      if key not in choice.values() and len(branch) >= length}
        choice.update(match_roles({name: samples}, candidates, cutoff=0.91, margin=0.034))
    challenge_callback = None
    if 'passkey_challenge' in catalog and 'passkey_challenge' not in choice and 'passkey_unknown' in choice:
        blob_reader = next(iter(calls(branches[choice['passkey_unknown']])), None)
        callbacks = {(key, fn): describe(module.functions[fn])
                     for key, branch in branches.items() if key is not None and key not in choice.values()
                     if len(branch) < 180 and calls(branch)[:1] == [blob_reader]
                     for fn in calls(branch)[1:] if 1500 < len(module.functions.get(fn, ())) < 4000}
        extracted = match_roles({'passkey_challenge': catalog['passkey_challenge']['examples']},
                                callbacks, cutoff=0.80, margin=0.05)
        if 'passkey_challenge' in extracted:
            choice['passkey_challenge'], challenge_callback = extracted['passkey_challenge']
    payloads = {name: [] for name in roles}
    for name, key in choice.items():
        if 'payload' not in catalog[name]:
            continue
        if key is None:
            # An out-of-range zero reaches this verified default reader.
            if base <= 0:
                continue
            key = 0
        roles[name] = key
        payloads[name] = catalog[name]['payload']
    return roles, payloads, branches.get(choice['profile']) if 'profile' in choice else None, challenge_callback


def _numeric_server_payloads(body, named, catalog):
    cases, _, _ = server_cases(body)
    branches = {opcode: body[slice(*bounds)] for opcode, bounds in cases.items()
                if opcode not in named.values()}
    candidates = {opcode: describe(branch) for opcode, branch in branches.items()}
    ranks = rank_roles({name: row['examples'] for name, row in catalog.items()}, candidates)
    stream_base = (None, None, 'i32.load', None, None, 'i32.load offset=4')
    reader = only((row[1].replace('.tee ', '.get '), row[3].replace('.set ', '.get '))
                  for _, row in section_match(body[:16], stream_base)
                  if (row[0].startswith('local.get ') and row[4] == row[0]
                      and row[1].startswith('local.tee ') and row[3].startswith('local.set ')))
    result = {}
    for opcode, branch in branches.items():
        if reader and (payload := _simple_server_payload(branch, *reader)) is not None:
            result[str(opcode)] = payload
            continue
        options = sorted(((scores.get(opcode, 0), name) for name, scores in ranks.items()), reverse=True)
        if not options:
            continue
        score, name = options[0]
        runner_up = options[1][0] if len(options) > 1 else 0
        if score >= 0.95 and score - runner_up >= 0.06:
            result[str(opcode)] = catalog[name]['payload']
    return result


def _simple_server_payload(branch, stream, base):
    # The dispatcher has aligned the record header. This path takes one bit
    # from the current byte and leaves the next header to align the cursor.
    packed = ('i32.add', 'i32.load8_u', None, stream, 'i32.const 1', 'i32.store offset=12',
              None, 'i32.const 1', 'i32.and', 'else', 'i32.const 0', 'end', 'i32.store8')
    for at, row in section_match(branch[:24], packed):
        if (at >= 1 and branch[at-1] == base and row[2].startswith('local.set ')
                and row[6] == row[2].replace('.set ', '.get ')
                and branch.count(stream) == branch.count(base) == 1):
            return ['packed_bool']
    # Each direct f32 read updates the stream cursor. Once the dispatcher
    # reuses its local for native state, it no longer denotes the stream.
    stream_writes = (stream.replace('.get ', '.set '), stream.replace('.get ', '.tee '))
    reused = next((i for i, op in enumerate(branch) if op in stream_writes), len(branch))
    prefix = branch[:reused]
    floats = (base, 'i32.add', 'f32.load align=1', None, stream, None, 'i32.store offset=8')
    reads = [i for i, _ in section_match(prefix, floats)]
    if len(reads) == 3 and prefix.count(base) == prefix.count(stream) == len(reads):
        return ['f'] * len(reads)
    return None


def client_write_sites(body):
    for index, instruction in enumerate(body):
        if instruction != 'i32.store8' or index < 6:
            continue
        value = immediate(body[index-1], 'i32.const')
        if value is None or not 0 <= value < 128 or not body[index-2].startswith(('local.get ', 'local.tee ')):
            continue
        before = body[max(0, index-23):index-1]
        if 'i32.store offset=24' not in before or 'i32.store offset=20' not in before:
            continue
        after = body[index+1:index+156]
        if not ('i32.store offset=16' in after or 'i64.store offset=12 align=4' in after):
            continue
        yield index-1, value


def client_windows(body, point):
    windows = {}
    for radius in (24, 52, 96):
        start = max(0, point-radius)
        block = list(body[start:point+radius+1])
        block[point-start] = 'command-opcode'
        windows[str(radius)] = describe(block)
    return windows


def _loadout_width(module, writers):
    """Count the regular sequence of descriptor writes in the loadout helper."""
    widths = set()
    for body, site in writers:
        for function in calls(body[site+2:site+24]):
            helper = module.functions.get(function, ())
            if len(helper) < 8 or helper[:2] != ('local.get 1', 'local.get 0'):
                continue
            descriptor = helper[2]
            if not descriptor.startswith('call '):
                continue
            count, tail = divmod(len(helper)-3, 5)
            if tail or count == 0:
                continue
            if all(helper[3+index*5:8+index*5] == (
                    'local.get 1', f'i32.const {2*(index+1)}', 'i32.add', 'local.get 0', descriptor)
                    for index in range(count)):
                widths.add(count + 1)
    return only(widths)


def _packet_payload(body, point):
    """Stop at the queue counter increment, before packet ownership transfers."""
    for at, row in section_match(body[point+2:], (None, None, None, None,
                                                'i32.const 1', 'i32.add', None)):
        offset = memory_offset(row[2], 'i32.load')
        if (row[0] == row[1] and row[0].startswith('local.get ')
                and row[3].startswith('local.tee ') and offset is not None
                and memory_offset(row[6], 'i32.store') == offset):
            return body[point+2:point+2+at]
    return ()


def _empty_packet(body, point):
    payload = _packet_payload(body, point)
    return (len(payload) == 3 and payload[0].startswith('local.get ')
            and payload[1:] == ('i32.const 1', 'i32.store offset=16')
            and any(row[0] == payload[0] for _, row in section_match(
                body[max(0, point-23):point], (None, None, 'i32.store offset=20'))))


def _bonus_command(module, pool):
    producers = defaultdict(list)
    for function, point, opcode in pool:
        producers[function].append((point, opcode))
    found = set()
    for function, body in module.functions.items():
        if 'f64.const 0x1.437p+16' not in body:
            continue
        control = _control(body)
        if control is None:
            continue
        bounds, _, branches, predecessors = control
        for at, op in enumerate(body):
            # The automatic activation path rejects an unexpired 82,800-second
            # cooldown. Follow its enclosing block, including an outlined sender.
            if (op != 'f64.const 0x1.437p+16' or at < 2
                    or body[at-1] != 'f64.load' or body[at+1:at+2] != ('f64.add',)):
                continue
            comparisons = [(at+2+offset+4, row[-1]) for offset, row in section_match(
                body[at+2:at+26], ('f64.sub', 'f64.const 0x0p+0', 'f64.le', 'i32.eqz', None))
                if row[-1].startswith('br_if ')]
            for test, _ in comparisons:
                target = branches.get(test, [None])[0]
                if (target is None or body[target] != 'block' or bounds[target] <= test
                        or sum(memory_offset(op, 'f64.load') is not None
                               for op in body[at+2:test-4]) != 1
                        or any(op.startswith('f64.') and memory_offset(op, 'f64.load') is None
                               for op in body[at+2:test-4])):
                    continue
                end = bounds[target]
                found.update(opcode for point, opcode in producers[function]
                             if test < point < end and predecessors[point] and _empty_packet(body, point))
                for offset, op in enumerate(body[test+1:end], start=test+1):
                    helper = immediate(op, 'call')
                    sites = producers.get(helper, ())
                    if (len(sites) == 1 and predecessors[offset]
                            and _empty_packet(module.functions[helper], sites[0][0])):
                        found.add(sites[0][1])
    return only(found)


def _renderer_state_payload(body, point):
    """Corroborate the two renderer flags and integer, recovering their order."""
    before = body[max(0, point-96):point]
    inputs = [(row[0], row[2].replace('.set ', '.get '), memory_offset(row[1], 'i32.load8_u'))
              for _, row in section_match(before, (None, None, None))
              if row[0].startswith('local.get ') and row[2].startswith('local.set ')
              and memory_offset(row[1], 'i32.load8_u') is not None]
    if (len(inputs) != 2 or inputs[0][0] != inputs[1][0]
            or inputs[0][2] == inputs[1][2] or inputs[0][1] == inputs[1][1]):
        return None
    payload = _packet_payload(body, point)
    if not payload:
        return None
    buffer = body[point-1]
    flags = {row[1] for row in inputs}
    flag_at = [at for at, row in section_match(payload, (buffer, None, None))
               if row[1] in flags and memory_offset(row[2], 'i32.store8') in (1, 5)]
    words = [at for at, op in enumerate(payload) if op in (
        'i32.store offset=1 align=1', 'i32.store align=1')]
    if (not flag_at or len(words) != 1 or 'i32.shl' not in payload or 'i32.or' not in payload):
        return None
    at = words[0]
    value = at - 1
    if payload[value] in ('i32.rotl', 'i32.rotr'):
        rotation = immediate(payload[value-1], 'i32.const')
        if rotation is None or not 0 < rotation < 32:
            return None
        value -= 2
    if not payload[value].startswith('local.get '):
        return None
    if payload[at] == 'i32.store offset=1 align=1':
        valid_word = value >= 1 and payload[value-1] == buffer
    else:
        valid_word = value >= 2 and payload[value-2:value] == (buffer, 'i32.add')
    if not valid_word:
        return None
    return ['B', 'I'] if min(flag_at) < at else ['I', 'B']


def _byte_write_sources(body):
    """Keep only byte provenance shared by every reachable local value."""
    sources, scopes, writes, live = {}, [], {}, True
    for at, op in enumerate(body):
        operator = op.split(' ', 1)[0]
        if operator in ('block', 'loop', 'if'):
            if operator == 'loop':
                # A backedge may carry a later assignment into the next read.
                depth = 1
                for nested in body[at+1:]:
                    kind = nested.split(' ', 1)[0]
                    if kind in ('block', 'loop', 'if'):
                        depth += 1
                    elif kind == 'end':
                        depth -= 1
                        if not depth:
                            break
                    elif kind in ('local.set', 'local.tee'):
                        sources.pop(nested.split()[-1], None)
            scopes.append(dict(kind=operator, entry=dict(sources) if live else None,
                               exits=[], alternate=False))
        elif operator == 'else':
            if not scopes or scopes[-1]['kind'] != 'if':
                return None
            scope = scopes[-1]
            if live:
                scope['exits'].append(dict(sources))
            sources = dict(scope['entry'] or {})
            live, scope['alternate'] = scope['entry'] is not None, True
        elif operator == 'end':
            if not scopes:
                return None
            scope = scopes.pop()
            paths = scope['exits']
            if live:
                paths.append(sources)
            if scope['kind'] == 'if' and not scope['alternate'] and scope['entry'] is not None:
                paths.append(scope['entry'])
            sources = {key: value for key, value in paths[0].items()
                       if all(path.get(key) == value for path in paths[1:])} if paths else {}
            live = bool(paths)
        elif operator in ('br', 'br_if'):
            label = immediate(op, operator)
            if label is None or label >= len(scopes):
                return None
            if live and scopes[-label-1]['kind'] != 'loop':
                scopes[-label-1]['exits'].append(dict(sources))
            if operator == 'br':
                sources, live = {}, False
        elif operator in ('br_table', 'return', 'try', 'try_table'):
            return None
        elif live and operator in ('local.set', 'local.tee'):
            target = op.split()[-1]
            offset = memory_offset(body[at-1], 'i32.load8_u') if at else None
            if at >= 2 and offset is not None and body[at-2].startswith('local.get '):
                sources[target] = (body[at-2], offset)
            elif at and body[at-1].startswith('local.get '):
                source = sources.get(body[at-1].split()[-1])
                if source is not None:
                    sources[target] = source
                else:
                    sources.pop(target, None)
            else:
                sources.pop(target, None)
        elif live and memory_offset(op, 'i32.store8') is not None:
            writes[at] = dict(sources)
    return writes


def _environment_payload(module, body, point, string_writer):
    """Follow three known string writes and the byte inputs between them."""
    payload = _packet_payload(body, point)
    targets = calls(payload)
    helper = module.functions.get(string_writer, ())
    if (targets.count(string_writer) != 3
            or not set(targets) <= {string_writer, *calls(helper)}
            or any(op.startswith(('f32.store', 'f64.store', 'i32.store16',
                                  'i64.store8', 'i64.store16', 'i64.store32')) or
                   op.split(' ', 1)[0] in ('i32.store', 'i64.store') and 'align=1' in op
                   for op in payload)):
        return None
    writes = _byte_write_sources(payload)
    if writes is None:
        return None
    groups, packed = [[]], [0]
    for at, op in enumerate(payload):
        if at in writes:
            sources = writes[at]
            previous = payload[at-1] if at else ''
            source = sources.get(previous.split()[-1]) if previous.startswith('local.get ') else None
            if source is not None:
                if source in groups[-1]:
                    return None
                groups[-1].append(source)
            elif previous == 'i32.or' and any(
                    payload[j] == 'i32.shl' and payload[j-2].startswith('local.get ')
                    and sources.get(payload[j-2].split()[-1]) in groups[-1]
                    for j in range(max(2, at-3), at-1)):
                packed[-1] += 1
            else:
                return None
        if op == f'call {string_writer}':
            groups.append([])
            packed.append(0)
    # Two packed values can share one byte. Keep unfamiliar bit combinations
    # unresolved rather than counting their logical inputs as separate bytes.
    if (len(groups) != 4 or not any(groups) or
            any(bits > 1 or bits and not group or len(group) > 2
                for group, bits in zip(groups, packed))):
        return None
    schema = []
    for index, group in enumerate(groups):
        schema.extend(['B'] * len(group))
        if index < 3:
            schema.append('string')
    return schema


def _client_commands(module, catalog, world, dispatcher, challenge_callback):
    pool = {}
    for fn, body in module.functions.items():
        if 'i32.store offset=24' not in body or 'i32.store offset=20' not in body:
            continue
        for point, opcode in client_write_sites(body):
            pool[(fn, point, opcode)] = client_windows(body, point)
    ranks = {name: defaultdict(float) for name in catalog}
    for name, row in catalog.items():
        for key, observed in pool.items():
            fn, _, opcode = key
            if ((name == 'world_loaded' and fn != world) or
                    (name == 'initialize_reply' and fn != dispatcher)):
                continue
            # Cheap ordered-window agreement screens the whole module. The
            # smaller windows corroborate a match after nearby code movement.
            for example in row['examples']:
                score = 0.0
                for radius, weight in (('24', 0.15), ('52', 0.35), ('96', 0.50)):
                    a, b = example[radius], observed[radius]
                    width = min(len(a['shape']), len(b['shape']))
                    if width == 0:
                        continue
                    shape = sum(x == y for x, y in zip(a['shape'], b['shape'])) / width
                    detail = sum(x == y for x, y in zip(a['detail'], b['detail'])) / width
                    score += weight * (0.72 * shape + 0.28 * detail)
                ranks[name][opcode] = max(score, ranks[name][opcode])
    selected = separated_choices(ranks, cutoff=0.84, margin=0.025)
    # Before an empty initialization request, a state setup block executes.
    # The compiler may split it into another function or move the queue commit.
    # Compare the state setup separately and confirm the packet has one byte.
    for name in ('initialize', 'client_environment', 'passkey_challenge', 'fingerprint'):
        if name in selected or name not in catalog:
            continue
        scores = defaultdict(float)
        for (fn, point, opcode), windows in pool.items():
            if opcode in selected.values() or ranks[name].get(opcode, 0) < 0.20:
                continue
            if name == 'passkey_challenge' and fn != challenge_callback:
                continue
            body = module.functions[fn]
            if not catalog[name]['payload'] and not any(
                    window[0].startswith('local.get ') for _, window in section_match(
                        body[point+2:point+9], (None, 'i32.const 1', 'i32.store offset=16'))):
                continue
            for example in catalog[name]['examples']:
                old, new = example['96']['detail'], windows['96']['detail']
                a, b = old.index('command-opcode'), new.index('command-opcode')
                left = SequenceMatcher(None, old[max(0, a-96):a-20],
                                       new[max(0, b-96):b-20], autojunk=False).ratio()
                right = SequenceMatcher(None, old[a+1:a+90], new[b+1:b+90], autojunk=False).ratio()
                score = {'initialize': left, 'client_environment': (left + right) / 2,
                         'passkey_challenge': right,
                         'fingerprint': SequenceMatcher(None, example['96']['shape'],
                                                        windows['96']['shape'], autojunk=False).ratio()}[name]
                scores[opcode] = max(scores[opcode], score)
        cutoff = 0.86 if name == 'client_environment' else 0.90
        selected.update(separated_choices({name: scores}, cutoff, 0.08))
    environments = {}
    if 'client_environment' in catalog and 'nickname' in selected:
        strings = {target for fn, point, opcode in pool if opcode == selected['nickname']
                   if len(targets := calls(_packet_payload(module.functions[fn], point))) == 1
                   for target in targets}
        if (string_writer := only(strings)) is not None:
            environments = {opcode: schema for fn, point, opcode in pool
                            if opcode == selected.get('client_environment') or opcode not in selected.values()
                            if (schema := _environment_payload(module, module.functions[fn],
                                                               point, string_writer)) is not None}
        if 'client_environment' not in selected and (opcode := only(environments)) is not None:
            selected['client_environment'] = opcode
    if 'renderer_state' in catalog and 'renderer_state' not in selected:
        producers = [{fn for fn, _, opcode in pool if opcode == selected.get(name)}
                     for name in ('renderer_scale', 'settings')]
        functions = set.intersection(*producers)
        states = {opcode for fn, point, opcode in pool
                  if fn in functions and opcode not in selected.values()
                  and _renderer_state_payload(module.functions[fn], point) is not None}
        if (opcode := only(states)) is not None:
            selected['renderer_state'] = opcode
    if 'select_loadout' in catalog and 'select_loadout' not in selected:
        loadouts = {opcode for fn, site, opcode in pool if opcode not in selected.values()
                    and _loadout_width(module, [(module.functions[fn], site)]) is not None}
        if (opcode := only(loadouts)) is not None:
            selected['select_loadout'] = opcode
    if 'initialize' in catalog and 'initialize' not in selected and 'client_environment' in selected:
        producers = {fn for fn, _, opcode in pool if opcode == selected['client_environment']}
        context = producers | {target for fn in producers for target in calls(module.functions[fn])}
        empty = {opcode for fn, point, opcode in pool
                 if fn in context and opcode not in selected.values()
                 and (payload := _packet_payload(module.functions[fn], point))
                 and payload == (payload[0], 'i32.const 1', 'i32.store offset=16')
                 and payload[0].startswith('local.get ')}
        if (opcode := only(empty)) is not None:
            selected['initialize'] = opcode
    if ('activate_bonus' in catalog
            and (opcode := _bonus_command(module, pool)) is not None and opcode not in selected.values()):
        selected['activate_bonus'] = opcode
    payloads = {name: catalog[name]['payload'] for name in selected}
    if selected.get('client_environment') in environments:
        payloads['client_environment'] = environments[selected['client_environment']]
    if 'renderer_state' in selected:
        schemas = {tuple(schema) for fn, point, opcode in pool
                   if opcode == selected['renderer_state']
                   and (schema := _renderer_state_payload(module.functions[fn], point)) is not None}
        if (schema := only(schemas)) is not None:
            payloads['renderer_state'] = list(schema)
    if 'select_loadout' in selected:
        width = _loadout_width(module, ((module.functions[fn], site)
                                       for fn, site, opcode in pool
                                       if opcode == selected['select_loadout']))
        if width is None:
            payloads.pop('select_loadout')
        else:
            payloads['select_loadout'] = ['B'] + ['descriptor'] * width
    return selected, payloads


def _bonus_storage(functions):
    found = set()
    cycle = (None, 'f64.load', 'f64.const 0x1.437p+16', 'f64.add',
             'f64.const 0x1.437p+16', 'f64.add')
    for body in functions:
        if 'i32.rem_u' not in body or 'f64.const 0x1.437p+16' not in body:
            continue
        for at, row in section_match(body, cycle):
            activated = immediate(row[0], 'i32.const')
            for _, counter in section_match(body[at+6:at+40],
                                             (None, 'i32.load', 'i32.const 7', 'i32.rem_u')):
                streak = immediate(counter[0], 'i32.const')
                if activated is not None and streak is not None:
                    found.add((activated, streak))
    return only(found)


def _stack_offset(body, point, local, stack, predecessors):
    todo, visited, offsets = [(point, local)], set(), set()
    while todo:
        point, local = todo.pop()
        if local == stack:
            offsets.add(0)
            continue
        if not local.startswith('local.get ') or not predecessors[point]:
            return None
        if (point, local) in visited:
            continue
        visited.add((point, local))
        writes = {local.replace('.get ', '.set '), local.replace('.get ', '.tee ')}
        for previous in predecessors[point]:
            if body[previous] not in writes:
                todo.append((previous, local))
            elif previous and body[previous-1].startswith('local.get '):
                todo.append((previous-1, body[previous-1]))
            elif (previous >= 3 and body[previous-3] == stack
                    and (offset := immediate(body[previous-2], 'i32.const')) is not None
                    and body[previous-1] in ('i32.add', 'i32.sub')):
                offsets.add(offset if body[previous-1] == 'i32.add' else -offset)
            else:
                return None
    return only(offsets)


def _profile_bonus(module, body, ranges):
    storage = _bonus_storage(module.functions.values())
    if (storage is None or body[:1] != ('global.get 0',) or len(body) < 4
            or body[2] != 'i32.sub' or not body[3].startswith('local.tee ')
            or (control := _control(body)) is None):
        return {}
    stack, predecessors = body[3].replace('.tee ', '.get '), control[3]
    copies = []
    for at, row in section_match(body, (None, None, None, None, 'drop')):
        destination = immediate(row[0], 'i32.const')
        size = immediate(row[2], 'i32.const')
        helper = module.functions.get(immediate(row[3], 'call'), ())
        if destination is None or size is None or size <= 0:
            continue
        if ('memory.copy' not in helper and not ('loop' in helper and any(
                section_match(helper, (None, None, 'i32.load8_u', 'i32.store8'))))):
            continue
        source = _stack_offset(body, at+1, row[1], stack, predecessors)
        if source is not None:
            copies.append((destination, source, size))
    found = defaultdict(set)
    for tag, (start, end) in ranges.items():
        for at, row in section_match(body[start:end], (None, None, None)):
            helper = module.functions.get(immediate(row[2], 'call'), ())
            if not row[0].startswith('local.get '):
                continue
            if ('f64.load offset=1 align=1' in helper and 'f64.const inf' in helper
                    and 'f64.store' in helper and 'i32.store8 offset=8' in helper):
                role, address, width = 'bonus_activated_at', storage[0], 9
            elif helper.count('i32.const 127') >= 4 and 'i32.store' in helper and 'f64.store' not in helper:
                role, address, width = 'bonus_streak', storage[1], 4
            else:
                continue
            offset = _stack_offset(body, start+at+1, row[1], stack, predecessors)
            if offset is not None and any(
                    destination + offset - source == address and 0 <= offset-source <= size-width
                    for destination, source, size in copies):
                found[role].add(tag)
    return {role: tag for role, tags in found.items() if (tag := only(tags)) is not None}


def _profile(module, branch):
    if not branch:
        return {}

    def extension_switch(body):
        # Former compilers branched past the explicit switch for the default.
        return only(index for index, labels, _ in switches(body)
                    if 14 < len(labels) < 28 and labels[:-1] == list(range(len(labels)-1))
                    and labels[-1] >= len(labels)-1)

    reader = only(fn for fn in calls(branch) if 4000 < len(module.functions.get(fn, ())) < 10000
                  and 'i32.load8_u' in module.functions[fn] and 'i64.store align=4' in module.functions[fn]
                  and extension_switch(module.functions[fn]) is not None)
    if reader is None:
        return {}
    body = module.functions[reader]
    version = only(value for _, window in section_match(body[:900], ('end', None, None, 'i32.ne', 'br_if 0'))
                   if window[1].startswith('local.get ') and
                   (value := immediate(window[2], 'i32.const')) is not None and 0 < value < 100)
    result = {'version': version} if version is not None else {}
    index = extension_switch(body)
    ranges = next(ranges for at, _, ranges in switches(body) if at == index)
    minimum = immediate(body[index-2], 'i32.const')
    if minimum is None or body[index-1] != 'i32.sub':
        return result
    tag = only(value for _, window in section_match(body[max(0,index-110):index],
                                                    (None, 'i32.xor', None, 'i32.eqz'))
               if (value := immediate(window[0], 'i32.const')) is not None and
               window[2].startswith('local.tee '))
    if tag is not None:
        result.update(tag_xor=tag, tag_end=tag)
    comparisons = Counter()
    for _, window in section_match(body[500:index], (None, 'i32.ne', 'br_if 0')):
        if (value := immediate(window[0], 'i32.const')) is not None and 64 < value < 16000:
            comparisons[value] += 1
    count = only(value for value, frequency in comparisons.items() if frequency == 2 and value > 255)
    if count is not None:
        result['inventory_count'] = count
    progress = only(value for _, window in section_match(body[500:index],
                    ('i32.const 1', 'i32.add', None, None, 'i32.ne', 'br_if 0'))
                    if window[2].startswith('local.tee ') and
                    (value := immediate(window[3], 'i32.const')) is not None and 64 < value <= 255)
    if progress is not None:
        result['progress_bytes'] = progress
    for label, (start, end) in ranges.items():
        branch = body[start:end]
        if len(branch) > 1200:
            continue
        padded_bits = [_width for _, window in section_match(
            branch, ('i32.const 0', None, None, 'i32.sub', None, 'drop'))
            if (_width := immediate(window[1], 'i32.const')) is not None and
            window[2].startswith('local.get ') and window[4].startswith('call ')]
        if 14 in padded_bits and 'i64.load offset=6 align=1' in branch:
            result.update(talents=label+minimum, talent_bytes=14)
        if 2 in padded_bits and 'i32.load16_u align=1' in branch:
            result['visited_maps'] = label+minimum
        for helper in set(calls(branch)):
            operations = module.functions.get(helper, ())
            widths = Counter(value for i, op in enumerate(operations[:-1])
                             if operations[i+1].startswith('call ') and
                             (value := immediate(op, 'i32.const')) is not None and 32 < value < 512)
            gallery = only(value for value, frequency in widths.items() if frequency >= 3)
            if 400 < len(operations) < 1400 and gallery is not None and 'i32.load8_u' in operations:
                result.update(gallery=label+minimum, gallery_species=gallery)
    result.update(_profile_bonus(module, body, {label+minimum: span for label, span in ranges.items()}))
    return result


def recognize_commands(module, dispatch, world, catalog):
    dispatcher = dispatch.get('dispatcher')
    inbound, server_payloads, profile_branch, challenge_callback = _server_commands(
        module, dispatcher, catalog['server'])
    outbound, client_payloads = _client_commands(module, catalog['client'], world, dispatcher,
                                                 challenge_callback)
    body = module.functions.get(dispatcher, ())
    if inbound.get('initialize') == 0 and 'initialize_reply' in outbound:
        _, default, base = server_cases(body)
        reply = outbound['initialize_reply']
        if default and base is not None and reply < base:
            # Preserve the request/reply opcode when it reaches the same
            # verified default reader as the canonical zero.
            inbound['initialize'] = reply
    if 'initialize' not in inbound and 'initialize_reply' in outbound:
        cases, _, _ = server_cases(body)
        replies = [opcode for opcode, bounds in cases.items()
                   if any(value == outbound['initialize_reply']
                          for _, value in client_write_sites(body[slice(*bounds)]))]
        if (opcode := only(replies)) is not None:
            inbound['initialize'] = opcode
            server_payloads['initialize'] = catalog['server']['initialize']['payload']
    if 'initialize' in catalog['server'] and 'initialize' not in inbound and 'initialize_reply' in outbound:
        cases, default, base = server_cases(body)
        opcode = outbound['initialize_reply']
        if default and opcode not in cases and base is not None and (opcode < base or opcode >= base+64):
            if 'initialize' in match_roles({'initialize': catalog['server']['initialize']['examples']},
                                           {True: describe(body[slice(*default)])}, cutoff=0.92, margin=0):
                inbound['initialize'] = opcode
                server_payloads['initialize'] = catalog['server']['initialize']['payload']
    profile = _profile(module, profile_branch)
    if len(client_payloads.get('select_loadout', ())) > 1:
        profile['equipment_slots'] = len(client_payloads['select_loadout']) - 1
    return dict(clientCommands=outbound, clientPayloads=client_payloads,
                serverCommands=inbound, serverPayloads=server_payloads, profile=profile,
                unnamedServerPayloads=_numeric_server_payloads(body, inbound, catalog.get('numericServer', {})))
