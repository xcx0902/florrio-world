"""Version selection and bounded entity schemas for both original client builds."""

import base64
import json
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import unittest

from tools.recording.analyze import decoded_frames, entity_rows, public_frame, summarize
from tools.recording.entities import full_record, scan_records, sparse_record
from tools.recording.protocol import Codec, DecodeError
from tools.recording.versions import (
    DEC04, BUILD_2026_12_04, DEC04_ENTITY_FIELDS, LEGACY, LEGACY_BUILD, get_version,
)

ROOT = Path(__file__).resolve().parents[2]


def vu(value):
    result = bytearray()
    while value >= 128:
        result.append((value & 127) | 128)
        value >>= 7
    result.append(value)
    return bytes(result)


def created(connection):
    return {'kind': 'websocket', 'sequence': 1, 'connection': connection,
            'method': 'Network.webSocketCreated', 'params': {'url': 'wss://test.s.m28n.net/'}}


def event(sequence, connection, data, direction='server-to-client'):
    return {'kind': 'websocket', 'sequence': sequence, 'connection': connection,
            'method': 'Network.webSocketFrame' + (
                'Sent' if direction == 'client-to-server' else 'Received'),
            'params': {'response': {'opcode': 2, 'payloadData': base64.b64encode(data).decode()}}}


def hello(build, resource_build=None):
    resource_build = build if resource_build is None else resource_build
    return b'\x30' + build.encode() + b'\0secret-account-token\0' + resource_build.encode() + b'\0'


def field(name):
    return DEC04_ENTITY_FIELDS[name][0]


def tags(values):
    result = bytearray()
    previous = 0
    for value in values:
        result.extend(vu((value - previous) ^ 1))
        previous = value
    return bytes(result) + b'\x01'


def sparse(fields, flags=None, components=b'\x01'):
    flags = DEC04.skip_components_flag if flags is None else flags
    result = bytearray(struct.pack('<IB', 32769, DEC04.header_xor ^ flags))
    if not flags & DEC04.skip_components_flag:
        result.extend(components)
    previous = 0
    for identity, payload in sorted(fields):
        result.extend(vu((identity - previous) ^ 1))
        result.extend(payload)
        previous = identity
    return bytes(result) + b'\x01'


def full(arriving=False, bitmask=False, components=None):
    flags = DEC04.full_flag | (DEC04.arriving_flag if arriving else 0)
    flags |= DEC04.component_bitmask_flag if bitmask else 0
    if components is None:
        components = (struct.pack('<I', DEC04.full_geometry_mask) if bitmask
                      else tags(DEC04.full_components))
    return (struct.pack('<IB', 32769, DEC04.header_xor ^ flags) + components
            + struct.pack('<BffIfH', 3, 25.0, 123.5, 0x12348002, -17.25, 54321))


def snapshot(record):
    return b'\x01\0\x01\0' + vu(len(record) + 7) + b'\0\x21\x37' + record + b'\0' * 9


