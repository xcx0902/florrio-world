"""Flower-body full readers keep the original scalar and extension boundary."""

import json
from pathlib import Path
import struct
import unittest

from tools.protocol.recognizer.full import _name_payload, _player_prefix
from tools.recording.entities import full_record
from tools.recording.protocol import DecodeError
from tools.recording.specification import recording_spec


def vu(value):
    result = bytearray()
    while value > 127:
        result.append((value & 127) | 128)
        value >>= 7
    return bytes(result + bytes([value]))


def scalar_prefix():
    # The distinct sinks and narrowed varuint shifts follow the original
    # reader. Registers, getter, IDs and destinations differ from Factory.
    identities = (41, 43, 47, 53, 59)
    targets = ('i32.store8 offset=32', 'i32.store16 offset=34', 'i32.store offset=36',
               'i32.store8 offset=40', 'i32.store8 offset=41')
    kinds = ('B', 'varuint', 'varuint', 'B', 'varuint')
    code = ()
    for target, kind in zip(targets, kinds):
        if kind == 'B':
            code += ('local.get 5', 'i32.load offset=12', 'i32.load8_u', target)
        else:
            high = 7 if 'store8 ' in target else 14 if 'store16 ' in target else 28
            code += ('local.get 5', 'i32.load offset=12', 'i32.load8_s',
                     'i32.const 127', 'i32.and', 'i32.load8_u',
                     'i32.const 127', 'i32.and', 'i32.const 7', 'i32.shl',
                     f'i32.const {high}', 'i32.shl', target)
    code += ('local.get 9', 'i32.const 32', 'i32.and', 'i32.eqz', 'br_if 0',
             'local.get 5', 'call 900')
    branches = {
        identity: ('local.get 0', 'call 700', 'local.set 2', target, 'br 3', 'end')
        for identity, target in zip(identities, targets)
    }
    fields = dict(flower_flags=47, gaze=53)
    types = dict(zip(identities, kinds))
    return code, branches, fields, types


class PlayerFullStrategyTests(unittest.TestCase):
    def recognize(self, code, branches, fields, types):
        return _player_prefix(code, 'local.get 5', 'local.get 9', 32,
                              branches, fields, types)

    def test_prefix_uses_sparse_sinks_and_types_after_ids_move(self):
        code, branches, fields, types = scalar_prefix()
        self.assertEqual(self.recognize(code, branches, fields, types), [
            dict(name='field_41', type='B'), dict(name='field_43', type='varuint'),
            dict(name='flower_flags', type='varuint'), dict(name='gaze', type='B'),
            dict(name='field_59', type='varuint'),
        ])

    def test_missing_or_ambiguous_sparse_sink_is_not_a_layout(self):
        code, branches, fields, types = scalar_prefix()
        for changed in (
                {key: value for key, value in branches.items() if key != 41},
                branches | {61: branches[41]},
                branches | {41: ('local.get 0', 'call 701', *branches[41][2:])}):
            with self.subTest(branches=changed):
                self.assertIsNone(self.recognize(code, changed, fields, types))
        self.assertIsNone(self.recognize(code, branches, fields, types | {43: 'f'}))

    def test_extra_read_or_missing_extension_guard_is_not_ignored(self):
        code, branches, fields, types = scalar_prefix()
        for changed in (
                ('i32.load8_u',) + code,
                code[:-7] + ('local.get 5', 'i32.load8_u') + code[-7:],
                tuple(op for op in code if op != 'br_if 0'),
                ('call 701',) + code):
            with self.subTest(code=changed):
                self.assertIsNone(self.recognize(changed, branches, fields, types))


class NameFullStrategyTests(unittest.TestCase):
    def test_string_sinks_follow_sparse_members_after_scratch_offset_moves(self):
        for offset in (8, 32, 80):
            with self.subTest(offset=offset):
                first = (
                    'block', 'local.get 5', 'i32.load offset=12', 'i32.load8_u', 'i32.eqz', 'br_if 1',
                    'call 700', 'call 701', 'local.get 2', 'local.get 3',
                    f'i64.load offset={offset}', 'i64.store offset=24 align=4',
                    'local.get 2', 'local.get 3', f'i32.load offset={offset+8}', 'i32.store offset=32',
                )
                second = tuple(op.replace('store offset=24', 'store offset=12')
                               .replace('store offset=32', 'store offset=20') for op in first)
                branches = {
                    53: ('i64.store offset=12 align=4', 'i32.store offset=20'),
                    54: ('i64.store offset=24 align=4', 'i32.store offset=32'),
                }
                fields = dict(name=54, name_metadata=53)
                self.assertEqual(_name_payload(first + second, 'local.get 5', branches, fields), [
                    dict(name='name', type='string'), dict(name='name_metadata', type='string'),
                ])
                mismatch = second[:-2] + (f'i32.load offset={offset+12}', 'i32.store offset=20')
                self.assertIsNone(_name_payload(first + mismatch, 'local.get 5', branches, fields))


class FactoryFlowerWireTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        root = Path(__file__).resolve().parents[2]
        raw = json.loads((root / 'docs/protocol/fixtures/factory-protocol.json').read_text())
        cls.spec = recording_spec(raw)

    def test_mecha_flower_full_body_has_independently_encoded_following_boundary(self):
        spec = self.spec
        mask = 0x49103b
        header = spec.header_xor ^ spec.full_flag ^ spec.component_bitmask_flag
        handle = struct.pack('<I', spec.encode_u32(32769))
        links = struct.pack('<II', spec.encode_u32(0), spec.encode_u32(32796))
        data = (handle + bytes([header]) + struct.pack('<I', mask)
                + bytes([3, 0]) + struct.pack('<HIff', 1234, spec.encode_u32(0), 321.25, -234.5)
                + bytes([0]) + vu(900) + vu(513) + bytes([7]) + vu(250)
                + struct.pack('<fB', 47.4, 0) + bytes([255, 0, 0])
                + struct.pack('<H', 0) + links + bytes([0]) + vu(70) + bytes([2, 1]))
        row = full_record(data + bytes(4), 0, spec)
        self.assertEqual(row['mob'], dict(type=70, rarity=2, flags=0))
        self.assertEqual((row['x'], row['y']), (-234.5, 321.25))
        self.assertEqual(row['namedFields']['flower_flags'], 513)
        self.assertEqual(row['namedFields']['field_13'], 250)
        self.assertEqual(row['endOffset'], len(data))
        self.assertTrue(row['followingBoundaryChecked'])
        extended = bytearray(data + bytes(4))
        extended[4] ^= spec.extended_header_flag
        with self.assertRaisesRegex(DecodeError, 'unknown extended full layout for component 4'):
            full_record(bytes(extended), 0, spec)


if __name__ == '__main__':
    unittest.main()
