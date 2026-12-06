"""Recover the native slot durability and petal links from DEC06 world frames."""

from bisect import bisect_right
from collections import Counter, defaultdict
import struct

from tools.recording.audit.support import require_build
from tools.recording.entities import _following_header, scan_records, sparse_record
from tools.recording.protocol import DecodeError
from tools.recording.versions import DEC06


SLOT_FIELDS = {str(DEC06.entity_fields[name][0]): name.removeprefix('slot_')
               for name in ('slot_counter', 'slot_recharge', 'slot_index',
                            'slot_health', 'slot_petals', 'slot_flags')}


def _locator(frame, record):
    return {key: frame[key] for key in ('sequence', 'connection', 'relativeMs') if key in frame} | {
        'epoch': frame['world']['epoch'], 'tick': frame['world']['tick'],
        'offset': record['offset'], 'endOffset': record['endOffset']}


def extract_slots(frames):
    """Return slot histories, original entity bytes, and locators for one epoch.

    Histories are ``{slot_handle: {tick: state}}``. Each state carries the native
    byte-valued ``health``, slot ``index``, eight linked ``petals``, recharge and
    counter, plus its last record's locator and writtenFields. Sparse reference
    updates preserve the other seven entries. No capture or fixture is read and
    no input frame is changed.
    """
    frames = sorted((frame for frame in frames if 'world' in frame),
                    key=lambda frame: (frame['world']['epoch'], frame['world']['tick'],
                                       frame.get('sequence', 0)))
    if len({frame['world']['epoch'] for frame in frames}) > 1:
        raise DecodeError('slot extraction requires frames from one world epoch')
    candidates, known = [], set()
    for frame in frames:
        require_build(frame, DEC06)
        header, fulls = scan_records(frame['logical'], build=DEC06)
        slots = [record for record in fulls if 'slot' in record]
        known.update(record['handle'] for record in slots)
        candidates.append((frame, header, fulls, slots))
    histories, states = defaultdict(dict), {}
    records, conflicts, counts = [], [], Counter()
    for frame, header, fulls, slots in candidates:
        data = frame['logical'][:header['entityEndOffset']]
        spans = sorted((record['offset'], record['endOffset']) for record in fulls)
        starts = [start for start, _ in spans]
        rows = [record | {'kind': 'full'} for record in slots]
        for handle in known:
            needle = struct.pack('<I', handle)
            offset = data.find(needle, header['entityOffset'])
            while offset >= 0:
                index = bisect_right(starts, offset) - 1
                if index >= 0 and offset < spans[index][1]:
                    offset = data.find(needle, offset + 4)
                    continue
                try:
                    record = sparse_record(data, offset, build=DEC06)
                    if record.get('error') or not record['fields'] or \
                            not set(record['fields']) <= SLOT_FIELDS.keys():
                        raise DecodeError('incomplete or unrelated slot update')
                    _following_header(data, record['endOffset'], DEC06)
                    if any(start < record['endOffset'] and offset < end
                           for start, end in spans[max(0, index):index + 3]):
                        raise DecodeError('slot update overlaps a known full record')
                    rows.append(record | {'kind': 'sparse'})
                except DecodeError:
                    pass
                offset = data.find(needle, offset + 4)
        for handle in header['deleted']:
            states.pop(handle, None)
        tick = header['tick']
        for record in sorted(rows, key=lambda row: row['offset']):
            handle = record['handle']
            state = states.setdefault(handle, {'petals': [0] * 8})
            if record['kind'] == 'full':
                state.update(record['slot'])
                written = list(SLOT_FIELDS)
            else:
                written = list(record['fields'])
                for field, value in record['fields'].items():
                    name = SLOT_FIELDS[field]
                    if name == 'petals':
                        for index, petal in value.items():
                            state['petals'][int(index) - 1] = petal
                    else:
                        state[name] = value
            locator = _locator(frame, record)
            sample = state.copy() | {'petals': state['petals'][:]} | locator | {
                'kind': record['kind'], 'writtenFields': written}
            previous = histories[handle].get(tick)
            if previous and any(previous.get(name) != sample.get(name)
                                for name in ('index', 'health', 'petals', 'recharge', 'flags')):
                conflicts.append({'handle': handle, 'tick': tick,
                                  'previous': previous, 'current': sample})
            histories[handle][tick] = sample
            records.append(record | locator | {
                'recordHex': data[record['offset']:record['endOffset']].hex()})
            counts[record['kind']] += 1
    return {'histories': dict(histories), 'records': records,
            'counts': dict(counts), 'conflicts': conflicts}
