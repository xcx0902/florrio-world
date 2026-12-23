"""Find command writes and dispatcher branches, then match their payload readers."""

from collections import Counter, defaultdict
from difflib import SequenceMatcher

from .full import _control
from .instructions import calls, delta_mask, immediate, memory_offset, only, section_match, switches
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


def server_branch(body, opcode):
    cases, default, base = server_cases(body)
    bounds = cases.get(opcode)
    if bounds is None and base is not None and opcode < base:
        bounds = default
    return body[slice(*bounds)] if bounds else ()


def _checked_command(branch):
    """Normalize a sticky reader-error check around the dispatcher's apply guard."""
    if len(branch) < 15:
        return branch
    zero, reset, error, negate, success, failure, close = branch[-7:]
    if (zero != 'i32.const 0' or not reset.startswith('local.set ')
            or not error.startswith('local.get ') or negate != 'i32.eqz'
            or not success.startswith('br_if ') or not failure.startswith('br ')
            or success.replace('br_if ', 'br ') == failure or close != 'end'):
        return branch
    # The same cached byte must skip the effect and decide the dispatch outcome.
    cache = error.replace('.get ', '.tee ')
    guard = ('block', None, None, cache, 'br_if 0', 'local.get 2', 'br_if 0')
    start = only(at for at, row in section_match(branch, guard)
                 if row[1].startswith('local.get ') and memory_offset(row[2], 'i32.load8_u') is not None)
    if (start is None or error == guard[5] or error in branch[start+7:-5]
            or cache in branch[start+7:] or error.replace('.get ', '.set ') in branch[start+7:]):
        return branch
    control = _control(branch[:-1])
    if not control or control[0][start] > len(branch)-8:
        return branch
    end = control[0][start]
    if end == len(branch)-8:
        action = (guard[5], success) + branch[start+7:end]
    else:
        # A string destructor or other cleanup still runs when apply is skipped.
        action = (guard[5], 'i32.eqz', 'if') + branch[start+7:-7]
    return branch[:start] + action + (success.replace('br_if ', 'br '), close)


def _transition_address(body, value):
    if (len(body) < 5 or body[0] != 'local.get 2' or not body[1].startswith('br_if ')
            or body[3:5] != (f'i32.const {value}', 'i32.store8')):
        return None
    return immediate(body[2], 'i32.const')


def _extended_transition(branches):
    # Some builds append the same notification routine after both effects.
    # Require a shared flag, the extra start effect and matching notification
    # calls, rather than accepting arbitrary long stores of zero and one.
    pairs = []
    for end_key, end in branches.items():
        address = _transition_address(end, 0)
        if address is None or not calls(end):
            continue
        for start_key, start in branches.items():
            if len(start) <= len(end) or _transition_address(start, 1) != address:
                continue
            split = len(start) - len(end) + 5
            tail = start[split:]
            if (calls(start[5:split]) and calls(tail) == calls(end)
                    and describe(tail)['shape'] == describe(end[5:])['shape']):
                pairs.append((end_key, start_key))
    return only(pairs)


def _identity_reader(module, branch):
    # When the string reader isn't inlined, verify its NUL scan and the key
    # used by the guarded string consumer, not the helper number or address.
    scan = ('i32.store offset=8', None, None, 'i32.add', 'i32.load8_u', 'i32.eqz')
    if any(section_match(branch, ('i32.load8_u', 'i32.eqz', 'br_if 1'))):
        for at, row in section_match(branch, ('i32.and', 'br_if 0', None)):
            address = immediate(row[2], 'i32.const')
            if (address is not None and address >= 0 and 'loop' in branch[:at]
                    and any(tail[-1].startswith('call ') for _, tail in section_match(
                        branch[at+3:at+16], ('i32.lt_s', 'select', None)))
                    and module.data_at(address, 14) == b'cp6_player_id\0'):
                return True
    for index, row in section_match(branch, (None, 'i32.eqz', 'if', None)):
        address = immediate(row[3], 'i32.const')
        if (not row[0].startswith('local.get ') or address is None or address < 0
                or index == 0 or (reader := immediate(branch[index-1], 'call')) is None
                or calls(branch[:index]) != [reader]):
            continue
        helper = module.functions.get(reader, ())
        if (any(section_match(helper, scan))
                and any(consumer[2].startswith('call ') for _, consumer in section_match(
                    branch[index+4:], ('i32.lt_s', 'select', None, 'end')))
                and module.data_at(address, len(b'cp6_player_id\0')) == b'cp6_player_id\0'):
            return True
    return False


def _hit_flash_payload(reader):
    """Check the handle and amount reads, optionally preceded by one flag."""
    packed = 'i32.store offset=12' in reader
    if packed:
        bit = reader.index('i32.store offset=12')
        if (reader[:bit].count('i32.load8_u') != 1
                or not any(section_match(reader[bit:], ('i32.const 1', 'i32.and', 'end')))):
            return None
    if (reader.count('i32.load8_u') != 5 + packed
            or reader.count('i32.store offset=8') != 5 + packed
            or reader.count('i32.store offset=12') != int(packed)
            or not any(section_match(reader, ('i32.const 24', 'i32.shl', 'i32.or')))):
        return None
    handle = only(offset for op in reader if (offset := memory_offset(op, 'i32.store')) is not None
                  and offset not in (8, 12))
    bytes_written = [offset for op in reader if (offset := memory_offset(op, 'i32.store8')) is not None]
    if handle is not None and sorted(bytes_written) == list(range(handle+4, handle+5+packed)):
        return ['packed_bool'] * packed + ['I', 'B']
    return None


