"""Sewers recoil evidence and sparse active-equipment semantics."""

import json
from pathlib import Path
import unittest

from tools.recording.audit.sewers_knockback import equipment_history, OWNER


ROOT = Path(__file__).resolve().parents[2]


class SewersKnockbackTest(unittest.TestCase):
    def test_equipment_updates_keep_unchanged_active_slots(self):
        def row(tick, update):
            return dict(tick=tick, sequence=tick, connection='fixture', relativeMs=tick,
                        offset=0, endOffset=1, field22=update)
        history = {OWNER: {
            1: row(1, {'3': {'type': 62, 'rarity': 4}, '13': {'type': 62, 'rarity': 6}}),
            2: row(2, {'8': {'type': 69, 'rarity': 5}}),
            3: row(3, {'3': {'type': 49, 'rarity': 5}}),
        }}
        equipment = equipment_history(history)
        self.assertEqual([equipment[t]['bonus'] for t in (1, 2, 3)], [1.5, 1.5, 0])
        self.assertEqual(equipment[2]['evidence'][0]['sequence'], 1)
        self.assertEqual(equipment[3]['evidence'], [])

    def test_recorded_calibration_keeps_a_separate_validation_set(self):
        data = json.loads((ROOT/'docs/recording/evidence/sewers-knockback.json').read_text())
        self.assertEqual(len(data['cases']), 21)
        self.assertEqual([row['rubberBonus'] for row in data['cases']], [0]+[1.5]*20)
        calibration = data['calibration']
        self.assertEqual(len(calibration['trainingTicks']), 10)
        self.assertEqual(len(calibration['validationTicks']), 10)
        self.assertFalse(set(calibration['trainingTicks']) & set(calibration['validationTicks']))
        self.assertLess(abs(calibration['baseKickFromNoRubber']-200), 2)
        self.assertLess(abs(calibration['unitScaleFitOnFirstTenRubberContacts']-1000), 10)
        self.assertLess(calibration['validationRoundedModelErrors']['rms'], 20)
        self.assertLess(data['comparisons']['additiveRetainedVelocity']['rms'], 20)
        self.assertGreater(data['comparisons']['oldMultiplicative']['rms'], 500)
        for case in data['cases']:
            self.assertEqual(len(case['endpoints']['flower']), 11)
            self.assertEqual(len(case['endpoints']['mob']), 5)
            for rows in case['endpoints'].values():
                for row in rows:
                    self.assertGreater(row['endOffset'], row['offset'])
                    self.assertTrue(row['connection'].startswith('page:28257.'))
            self.assertLess(case['after']['coordinateRmse'], .03)
            self.assertLess(case['tangentImpulse'], 5)
        self.assertEqual(data['rawVerification'], dict(worldPackets=225, entityRecords=330,
                                                       explicitCoordinates=658))


if __name__ == '__main__':
    unittest.main()
