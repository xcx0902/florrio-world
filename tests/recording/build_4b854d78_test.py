"""Regression witnesses for the reviewed original f1437 component/field order."""
import struct
import unittest

from tools.recording.audit.sewers_wire import world_commands
from tools.recording.entities import full_record, sparse_record, world_header
from tools.recording.protocol import DecodeError
from tools.recording.versions import DEC06, get_version

BUILD = get_version('4b854d78ea869acd61008ade02181ecdd4f72866')


def vu(value):
    data = bytearray()
    while True:
        data.append((value & 127) | (128 if value > 127 else 0))
        value >>= 7
        if not value:
            return bytes(data)


# Original decoder destinations, independent of the Python full reader:
# radius1; health3; transform4; petal5; recharge6; style7; state9;
# mob11; effects12; web14; marker19; owner-links28.
COMPONENTS = {
    1: struct.pack('<Bf', 0, 22.5),
    3: bytes([2, 192, 64]),
    4: struct.pack('<IffH', 32771, -41.25, 102.5, 54321),
    5: bytes([118, 9, 1]),
    6: bytes([17]) + vu(200) + bytes([219]) + struct.pack('<8I', 11, 22, 33, 44, 55, 66, 77, 88)
       + vu(300) + bytes([3]),
    7: bytes([8, 16]),
    9: bytes([7]),
    11: bytes([84, 7, 3]),
    12: struct.pack('<H', 0x2a3),
    14: bytes([3]),
    19: b'',
    28: struct.pack('<II', 400, 500),
}
MASKS = (32, 9, 134217821, 134225997, 134220877, 134483021, 134221133)


def full(mask, *, listed=False, extended=False, arriving=False):
    flags = 1 | (0 if listed else 64) | (32 if extended else 0) | (8 if arriving else 0)
    data = struct.pack('<IB', 32769, 226 ^ flags)
    if listed:
        previous = 0
        for component in COMPONENTS:
            if mask & (1 << (component - 1)):
                data += vu((component - previous) ^ 1)
                previous = component
        data += b'\x01'
    else:
        data += struct.pack('<I', mask)
    return data + b''.join(payload for component, payload in COMPONENTS.items()
                           if mask & (1 << (component - 1)))