def _copied_hit_flash_payload(reader, effect):
    """Follow a bit, handle and amount through a six-byte stack copy."""
    if len(reader) < 9 or calls(reader):
        return None
    frame = reader[-8]
    source = memory_offset(reader[-2], 'i32.load')
    target = memory_offset(reader[-1], 'i32.store')
    if (source is None or target is None or abs(source-target) < 6
            or not frame.startswith('local.get ') or reader[-7] != frame
            or frame.replace('.get ', '.set ') in reader or frame.replace('.get ', '.tee ') in reader
            or reader[-4:-2] != (frame, frame)
            or memory_offset(reader[-6], 'i32.load16_u') != source+4
            or memory_offset(reader[-5], 'i32.store16') != target+4):
        return None
    fixed = only(at for at, _ in section_match(reader, (frame, 'block (result i32)')))
    if (fixed is None or _hit_flash_payload(reader[fixed:-8]) != ['I', 'B']
            or memory_offset(reader[-9], 'i32.store8') != source+4):
        return None
    # A general bit reader advances the bit cursor, then masks the input byte
    # with 1 << old_cursor. The fixed-width reads start on the following byte.
    prefix = reader[:fixed]
    bit = ('i32.load8_u', None, None, None, 'i32.load offset=12', None,
           'i32.const 1', 'i32.add', None, 'i32.store offset=12',
           'i32.const 1', None, 'i32.shl', None, 'i32.and', None)
    if prefix.count('i32.load8_u') != 1:
        return None
    for at, row in section_match(prefix, bit):
        if (row[2] != row[3] or not row[2].startswith('local.get ')
                or not row[5].startswith('local.tee ') or row[5].replace('.tee ', '.get ') != row[11]
                or not row[1].startswith('local.set ') or row[1].replace('.set ', '.get ') != row[13]
                or not row[8].startswith('local.tee ') or not row[15].startswith('local.set ')
                or len({row[8].replace('.tee ', '.get '), row[11], row[13]}) != 3):
            continue
        flag = row[15].replace('.set ', '.get ')
        tail = prefix[at+len(bit):]
        # The compiler may canonicalize the mask to 0/1 on either path.
        if any(op in (row[15], flag.replace('.get ', '.tee '))
               and tail[i-3:i] != (flag, 'i32.const 0', 'i32.ne') for i, op in enumerate(tail)):
            continue
        output = f'i32.store8 offset={source+5}'
        if output not in tail or any(op.startswith('i32.store8') and (
                op != output or tail[i-2:i] != (frame, flag)
                and tail[i-4:i] != (frame, flag, 'i32.const 0', 'i32.ne')) for i, op in enumerate(tail)):
            continue
        strength = (frame, f'i32.load8_u offset={target+4}', 'f64.convert_i32_u',
                    'f64.const 0x1.fep+7', 'f64.div')
        # The copied bytes must be consumed as one record: the full handle,
        # normalized amount, and copied flag all participate in the effect.
        consumed_handle = any(section_match(effect, (frame, f'i32.load offset={target}')))
        consumed_flag = any(section_match(effect, (frame, f'i32.load8_u offset={target+5}', 'if')))
        if consumed_handle and consumed_flag and any(section_match(effect, strength)):
            return ['packed_bool', 'I', 'B']
    return None


def _extended_hit_flash(branches, examples):
    # Match the effect from the dispatcher's apply guard up to the reviewed
    # handler length. Both the wire prefix and subsequent effects can vary.
    samples = []
    for example in examples:
        shape = example['shape']
        if 'br_if' not in shape:
            continue
        guard = shape.index('br_if') - 1
        if guard >= 0 and shape[guard] == 'local.get' and shape[-2:] == ['br', 'end']:
            samples.append({part: example[part][guard:-2] for part in ('shape', 'detail')})
    if not samples:
        return None
    length = min(len(sample['shape']) for sample in samples)
    candidates, payloads = {}, {}
    for key, branch in branches.items():
        guard = next((at for at in range(len(branch)-length+1)
                      if branch[at].startswith('local.get ') and branch[at+1].startswith('br_if ')), None)
        if guard is None:
            continue
        reader, effect = branch[:guard], branch[guard:]
        if payload := _hit_flash_payload(reader) or _copied_hit_flash_payload(reader, effect):
            candidates[key] = describe(effect[:length])
            payloads[key] = payload
    result = match_roles({'hit_flash': samples}, candidates, cutoff=0.91, margin=0.034)
    if 'hit_flash' in result:
        key = result['hit_flash']
        return key, payloads[key]
    return None


def _initialization_reader(branches, settings, assigned):
    """The initialization blob sets the ready flag tested by the settings reader."""
    reader = next(iter(calls(settings)), None)
    flags = {row[0] for _, row in section_match(settings, (None, 'i32.load8_u', 'i32.eqz', 'if'))
             if row[0].startswith('i32.const ')}
    # Ignore lazy one-time setup shared by several blob readers. The settings
    # path tests readiness but does not establish it itself.
    flags.difference_update(row[0] for _, row in section_match(settings, (None, 'i32.const 1', 'i32.store8')))
    if reader is None or not flags:
        return []
    matches = []
    for key, branch in branches.items():
        if key in assigned or calls(branch)[:1] != [reader]:
            continue
        for at, row in section_match(branch, (None, 'i32.const 1', 'i32.store8')):
            if row[0] in flags and any(section_match(branch[:at], (row[0], 'i32.load8_u'))):
                matches.append(key)
                break
    return matches


def _guarded_readers(branches):
    """Separate the wire reads from effects guarded by apply and a sticky error bit."""
    guard = ('i32.load8_u offset=16', None, 'block', 'local.get 2', 'br_if 0',
             None, 'i32.const 1', 'i32.and', 'br_if 0')
    for key, branch in branches.items():
        matches = [i for i, row in section_match(branch, guard)
                   if i and branch[i-1].startswith('local.get ') and row[1].startswith('local.set ')
                   and row[5] == row[1].replace('.set ', '.get ')]
        if len(matches) == 1:
            at = matches[0]
            yield key, branch[:at-1], branch[at+len(guard):]


