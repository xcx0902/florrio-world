"""Frozen historical protocols and the Dec06 layouts recovered from original Wasm."""

import base64
from dataclasses import FrozenInstanceError, replace
import importlib
import json
from pathlib import Path
import struct
import subprocess
import tempfile
import sys
import unittest

from tools.recording.analyze import decoded_frames, entity_rows, public_frame, summarize
from tools.recording.commands import command_records
from tools.recording.entities import full_record, scan_records, sparse_record
from tools.recording.protocol import Codec, DecodeError, next_state, permutation
from tools.recording.versions import (
    BUILDS, CURRENT, CURRENT_BUILD, NOV30, DEC04, DEC06, get_version,
)
from tools.recording.audit.sewers_wire import boundary_rows, sparse_with_extra, world_commands
from tools.recording.audit.support import dec04_frames, nov30_frames

ROOT = Path(__file__).resolve().parents[2]


def vu(value):
    result = bytearray()
    while value >= 128:
        result.append((value & 127) | 128)
        value >>= 7
    result.append(value)
    return bytes(result)


def tags(values):
    previous, result = 0, bytearray()
    for value in values:
        result.extend(vu((value - previous) ^ 1))
        previous = value
    return bytes(result) + b'\x01'


def hello(spec):
    return b'\x30' + spec.build_hash.encode() + b'\0secret-account-token\0' + spec.build_hash.encode() + b'\0'


def created(connection):
    return dict(kind='websocket', sequence=1, connection=connection,
                method='Network.webSocketCreated', params={'url': 'wss://game.s.m28n.net/fixture'})


def event(sequence, connection, data, direction):
    return dict(kind='websocket', sequence=sequence, connection=connection,
                relativeMs=sequence * 20,
                method='Network.webSocketFrameSent' if direction == 'client-to-server' else
                       'Network.webSocketFrameReceived',
                params={'timestamp': sequence * .02,
                        'response': {'opcode': 2, 'payloadData': base64.b64encode(data).decode()}})


def snapshot(record):
    return b'\x01\0\x01\0' + vu(len(record) + 7) + b'\0\x21\x37' + record + b'\0' * 9


def sparse(spec, fields, flags=None, components=None):
    flags = spec.skip_components_flag if flags is None else flags
    result = bytearray(struct.pack('<IB', 32769, spec.header_xor ^ flags))
    if not flags & spec.skip_components_flag:
        result.extend(components if components is not None else tags(spec.full_components))
    previous = 0
    for field, payload in sorted(fields):
        result.extend(vu((field - previous) ^ 1))
        result.extend(payload)
        previous = field
    return bytes(result) + b'\x01'


def full06(arriving=False, bitmask=False, mask=0x14):
    flags = 64 | (8 if arriving else 0) | (4 if bitmask else 0)
    components = struct.pack('<I', mask) if bitmask else tags((3, 5))
    # Original f1580/f1582 reads radiusFlags, radius, parent, y, angle, x.
    return (struct.pack('<IB', 32769, 87 ^ flags) + components +
            struct.pack('<BfIfHf', 3, 25, 0x12348002, -17.25, 54321, 123.5))


def frame(spec, data):
    return dict(buildHash=spec.build_hash, logical=data, sequence=1,
                connection='fixture', relativeMs=0,
                world=dict(entityOffset=0, entityEndOffset=len(data), epoch=1, tick=2))


