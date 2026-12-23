"""Recording-only inference and versioned entity framing."""

import io
import json
from pathlib import Path
import shutil
import struct
import unittest
from unittest.mock import patch

from tools.protocol.recognizer.transport import _byte_periods, _unit_advances
from tools.recording import analyze
from tools.recording.entities import walk_records, world_header
from tools.recording.inference import _measure, infer
from tools.recording.inference.entities import _infer_type
from tools.recording.inference.framing import frame_spec, indexed_header, stripped
from tools.recording.specification import GEOMETRY_TYPES, recording_spec

ROOT = Path(__file__).resolve().parents[2]
BUILD = '8533198001c58f5497f2fed99542ffc5766d249b'
WASM = ROOT / 'data/local/build-spec' / f'{BUILD}.wasm'
RECORDING = ROOT / 'data/local/recording/florrio-2026-12-23T12-17-24.945Z-a4b504ae'


def example():
    raw = json.loads((ROOT / 'protocol/builds/52618cae.json').read_text())
    raw['transport']['server_compressed'] = 2
    raw = stripped(raw)
    raw.pop('target')
    raw.update(entityHeader=dict(xor_mask=54, full=128, arriving=4, component_bitmask=2,
                                 extended=16, skip_component_list=32, index_delta_end=1),
               entityFields={'value': dict(id=7, type='B')}, tags=dict(xor_mask=3, end=3),
               fullGeometry={}, entityComponents={}, unnamedFieldTypes={},
               fullMaskReaders=[dict(mask=12, extended=False, byteLength=7,
                                     members=[dict(name='radius', type='f', offset=2)])])
    return raw


