"""Original Spider-Web entity/input bytes and measured movement platforms."""

import json
import math
from pathlib import Path
import statistics
import struct
import unittest

from tools.recording.audit.spider_web import BUILD, FLOWER, CLOCK, native_full
from tools.recording.entities import sparse_record
from tools.recording.protocol import Reader


ROOT = Path(__file__).resolve().parents[2]
FIXTURE = json.loads((ROOT / 'tests/recording/fixtures/spider-web-motion.json').read_text())


class SpiderWebTests(unittest.TestCase):
    def test_original_entity_records_and_acknowledged_movement(self):
        self.assertEqual(FIXTURE['buildHash'], BUILD.build_hash)
        for case in FIXTURE['cases']:
            for sample in case['samples']:
                with self.subTest(case=case['name'], tick=sample['tick']):
                    for name, handle in (('playerRecord', FLOWER), ('clockRecord', CLOCK)):
                        record = sample[name]
                        data = bytes.fromhex(record['recordHex'])
                        row = sparse_record(data, 0, build=BUILD)
                        self.assertNotIn('error', row)
                        self.assertEqual(row['handle'], handle)
                        self.assertEqual(row['endOffset'], len(data))
                        self.assertEqual(record['endOffset'] - record['offset'], len(data))
                        if name == 'playerRecord':
                            self.assertEqual([row['fields'][key] for key in ('20', '21')],
                                             sample['position'])
                        else:
                            self.assertEqual(row['fields']['63'], sample['serverTimeMs'])
                    command = sample['inputRecord']
                    reader = Reader(bytes.fromhex(command['recordHex']))
                    self.assertEqual(reader.varuint(), command['reliableSequence'])
                    input_id = next(k for k, v in BUILD.command_names('client-to-server').items()
                                    if v == 'input')
                    self.assertEqual(reader.varuint(), input_id)
                    payload = dict(buttons=reader.varuint(), angle=reader.number('f'),
                                   distance=reader.number('f'), control=reader.number('B'),
                                   zoom=reader.number('f'))
                    self.assertEqual(reader.offset, len(reader.data))
                    self.assertEqual(payload, command['payload'])
                    self.assertGreater(payload['distance'], 500)
                    self.assertLessEqual(command['reliableSequence'], sample['playerRecord']['ack'])
                    if case['webs']:
                        self.assertEqual(sample['health'], 255)

    def test_trails_link_to_spiders_and_original_native_geometry(self):
        geometry = FIXTURE['flowerGeometry']
        prefix = bytes.fromhex(geometry['prefixHex'])
        self.assertEqual(struct.unpack_from('<I', prefix)[0], FLOWER)
        self.assertEqual(struct.unpack_from('<I', prefix, 5)[0], 0x0800184f)
        self.assertEqual(struct.unpack_from('<f', prefix, 10)[0], geometry['radius'])
        seen_rarities, overlap_intervals = set(), 0
        for case in FIXTURE['cases']:
            for web in case['webs']:
                for key in ('fullRecord', 'sourceFullRecord'):
                    proof = web[key]
                    row = native_full(bytes.fromhex(proof['recordAndFollowingHex']), 0)
                    self.assertEqual(row['handle'], proof['handle'])
                    self.assertEqual(row['endOffset'], len(bytes.fromhex(proof['recordHex'])))
                    self.assertTrue(row['followingBoundaryChecked'])
                trail = native_full(bytes.fromhex(web['fullRecord']['recordAndFollowingHex']), 0)
                spider = native_full(bytes.fromhex(web['sourceFullRecord']['recordAndFollowingHex']), 0)
                self.assertEqual(trail['sourceHandle'], spider['handle'])
                self.assertEqual(spider['mob']['type'], 21)
                self.assertEqual(spider['mob']['rarity'], web['sourceRarity'])
                self.assertEqual((trail['layer'], trail['renderFlags'], trail['nativeByte']), (2, 8, 0))
                self.assertAlmostEqual(trail['radius'], spider['radius'] * .7, places=5)
                seen_rarities.add(spider['mob']['rarity'])
            for sample in case['samples'][:-1]:
                contacts = sum(math.dist(sample['position'], web['position']) <
                               web['radius'] + geometry['radius']
                               for web in case['webs'])
                if case['webs']:
                    self.assertGreaterEqual(contacts, 1)
                overlap_intervals += contacts > 1
        self.assertEqual(seen_rarities, {4, 5})
        self.assertEqual(overlap_intervals, 2)

    def test_legendary_and_mythic_trails_have_the_same_thirty_percent_platform(self):
        baselines, slowed = [], []
        for case in FIXTURE['cases']:
            speeds = []
            for a, b in zip(case['samples'], case['samples'][1:]):
                self.assertEqual(b['tick'], a['tick'] + 1)
                dt = (b['serverTimeMs'] - a['serverTimeMs']) / 1000
                self.assertGreater(dt, .015)
                self.assertLess(dt, .06)
                speeds.append(math.dist(a['position'], b['position']) / dt)
            (slowed if case['webs'] else baselines).append(statistics.median(speeds))
            self.assertAlmostEqual(statistics.median(speeds), case['measurement']['medianSpeed'])
        for normal in baselines:
            self.assertAlmostEqual(normal, 312.5, delta=1.5)
        for speed in slowed:
            self.assertAlmostEqual(speed / statistics.median(baselines), .3, delta=.003)
        self.assertLess(max(slowed) - min(slowed), .5)


if __name__ == '__main__':
    unittest.main()