def _guarded_commands(module, branches):
    empty, blobs, choices = {}, defaultdict(dict), defaultdict(set)
    for key, reader, effect in _guarded_readers(branches):
        if not reader:
            empty[key] = ('local.get 2', 'br_if 0') + effect
            continue
        if targets := calls(reader):
            if (len(targets) == 1 and 'i64.const 0' in reader
                    and reader[-1].startswith('local.set ') and 'i32.add' in reader):
                blobs[targets[0]][key] = effect
            continue
        # Count only the reads before the guard. Inlined effects frequently
        # contain additional floats and bytes unrelated to the packet.
        floats = reader.count('f32.load align=1')
        octets = reader.count('i32.load8_u')
        rotations = reader.count('i32.rotl') + reader.count('i32.rotr')
        varints = sum(1 for _ in section_match(reader, ('i32.const 28', 'i32.shl')))
        if floats == 4 and not octets and reader.count('i32.reinterpret_f32') == floats:
            choices['lightning_arc'].add(key)
        if rotations == 1 and not varints and any(section_match(
                reader, ('i32.load8_u', 'i32.const 24', 'i32.shl', 'i32.or'))):
            if floats == 1 and octets == 5 and 'i32.store offset=12' not in reader:
                choices['combat_number'].add(key)
            if (not floats and octets == 6 and 'i32.store offset=12' in reader
                    and any(section_match(reader, ('i32.const 1', None, 'i32.shl', 'i32.and')))
                    and _copied_flash_members(reader, effect)):
                choices['hit_flash'].add(key)
        # A bounded descriptor precedes one count (pickup) or two counts
        # after a leading byte (craft result).
        check = (None, 'i32.sub', 'i32.const 255', 'i32.and', None, 'i32.lt_u')
        for at, row in section_match(reader, check):
            limit, span = immediate(row[0], 'i32.const'), immediate(row[4], 'i32.const')
            if (not limit or not span or limit+span != 257 or 'i32.const 28' in reader[:at]
                    or 'i32.const 7' not in reader[:at]):
                continue
            if varints == 1 and octets == 5 and not reader[:at].count('i32.load8_u'):
                choices['pickup_notice'].add(key)
            if varints == 2 and octets == 10 and reader[:at].count('i32.load8_u') == 1:
                choices['craft_result'].add(key)
    if pair := _extended_transition(empty):
        choices['warp_end'].add(pair[0])
        choices['warp_start'].add(pair[1])
    callback = None
    for reader, effects in blobs.items():
        wrapped = {}
        requests = []
        for key, effect in effects.items():
            targets = calls(effect)
            if len(targets) == 3 and targets[1] == targets[2] and targets[0] != targets[1]:
                wrapped[key] = (f'call {reader}',) + module.functions.get(targets[0], ())
            for fn in set(targets):
                if request := _challenge_request(module.functions.get(fn, ())):
                    requests.append((key, fn, request[1]))
        for key, handler in wrapped.items():
            if not any(delta_mask(handler, i) is not None for i, _, _ in switches(handler)):
                continue
            init = _initialization_reader(wrapped, handler, {key})
            if len(init) == 1:
                choices['settings'].add(key)
                choices['initialize'].add(init[0])
        if len(requests) == 1:
            key, callback, mode = requests[0]
            choices['passkey_challenge'].add(key)
            # Failure clears the pending mode and invokes the same cleanup
            # as the unknown-credential blob.
            for opcode, code in empty.items():
                fn = immediate(code[2], 'call')
                failure = module.functions.get(fn, ())
                if failure[:3] != (mode, 'i32.const 0', 'i32.store8') or len(failure) < 4:
                    continue
                cleanup = immediate(failure[3], 'call')
                linked = [n for n, effect in effects.items() if cleanup in calls(effect)
                          and 'version' not in _profile(module, effect)]
                if len(linked) == 1:
                    choices['passkey_failed'].add(opcode)
                    choices['passkey_unknown'].add(linked[0])
    return {role: next(iter(ids)) for role, ids in choices.items() if len(ids) == 1}, callback


def _copied_flash_members(reader, effect):
    """Check adjacent handle, amount and flag through the stack copy."""
    source = memory_offset(reader[-2], 'i32.load')
    target = memory_offset(reader[-1], 'i32.store')
    return (source is not None and target is not None
            and memory_offset(reader[-6], 'i32.load16_u') == source+4
            and memory_offset(reader[-5], 'i32.store16') == target+4
            and all(f'i32.store8 offset={source+byte}' in reader for byte in (4, 5))
            and f'i32.load offset={target}' in effect
            and all(f'i32.load8_u offset={target+byte}' in effect for byte in (4, 5)))


def _server_commands(module, dispatcher, catalog):
    body = module.functions.get(dispatcher, ())
    cases, default, base = server_cases(body)
    if not cases:
        return {}, {}, None, None
    branches = {opcode: body[start:end] for opcode, (start, end) in cases.items()}
    if default:
        branches[None] = body[slice(*default)]
    branches = {key: _checked_command(branch) for key, branch in branches.items()}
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
    elif pair := _extended_transition(branches):
        for name, key in zip(('warp_end', 'warp_start'), pair):
            if key is not None or base > 0:
                roles[name] = key if key is not None else 0
    positions = {key: describe(branch) for key, branch in branches.items()}
    choice = match_roles({name: row['examples'] for name, row in catalog.items()
                          if name not in ('warp_start', 'warp_end')},
                         positions, cutoff=0.87, margin=0.023)
    guarded, challenge_callback = _guarded_commands(module, branches)
    for role, key in guarded.items():
        if role in catalog and role not in roles and role not in choice and key not in choice.values():
            choice[role] = key
    if 'identity' in catalog and 'identity' not in choice:
        identities = [key for key, branch in branches.items()
                      if key not in choice.values() and _identity_reader(module, branch)]
        if len(identities) == 1:
            choice['identity'] = identities[0]
    flash = None
    if 'hit_flash' in choice and choice['hit_flash'] == guarded.get('hit_flash', -1):
        flash = (choice['hit_flash'], ['packed_bool', 'I', 'B'])
    if 'hit_flash' in catalog and 'hit_flash' not in choice:
        flash = _extended_hit_flash({key: branch for key, branch in branches.items()
                                     if key not in choice.values()}, catalog['hit_flash']['examples'])
        if flash:
            choice['hit_flash'] = flash[0]
    if 'profile' in catalog and 'profile' not in choice:
        required = {'version', 'inventory_count', 'progress_bytes', 'tag_xor',
                    'gallery', 'talents', 'visited_maps'}
        profiles = [key for key, branch in branches.items()
                    if key not in choice.values() and required <= _profile(module, branch).keys()]
        if len(profiles) == 1:
            choice['profile'] = profiles[0]
    if 'initialize' in catalog and 'initialize' not in choice and 'settings' in choice:
        initializers = _initialization_reader(branches, branches[choice['settings']], choice.values())
        if len(initializers) == 1:
            choice['initialize'] = initializers[0]
    for name, length in READER_PREFIX.items():
        if name in choice or name not in catalog:
            continue
        samples = [{part: row[part][:length] for part in ('shape', 'detail')}
                   for row in catalog[name]['examples'] if len(row['shape']) >= length]
        candidates = {key: describe(branch[:length]) for key, branch in branches.items()
                      if key not in choice.values() and len(branch) >= length}
        choice.update(match_roles({name: samples}, candidates, cutoff=0.91, margin=0.034))
    if 'passkey_challenge' in catalog and 'passkey_challenge' not in choice and 'passkey_unknown' in choice:
        blob_reader = next(iter(calls(branches[choice['passkey_unknown']])), None)
        callbacks = {(key, fn): describe(module.functions[fn])
                     for key, branch in branches.items() if key not in choice.values()
                     if key is not None or base > 0
                     if len(branch) < 180 and calls(branch)[:1] == [blob_reader]
                     for fn in calls(branch)[1:] if 1500 < len(module.functions.get(fn, ())) < 4000}
        extracted = match_roles({'passkey_challenge': catalog['passkey_challenge']['examples']},
                                callbacks, cutoff=0.80, margin=0.05)
        if 'passkey_challenge' in extracted:
            choice['passkey_challenge'], challenge_callback = extracted['passkey_challenge']
        else:
            # The callback can lose a large inlined block but still issues
            # an empty challenge request when the response has zero length.
            requests = [(key, fn) for key, fn in callbacks
                        if _challenge_request(module.functions[fn]) is not None]
            if len(requests) == 1:
                choice['passkey_challenge'], challenge_callback = requests[0]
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
        payloads[name] = flash[1] if name == 'hit_flash' and flash else catalog[name]['payload']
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
    for opcode, code, _ in _guarded_readers(branches):
        if count := _string_reads(code):
            result[str(opcode)] = ['string'] * count
    for opcode, branch in branches.items():
        if str(opcode) in result:
            continue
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


