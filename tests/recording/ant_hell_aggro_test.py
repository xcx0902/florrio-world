import json
import math
from pathlib import Path
import unittest

from tools.recording.audit.ant_hell_aggro import full_state
from tools.recording.audit.scene import known_full
from tools.recording.entities import sparse_record
from tools.recording.versions import NOV30

ROOT = Path(__file__).resolve().parents[2]


def decode(observation):
    data = bytes.fromhex(observation['recordHex'])
    if (data[4] ^ NOV30.header_xor) & NOV30.full_flag:
        row = known_full(data + bytes.fromhex(observation['followingHeaderHex']), 0)
        row['fields'] = {'23': row['y'], '24': row['x'], '28': row['healthBytes'][0],
                         '86': full_state(row, data)}
    else:
        row = sparse_record(data, 0, build=NOV30)
    if row.get('error') or row['endOffset'] != len(data):
        raise AssertionError('record payload does not end at the retained boundary')
    if len(data) != observation['endOffset'] - observation['offset']:
        raise AssertionError('source byte offsets do not match payload')
    return row


class AntHellAlertEvidenceTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.report = json.loads(
            (ROOT / 'docs/recording/evidence/ant-hell-aggro.json').read_text())

    def test_raw_records_reproduce_both_distance_endpoints(self):
        expected = {
            'queen-common': (448.7870821069503, 457.50602097014854),
            'queen-legendary': (1037.5702922977212, 1057.8633276872292),
            'worm-common': (690.3038752723792, 713.5325923845736),
            'worm-legendary': (1253.7466016774697, 1260.354456115456),
        }
        self.assertEqual(self.report['build'], NOV30.build_hash)
        self.assertEqual({case['name'] for case in self.report['cases']}, set(expected))
        for case in self.report['cases']:
            with self.subTest(case=case['name']):
                self.assertEqual(decode(case['targetIdentityObservation'])['ownerHandle'],
                                 case['targetHandle'])
                before, after = case['samples']
                self.assertEqual(after['tick'], before['tick'] + 1)
                for sample in case['samples']:
                    for key, handle in (('mob', case['mobHandle']),
                                        ('target', case['targetHandle'])):
                        entity = sample[key]
                        actual = []
                        for axis, field in (('x', '24'), ('y', '23')):
                            observation = entity[axis + 'Observation']
                            self.assertEqual(observation['tick'], sample['tick'])
                            row = decode(observation)
                            self.assertEqual(row['handle'], handle)
                            actual.append(row['fields'][field])
                        self.assertEqual(entity['position'], actual)
                    mob = sample['mob']
                    full = decode(mob['full'])
                    self.assertEqual((full['type'], full['rarity'], full['radius']),
                                     (mob['type'], mob['rarity'], mob['radius']))
                    self.assertEqual(decode(mob['stateObservation'])['fields']['86'],
                                     mob['mobState'])
                    self.assertEqual(decode(mob['healthObservation'])['fields']['28'], 255)
                    self.assertAlmostEqual(
                        math.dist(sample['mob']['position'], sample['target']['position']),
                        sample['centerDistance'], places=9)
                self.assertEqual(before['mob']['mobState'] & 1, 0)
                self.assertEqual(after['mob']['mobState'] & 1, 1)
                self.assertEqual(case['centerDistanceBracket'], list(expected[case['name']]))

    def test_buried_full_record_is_not_an_alert(self):
        worms = [case for case in self.report['cases'] if case['sid'] == 'worm']
        self.assertEqual(len(worms), 2)
        for case in worms:
            observation = case['samples'][0]['mob']['full']
            row = decode(observation)
            data = bytes.fromhex(observation['recordHex'])
            self.assertEqual(row['fields']['86'], 0)
            self.assertEqual(int.from_bytes(data[-2:], 'little') & 8, 8)


if __name__ == '__main__':
    unittest.main()
