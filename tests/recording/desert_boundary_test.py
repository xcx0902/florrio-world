import json
from pathlib import Path
import struct
import sys
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.recording.entities import scan_records
from tools.recording.audit.sewers_wire import boundary_rows, sparse_with_extra
from tools.recording.versions import DEC04


class DesertBoundaryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        fixture = json.loads((Path(__file__).parent / 'fixtures/desert-boundary-records.json').read_text())
        cls.frames = {row['sequence']: row | {'logical': bytes.fromhex(row['logicalHex'])}
                      for row in fixture['samples']}

    def test_geometry_coincidences_inside_real_sparse_positions_are_not_full_anchors(self):
        cases = {
            84133: [(56, 37716043), (72, 41550478)],
            121658: [(112, 35456838), (128, 38275554)],
            130604: [(373, 33925328)],
            165527: [(117, 33625658), (133, 38737811)],
        }
        for sequence, expected in cases.items():
            with self.subTest(sequence=sequence):
                frame = self.frames[sequence]
                candidates = scan_records(frame['logical'], build=DEC04)[1]
                geometry = [row for row in candidates
                            if row['componentMask'] == DEC04.full_geometry_mask]
                self.assertEqual(len(geometry), 1, 'The actual bytes retain the misleading full candidate')
                full, sparse, _ = boundary_rows(frame, candidates)
                self.assertNotIn(geometry[0]['offset'], {row['offset'] for row in full})
                observed = {(row['offset'], row['handle']) for row in sparse}
                self.assertTrue(set(expected) <= observed,
                                'Established native position updates must remain readable')

    def test_real_mob_and_scorpion_projectile_fulls_fence_inner_handle_bytes(self):
        for sequence in (2469, 15259):
            with self.subTest(sequence=sequence):
                frame = self.frames[sequence]
                offset = frame['expectedSparseRejectOffset']
                fake = sparse_with_extra(frame['logical'], offset, build=DEC04)
                self.assertNotIn('error', fake)
                candidates = scan_records(frame['logical'], build=DEC04)[1]
                full, sparse, _ = boundary_rows(frame, candidates)
                self.assertTrue(any(row['offset'] < offset < row['endOffset'] and
                                    frame['enclosingKind'] in row for row in full))
                self.assertNotIn(offset, {row['offset'] for row in sparse})

    def test_geometry_full_is_still_read_at_an_established_boundary(self):
        geometry = (struct.pack('<IBI', 12345, DEC04.header_xor ^ 65,
                                DEC04.full_geometry_mask) + b'\0' +
                    struct.pack('<ffIfH', 18, 100, 32779, 200, 0))
        logical = geometry + b'\0' * 4
        frame = dict(sequence=1, connection='fixture', relativeMs=0, logical=logical,
                     buildHash=DEC04.build_hash,
                     world=dict(epoch=1, tick=1, entityOffset=0, entityEndOffset=len(logical)))
        full, sparse, _ = boundary_rows(frame, [])
        self.assertEqual(len(full), 1)
        self.assertEqual(full[0]['handle'], 12345)
        self.assertEqual(full[0]['radius'], 18)
        self.assertEqual(full[0]['boundary'], 'established-with-following-header')
        self.assertFalse(sparse)


if __name__ == '__main__':
    unittest.main()