class ThreeBuildSelectionTests(unittest.TestCase):
    def test_builds_are_frozen_and_none_is_never_a_low_level_default(self):
        self.assertIs(CURRENT, get_version('4b854d78ea869acd61008ade02181ecdd4f72866'))
        self.assertEqual(CURRENT_BUILD, '4b854d78ea869acd61008ade02181ecdd4f72866')
        self.assertEqual(DEC06.build_hash, '8446a53529c8f53465a40f7f69c48cf565c97db0')
        self.assertIsNot(CURRENT, DEC06)
        self.assertEqual(len(BUILDS), 4)
        with self.assertRaises(FrozenInstanceError):
            DEC04.reliable_key = DEC06.reliable_key
        with self.assertRaises(TypeError):
            DEC06.server_commands['identity'] = 92
        with self.assertRaisesRegex(ValueError, 'unregistered'):
            get_version(replace(DEC06))
        calls = (lambda: get_version(), lambda: Codec(), lambda: next_state(1),
                 lambda: permutation(1, ()), lambda: full_record(b'', 0),
                 lambda: sparse_record(b'', 0), lambda: scan_records(b''),
                 lambda: command_records(b'', direction='server-to-client'),
                 lambda: sparse_with_extra(b'', 0))
        for call in calls:
            with self.subTest(call=call), self.assertRaisesRegex(ValueError, 'unsupported recording build'):
                call()
        logical = snapshot(full06())
        rows = list(entity_rows([dict(logical=logical, world={})]))
        self.assertEqual(len(rows), 1)
        self.assertIn('unsupported recording build None', rows[0]['diagnostic'])
        self.assertNotIn('handle', rows[0])

    def test_auto_all_connections_select_keys_names_and_both_codec_directions(self):
        events, expected = [], {}
        for index, spec in enumerate(BUILDS.values()):
            connection = spec.build_hash[:8]
            events.append(created(connection))
            events.append(event(10 + index * 10, connection, hello(spec), 'client-to-server'))
            encoder = Codec(build=spec)
            for direction, opcode, name, payload in (
                ('client-to-server', 1, 'ready', b'\x01'),
                ('server-to-client', 5, 'identity', b'private-id\0'),
            ):
                commands = spec.client_commands if direction == 'client-to-server' else spec.server_commands
                body = vu(17) + vu(commands[name]) + payload
                logical = bytes([opcode]) + vu(3) + bytes(
                    byte ^ spec.reliable_key[i & 255] for i, byte in enumerate(body))
                events.append(event(len(events) + 100, connection,
                                    encoder.transform(logical, direction, False), direction))
                expected[(connection, direction)] = (spec, logical, name)
        frames = list(decoded_frames(events))
        for item in frames:
            self.assertNotIn('error', item)
            self.assertNotIn('secret-account-token', json.dumps(public_frame(item)))
            if 'reliable' not in item:
                continue
            spec, logical, name = expected[(item['connection'], item['direction'])]
            self.assertEqual(item['logical'], logical)
            self.assertEqual(item['buildHash'], spec.build_hash)
            self.assertEqual(item['reliable']['commandName'], name)
            self.assertTrue(item['reliable']['complete'])
            self.assertEqual(item['reliable']['records'][0]['commandName'], name)
            self.assertNotIn('private-id', json.dumps(public_frame(item)))
        self.assertEqual(set(summarize(frames)['buildHashes']), set(BUILDS))

    def test_command_payloads_stop_at_unknown_without_scanning_for_fake_headers(self):
        for spec in (NOV30, DEC04, DEC06):
            names = spec.client_commands
            prefix = vu(1) + vu(names['ready']) + b'\x01'
            unknown = vu(2) + vu(12345)
            opaque = vu(3) + vu(names['leave_run'])
            result = command_records(prefix + unknown + opaque, spec, 'client-to-server')
            self.assertEqual(len(result['records']), 2)
            self.assertEqual(result['records'][0]['commandName'], 'ready')
            self.assertIsNone(result['records'][1]['commandName'])
            self.assertFalse(result['complete'])
            self.assertEqual(result['opaqueTailHex'], opaque.hex())
            self.assertEqual(result['endOffset'], len(prefix + unknown))
            truncated = command_records(vu(1) + vu(names['ready']), spec, 'client-to-server')
            self.assertIn('truncated', truncated['records'][0]['error'])
            self.assertEqual(truncated['opaqueTailOffset'], 0)

    def test_cli_selects_dec06_before_filtering_and_emits_its_entity_schema(self):
        logical = snapshot(full06(arriving=True))
        encoded = Codec(build=DEC06).transform(logical, 'server-to-client', False)
        events = [created('new'), event(2, 'new', hello(DEC06), 'client-to-server'),
                  event(3, 'new', encoded, 'server-to-client')]
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'events.ndjson'
            path.write_text(''.join(json.dumps(item) + '\n' for item in events))
            for command in ([sys.executable, str(ROOT / 'tools/recording/analyze.py')],
                            [sys.executable, '-m', 'tools.recording.analyze']):
                result = subprocess.run(command + ['entities', str(path), '--sequence', '3'],
                                        cwd=ROOT, capture_output=True, text=True, timeout=15)
                self.assertEqual(result.returncode, 0, result.stderr)
                row, = [json.loads(line) for line in result.stdout.splitlines()]
                self.assertEqual((row['buildHash'], row['x'], row['y']),
                                 (DEC06.build_hash, 123.5, -17.25))

    def test_verified_command_maps_and_unknown_legacy_passkey_are_isolated(self):
        for spec in (DEC04, DEC06):
            self.assertEqual((len(spec.client_commands), len(spec.server_commands)), (28, 15))
        self.assertEqual([spec.client_commands['input'] for spec in (NOV30, DEC04, DEC06)], [65, 2, 97])
        self.assertEqual([spec.server_commands['combat_number'] for spec in (NOV30, DEC04, DEC06)], [17, 99, 66])
        self.assertEqual([spec.client_commands['initialize_reply'] for spec in (NOV30, DEC04, DEC06)], [72, 70, 4])
        self.assertNotIn('passkey_create', NOV30.client_commands)
        self.assertNotIn('passkey_challenge', NOV30.server_commands)
        for spec in (NOV30, DEC04, DEC06):
            self.assertEqual(len(set(spec.client_commands.values())), len(spec.client_commands))
            self.assertEqual(len(set(spec.server_commands.values())), len(spec.server_commands))


