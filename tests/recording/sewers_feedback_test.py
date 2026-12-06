"""Original raw bytes for colored damage, Second Chance HUD and poison impacts."""

import json
from pathlib import Path
import unittest

from tools.recording.audit.sewers_feedback import second_chance_progress
from tools.recording.audit.sewers_wire import sparse_with_extra, world_commands


ROOT = Path(__file__).resolve().parents[2]
FIXTURE = json.loads((ROOT / 'docs/protocol/evidence/sewers-native-feedback.json').read_text())


from tools.recording.versions import DEC04


class SewersFeedbackTest(unittest.TestCase):
    def test_second_chance_raw_labels_and_producer_progress(self):
        source = FIXTURE['recordings']['Sewers']
        samples = source['secondChanceRecords']
        self.assertEqual(len(samples), 47)
        self.assertEqual({r['tick'] for r in samples}, set(range(3680878, 3680925)))
        for sample in samples:
            with self.subTest(tick=sample['tick'], sequence=sample['sequence']):
                data = bytes.fromhex(sample['recordHex'])
                row = sparse_with_extra(data, 0, build=DEC04)
                self.assertNotIn('error', row)
                self.assertEqual(row['endOffset'], len(data))
                self.assertEqual(row['fields'], sample['fields'])
        progress = second_chance_progress(samples, source['nativeClocksMs'])
        self.assertEqual(progress, FIXTURE['secondChanceProgress'])
        for observation in progress['observations']:
            self.assertEqual(observation['recordedPackedByte'],
                             observation['reconstructedPackedByte'])
        self.assertEqual(samples[0]['fields']['54']['1'],
                         {'variant': 2, 'value': 68, 'flags': 124, 'number': 0})
        self.assertEqual(samples[-1]['fields']['54']['1'],
                         {'variant': 2, 'value': 84, 'flags': 249, 'number': 0})

    def test_poison_window_has_no_unknown_command_tails(self):
        rows = FIXTURE['recordings']['Sewers']['poisonWindow']
        self.assertEqual([r['tick'] for r in rows], list(range(3691518, 3691537)))
        health = []
        flashes = []
        for sample in rows:
            with self.subTest(tick=sample['tick'], sequence=sample['sequence']):
                self.assertTrue(sample['commandTailComplete'])
                record = bytes.fromhex(sample['recordHex'])
                entity = sparse_with_extra(record, 0, build=DEC04)
                self.assertNotIn('error', entity)
                self.assertEqual(entity['endOffset'], len(record))
                self.assertEqual(entity['fields'], sample['fields'])
                health.append(entity['fields']['11'])
                frame = {key: sample[key] for key in ('sequence', 'connection', 'relativeMs')}
                frame.update(buildHash=DEC04.build_hash, logical=b'\0' + bytes.fromhex(sample['commandTailHex']),
                             world={'entityEndOffset': 0, 'epoch': sample['epoch'],
                                    'tick': sample['tick']})
                commands = world_commands(frame)
                self.assertFalse(any('error' in c or 'stopped' in c for c in commands))
                main_flashes = [c for c in commands if c.get('command') == 58 and
                                c.get('handle') == sample['handle']]
                self.assertEqual([(c['commandSequence'], c['amount']) for c in main_flashes],
                                 [(c['commandSequence'], c['amount'])
                                  for c in sample['mainHitFlashes']])
                flashes.extend((sample['tick'], c['amount']) for c in main_flashes)
        self.assertEqual(health[0], 43)
        self.assertEqual(health[-1], 0)
        self.assertTrue(all(b < a for a, b in zip(health, health[1:])))
        self.assertEqual(flashes, [(3691526, 1), (3691533, 0)])

    def test_main_life_census_is_bounded_and_keeps_evade(self):
        sewers = FIXTURE['recordings']['Sewers']
        battery = FIXTURE['recordings']['Sewers-Battery']
        self.assertEqual(len(sewers['mainLives']), 9)
        self.assertTrue(sewers['unknownCommandTailStops'])
        for source in (sewers, battery):
            for life in source['mainLives']:
                counts = life['parsedFeedbackCounts']
                self.assertFalse(any(counts.get(f'99-kind{kind}', 0) for kind in range(4)))
        self.assertEqual(sum(x['parsedFeedbackCounts'].get('99-kind5', 0)
                             for x in sewers['mainLives']), 3638)
        self.assertEqual(battery['mainLives'][0]['parsedFeedbackCounts'], {'58': 82})

    def test_battery_cyan_command_matches_original_bytes(self):
        sample, = FIXTURE['recordings']['Sewers-Battery']['selectedCommands']
        frame = {key: sample[key] for key in ('sequence', 'connection', 'relativeMs')}
        # Transient/reliable sequence is irrelevant to the command's payload.
        frame.update(buildHash=DEC04.build_hash, logical=b'\0\x01' + bytes.fromhex(sample['commandHex']) + b'\0',
                     world={'entityEndOffset': 0, 'epoch': sample['epoch'], 'tick': sample['tick']})
        command, = world_commands(frame)
        self.assertEqual((command['handle'], command['kind'], command['amount']),
                         (8904033, 2, 2916))
        self.assertEqual(sample['offset'], 775)


if __name__ == '__main__':
    unittest.main()
