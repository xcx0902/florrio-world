"""Battery movement checks against native arc, entity and server-clock bytes."""

import json
import math
from pathlib import Path
import statistics
import unittest

from tools.recording.entities import full_record
from tools.recording.protocol import Reader
from tools.recording.audit.sewers_wire import sparse_with_extra
from tools.recording.versions import DEC04, BUILD_2026_12_04

ROOT = Path(__file__).resolve().parents[2]


class SewersBatteryMotionTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.report = json.loads((ROOT / 'docs/recording/evidence/sewers-battery-motion.json').read_text())
        cls.examples = [row for source in cls.report['sources'] for row in source['examples']]

    def test_native_bytes_confirm_arc_targets_positions_and_server_clocks(self):
        for example in self.examples:
            with self.subTest(tick=example['tick'], handle=example['handle']):
                arc = example['arc']
                reader = Reader(bytes.fromhex(arc['recordHex']))
                self.assertEqual(reader.varuint(), 75)
                self.assertEqual([reader.number('f'), reader.number('f')], arc['source'])
                self.assertEqual([reader.number('f'), reader.number('f')], arc['target'])
                self.assertEqual(reader.offset, len(bytes.fromhex(arc['recordHex'])))
                self.assertEqual(next(row['position'] for row in example['trace']
                                      if row['tick'] == example['tick']), arc['target'])
                for row in example['trace']:
                    clock = sparse_with_extra(bytes.fromhex(row['clock']['recordHex']), 0, build=DEC04)
                    self.assertEqual(clock['handle'], 32776)
                    self.assertEqual(clock['fields']['85'], row['serverTimeMs'])
                    raw = bytes.fromhex(row['recordHex'])
                    if (raw[4] ^ DEC04.header_xor) & DEC04.full_flag:
                        decoded = full_record(raw + bytes.fromhex(row['followingHex']), 0, BUILD_2026_12_04)
                        self.assertEqual(decoded['mob'], example['mob'])
                        position = [decoded['x'], decoded['y']]
                    else:
                        decoded = sparse_with_extra(raw, 0, build=DEC04)
                        self.assertIn('29', decoded['fields'])
                        self.assertIn('31', decoded['fields'])
                        position = [decoded['fields']['29'], decoded['fields']['31']]
                        if '11' in decoded['fields']:
                            self.assertEqual(decoded['fields']['11'], row['health'])
                    self.assertEqual(decoded['handle'], example['handle'])
                    self.assertEqual(decoded['endOffset'], len(raw))
                    self.assertEqual(position, row['position'])

    def test_surviving_targets_move_on_the_next_update_and_through_half_a_second(self):
        self.assertEqual({row['mob']['type'] for row in self.examples}, {21, 42, 52, 53, 80})
        for example in self.examples:
            with self.subTest(tick=example['tick'], handle=example['handle']):
                trace = example['trace']
                hit_index = next(i for i, row in enumerate(trace) if row['tick'] == example['tick'])
                self.assertLess(trace[hit_index]['health'], trace[hit_index - 1]['health'])
                self.assertTrue(all(row['health'] > 0 and not row['renderFlags'] & 1 for row in trace))
                time = trace[hit_index]['serverTimeMs']
                pre, post = [], []
                for a, b in zip(trace, trace[1:]):
                    self.assertEqual(b['tick'], a['tick'] + 1)
                    dt = b['serverTimeMs'] - a['serverTimeMs']
                    velocity = math.dist(a['position'], b['position']) * 1000 / dt
                    if b['tick'] <= example['tick']:
                        pre.append(velocity)
                    if a['tick'] >= example['tick'] and b['serverTimeMs'] - time <= 500:
                        post.append(velocity)
                self.assertAlmostEqual(statistics.median(pre), example['preMedianSpeed'])
                self.assertAlmostEqual(post[0], example['firstPostSpeed'])
                self.assertAlmostEqual(min(post), example['postMinSpeed'])
                self.assertLess(example['firstPostMs'], 40)
                self.assertGreater(example['firstPostDisplacement'], 2)
                self.assertGreater(min(post), 100)
                self.assertGreater(trace[-1]['serverTimeMs'] - time, 700)


if __name__ == '__main__':
    unittest.main()
