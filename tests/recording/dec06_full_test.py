"""Bounded DEC06 entity witnesses from Petal-Attraction-2."""

import json
from copy import deepcopy
from pathlib import Path
import struct
import unittest

from tools.recording.audit.attraction2_slots import extract_slots
from tools.recording.entities import full_record, scan_records, sparse_record, world_header
from tools.recording.protocol import DecodeError
from tools.recording.versions import DEC04, DEC06


ROOT = Path(__file__).resolve().parents[2]
FIXTURE = json.loads((ROOT / 'tests/recording/fixtures/'
                     'petal-attraction-2-records.json').read_text())


def vu(value):
    result = bytearray()
    while value >= 128:
        result.append((value & 127) | 128)
        value >>= 7
    result.append(value)
    return bytes(result)


def snapshot(record):
    return b'\x01\0\x01\0' + vu(len(record) + 7) + b'\0\x21\x37' + record + b'\0' * 9


class December06FullTests(unittest.TestCase):
    def test_recorded_petals_mobs_web_and_marker_have_exact_boundaries(self):
        self.assertEqual(FIXTURE['clientBuild'], DEC06.build_hash)
        for sample in FIXTURE['samples']:
            with self.subTest(sample=sample['name']):
                data = bytes.fromhex(sample['recordAndFollowingHex'])
                row = full_record(data, 0, build=DEC06)
                for key, expected in sample['expected'].items():
                    self.assertEqual(row[key], expected, key)
                self.assertEqual(row['endOffset'], sample['recordBytes'])
                self.assertTrue(row['followingBoundaryChecked'])
                self.assertEqual(row['following']['offset'], sample['recordBytes'])
                for key, expected in sample['expectedFollowing'].items():
                    self.assertEqual(row['following'][key], expected, key)
                with self.assertRaises(DecodeError):
                    full_record(data, 0, build=DEC04)

    def test_compound_records_require_a_bounded_following_header(self):
        for sample in FIXTURE['samples']:
            with self.subTest(sample=sample['name']):
                data = bytes.fromhex(sample['recordAndFollowingHex'])
                end = sample['recordBytes']
                with self.assertRaises(DecodeError):
                    full_record(data[:end], 0, build=DEC06)
                terminal = data[:end] + b'\0' * 4
                self.assertEqual(full_record(terminal, 0, build=DEC06)['following']['handle'], 0)
                invalid = bytearray(data)
                invalid[end + 4] = DEC06.header_xor ^ 1
                with self.assertRaises(DecodeError):
                    full_record(invalid, 0, build=DEC06)
                # A footer can look like a valid next header. The world length
                # must prevent it from validating a truncated entity block.
                logical = snapshot(data[:end - 2]) + data[end:]
                _, rows = scan_records(logical, build=DEC06)
                self.assertFalse(any(r['handle'] == sample['expected']['handle'] for r in rows))

    def test_extended_header_only_changes_components_with_extended_payloads(self):
        corn = FIXTURE['samples'][0]
        raw = bytes.fromhex(corn['recordAndFollowingHex'])
        self.assertEqual(full_record(raw, 0, build=DEC06)['flags'] & 16, 16)
        ordinary = bytearray(raw)
        ordinary[4] ^= 16
        self.assertEqual(full_record(ordinary, 0, build=DEC06)['petal'], corn['expected']['petal'])
        for sample in FIXTURE['samples']:
            if not sample['expected']['componentMask'] & 0x8000000:
                continue
            raw = bytearray.fromhex(sample['recordAndFollowingHex'])
            raw[4] ^= 16
            with self.assertRaisesRegex(DecodeError, 'extended full effect-component'):
                full_record(raw, 0, build=DEC06)

    def test_component_list_variant_and_unknown_compound_layouts(self):
        sample = FIXTURE['samples'][0]
        raw = bytes.fromhex(sample['recordAndFollowingHex'])
        mask = sample['expected']['componentMask']
        previous, tags = 0, bytearray()
        for index in range(30):
            if mask & (1 << index):
                tags.extend(vu(((index + 1) - previous) ^ 1))
                previous = index + 1
        tags.extend(b'\x01')
        listed = raw[:4] + bytes([raw[4] ^ 4]) + tags + raw[9:]
        row = full_record(listed, 0, build=DEC06)
        self.assertEqual(row['petal'], sample['expected']['petal'])
        self.assertEqual(row['petalOwner'], sample['expected']['petalOwner'])
        self.assertEqual(row['endOffset'], sample['recordBytes'] + len(tags) - 4)
        # Slot and flower layouts contain unconfirmed payloads before/after
        # transform. Do not accept them by masking off the unknown components.
        for unknown in (mask | 8, mask | 64, mask | 0x200000):
            invalid = raw[:5] + struct.pack('<I', unknown) + raw[9:]
            with self.assertRaisesRegex(DecodeError, 'unknown full component bitmask'):
                full_record(invalid, 0, build=DEC06)

    def test_recorded_corn_break_writes_zero_health_and_hidden_render_flag(self):
        for sample in FIXTURE['sparseSamples']:
            with self.subTest(sample=sample['name']):
                data = bytes.fromhex(sample['recordHex'])
                row = sparse_record(data, 0, build=DEC06)
                self.assertNotIn('error', row)
                self.assertEqual(row['endOffset'], len(data))
                for key, expected in sample['expected'].items():
                    self.assertEqual(row[key], expected, key)
                self.assertEqual(row['fields']['4'], 0)
                self.assertEqual(row['fields']['2'], 1)

    def test_slot_petals_and_durability_are_independent_of_visible_petal_health(self):
        for sample in FIXTURE['slotSamples']:
            with self.subTest(sample=sample['name']):
                data = bytes.fromhex(sample['recordHex'])
                row = sparse_record(data, 0, build=DEC06)
                self.assertNotIn('error', row)
                self.assertEqual(row['endOffset'], len(data))
                for key, expected in sample['expected'].items():
                    self.assertEqual(row[key], expected, key)
        for sample in FIXTURE['slotHealthSequence']:
            row = sparse_record(bytes.fromhex(sample['recordHex']), 0, build=DEC06)
            self.assertEqual(row['fields']['11'], sample['health'])
        # Field 12 is an eight-entry, indexed handle update, not an unbounded
        # byte string or a fixed list in the sparse stream.
        invalid = (struct.pack('<IB', 1487227, DEC06.header_xor ^ 128) + vu(12 ^ 1)
                   + vu(9 ^ 1) + b'\0' * 4 + b'\x01\x01')
        row = sparse_record(invalid, 0, build=DEC06)
        self.assertIn('slot petal index 9 exceeds 1..8', row['error'])
        self.assertNotIn('12', row['fields'])

    def test_slot_extraction_uses_tick_order_preserves_inputs_and_returns_locators(self):
        def frame(raw, tick, sequence):
            body = b'\0\x21\x37' + raw + b'\0' * 4
            data = b'\x01' + vu(1) + vu(tick) + vu(0) + vu(len(body)) + body + b'\0' * 5
            return dict(sequence=sequence, connection='recorded-gameplay', relativeMs=sequence,
                        buildHash=DEC06.build_hash, logical=data, world=world_header(data))

        full = next(sample for sample in FIXTURE['samples'] if 'slot' in sample['expected'])
        full_raw = bytes.fromhex(full['recordAndFollowingHex'])[:full['recordBytes']]
        link = next(sample for sample in FIXTURE['slotSamples'] if sample['name'] == 'corn-slot-0-link')
        frames = [frame(full_raw, full['tick'], full['frameSequence']),
                  frame(bytes.fromhex(link['recordHex']), link['tick'], link['frameSequence'])]
        frames.extend(frame(bytes.fromhex(sample['recordHex']), sample['tick'], sample['frameSequence'])
                      for sample in FIXTURE['slotHealthSequence'])
        frames.reverse()
        original = deepcopy(frames)
        result = extract_slots(frames)
        self.assertEqual(frames, original)
        self.assertEqual(result['conflicts'], [])
        history = result['histories'][1487227]
        for sample in FIXTURE['slotHealthSequence']:
            self.assertEqual(history[sample['tick']]['health'], sample['health'])
            self.assertEqual(history[sample['tick']]['sequence'], sample['frameSequence'])
            self.assertIn('offset', history[sample['tick']])
        self.assertEqual(history[165747]['petals'], [1618928] + [0] * 7)
        self.assertEqual(history[165768]['petals'], [0] * 8)
        # A later sparse clear must not mutate an earlier snapshot's links.
        self.assertEqual(history[165747]['health'], 240)
        wrong = dict(frames[0], buildHash=DEC04.build_hash)
        with self.assertRaisesRegex(DecodeError, 'requires frozen 2026-12-06'):
            extract_slots([wrong])


if __name__ == '__main__':
    unittest.main()