class InferenceTests(unittest.TestCase):
    def setUp(self):
        self.raw = example()
        self.spec = recording_spec(self.raw)
        self.terminator = bytes([54 ^ 1])

    def block(self, *records):
        payload = bytes(3) + b''.join(records) + self.terminator
        return bytes((1, 1, 5, 0, len(payload))) + payload

    def full(self, handle, extended=0):
        return struct.pack('<BII2xfB', 54 ^ 128 ^ 2 ^ extended,
                           self.spec.encode_u32(handle), 12, 17.5, 8)

    def sparse(self, delta):
        return bytes((54 ^ 32, delta, 7 ^ 3, 48, 3))

    def test_delta_is_relative_to_previous_index_not_previous_generation(self):
        identities = {11: 65547}
        data = self.block(self.full(32776), self.sparse(3), self.sparse(1))
        a, b, c = walk_records(data, build=self.spec, identities=identities)
        self.assertEqual((a['handle'], a['radius'], a['radiusOffset']), (32776, 17.5, a['offset']+11))
        self.assertEqual((b['handle'], b['entityIndex'], b['namedFields']['value']), (65547, 11, 48))
        self.assertEqual((c['handle'], c['entityIndex']), (None, 12))
        data = self.block(self.full(65544))
        list(walk_records(data, build=self.spec, identities=identities))
        self.assertEqual(identities[8], 65544)
        data = self.block(self.sparse(8))
        record, = walk_records(data, build=self.spec, identities=identities)
        self.assertEqual(record['handle'], 65544)

    def test_unknown_width_or_bad_terminator_stops_before_next_record(self):
        for data in (self.block(self.full(32776, 16), self.sparse(2)),
                     self.block(self.full(32776))[:-1] + bytes(1),
                     self.block(self.sparse(2), self.terminator, self.sparse(3))):
            identities = {3: 32771}
            rows = list(walk_records(data, build=self.spec, identities=identities))
            self.assertIn('error', rows[-1])
            self.assertFalse(identities)

    def test_window_and_holdout_preserve_only_prior_same_connection_identities(self):
        frames = []
        for i, data in enumerate((self.block(self.full(32776)), self.block(self.sparse(8)),
                                  self.block(self.sparse(8)))):
            frames.append(dict(logical=data, sequence=i+1, connection='a' if i < 2 else 'b',
                               buildHash=self.spec.build_hash, world=world_header(data, self.spec)))
        counts = _measure(frames, self.spec, skip=1)['counts']
        self.assertEqual(counts['worldSnapshots'], 2)
        self.assertEqual(counts['indexOnlyRecords'], 1)
        self.assertEqual(counts['identifiedSparseRecords'], 1)
        for command in ('behavior', 'entities'):
            with self.subTest(command=command), patch.object(analyze, 'decoded_frames', return_value=iter(frames)), \
                    patch.object(analyze, 'load_recording_spec', return_value=self.spec), \
                    patch('sys.stdout', new_callable=io.StringIO) as output:
                analyze.main([command, 'recording', '--spec', 'example.json', '--sequence', '2'])
                self.assertEqual(json.loads(output.getvalue())['handle'], 32776)

    def test_mask_readers_are_bounded_and_unique(self):
        plan, = self.raw['fullMaskReaders']
        for changes in ([plan, plan], [plan | {'byteLength': 4}], [plan | {'extended': 1}],
                        [plan | {'members': [*plan['members'], dict(name='x', type='f', offset=3)]}]):
            with self.assertRaises(ValueError):
                recording_spec(self.raw | dict(fullMaskReaders=changes))

    def test_exact_mask_variant_never_falls_back_to_generic_geometry(self):
        raw = self.raw | dict(
            entityComponents=dict(radius=3, transform=4),
            fullGeometry=dict(layout=self.raw['buildHash'][:8], components=[3, 4], componentMask=12,
                              acceptedMasks=[12], members=[dict(name=k, type=v) for k, v in GEOMETRY_TYPES.items()]))
        row, = walk_records(self.block(self.full(32776, 16)), build=recording_spec(raw))
        self.assertIn('unknown full variant', row['error'])

    def test_framing_only_drops_all_business_tables(self):
        raw = stripped(self.raw | dict(clientCommands={'wrong': 99}, unnamedServerPayloads={'1': ['B']}))
        spec = recording_spec(raw)
        self.assertFalse(spec.client_commands or spec.unnamed_server_payloads or spec.field_types)
        self.assertIsNone(spec.header_xor)
        self.assertIsNone(indexed_header([], spec))
        self.assertEqual(_infer_type(10, [bytes(4)] * 16, self.spec), 'bytes4')

    def test_recording_header_independent_of_build_and_flags(self):
        frames = []
        for i in range(64):
            h = 32780 + i
            flag = 54 ^ 128 ^ (4 if i % 2 else 0)
            payload = (self.sparse(1) + bytes([flag ^ 2]) +
                       struct.pack('<II', self.spec.encode_u32(h), 12) + bytes(9) +
                       bytes([flag]) + struct.pack('<I', self.spec.encode_u32(h)) +
                       bytes((5 ^ 3, 3, 1, 2, 3)) + self.terminator)
            frames.append(dict(logical=payload, world=dict(deleted=[h], entityOffset=0,
                                                          entityEndOffset=len(payload))))
        result = indexed_header(frames, self.spec)
        self.assertEqual(result['entityHeader'], self.raw['entityHeader'] | {'extended': 0})
        self.assertEqual(result['tags'], self.raw['tags'])

    def test_wrap_counter_and_unit_cursor_do_not_require_function_size(self):
        pattern = ('i32.load offset=4', 'local.get 7', 'i32.add', 'i32.load8_u', 'i32.xor', 'i32.store8')
        step = ('local.get 7', 'i32.const 1', 'i32.add', 'local.tee 7', 'i32.const 0',
                'local.get 7', 'i32.const 6', 'i32.ne', 'select', 'local.set 7')
        self.assertEqual(list(_byte_periods(('nop',)*200 + pattern + step)), [6])
        self.assertEqual(list(_byte_periods(pattern + step[:-1] + ('local.set 8',))), [])
        self.assertEqual(list(_byte_periods(('i32.load offset=4', 'i32.const 3', 'i32.and', *pattern[2:]))), [4])
        cursor = ('nop', 'nop', 'local.get 3', 'local.get 3', 'local.get 8', 'i32.ne', 'i32.add')
        self.assertEqual(list(_unit_advances(cursor)), [(6, 1)])

    @unittest.skipUnless(WASM.is_file() and (RECORDING / 'events.ndjson').is_file()
                         and shutil.which('wasm2wat'), 'local recording and WABT required')
    def test_local_blind_replay(self):
        raw = frame_spec(WASM)
        self.assertEqual(raw['buildHash'], BUILD)
        self.assertEqual(raw['transport']['snapshot_deletion_prefix_bytes'], 2)
        self.assertTrue(raw['transport']['server_reliable_receipt'])
        inferred, report = infer(RECORDING, raw, holdout=.2)
        self.assertEqual(report['framingSource'], 'recording')
        self.assertTrue(report['framingAgreement'])
        self.assertEqual(inferred['clientCommands']['input'], 85)
        self.assertEqual(inferred['serverCommands']['combat_number'], 0)
        self.assertEqual(inferred['entityFields']['position_x']['id'], 26)
        self.assertEqual(inferred['entityFields']['position_y']['id'], 28)
        self.assertEqual(len(inferred['fullMaskReaders']), 5)
        held = report['heldOutCoverage']['counts']
        self.assertEqual(held['completeEntityBlocks'], held['worldSnapshots'])
        self.assertEqual(held['worldSnapshots'], 550)
        self.assertEqual(held['completeWorldCommands'], 549)
        self.assertEqual(held['completeClientReliable'], 636)
        self.assertEqual(held['completeServerReliable'], 1)
        self.assertEqual(report['coverage']['counts'].get('frameErrors', 0), 0)
        self.assertNotIn('reliableKeyHex', json.dumps(report))
