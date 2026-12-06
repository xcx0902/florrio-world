"""Regressions anchored in captured Battery slot records and arc coordinates."""

import json
import math
from pathlib import Path
import unittest

from tools.recording.audit.sewers_wire import sparse_with_extra

ROOT = Path(__file__).resolve().parents[2]


from tools.recording.versions import DEC04


class SewersBatteryEvidenceTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.report = json.loads((ROOT / 'docs/protocol/evidence/sewers-battery.json').read_text())

    def test_real_slot_bytes_show_three_separate_charges_and_recharge(self):
        transitions, previous = [], None
        for row in self.report['chargeHealthSequence']:
            raw = bytes.fromhex(row['recordHex'])
            decoded = sparse_with_extra(raw, 0, build=DEC04)
            self.assertNotIn('error', decoded)
            self.assertEqual(decoded['endOffset'], len(raw))
            self.assertEqual(decoded['handle'], 50835393)
            self.assertEqual(decoded['fields'], row['fields'])
            health = decoded['fields'].get('4')
            if health is not None and health != previous:
                transitions.append(health)
                previous = health
        self.assertEqual(transitions, [255, 170, 85, 0])
        last = self.report['chargeHealthSequence'][-1]['fields']
        self.assertEqual(last['3'], 65535)
        self.assertEqual(last['6'], {'1': 49392638})

    def test_recorded_initial_and_chain_range_brackets(self):
        geometry = self.report['geometry']
        for label in ('initialHit', 'chainHit'):
            row = geometry[label]
            center = math.dist(row['arc']['source'], row['arc']['target'])
            gap = center - row['target']['radius']
            if row['chain']:
                gap -= row['source']['radius']
            self.assertAlmostEqual(row['surfaceDistance'], gap, places=8)
        self.assertGreater(geometry['initialHit']['surfaceDistance'], 596)
        self.assertLess(geometry['initialHit']['surfaceDistance'], 600)
        self.assertGreater(geometry['initialStop']['surfaceDistance'], 600)
        self.assertLess(geometry['initialStop']['surfaceDistance'], 601)
        self.assertGreater(geometry['chainHit']['surfaceDistance'], 297)
        self.assertLess(geometry['chainHit']['surfaceDistance'], 300)
        self.assertGreater(geometry['chainStop']['surfaceDistance'], 319)
        self.assertLess(geometry['chainStop']['surfaceDistance'], 320)
        self.assertTrue(geometry['initialStop']['slotsWithoutChargeUpdate'])

    def test_recorded_target_order_follows_edges(self):
        examples = self.report['geometry']['edgeSelectionExamples']
        self.assertTrue(examples)
        for row in examples:
            self.assertLess(row['alternativeCenterDistance'], row['centerDistance'])
            self.assertGreater(row['alternativeSurfaceDistance'], row['surfaceDistance'])


if __name__ == '__main__':
    unittest.main()