class December06EntityTests(unittest.TestCase):
    def test_minimal_full_component_lists_bitmasks_arrival_and_coordinate_order(self):
        for arriving in (False, True):
            for bitmask in (False, True):
                raw = full06(arriving, bitmask)
                with self.subTest(arriving=arriving, bitmask=bitmask):
                    row = full_record(raw, 0, build=DEC06)
                    self.assertEqual((row['componentMask'], row['radiusByte'], row['radius'],
                                      row['parent'], row['x'], row['y'], row['angle']),
                                     (0x14, 3, 25, 0x12348002, 123.5, -17.25, 54321))
                    self.assertEqual(row['endOffset'], len(raw))
                    with self.assertRaises(DecodeError):
                        full_record(raw, 0, build=DEC04)
        with self.assertRaisesRegex(DecodeError, 'unknown full component bitmask'):
            full_record(full06(bitmask=True, mask=0x54), 0, build=DEC06)
        malformed = bytearray(full06())
        malformed[4] ^= 1
        with self.assertRaisesRegex(DecodeError, 'unknown full entity header'):
            full_record(malformed, 0, build=DEC06)

    def test_encoded_world_and_entity_rows_carry_the_selected_build(self):
        logical = snapshot(full06(arriving=True, bitmask=True))
        wire = Codec(build=DEC06).transform(logical, 'server-to-client', False)
        frames = list(decoded_frames([created('new'), event(2, 'new', hello(DEC06), 'client-to-server'),
                                      event(3, 'new', wire, 'server-to-client')]))
        rows = list(entity_rows(frames, handles=(32769,)))
        self.assertEqual(len(rows), 1)
        self.assertEqual((rows[0]['buildHash'], rows[0]['x'], rows[0]['y']),
                         (DEC06.build_hash, 123.5, -17.25))
        self.assertEqual(rows[0]['endOffset'], frames[1]['world']['entityEndOffset'] - 4)

    def test_all_verified_sparse_fields_have_complete_payload_boundaries(self):
        payloads = {
            'varuint': vu(300), 'B': b'\x7b', 'H': struct.pack('<H', 54321),
            'I': struct.pack('<I', 0x12348002), 'f': struct.pack('<f', 12.5),
            'd': struct.pack('<d', 1700000000.125), 'string': '测试'.encode() + b'\0',
            'descriptor': vu(118) + b'\x07', 'pair': vu(300) + vu(10),
            'rgb': b'\x01\x02\xff', 'bytes14': bytes(range(14)),
            'equipment': b'\0' + vu(4) + b'\x02' + vu(19 ^ 1) + b'\0\x01',
            'indexed_handles8': b'\0' + struct.pack('<I', 32769) + vu(7 ^ 1) + b'\0' * 4 + b'\x01',
            'death_source': vu(2) + vu(300), 'loot_descriptor': vu(1) + vu(300),
            'status_labels': b'\0\x01' + vu(2) + vu(300) + b'\x7c' + vu(7) + b'\x01',
        }
        self.assertEqual(len(DEC06.entity_fields), 47)
        raw = sparse(DEC06, [(identity, payloads[kind]) for identity, kind in DEC06.entity_fields.values()])
        row = sparse_record(raw, 0, build=DEC06)
        self.assertNotIn('error', row)
        self.assertEqual(row['endOffset'], len(raw))
        self.assertEqual(len(row['fields']), 47)
        self.assertEqual(row['fields']['12'], {'1': 32769, '8': 0})
        self.assertEqual(row['fields']['100']['1'], {'variant': 2, 'value': 44, 'flags': 124, 'number': -4})
        self.assertEqual(row['fields']['73'], {'variant': 2, 'value': 44})
        self.assertEqual(row['fields']['27'], {'1': {'type': 4, 'rarity': 2}, '20': {'type': 0}})
        self.assertEqual(row['fields']['17'], 12.5)
        self.assertEqual(sparse_with_extra(raw, 0, build=DEC06)['fields'], row['fields'])
        # Original f1276 normalizes health/shield; f2409 tests the independent
        # visibility flags. The hotbar consumer establishes slot index/health.
        ids = {name: DEC06.entity_fields[name][0] for name in
               ('health', 'shield', 'health_flags', 'slot_health', 'slot_index')}
        self.assertEqual(ids, dict(health=4, shield=5, health_flags=3, slot_health=11, slot_index=10))
        health = sparse_record(sparse(DEC06, [(3, b'\x02'), (4, b'\x55'), (5, b'\x11'),
                                             (10, b'\x02'), (11, b'\x77')]), 0, build=DEC06)
        self.assertEqual(health['fields'][str(ids['health'])], 0x55)
        self.assertEqual(health['fields'][str(ids['shield'])], 0x11)
        self.assertEqual(health['fields'][str(ids['health_flags'])], 2)
        self.assertEqual(health['fields'][str(ids['slot_health'])], 0x77)

    def test_sparse_components_use_new_flags_and_unknown_fields_keep_only_the_prefix(self):
        for flags, components in ((8, tags((3, 5))), (8 | 4, struct.pack('<I', 0x14)), (128, None)):
            raw = sparse(DEC06, [(17, struct.pack('<f', 123.5))], flags, components)
            row = sparse_record(raw, 0, build=DEC06)
            self.assertNotIn('error', row)
            self.assertEqual(row['fields'], {'17': 123.5})
            self.assertEqual(row['endOffset'], len(raw))
        raw = sparse(DEC06, [(1, b'\x01'), (6, b'opaque'), (7, struct.pack('<f', 25))])
        row = sparse_record(raw, 0, build=DEC06)
        self.assertEqual(row['fields'], {'1': 1})
        self.assertIn('unknown sparse field 6', row['error'])
        self.assertLess(row['endOffset'], len(raw))


