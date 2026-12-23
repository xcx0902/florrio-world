"""Independent fixtures for recording-only full layout inference."""

import struct
import unittest

from tools.recording.inference.full import infer_full
from tools.recording.versions import CURRENT


class FullInferenceTest(unittest.TestCase):
    def setUp(self):
        self.samples, self.tracks = [], {}
        for i in range(12):
            handle = 34000 + i
            x, y = 80.5 + i * 2.75, 1580.25 - i * 4.125
            data = struct.pack('<fBfHIf', 12.5 + i % 3, i % 2, y, 700 + i * 1003,
                               CURRENT.encode_u32(32779), x)
            self.samples.append((0x402, False, data, handle))
            self.tracks[handle] = dict(position_x=[x + 2], position_y=[y - 1])

    def test_geometry_uses_sparse_witnesses_for_orientation(self):
        patch, _ = infer_full(self.samples, self.tracks, CURRENT)
        self.assertEqual([m['name'] for m in patch['fullGeometry']['members']],
                         ['radius', 'radius_flags', 'y', 'angle', 'parent', 'x'])
        self.assertEqual(patch['fullGeometry']['componentMask'], 0x402)
        self.assertEqual(patch['entityComponents'], dict(radius=2, transform=11))

    def test_unknown_axes_are_not_named_from_byte_order(self):
        patch, _ = infer_full(self.samples, {}, CURRENT)
        row, = patch['fullMaskReaders']
        self.assertFalse(patch.get('fullGeometry'))
        self.assertEqual(row['byteLength'], 19)
        self.assertEqual({m['name']: m['offset'] for m in row['members']},
                         dict(radius=0, radius_flags=4, position_0=5, angle=9,
                              parent=11, position_1=15))

    def test_disagreement_in_held_out_tracks_blocks_semantic_claim(self):
        for _, _, _, handle in self.samples[-3:]:
            values = self.tracks[handle]
            values['position_x'], values['position_y'] = values['position_y'], values['position_x']
        patch, _ = infer_full(self.samples, self.tracks, CURRENT)
        self.assertFalse(patch.get('fullGeometry'))
        self.assertFalse({'x', 'y'} & {m['name'] for m in patch['fullMaskReaders'][0]['members']})

    def test_does_not_generalize_to_other_component_combinations(self):
        rows = [(0x103, False, b'\x01\x02' + data, h) for _, _, data, h in self.samples]
        rows.extend([(0x103, True, b'xx', 17)] * 20)
        patch, _ = infer_full(rows, self.tracks, CURRENT)
        self.assertFalse(patch.get('fullGeometry'))
        row, = patch['fullMaskReaders']
        self.assertEqual((row['mask'], row['extended'], row['byteLength']), (0x103, False, 21))
        self.assertEqual(next(m['offset'] for m in row['members'] if m['name'] == 'x'), 17)

    def test_shared_coordinates_do_not_prove_adjacent_angle_offset(self):
        samples = []
        for i, (_, _, _, handle) in enumerate(self.samples):
            angle = (65530 + 1133 * i) % 65536
            x, y = self.tracks[handle]['position_x'][0], self.tracks[handle]['position_y'][0]
            payload = struct.pack('<HffIH', 20123, x, y, CURRENT.encode_u32(32779), angle)
            samples.append((0x103, False, payload, handle))
        patch, _ = infer_full(samples, self.tracks, CURRENT)
        members = patch['fullMaskReaders'][0]['members']
        self.assertEqual([m['name'] for m in members], ['x', 'y', 'parent'])
        for i, (_, _, _, handle) in enumerate(samples):
            self.tracks[handle]['angle'] = [(12 + 1133 * i) % 65536]
        patch, _ = infer_full(samples, self.tracks, CURRENT)
        members = patch['fullMaskReaders'][0]['members']
        self.assertEqual(members[-1], dict(name='angle', type='H', offset=14))

    def test_repeated_handles_and_variable_widths_are_not_fixed_readers(self):
        changed = [*self.samples, (0x402, False, b'bad', 39000)]
        same_data = [(mask, ext, self.samples[0][2], h) for mask, ext, _, h in self.samples]
        for samples in (self.samples[:2] * 80, same_data, changed, []):
            with self.subTest(size=len(samples)):
                patch, _ = infer_full(samples, self.tracks, CURRENT)
                self.assertFalse(patch.get('fullGeometry'))
                self.assertFalse(patch.get('fullMaskReaders'))