def _string_reads(code):
    """Count NUL scans only when they account for all reads after alignment."""
    scan = ('loop', None, None, 'i32.const 1', 'i32.add', None, 'i32.store offset=8',
            None, None, 'i32.add', 'i32.load8_u', 'i32.eqz')
    scans = [(at, row) for at, row in section_match(code, scan)
             if row[2] == row[7] and row[5].startswith('local.tee ')]
    if (not scans or len(scans) != code.count('loop') or len(scans) != code.count('memory.copy')
            or len(scans) != code.count('i32.load8_u') or len(scans) != code.count('i32.store8')):
        return None
    source = only((row[1], row[8]) for _, row in scans)
    if not source:
        return None
    stream, base = source
    start = scans[0][0]
    if (calls(code[:start]) or not stream.startswith('local.get ') or not base.startswith('local.get ')
            or not any(section_match(code[:start], (stream, 'i32.load', base.replace('.get ', '.tee '))))
            or not any(section_match(code[:start], (stream, 'i32.load offset=4')))
            or code[start:].count(stream) != len(scans)
            or any(op.startswith(('f32.load', 'f64.load')) for op in code)
            or any(op in code[start:] for op in (stream.replace('.get ', '.set '),
                                                 stream.replace('.get ', '.tee ')))):
        return None
    # The only required calls allocate a long string. Some string moves
    # also free the previous destination, once per member.
    targets = calls(code)
    if len(targets) not in (len(scans), 2*len(scans)) or len(set(targets[:len(scans)])) != 1:
        return None
    return len(scans)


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


def _loadout_layout(module, writers):
    """Find both the descriptor writer and its repetition count."""
    layouts = set()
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
                layouts.add((immediate(descriptor, 'call'), count + 1))
    return only(layouts)


def _loadout_width(module, writers):
    layout = _loadout_layout(module, writers)
    return layout[1] if layout else None


def _packet_payload(body, point, *, static_queue=False):
    """Stop at the queue counter increment, before packet ownership transfers."""
    for at, row in section_match(body[point+2:], (None, None, None, None,
                                                'i32.const 1', 'i32.add', None)):
        offset = memory_offset(row[2], 'i32.load')
        if (offset is None or not row[3].startswith('local.tee ')
                or memory_offset(row[6], 'i32.store') != offset):
            continue
        if row[0] == row[1] and (row[0].startswith('local.get ')
                                 or static_queue and row[0].startswith('i32.const ')):
            return body[point+2:point+2+at]
        # The queue base may be selected from two static addresses, then
        # saved and immediately reused for the same counter increment.
        if (static_queue and row[0].startswith('local.tee ')
                and row[1] == row[0].replace('.tee ', '.get ')):
            end = point+2+at
            for mask in ((), ('i32.const 1', 'i32.and')):
                start = end-4-len(mask)
                if (start >= point+2 and body[end-1] == 'select'
                        and all(op.startswith('i32.const ') for op in body[start:start+2])
                        and body[start+2].startswith('local.get ')
                        and body[start+3:end-1] == mask):
                    return body[point+2:start]
    return ()


def _varuint_writes(code):
    """The low seven bits and the continuation flag come from the same value."""
    pattern = (None, 'i32.const 127', 'i32.and', 'i32.const -128', 'i32.const 0',
               None, 'i32.const 7', 'i32.shr_u', None, 'select', 'i32.or', 'i32.store8')
    return [at for at, row in section_match(code, pattern)
            if row[0].startswith('local.get ') and row[0] == row[5]
            and row[8] == row[0].replace('.get ', '.tee ')]


def _blob_writer(module, payload):
    """An outlined blob writer prefixes a byte-copy loop with a varuint length."""
    if (len(payload) < 11 or payload[1:3] != ('i32.const 1', 'i32.store offset=16')
            or payload[3:6] != (payload[0], 'i32.const 12', 'i32.add')
            or not payload[6].startswith('local.tee ') or payload[9] != 'i32.add'):
        return None
    target = immediate(payload[10], 'call')
    helper = module.functions.get(target, ())
    length = only(_varuint_writes(helper))
    if length is None:
        return None
    for at, row in section_match(helper, ('loop', None, 'i32.load8_u', None)):
        if at <= length or not row[3].startswith('local.set '):
            continue
        byte = row[3].replace('.set ', '.get ')
        for pos, _ in section_match(helper[at+4:], (byte, 'i32.store8')):
            if ('br_if 0' in helper[at+pos+6:] and row[3] not in helper[at+4:at+pos+4]
                    and row[3].replace('.set ', '.tee ') not in helper[at+4:at+pos+4]):
                return target


def _blob_payload(body, point, string_writer=None):
    """Require a varuint length followed by a byte-copy loop up to the queue commit."""
    if 'i32.const 127' not in body[point+2:point+52]:
        return None
    payload = _packet_payload(body, point, static_queue=True)
    if not payload or payload[1:3] != ('i32.const 1', 'i32.store offset=16'):
        return None
    length = (None, 'i32.const 127', 'i32.and', None, 'i32.const 127', 'i32.gt_u', None,
              'i32.const 7', 'i32.shl', 'i32.or', 'i32.store8')
    start = only(at for at, row in section_match(payload, length)
                 if row[0] == row[3] and row[0].startswith('local.get '))
    if start is None:
        return None
    copy = ('loop', None, 'i32.load8_u', None)
    loop = only(at for at, row in section_match(payload, copy)
                if at > start and row[3].startswith('local.set '))
    if loop is None or not any(section_match(payload[start:loop], (payload[start], 'i32.const 7', 'i32.shr_u'))):
        return None
    source = payload[loop+3].replace('.set ', '.get ')
    write = (source, 'i32.store8', payload[0], None, 'i32.store offset=16')
    at = only(index for index, _ in section_match(payload, write) if index > loop)
    if at is None:
        return None
    if any(op in (payload[loop+3], source.replace('.get ', '.tee ')) for op in payload[loop+4:at]):
        return None
    tail = payload[at+len(write):]
    if tail.count('br_if 0') != 1 or any('.store' in op for op in tail):
        return None
    targets = calls(tail)
    if not targets:
        return ['blob']
    if targets == [string_writer] and tail[-1] == f'call {string_writer}':
        return ['blob', 'string']
    return None


def _resizable_blob_payload(body, point):
    """Recognize an inline blob writer that grows its packet buffer."""
    payload = _packet_payload(body, point, static_queue=True)
    copies = [index for index, op in enumerate(payload) if op == 'memory.copy']
    lengths = [index for index, op in enumerate(payload) if op == 'i32.store offset=16']
    if (not payload or payload[1:3] != ('i32.const 1', 'i32.store offset=16')
            or not _varuint_writes(payload) or len(copies) < 2 or len(lengths) < 2
            or lengths[-1] <= copies[-1]):
        return None
    if not any(index < copies[0] for index in _varuint_writes(payload)):
        return None
    return ['blob']


