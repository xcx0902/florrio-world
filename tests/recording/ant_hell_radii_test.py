"""Sanitized real Ant-Hell full records, independent of local capture files."""

import json
import math
from pathlib import Path
import struct
import unittest

from tools.recording.entities import full_record
from tools.recording.versions import LEGACY

ROOT = Path(__file__).resolve().parents[2]


class AntHellRadiiTest(unittest.TestCase):
    def test_real_records_keep_descriptor_and_radius_alignment(self):
        fixture = json.loads((ROOT / 'tests/fixtures/ant-hell-mob-records.json').read_text())
        species = set()
        for sample in fixture['samples']:
            with self.subTest(sid=sample['sid'], rarity=sample['rarity'], radius=sample['expectedRadius']):
                record = full_record(bytes.fromhex(sample['recordAndFollowingHex']), 0, build=LEGACY)
                self.assertTrue(record['followingBoundaryChecked'])
                self.assertEqual(record['handle'], sample['handle'])
                self.assertEqual(record['mob']['type'], sample['mobType'])
                self.assertEqual(record['mob']['rarity'], sample['rarity'])
                self.assertEqual(record['mob']['flags'], sample['mobFlags'])
                self.assertEqual(record['radius'], sample['expectedRadius'])
                self.assertEqual(record['radiusHex'], sample['radiusHex'])
                self.assertEqual(record['radiusOffset'], sample['radiusOffset'] - sample['offset'])
                self.assertEqual(record['endOffset'], sample['endOffset'] - sample['offset'])
                species.add(sample['mobType'])
        self.assertEqual(species, {1, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 21, 27, 36, 40, 68})

    def test_catalog_sizes_follow_latest_recorded_fixed_species(self):
        fixture = json.loads((ROOT / 'tests/fixtures/ant-hell-mob-records.json').read_text())
        factory = json.loads((ROOT / 'docs/protocol/evidence/factory-mob-audit.json').read_text())
        catalog = json.loads((ROOT / 'data/catalog/catalog.json').read_text())
        mobs = {mob['id']: mob for mob in catalog['mobs']}
        # The older full-record bytes above remain valid. Factory's later build
        # changes these body sizes without changing their rarity scale.
        resized = {3, 12, 13, 36}
        latest_bases = {
            row['type']: row['normalizedBaseRadius']['percentiles']['50']
            for row in factory['geometry']['rows']
            if row['type'] in resized and not row['owned']
        }
        self.assertEqual(set(latest_bases), resized)
        multipliers = [1, 1.2, 1.5, 1.9, 3, 5, 8, 13]
        for sample in fixture['samples']:
            with self.subTest(sid=sample['sid'], rarity=sample['rarity']):
                simulation = mobs[sample['mobType']]['simulation']
                scale = multipliers[sample['rarity']]
                if sample['mobFlags'] & 1 and sample['mobType'] != 18:
                    scale = struct.unpack('<f', struct.pack('<f', math.cbrt(scale)))[0]
                if sample['mobType'] == 1:
                    self.assertGreaterEqual(sample['expectedRadius'], simulation['radiusMin'] * scale)
                    self.assertLessEqual(sample['expectedRadius'], simulation['radiusMax'] * scale)
                elif sample['mobType'] in resized:
                    self.assertAlmostEqual(
                        simulation['radius'], latest_bases[sample['mobType']], places=5)
                else:
                    self.assertAlmostEqual(sample['expectedRadius'], simulation['radius'] * scale, places=5)

    def test_factory_fixed_species_keep_full_record_geometry(self):
        factory = json.loads((ROOT / 'docs/protocol/evidence/factory-mob-audit.json').read_text())
        catalog = json.loads((ROOT / 'data/catalog/catalog.json').read_text())
        mobs = {mob['id']: mob for mob in catalog['mobs']}
        multipliers = [1, 1.2, 1.5, 1.9, 3, 5, 8]
        for row in factory['census']:
            if row['type'] in (1, 25):
                continue  # Rock and summoned Sandstorm have variable sizes.
            with self.subTest(type=row['type'], rarity=row['rarity']):
                expected = mobs[row['type']]['simulation']['radius'] * multipliers[row['rarity']]
                for radius in row['radii']:
                    self.assertAlmostEqual(radius, expected, delta=0.0001)


if __name__ == '__main__':
    unittest.main()