class VersionSelectionTests(unittest.TestCase):
    def test_auto_selects_both_builds_and_their_frozen_reliable_keys(self):
        events = [created('legacy'), created('current')]
        expected = {}
        for index, (connection, spec) in enumerate((('legacy', LEGACY), ('current', DEC04))):
            body = vu(17) + vu(12345) + b'opaque-command-body'
            logical = b'\x05' + vu(3) + bytes(value ^ spec.reliable_key[i & 255]
                                             for i, value in enumerate(body))
            encoder = Codec(build=spec)
            events.append(event(2 + index * 2, connection, hello(spec.build_hash), 'client-to-server'))
            events.append(event(3 + index * 2, connection,
                                encoder.transform(logical, 'server-to-client', False)))
            expected[connection] = spec
        frames = list(decoded_frames(events))
        for frame in frames:
            spec = expected[frame['connection']]
            self.assertEqual(frame['buildHash'], spec.build_hash)
            self.assertNotIn('error', frame)
            if 'reliable' in frame:
                self.assertEqual(frame['reliable']['sequence'], 17)
                self.assertEqual(frame['reliable']['command'], 12345)
                self.assertEqual(frame['reliable']['bodyHex'], body.hex())
            else:
                self.assertEqual(frame['codecBefore'], list(spec.initial_states))
                self.assertEqual(frame['codecAfter'], list(spec.initial_states))
                self.assertEqual(frame['recordedResourceBuildHash'], spec.build_hash)
            self.assertNotIn('secret-account-token', json.dumps(public_frame(frame)))
        report = summarize(frames)
        self.assertIsNone(report['buildHash'])
        self.assertEqual(set(report['buildHashes']), {LEGACY_BUILD, BUILD_2026_12_04})
        self.assertEqual(report['connections']['legacy']['buildHashes'], [LEGACY_BUILD])
        self.assertEqual(report['connections']['current']['buildHashes'], [BUILD_2026_12_04])

    def test_auto_requires_hello_or_explicit_build(self):
        logical = b'\x03token\0'
        wire = Codec(build=DEC04).transform(logical, 'server-to-client', False)
        events = [created('a'), event(2, 'a', wire)]
        automatic = list(decoded_frames(events))[0]
        self.assertFalse(automatic['decoded'])
        self.assertIn('specify --build', automatic['error'])
        self.assertNotIn('logical', automatic)
        explicit = list(decoded_frames(events, build=BUILD_2026_12_04))[0]
        self.assertEqual(explicit['logical'], logical)
        self.assertEqual(explicit['buildHash'], BUILD_2026_12_04)
        with self.assertRaisesRegex(DecodeError, 'unsupported recording build'):
            list(decoded_frames(events, build='unknown'))
        with self.assertRaisesRegex(ValueError, 'unsupported recording build'):
            get_version('unknown')

    def test_mismatched_unknown_or_truncated_hello_stops_both_directions(self):
        cases = ((hello(BUILD_2026_12_04, LEGACY_BUILD), None),
                 (hello(BUILD_2026_12_04), LEGACY),
                 (hello('unsupported-build'), None),
                 (b'\x30missing-resource\0credential\0', None))
        for data, selected in cases:
            with self.subTest(data=data, build=selected):
                frames = list(decoded_frames([
                    created('a'), event(2, 'a', data, 'client-to-server'),
                    event(3, 'a', b'\x03token\0'),
                    event(4, 'a', b'\x03token\0', 'client-to-server'),
                ], build=selected))
                self.assertFalse(frames[0]['decoded'])
                self.assertIn('error', frames[0])
                self.assertTrue(all('codec state unavailable' in item['error'] for item in frames[1:]))

    def test_late_hello_does_not_restore_lost_direction_state(self):
        encoder = Codec(build=DEC04)
        first = encoder.transform(b'\x03first\0', 'server-to-client', False)
        second = encoder.transform(b'\x03second\0', 'server-to-client', False)
        frames = list(decoded_frames([
            created('a'), event(2, 'a', first),
            event(3, 'a', hello(BUILD_2026_12_04), 'client-to-server'), event(4, 'a', second),
        ]))
        self.assertIn('specify --build', frames[0]['error'])
        self.assertTrue(frames[1]['decoded'])
        self.assertIn('codec state unavailable', frames[2]['error'])

    def test_reserved_prehello_frame_does_not_consume_codec_state(self):
        wire = Codec(build=DEC04).transform(b'\x03token\0', 'server-to-client', False)
        frames = list(decoded_frames([
            created('a'), event(2, 'a', b'\x00'),
            event(3, 'a', hello(BUILD_2026_12_04), 'client-to-server'), event(4, 'a', wire),
        ]))
        self.assertIn('specify --build', frames[0]['error'])
        self.assertEqual(frames[2]['logical'], b'\x03token\0')

    def test_cli_automatic_version_selection_precedes_output_filtering(self):
        encoder = Codec(build=DEC04)
        events = [created('a'), event(2, 'a', hello(BUILD_2026_12_04), 'client-to-server')]
        for sequence in (3, 4):
            events.append(event(sequence, 'a', encoder.transform(b'\x03token\0', 'server-to-client', False)))
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'events.ndjson'
            path.write_text(''.join(json.dumps(item) + '\n' for item in events))
            result = subprocess.run([
                sys.executable, str(ROOT / 'tools/recording/analyze.py'), 'frames', str(path),
                '--sequence', '4', '--hex',
            ], check=True, capture_output=True, text=True)
            rows = [json.loads(line) for line in result.stdout.splitlines()]
            self.assertEqual(len(rows), 1)
            self.assertEqual(rows[0]['buildHash'], BUILD_2026_12_04)
            self.assertEqual(rows[0]['logicalHex'], '03746f6b656e00')