def _empty_packet(body, point):
    payload = _packet_payload(body, point)
    return (len(payload) == 3 and payload[0].startswith('local.get ')
            and payload[1:] == ('i32.const 1', 'i32.store offset=16')
            and any(row[0] == payload[0] for _, row in section_match(
                body[max(0, point-23):point], (None, None, 'i32.store offset=20'))))


def _challenge_request(body):
    """Join the pending mode and the one-shot empty request in a challenge callback."""
    requests = []
    for point, opcode in client_write_sites(body):
        if not _empty_packet(body, point):
            continue
        prefix = body[:point]
        for at, row in section_match(prefix, (None, 'i32.load8_u', None, 'i32.eqz', None)):
            if (not row[0].startswith('i32.const ') or not row[2].startswith('local.tee ')
                    or not row[4].startswith('br_if ')):
                continue
            for _, guard in section_match(prefix[at+5:], (None, None, None, None, 'i32.const 1', None)):
                flag = memory_offset(guard[1], 'i32.load8_u')
                if (flag is not None and guard[0] == guard[3] and guard[0].startswith('local.get ')
                        and guard[2].startswith('br_if ') and memory_offset(guard[5], 'i32.store8') == flag):
                    requests.append((opcode, row[0]))
    return only(requests)


def _passkey_writers(module, pool, callback, selected, string_writer, blob_writer=None):
    """Corroborate the two modes with a known callback or shared settings writer."""
    request = _challenge_request(module.functions.get(callback, ()))
    if not request:
        return {}
    challenge, state = request
    names = {1: 'passkey_get', 2: 'passkey_create'}
    writers = defaultdict(set)
    outlined = set()
    for fn, point, opcode in pool:
        body = module.functions[fn]
        for _, row in section_match(body[:min(64, point)], (state, 'i32.load8_u', None, 'i32.ne', None)):
            name = names.get(immediate(row[2], 'i32.const'))
            if not name or not row[4].startswith('br_if '):
                continue
            schema = _blob_payload(body, point, string_writer)
            if not schema and blob_writer is not None:
                payload = _packet_payload(body, point, static_queue=True)
                if _blob_writer(module, payload) != blob_writer:
                    continue
                tail = payload[11:]
                if not tail:
                    schema = ['blob']
                elif (calls(tail) == [string_writer] and tail[-1] == f'call {string_writer}'
                      and not any('.store' in op for op in tail)):
                    schema = ['blob', 'string']
                if schema:
                    outlined.add(name)
            if schema:
                writers[name].add((opcode, tuple(schema)))
    matches = {name: only(items) for name, items in writers.items()}
    if (not all(matches.get(name) for name in names.values())
            or len(outlined) != 2 and not any(selected.get(name) == pair[0] for name, pair in matches.items())):
        return {}
    matches['passkey_challenge'] = (challenge, ())
    if len({pair[0] for pair in matches.values()}) != len(matches):
        return {}
    if any(selected.get(name, opcode) != opcode or name not in selected and opcode in selected.values()
           for name, (opcode, _) in matches.items()):
        return {}
    return matches


def _packed_exit_status(module, warp):
    """Warp handling reports multiple statuses with the opcode in the low byte."""
    candidates = set()
    for target in set(calls(warp)):
        body = module.functions.get(target, ())
        statuses = defaultdict(set)
        pattern = (None, 'i32.store offset=24', None, None, 'i32.store offset=20',
                   None, None, 'i32.store16 align=1', None, 'i32.const 2', 'i32.store offset=16')
        for at, row in section_match(body, pattern):
            word = immediate(row[6], 'i32.const')
            if (word is None or not 0 <= word <= 0xffff or (word & 255) >= 128
                    or not row[0].startswith('local.tee ') or row[0].replace('.tee ', '.get ') != row[5]
                    or row[2] != row[8] or not row[2].startswith('local.get ')):
                continue
            if _packet_payload(body, at+6) == row[8:]:
                statuses[word & 255].add(word >> 8)
        candidates.update(opcode for opcode, values in statuses.items() if len(values) > 1)
    return only(candidates)


def _inline_swap(module, pool, selected):
    """Two byte/descriptor pairs, using the same writer as the single-slot commands."""
    sources = {selected.get(name) for name in ('assign_secondary', 'unequip_to_inventory', 'equip_from_inventory')}
    writers = defaultdict(set)
    for fn, point, opcode in pool:
        if opcode not in sources:
            continue
        targets = calls(_packet_payload(module.functions[fn], point, static_queue=True))
        if len(targets) == 1:
            writers[targets[0]].add(opcode)
    writer = only(fn for fn, opcodes in writers.items() if len(opcodes) >= 2)
    if writer is None:
        return None
    command = f'call {writer}'
    swaps = set()
    for fn, point, opcode in pool:
        body = module.functions[fn]
        if opcode in selected.values() or command not in body[point+2:point+32]:
            continue
        payload = _packet_payload(body, point)
        if payload.count(command) != 2 or payload[-1] != command:
            continue
        first = payload.index(command)
        stores = [(i, offset) for i, op in enumerate(payload)
                  if (offset := memory_offset(op, 'i32.store8')) is not None]
        # A fixed first byte can be stored before the opcode is committed.
        if (point >= 4 and body[point-4] == body[point-1] and body[point-2] == 'i32.store8 offset=1'
                and payload[1:3] == ('i32.const 2', 'i32.store offset=16')):
            stores.insert(0, (-1, 1))
        if (len(stores) == 2 and stores[0][0] < first < stores[1][0]
                and stores[0][1] == 1 and stores[1][1] == 0):
            swaps.add(opcode)
    return only(swaps)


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
    # With sufficient capacity both flags can be packed before the first
    # store. The following word then starts at byte two of this same buffer.
    packed = (buffer, None, None, 'i32.const 1', 'i32.shl', 'i32.or', 'i32.store8 offset=1')
    for at, row in section_match(payload, packed):
        if ({row[1], row[2]} == flags and payload[-4:] == (
                'i32.store offset=2 align=1', payload[0], 'i32.const 6', 'i32.store offset=16')
                and payload[-8] == buffer and payload[-7].startswith('local.get ')
                and payload[-5] in ('i32.rotl', 'i32.rotr')
                and 0 < (immediate(payload[-6], 'i32.const') or 0) < 32
                and payload[at+len(row):-8] == (payload[0], 'i32.const 0', 'i32.store offset=12')):
            return ['B', 'I']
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
            if (at >= 3 and payload[at-3] == body[point-1] and payload[at-2].startswith('local.get ')
                    and memory_offset(op, 'i32.store8') == 1
                    and (offset := memory_offset(previous, 'i32.load8_u')) is not None):
                source = (payload[at-2], offset)
            if source is not None:
                if source in groups[-1]:
                    return None
                groups[-1].append(source)
            elif previous == 'i32.shl' and at >= 3 and payload[at-3].startswith('local.get ') and (
                    sources.get(payload[at-3].split()[-1]) in groups[-1]
                    and any(section_match(payload[:at], ('br 1', 'end')))):
                # The alternative path starts with a cleared byte, eliding the OR.
                packed[-1] += 1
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