class Build4b854d78Tests(unittest.TestCase):
    def test_snapshot_command_boundary_is_selected_by_build(self):
        for spec, separator_bytes in ((DEC06, 1), (BUILD, 2)):
            self.assertEqual(spec.transport['snapshot_trailer_bytes'], separator_bytes)
            # DeletedCount/skip/skip/u32 terminator are the complete seven-byte
            # block. Post-terminator separators must stay outside blockBytes.
            prefix = bytes([1, 1, 75, 0, 7]) + b'\0' * 7
            command = (vu(76) + vu(spec.server_commands['combat_number']) +
                       struct.pack('<IBf', 0x8093, 0, 10))
            data = prefix + b'\0' * separator_bytes + command + b'\0' * 4
            header = world_header(data, spec)
            self.assertEqual(header['entityEndOffset'], 12)
            self.assertEqual(header['commandOffset'], 12 + separator_bytes)
            frame = dict(sequence=1, connection='fixture', relativeMs=0,
                         buildHash=spec.build_hash, logical=data, world=header)
            commands = world_commands(frame)
            self.assertEqual(len(commands), 1)
            self.assertEqual((commands[0]['commandSequence'], commands[0]['commandName'],
                              commands[0]['handle'], commands[0]['amount']),
                             (76, 'combat_number', 0x8093, 10))
            if spec is BUILD:
                # The prior one-byte writer reproduces the original trap:
                # sequence36, command19 read from handle bytes93800000.
                frame['logical'] = prefix + b'\0' + command + b'\0' * 4
                bad = world_commands(frame)[0]
                self.assertEqual((bad['commandSequence'], bad['command']), (36, 19))

    def test_full_geometry_uses_original_parent_x_y_angle_order(self):
        for listed in (False, True):
            for arriving in (False, True):
                data = full(9, listed=listed, arriving=arriving)
                row = full_record(data, 0, BUILD)
                self.assertEqual((row['parent'], row['x'], row['y'], row['angle']),
                                 (32771, -41.25, 102.5, 54321))
                self.assertEqual(row['radius'], 22.5)
                self.assertEqual(row['endOffset'], len(data))
                self.assertEqual(row['flags'] & 8, 8 if arriving else 0)
                if listed:
                    self.assertEqual(data[5:8].hex(), '000201')
                with self.assertRaises(DecodeError):
                    full_record(data, 0, DEC06)

    def test_reviewed_compound_masks_preserve_meaning_after_component_reorder(self):
        self.assertEqual(BUILD.full_masks, frozenset(MASKS))
        for mask in MASKS:
            if mask == 9:
                continue
            for listed in (False, True):
                with self.subTest(mask=mask, listed=listed):
                    record = full(mask, listed=listed)
                    row = full_record(record + b'\0' * 4, 0, BUILD)
                    self.assertEqual(row['endOffset'], len(record))
                    self.assertTrue(row['followingBoundaryChecked'])
                    self.assertEqual(row['following']['handle'], 0)
                    if mask == 32:
                        self.assertEqual(row['slot'], dict(index=17, recharge=200, health=219,
                            petals=[11, 22, 33, 44, 55, 66, 77, 88], counter=300, flags=3))
                        continue
                    self.assertEqual(row['healthBytes'], [192, 64, 2])
                    self.assertEqual(row['styleBytes'], [16, 8])
                    self.assertEqual((row['x'], row['y']), (-41.25, 102.5))
                    self.assertEqual((row['attachedSource'], row['petalOwner']), (400, 500))
                    if mask & 16:
                        self.assertEqual(row['petal'], dict(type=118, rarity=9, flags=1))
                    if mask & 1024:
                        self.assertEqual(row['mob'], dict(type=84, rarity=7, flags=3))
                    if mask & 2048:
                        self.assertEqual(row['effectFlags'], 0x2a3)
                    if mask & 256:
                        self.assertEqual(row['mobState'], 7)
                    if mask & 8192:
                        self.assertEqual(row['webFlags'], 3)
                    if mask & 262144:
                        self.assertTrue(row['component19Present'])

    def test_compound_boundary_extended_effect_and_unknown_schema_rejection(self):
        for mask in MASKS:
            if mask == 9:
                continue
            record = full(mask)
            with self.assertRaises(DecodeError):
                full_record(record, 0, BUILD)
            with self.assertRaises(DecodeError):
                full_record(record + b'\0' * 5, 0, BUILD)
            if mask & 2048:
                with self.assertRaisesRegex(DecodeError, 'extended full effect-component'):
                    full_record(full(mask, extended=True) + b'\0' * 4, 0, BUILD)
        # The extended bit carries no additional tail for a basic petal.
        row = full_record(full(134217821, extended=True) + b'\0' * 4, 0, BUILD)
        self.assertEqual(row['petal']['type'], 118)
        invalid = bytearray(full(134217821))
        struct.pack_into('<I', invalid, 5, 134217821 | 2)
        with self.assertRaisesRegex(DecodeError, 'unknown full component bitmask'):
            full_record(bytes(invalid) + b'\0' * 4, 0, BUILD)

    def test_all_current_named_sparse_payloads_and_axis_link_roles(self):
        floats = lambda v: struct.pack('<f', v)
        u32 = lambda v: struct.pack('<I', v)
        payloads = {
            2: floats(26.5), 4: vu(13000), 6: bytes([50]), 8: bytes(range(14)),
            10: bytes.fromhex('00030105760901'),
            16: bytes([2]), 17: bytes([225]), 18: bytes([65]),
            20: floats(101.25), 21: floats(-50.5), 22: struct.pack('<H', 55555),
            23: bytes([118, 9]), 24: bytes([1]), 25: bytes([17]), 26: vu(200),
            27: bytes([219]), 28: bytes([0]) + u32(11) + bytes([3]) + u32(33) + bytes([1]),
            29: vu(300), 30: bytes([3]), 31: bytes([8]), 32: bytes([16]),
            34: vu(1) + vu(123456), 36: bytes([7]), 37: bytes([2, 0]),
            39: bytes([4]), 40: floats(-20.125), 42: u32(32769), 43: floats(4.75),
            45: floats(2.5), 46: bytes([84, 7]), 47: bytes([3]), 48: struct.pack('<H', 0x2a3),
            51: bytes.fromhex('000102000f0a01'), 53: b'metadata\0', 54: 'Probe中文\0'.encode(),
            55: bytes([3]), 56: vu(200), 57: bytes([1]), 58: vu(50), 59: bytes([1]),
            60: bytes([0, 118, 3]), 63: struct.pack('<d', 12345.67),
            65: struct.pack('<d', 1796515200), 94: u32(42), 100: bytes([17, 99, 235]),
            101: u32(400), 102: u32(500),
        }
        self.assertEqual(set(payloads), {identity for identity, _ in BUILD.entity_fields.values()})
        data, previous = struct.pack('<IB', 32769, 226) + b'\x01', 0
        for field, payload in sorted(payloads.items()):
            data += vu((field - previous) ^ 1) + payload
            previous = field
        data += b'\x01'
        row = sparse_record(data, 0, build=BUILD)
        self.assertNotIn('error', row)
        self.assertEqual(row['endOffset'], len(data))
        values = {name: row['fields'][str(identity)] for name, (identity, _) in BUILD.entity_fields.items()}
        self.assertEqual((values['camera_x'], values['camera_y']), (4.75, -20.125))
        self.assertEqual((values['position_x'], values['position_y']), (101.25, -50.5))
        self.assertEqual((values['attached_source'], values['petal_owner']), (400, 500))
        self.assertEqual((values['health'], values['shield'], values['health_flags']), (225, 65, 2))
        self.assertEqual(values['slot_petals'], {'1': 11, '3': 33})
        self.assertEqual(values['equipment'], {'1': {'type': 3, 'rarity': 1},
                                              '5': {'type': 118, 'rarity': 9}})
        self.assertEqual(values['status_labels']['1']['number'], 5)
        self.assertEqual(values['death_source'], {'variant': 2, 'value': 0})
        self.assertEqual(values['projectile_type'], 200)
        self.assertEqual((values['mob_state'], values['web_flags']), (7, 3))
        self.assertEqual(values['name'], 'Probe中文')
        self.assertEqual(values['name_metadata'], 'metadata')
        self.assertEqual((values['monotonic_milliseconds'], values['unix_seconds']),
                         (12345.67, 1796515200))


if __name__ == '__main__':
    unittest.main()