class December04EntityTests(unittest.TestCase):
    def test_full_geometry_component_lists_bitmasks_and_arrival_flag(self):
        for arriving in (False, True):
            for bitmask in (False, True):
                with self.subTest(arriving=arriving, bitmask=bitmask):
                    data = full(arriving, bitmask)
                    record = full_record(data, 0, build=DEC04)
                    self.assertEqual(record['componentMask'], 0x42)
                    self.assertEqual((record['radiusByte'], record['radius'], record['x'],
                                      record['parent'], record['y'], record['angle']),
                                     (3, 25.0, 123.5, 0x12348002, -17.25, 54321))
                    self.assertEqual(record['radiusOffset'], 10 if bitmask else 9)
                    self.assertEqual(record['endOffset'], len(data))
                    self.assertEqual(record['boundary'], 'scan-candidate')

    def test_recorded_full_petals_mobs_and_extended_sparse_header(self):
        fixture = json.loads((ROOT / 'tests/recording/fixtures/'
                              'petal-attraction-records.json').read_text())
        self.assertEqual(fixture['clientBuild'], BUILD_2026_12_04)
        for sample in fixture['samples']:
            with self.subTest(sample=sample['name']):
                data = bytes.fromhex(sample['recordAndFollowingHex'])
                record = full_record(data, 0, build=DEC04)
                for key, expected in sample['expected'].items():
                    self.assertEqual(record[key], expected, key)
                self.assertEqual(record['endOffset'], sample['recordBytes'])
                self.assertTrue(record['followingBoundaryChecked'])
                for key, expected in sample['expectedFollowing'].items():
                    self.assertEqual(record['following'][key], expected, key)
                self.assertEqual(record['following']['offset'], sample['recordBytes'])
                # The fixture is only one entity record and its next header.
                # Neither a missing next header nor a random byte is a boundary.
                with self.assertRaises(DecodeError):
                    full_record(data[:sample['recordBytes']], 0, build=DEC04)
                invalid = bytearray(data)
                invalid[sample['recordBytes'] + 4] = DEC04.header_xor ^ 4
                with self.assertRaises(DecodeError):
                    full_record(invalid, 0, build=DEC04)
                terminal = data[:sample['recordBytes']] + b'\0' * 4
                self.assertEqual(full_record(terminal, 0, build=DEC04)['following']['handle'], 0)
                if record['componentMask'] & 0x1000:
                    # The same extended-header bit has a component-specific
                    # payload on effects; do not parse it as this basic layout.
                    extended = bytearray(data)
                    extended[4] ^= 128
                    with self.assertRaisesRegex(DecodeError, 'extended full effect-component'):
                        full_record(extended, 0, build=DEC04)
        for sample in fixture['sparseSamples']:
            with self.subTest(sample=sample['name']):
                data = bytes.fromhex(sample['recordHex'])
                record = sparse_record(data, 0, build=DEC04)
                self.assertNotIn('error', record)
                for key, expected in sample['expected'].items():
                    self.assertEqual(record[key], expected, key)
                self.assertEqual(record['endOffset'], len(data))
                _, scanned = scan_records(snapshot(data), handles=(record['handle'],), build=DEC04)
                self.assertEqual(len(scanned), 1)
                self.assertEqual(scanned[0]['fields'], record['fields'])

    def test_recorded_entity_scan_is_bounded_before_the_world_footer(self):
        fixture = json.loads((ROOT / 'tests/recording/fixtures/'
                              'petal-attraction-records.json').read_text())
        sample = fixture['samples'][0]
        record = bytes.fromhex(sample['recordAndFollowingHex'])[:sample['recordBytes']]
        # A valid-looking duplicate in the footer must never be scanned, nor
        # may footer bytes complete a truncated record in the entity block.
        data = snapshot(record)
        header, scanned = scan_records(data + record + b'\0' * 4, build=DEC04)
        self.assertEqual(len(scanned), 1)
        self.assertEqual(header['entityEndOffset'], len(data) - 5)
        self.assertEqual(scanned[0]['petal'], sample['expected']['petal'])
        _, truncated = scan_records(snapshot(record[:-10]) + record[34:] + b'\0' * 4,
                                    build=DEC04)
        self.assertFalse(any(row['handle'] == sample['expected']['handle'] for row in truncated))

    def test_unknown_full_schemas_are_rejected(self):
        for data in (full(bitmask=True, components=struct.pack('<I', 0x43)),
                     full(bitmask=True, components=struct.pack('<I', 0x1000556a)),
                     full(components=tags((2, 4))),
                     struct.pack('<IB', 32769, DEC04.header_xor ^ (
                         DEC04.full_flag | DEC04.skip_components_flag)) + b'\0' * 30):
            with self.assertRaises(DecodeError):
                full_record(data, 0, build=DEC04)

    def test_recorded_native_projectiles_and_segment_links(self):
        for name in ('jungle-native-projectile-records.json',
                     'ocean2-native-projectile-segment-records.json'):
            fixture = json.loads((ROOT / 'tests/recording/fixtures' / name).read_text())
            self.assertEqual(fixture['clientBuild'], BUILD_2026_12_04)
            for sample in fixture['samples']:
                with self.subTest(sample=sample['name']):
                    data = bytes.fromhex(sample['recordAndFollowingHex'])
                    record = full_record(data, 0, build=DEC04)
                    for key, expected in sample['expected'].items():
                        self.assertEqual(record[key], expected, key)
                    self.assertEqual(record['endOffset'], sample['recordBytes'])
                    self.assertEqual(record['following']['offset'], sample['recordBytes'])
                    for key, expected in sample['expectedFollowing'].items():
                        self.assertEqual(record['following'][key], expected, key)
                    self.assertTrue(record['followingBoundaryChecked'])
                    # Without the native projectile discriminator or final segment
                    # handle, the following real entity is no longer a boundary.
                    with self.assertRaises(DecodeError):
                        full_record(data[:sample['recordBytes']], 0, build=DEC04)
                    terminal = data[:sample['recordBytes']] + b'\0' * 4
                    self.assertEqual(full_record(terminal, 0, build=DEC04)
                                     ['following']['handle'], 0)

    def test_recorded_wasp_projectile_detaches_without_changing_identity(self):
        fixture = json.loads((ROOT / 'tests/recording/fixtures/'
                              'jungle-native-projectile-records.json').read_text())
        attached = full_record(bytes.fromhex(fixture['samples'][1]['recordAndFollowingHex']),
                               0, build=DEC04)
        sample = fixture['sparseSamples'][0]
        data = bytes.fromhex(sample['recordHex'])
        detached = sparse_record(data, 0, build=DEC04)
        self.assertEqual(attached['petalOwner'], attached['attachedSource'])
        self.assertEqual(detached['handle'], attached['handle'])
        for key, expected in sample['expected'].items():
            self.assertEqual(detached[key], expected, key)
        self.assertEqual(detached['endOffset'], len(data))
        self.assertNotIn('43', detached['fields'])  # The source owner is retained.

    def test_arrival_reads_component_list_and_skip_bit_omits_it(self):
        fields = [(field('radius'), struct.pack('<f', 25)), (field('flower_flags'), vu(0x1234))]
        for flags, components in ((DEC04.arriving_flag, tags(DEC04.full_components)),
                                  (DEC04.skip_components_flag, b'')):
            data = sparse(fields, flags, components)
            record = sparse_record(data, 0, build=DEC04)
            self.assertNotIn('error', record)
            self.assertEqual(record['fields'], {'8': 25.0, '15': 0x1234})
            self.assertEqual(record['endOffset'], len(data))

    def test_all_44_verified_sparse_fields_preserve_alignment(self):
        payloads = {'B': b'\x07', 'H': struct.pack('<H', 321), 'I': struct.pack('<I', 32770),
                    'f': struct.pack('<f', 1.25), 'd': struct.pack('<d', 2.5),
                    'varuint': vu(159), 'descriptor': vu(7) + b'\x02',
                    'string': '原客户端'.encode() + b'\0', 'pair': vu(3) + vu(22),
                    'rgb': b'\x11\x22\x33', 'bytes14': bytes(range(14)),
                    'equipment': vu(1 ^ 1) + vu(7) + b'\x02' + vu(19 ^ 1) + vu(0) + b'\x01',
                    'death_source': vu(0) + b'Flower\0',
                    'loot_descriptor': vu(0) + vu(7) + b'\x02'}
        self.assertEqual(len(DEC04_ENTITY_FIELDS), 44)
        data = sparse([(identity, payloads[kind]) for identity, kind in DEC04_ENTITY_FIELDS.values()])
        record = sparse_record(data, 0, build=DEC04)
        self.assertNotIn('error', record)
        self.assertEqual(len(record['fields']), 44)
        self.assertEqual(record['fields'][str(field('equipment'))],
                         {'1': {'type': 7, 'rarity': 2}, '20': {'type': 0}})
        self.assertEqual(record['fields'][str(field('talents'))], bytes(range(14)).hex())
        self.assertEqual(record['fields'][str(field('name'))], '原客户端')
        self.assertEqual(record['endOffset'], len(data))

    def test_native_camera_axes_use_the_new_view_layout(self):
        # f1971 clamps view+48 against map width and view+144 against height.
        self.assertEqual(field('camera_x'), 62)
        self.assertEqual(field('camera_y'), 68)
        data = sparse([(62, struct.pack('<f', 20736)), (68, struct.pack('<f', 24320))])
        record = sparse_record(data, 0, build=DEC04)
        self.assertNotIn('error', record)
        self.assertEqual(record['fields'][str(field('camera_x'))], 20736)
        self.assertEqual(record['fields'][str(field('camera_y'))], 24320)
        self.assertEqual(record['endOffset'], len(data))

    def test_variants_zero_descriptors_and_unknown_payloads(self):
        for name, payload, expected in (
                ('death_source', vu(1) + vu(0), {'variant': 1, 'descriptor': {'type': 0}}),
                ('death_source', vu(1) + vu(7) + b'\x02',
                 {'variant': 1, 'descriptor': {'type': 7, 'rarity': 2}}),
                ('loot_descriptor', vu(0) + vu(0), {'variant': 0, 'type': 0}),
                ('loot_descriptor', vu(1) + vu(999), {'variant': 1, 'value': 999})):
            data = sparse([(field(name), payload), (field('loot_count'), vu(321))])
            record = sparse_record(data, 0, build=DEC04)
            self.assertNotIn('error', record)
            self.assertEqual(record['fields'][str(field(name))], expected)
            self.assertEqual(record['fields'][str(field('loot_count'))], 321)
            self.assertEqual(record['endOffset'], len(data))
        for name, payload in (('death_source', vu(2) + b'unknown'),
                              ('loot_descriptor', vu(2) + b'unknown'),
                              ('equipment', vu(21 ^ 1) + b'unknown')):
            data = sparse([(field(name), payload), (field('loot_count'), vu(321))])
            record = sparse_record(data, 0, build=DEC04)
            self.assertIn('error', record)
            self.assertNotIn(str(field('loot_count')), record['fields'])
            self.assertLess(record['endOffset'], len(data))
        data = sparse([(1, vu(159)), (6, b'unknown')])
        record = sparse_record(data, 0, build=DEC04)
        self.assertEqual(record['fields'], {'1': 159})
        self.assertIn('unknown sparse field 6', record['error'])

    def test_entity_scanning_uses_the_selected_frame_version(self):
        logical = snapshot(full(arriving=True))
        wire = Codec(build=DEC04).transform(logical, 'server-to-client', False)
        frames = list(decoded_frames([
            created('a'), event(2, 'a', hello(BUILD_2026_12_04), 'client-to-server'), event(3, 'a', wire),
        ]))
        rows = list(entity_rows(frames, handles=(32769,)))
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]['buildHash'], BUILD_2026_12_04)
        self.assertEqual((rows[0]['x'], rows[0]['y']), (123.5, -17.25))
        data = sparse([(field('radius'), struct.pack('<f', 25))])
        _, records = scan_records(snapshot(data), handles=(32769,), build=DEC04)
        self.assertEqual(len(records), 1)
        self.assertEqual(records[0]['fields'], {'8': 25.0})


if __name__ == '__main__':
    unittest.main()