def ready_flag_slot(helpers, body, point):
    """Trace the byte written into a ready request back to its boolean gate."""
    if (point < 4 or body[point-4] != body[point-1] or not body[point-3].startswith('local.get ')
            or body[point-2] != 'i32.store8 offset=1'):
        return None
    slots = set()
    for _, row in section_match(body[max(0, point-42):point], (None, body[point-3], 'i32.eq', 'br_if 0')):
        reader = helpers.get(immediate(row[0], 'call'), ())
        for _, test in section_match(reader, (None, 'i32.const 2', 'i32.and',
                                              'i32.const 1', 'i32.shr_u', None)):
            if (test[5].startswith('local.set ') and
                    reader[-3:] == (test[5].replace('.set ', '.get '), 'i32.const 1', 'i32.and')
                    and (offset := memory_offset(test[0], 'i32.load8_u')) is not None):
                slots.add(offset)
    return only(slots)


def _producer_context(windows):
    """Exclude serialization and queue code, which change together across commands."""
    window = windows['96']
    end = window['detail'].index('command-opcode')
    return {part: window[part][:end] for part in ('shape', 'detail')}


def _typed_producers(catalog, pool, payloads, string_writer, descriptor):
    """Compare the producer only against roles with the observed payload."""
    types = {}
    for site, code in payloads.items():
        if not code:
            continue
        targets = calls(code)
        if code[1:] == ('i32.const 1', 'i32.store offset=16'):
            types[site] = []
        elif targets == [string_writer] and code[-1] == f'call {string_writer}' and code.count('select') == 2:
            types[site] = ['string']
        elif 'memory.copy' in code:
            integers = _varuint_writes(code)
            # Short values may use an unrolled one/two-byte encoding.
            if not targets and (len(integers) == 1 or (
                    'i32.extend8_s' in code and 'i32.lt_s' in code and code.count('memory.copy') == 1
                    and sum(op.startswith('i32.store8 ') for op in code) == 2)):
                types[site] = ['varuint']
            elif len(integers) == 2 and code[-1] == f'call {descriptor}':
                types[site] = ['varuint', 'varuint', 'descriptor']
    candidates = {site: _producer_context(pool[site]) for site in types}
    examples = {name: [_producer_context(row) for row in entry['examples']]
                for name, entry in catalog.items() if entry['payload'] in types.values()
                and name not in ('world_loaded', 'initialize', 'passkey_challenge')}
    scores = rank_roles(examples, candidates, eligible=lambda name, site: catalog[name]['payload'] == types[site])
    # String arguments can move between stack slots. Require an independent
    # match on both sides of the opcode for these otherwise identical calls.
    for name, ranks in scores.items():
        if catalog[name]['payload'] != ['string']:
            continue
        for site, score in ranks.items():
            observed = pool[site]['96']['shape']
            start = observed.index('command-opcode') + 1
            width = len(payloads[site])+1
            agreement = []
            for example in catalog[name]['examples']:
                old = example['96']['shape']
                at = old.index('command-opcode') + 1
                agreement.append(SequenceMatcher(None, old[at:at+width], observed[start:start+width],
                                                 autojunk=False).ratio())
            ranks[site] = (score + max(agreement)) / 2
    return {name: site[2] for name, site in separated_choices(scores, 0.70, 0.10).items()}


def _slot_commands(module, payloads, loadout, descriptor):
    """Trace the optional removal and unconditional replacement in a slot action."""
    if descriptor is None or loadout is None:
        return {}
    writers = {}
    for (fn, point, opcode), code in payloads.items():
        if (len(code) == 15 and code[0] == module.functions[fn][point-1]
                and code[2:4] == ('i32.load8_u', 'i32.store8 offset=1')
                and code[5:13] == ('i32.const 2', 'i32.store offset=16', code[1],
                                   'i32.const 1', 'i32.add', code[4], 'i32.const 12', 'i32.add')
                and code[-1] == f'call {descriptor}'):
            writers[f'call {fn}'] = opcode
    if len(set(writers.values())) < 3:
        return {}
    pairs, secondary = set(), set()
    for fn, _, opcode in payloads:
        if opcode != loadout:
            continue
        body = module.functions[fn]
        # Check the caller's slot and descriptor stores against the
        # three-byte argument read by the outlined writers.
        argument = (None, None, None, 'i32.load16_u', None, None, None, 'i32.add', None)
        for at, row in section_match(body, argument):
            opcode = writers.get(row[-1])
            offset = immediate(row[6], 'i32.const')
            if (opcode is None or offset is None or row[1] != row[5]
                    or memory_offset(row[0], 'i32.store8') != offset
                    or memory_offset(row[4], 'i32.store16') != offset+1):
                continue
            # The new slot can be a local or loaded from the slot object.
            start = at - (5 if memory_offset(body[at-1], 'i32.load') is not None else 4)
            if start < 0 or body[start+2] != row[1]:
                continue
            before = body[max(0, start-5):start]
            if (len(before) == 5 and before[:3] == row[5:8] and before[3] in writers
                    and before[4] == 'end'):
                pairs.add((writers[before[3]], opcode))
            # A modifier bit routes the same packed argument to the
            # secondary assignment instead of the normal replacement.
            end = at + len(row)
            if (before[-3:] == ('i32.const 1', 'i32.and', 'br_if 0')
                    and body[end:end+2] == ('br 1', 'end')):
                secondary.add(opcode)
    pair, alternate = only(pairs), only(secondary)
    if pair and alternate is not None and len({*pair, alternate}) == 3:
        return {'unequip_to_inventory': pair[0], 'equip_from_inventory': pair[1],
                'assign_secondary': alternate}
    return {}