class AuditMigrationTests(unittest.TestCase):
    def test_historical_audits_reject_a_hello_for_another_build(self):
        for loader, wrong in ((nov30_frames, DEC06), (dec04_frames, DEC06), (dec04_frames, NOV30)):
            with self.subTest(loader=loader, wrong=wrong.snapshot_date):
                with self.assertRaisesRegex(DecodeError, 'build mismatch'):
                    list(loader([created('wrong'), event(2, 'wrong', hello(wrong), 'client-to-server')]))
        with self.assertRaisesRegex(DecodeError, 'requires frozen 2026-12-04'):
            boundary_rows(frame(DEC06, b'\0' * 4), [])
        with self.assertRaisesRegex(ValueError, 'unsupported recording build None'):
            world_commands(dict(logical=b'\0\0', world={'entityEndOffset': 0}))

    def test_world_tail_commands_use_each_build_map_and_do_not_reuse_old_unknown_ids(self):
        for spec in (NOV30, DEC04, DEC06):
            command = spec.server_commands['combat_number']
            raw = b'\0\x01' + vu(command) + struct.pack('<IBf', 32769, 2, 2916) + b'\0'
            source = frame(spec, raw)
            source['world']['entityEndOffset'] = 0
            row, = world_commands(source)
            self.assertEqual((row['commandName'], row['handle'], row['amount']), ('combat_number', 32769, 2916))
            self.assertEqual(row['buildHash'], spec.build_hash)
        source = frame(DEC06, b'\0\x01\x05' + struct.pack('<I', 32769) + b'\0')
        source['world']['entityEndOffset'] = 0
        row, = world_commands(source)
        self.assertIn('stopped', row)
        self.assertNotIn('handle', row)
        self.assertEqual(row['opaqueTailHex'], (struct.pack('<I', 32769) + b'\0').hex())

    def test_all_moved_audits_import_and_support_direct_and_module_help(self):
        directory = ROOT / 'tools/recording/audit'
        self.assertFalse(list((ROOT / 'tools/recording').glob('*audit*.py')))
        helpers = ('__init__.py', 'support.py', 'attraction2_slots.py')
        scripts = [p for p in sorted(directory.glob('*.py')) if p.name not in helpers]
        self.assertGreaterEqual(len(scripts), 35)
        for path in scripts:
            module = 'tools.recording.audit.' + path.stem
            with self.subTest(module=module):
                imported = importlib.import_module(module)
                self.assertTrue(imported.__file__.endswith('/audit/' + path.name))
                for command in ([sys.executable, str(path), '--help'], [sys.executable, '-m', module, '--help']):
                    result = subprocess.run(command, cwd=ROOT, capture_output=True, text=True, timeout=15)
                    self.assertEqual(result.returncode, 0, result.stderr)
                    self.assertIn('usage:', result.stdout)


if __name__ == '__main__':
    unittest.main()