def _structured_writers(module, pool, catalog, world, selected):
    """Use wire shapes and shared writers when opcode windows have shifted."""
    payloads = {site: _packet_payload(module.functions[site[0]], site[1], static_queue=True)
                for site in pool}
    strings = {(opcode, targets[0]) for (fn, _, opcode), code in payloads.items()
               if fn == world and len(targets := calls(code)) == 1 and code.count('select') == 2
               and code[-1] == f'call {targets[0]}' and any(op.startswith('i32.load8_s') for op in code)}
    choices = defaultdict(set)
    string_writer = None
    if target := only(strings):
        opcode, string_writer = target
        choices['world_loaded'].add(opcode)
    layout = _loadout_layout(module, ((module.functions[fn], point) for fn, point, opcode in pool
                                      if opcode == selected.get('select_loadout')))
    descriptor = layout[0] if layout else None
    inferred = _typed_producers(catalog, pool, payloads, string_writer, descriptor)
    inferred.update(_slot_commands(module, payloads, selected.get('select_loadout'), descriptor))
    for role, opcode in inferred.items():
        choices[role].add(opcode)
    inputs, scales, blobs = set(), set(), {}
    for (fn, point, opcode), code in payloads.items():
        body = module.functions[fn]
        if not code:
            continue
        if (code[1:] == ('i32.const 5', 'i32.store offset=16')
                and body[point-4] == body[point-1] and body[point-2] == 'f32.store offset=1 align=1'):
            scales.add(fn)
            choices['renderer_scale'].add(opcode)
        if (code[1:] == (f'i64.const {(2 << 32) | 1}', 'i64.store offset=12 align=4')
                and ready_flag_slot(module.functions, body, point) is not None):
            choices['ready'].add(opcode)
        if (writer := _blob_writer(module, code)) is not None:
            blobs[fn, opcode] = (writer, code)
        integers = _varuint_writes(code)
        if len(integers) != 1:
            continue
        if (string_writer is not None and code[-1] == f'call {string_writer}'
                and code.count(code[-1]) == 2 and code.index(code[-1]) < integers[0]
                and code.count('i32.store8') == 1):
            choices['chat'].add(opcode)
        floats = [i for i, op in enumerate(code) if op == 'f32.store align=1']
        if (len(floats) == 3 and integers[0] < floats[0]
                and code[floats[1]:floats[2]].count('i32.store8') == 1
                and 'i32.store8' not in code[floats[0]:floats[1]]):
            inputs.add(fn)
            choices['input'].add(opcode)
    for fn, point, opcode in pool:
        if fn in scales and _renderer_state_payload(module.functions[fn], point):
            choices['renderer_state'].add(opcode)
    settings = only((op, writer) for (fn, op), (writer, code) in blobs.items()
                    if len(code) == 11 and inputs.intersection(calls(module.functions[fn])))
    blob_writer = None
    if settings:
        opcode, blob_writer = settings
        choices['settings'].add(opcode)
        for (fn, op), (writer, code) in blobs.items():
            if (writer == blob_writer and code.count('f64.store align=1') == 1
                    and len(_varuint_writes(code)) == 1 and f'call {fn}' in module.functions.get(world, ())):
                choices['fingerprint'].add(op)
    unique = {name: next(iter(values)) for name, values in choices.items() if len(values) == 1}
    counts = Counter(unique.values())
    selected.update({name: op for name, op in unique.items() if name in catalog and name not in selected
                     and op not in selected.values() and counts[op] == 1})
    return blob_writer


def _write_sites(module):
    for fn, body in module.functions.items():
        if 'i32.store offset=24' not in body or 'i32.store offset=20' not in body:
            continue
        for point, opcode in client_write_sites(body):
            yield fn, point, opcode


def _writer_plan(module, body, point, string_writer, descriptor):
    code = _packet_payload(body, point, static_queue=True)
    if not code:
        return None
    if code[1:] == ('i32.const 1', 'i32.store offset=16'):
        return []
    targets = calls(code)
    if string_writer is not None:
        if targets in ([string_writer], [string_writer]*2) and code[-1] == f'call {string_writer}':
            return ['string'] * len(targets)
        if (targets[:3] == [string_writer]*3 and len(targets) == 6 and
                code[-4] == 'f64.store align=1' and code[-1] == 'i32.store offset=16'):
            return ['string', 'string', 'string', 'd']
    if blob := _blob_payload(body, point, string_writer) or _resizable_blob_payload(body, point):
        return blob
    if _blob_writer(module, code) is not None and len(code) == 11:
        return ['blob']
    # Inline writers assemble a varuint in a scratch buffer, then commit its
    # actual length. The extra store8 on growth copies the original opcode.
    integer = (None, 'i32.const 127', 'i32.and', None, 'i32.const 127', 'i32.gt_u',
               None, 'i32.const 7', 'i32.shl', 'i32.or', 'i32.store8')
    writes = [i for i, row in section_match(code, integer) if row[0] == row[3] and
              any(section_match(code[i+11:i+22], (row[0], 'i32.const 7', 'i32.shr_u')))]
    if len(writes) == 2 and code.count('i32.store8') == 5:
        # Two independent length-prefixed copy loops in the same packet.
        for start, end in zip(writes, (writes[1], len(code))):
            block = code[start:end]
            loop = only(row for _, row in section_match(block, ('loop', None, 'i32.load8_u', None)))
            if not loop or not loop[-1].startswith('local.set '):
                return None
            byte = loop[-1].replace('.set ', '.get ')
            if not any(section_match(block, (byte, 'i32.store8', code[0], None, 'i32.store offset=16'))):
                return None
        return ['blob', 'blob']
    if not writes or code.count('i32.store8') != len(writes)+1:
        return None
    if len(writes) == 1 and len(targets) == 3 and code[-1] == 'i32.store offset=16':
        return ['varuint']
    if len(writes) == 1 and descriptor is not None and code[-1] == f'call {descriptor}' and len(targets) == 4:
        return ['varuint', 'descriptor']
    if len(writes) == 2 and string_writer is not None and code[-1] == f'call {string_writer}':
        return ['varuint', 'varuint', 'string']


def client_candidates(module, selected):
    """Keep only unambiguous producer shapes, pending a complete reliable replay."""
    sites = list(_write_sites(module))
    strings = {targets[0] for fn, point, opcode in sites if opcode == selected.get('nickname')
               and len(targets := calls(_packet_payload(module.functions[fn], point))) == 1}
    layout = _loadout_layout(module, ((module.functions[fn], point) for fn, point, opcode in sites
                                      if opcode == selected.get('select_loadout')))
    plans = defaultdict(set)
    for fn, point, opcode in sites:
        if opcode in selected.values():
            continue
        plan = _writer_plan(module, module.functions[fn], point, only(strings), layout[0] if layout else None)
        plans[opcode].add(tuple(plan) if plan is not None else None)
    return {str(op): list(plan) for op, options in plans.items() if (plan := only(options)) is not None}


def _client_commands(module, catalog, world, dispatcher, challenge_callback, inbound):
    pool = {(fn, point, opcode): client_windows(module.functions[fn], point)
            for fn, point, opcode in _write_sites(module)}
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
    if 'initialize_reply' in catalog and 'initialize_reply' not in selected:
        replies = {
            opcode for (fn, point, opcode) in pool
            if fn == dispatcher and _resizable_blob_payload(module.functions[fn], point) == ['blob']
        }
        if (opcode := only(replies)) is not None:
            selected['initialize_reply'] = opcode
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
    if 'select_loadout' in catalog and 'select_loadout' not in selected:
        loadouts = {opcode for fn, site, opcode in pool if opcode not in selected.values()
                    and _loadout_width(module, [(module.functions[fn], site)]) is not None}
        if (opcode := only(loadouts)) is not None:
            selected['select_loadout'] = opcode
    blob_writer = None
    if catalog.keys() - selected.keys() - {'initialize_reply', 'activate_bonus', 'exit_status'}:
        blob_writer = _structured_writers(module, pool, catalog, world, selected)
    environments = {}
    string_writer = None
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
    if 'settings' in catalog and 'settings' not in selected and 'renderer_scale' in selected:
        renderers = {fn for fn, _, opcode in pool if opcode == selected['renderer_scale']}
        settings = {opcode for fn, point, opcode in pool
                    if fn in renderers and opcode not in selected.values()
                    and _blob_payload(module.functions[fn], point) == ['blob']}
        if (opcode := only(settings)) is not None:
            selected['settings'] = opcode
    if 'exit_status' in catalog and 'exit_status' not in selected and 'warp_start' in inbound:
        warp = server_branch(module.functions[dispatcher], inbound['warp_start'])
        opcode = _packed_exit_status(module, warp)
        if opcode is not None and opcode not in selected.values():
            selected['exit_status'] = opcode
    if 'swap_equipment' in catalog and 'swap_equipment' not in selected:
        if (opcode := _inline_swap(module, pool, selected)) is not None:
            selected['swap_equipment'] = opcode
    if 'renderer_state' in catalog and 'renderer_state' not in selected:
        producers = [{fn for fn, _, opcode in pool if opcode == selected.get(name)}
                     for name in ('renderer_scale', 'settings')]
        functions = set.intersection(*producers)
        states = {opcode for fn, point, opcode in pool
                  if fn in functions and opcode not in selected.values()
                  and _renderer_state_payload(module.functions[fn], point) is not None}
        if (opcode := only(states)) is not None:
            selected['renderer_state'] = opcode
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
    callbacks = _passkey_writers(module, pool, challenge_callback, selected, string_writer, blob_writer)
    selected.update({name: opcode for name, (opcode, _) in callbacks.items() if name in catalog})
    payloads = {name: catalog[name]['payload'] for name in selected}
    payloads.update({name: list(schema) for name, (_, schema) in callbacks.items() if name in catalog})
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
    for at, row in section_match(body, (None, None, None, 'memory.copy')):
        destination = immediate(row[0], 'i32.const')
        size = immediate(row[2], 'i32.const')
        if destination is not None and size is not None and size > 0:
            source = _stack_offset(body, at+1, row[1], stack, predecessors)
            if source is not None:
                copies.append((destination, source, size))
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
        branch = body[start:end]
        for role, address, width, store in (('bonus_activated_at', storage[0], 9, 'f64.store'),
                                            ('bonus_streak', storage[1], 4, 'i32.store')):
            for dest, source, size in copies:
                offset = address - dest + source
                if not 0 <= offset-source <= size-width or f'{store} offset={offset}' not in branch:
                    continue
                if store == 'f64.store':
                    if ('f64.load offset=1 align=1' in branch and 'i64.reinterpret_f64' in branch
                            and f'i32.store8 offset={offset+8}' in branch):
                        found[role].add(tag)
                elif (branch.count('i32.const 127') >= 4 and 'i32.const 28' in branch
                      and any(section_match(branch, (stack, None, f'{store} offset={offset}')))):
                    found[role].add(tag)
        for at, row in section_match(branch, (None, None, None)):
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
    if tag is None:
        tag = delta_mask(body, index)
    if tag is not None:
        result.update(tag_xor=tag, tag_end=tag)
    comparisons = Counter()
    for _, window in section_match(body[500:index], (None, 'i32.ne', 'br_if 0')):
        if (value := immediate(window[0], 'i32.const')) is not None and 64 < value < 16000:
            comparisons[value] += 1
    count = only(value for value, frequency in comparisons.items() if frequency == 2 and value > 255)
    if count is not None:
        # Pointer induction counts bytes rather than entries. Both inventory
        # passes must step over the same word that they just stored.
        step = ('i32.store', None, 'i32.const 4', 'i32.add', None,
                f'i32.const {count}', 'i32.ne', 'br_if 0')
        byte_loops = [at for at, row in section_match(body[:index], step)
                      if row[1].startswith('local.get ') and row[4] == row[1].replace('.get ', '.tee ')]
        if not byte_loops:
            result['inventory_count'] = count
        elif len(byte_loops) == 2 and count % 4 == 0:
            result['inventory_count'] = count // 4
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
        if 'memory.fill' in branch and 'memory.copy' in branch:
            padded_bits.extend(width for _, row in section_match(
                branch, (None, 'i32.le_u', None, None, None, 'i32.sub'))
                if (width := immediate(row[3], 'i32.const')) is not None
                and immediate(row[0], 'i32.const') == width-1 and row[2].startswith('if'))
        if 14 in padded_bits and ('i64.load offset=6 align=1' in branch or any(
                memory_offset(row[0], 'i64.load') == low+6
                for _, row in section_match(branch, (None, None, None, None, None, None))
                if (low := memory_offset(row[4], 'i64.load')) is not None
                and row[1].startswith('i64.store') and row[5].startswith('i64.store'))):
            result.update(talents=label+minimum, talent_bytes=14)
        if 2 in padded_bits and 'i32.load16_u align=1' in branch:
            result['visited_maps'] = label+minimum
        for helper in set(calls(branch)):
            operations = module.functions.get(helper, ())
            widths = Counter(value for i, op in enumerate(operations[:-1])
                             if operations[i+1].startswith('call ') and
                             (value := immediate(op, 'i32.const')) is not None and 32 < value < 512)
            gallery = only(value for value, frequency in widths.items() if frequency >= 3)
            if gallery is None and 'memory.fill' in operations:
                gallery = only(value for i, op in enumerate(operations[:-1])
                               if operations[i+1] == 'memory.fill'
                               and (value := immediate(op, 'i32.const')) is not None
                               and 32 < value < 512 and any(section_match(
                                   operations[i+2:], (op, 'memory.copy'))))
            if 400 < len(operations) < 1400 and gallery is not None and 'i32.load8_u' in operations:
                result.update(gallery=label+minimum, gallery_species=gallery)
    result.update(_profile_bonus(module, body, {label+minimum: span for label, span in ranges.items()}))
    return result


def recognize_commands(module, dispatch, world, catalog):
    dispatcher = dispatch.get('dispatcher')
    inbound, server_payloads, profile_branch, challenge_callback = _server_commands(
        module, dispatcher, catalog['server'])
    outbound, client_payloads = _client_commands(module, catalog['client'], world, dispatcher,
                                                 challenge_callback, inbound)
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
