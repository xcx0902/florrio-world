"""Actual original-client bytes for Sewers' critical display state transitions."""

import json
from pathlib import Path
import unittest

from tools.recording.audit.sewers_wire import sparse_with_extra, world_commands


ROOT = Path(__file__).resolve().parents[2]
FIXTURE = json.loads((ROOT / 'docs/protocol/evidence/sewers-native-display.json').read_text())


from tools.recording.versions import DEC04


class SewersNativeDisplayTest(unittest.TestCase):
    def test_recorded_sparse_bytes_have_complete_known_payloads(self):
        for sample in FIXTURE['records']:
            with self.subTest(purpose=sample['purpose'], sequence=sample['sequence']):
                data = bytes.fromhex(sample['recordHex'])
                row = sparse_with_extra(data, 0, build=DEC04)
                self.assertNotIn('error', row)
                self.assertEqual(row['endOffset'], len(data))
                self.assertEqual(row['handle'], sample['handle'])
                self.assertEqual(row['fields'], sample['fields'])

    def test_actual_second_chance_and_poison_records(self):
        samples = {row['purpose']: row for row in FIXTURE['records']}
        self.assertEqual(samples['alive-health-flags']['fields']['13'], 3)
        self.assertEqual(samples['dead-health-flags']['fields']['13'], 2)
        self.assertEqual(samples['final-second-chance-active']['fields']['50'], 37)
        self.assertEqual(samples['final-second-chance-cleared']['fields']['50'], 5)
        self.assertEqual(samples['poison-death-view-special-cause']['fields']['65'],
                         {'variant': 2, 'value': 0})

    def test_recorded_feedback_and_lightning_command_payloads(self):
        def varuint(value):
            result = bytearray()
            while value >= 128:
                result.append((value & 127) | 128)
                value >>= 7
            result.append(value)
            return bytes(result)

        for sample in FIXTURE['commands']:
            with self.subTest(purpose=sample['purpose']):
                # The fixture retains the native command and payload. Restore
                # its preceding command sequence and the stream terminator.
                data = b'\0' + varuint(sample['commandSequence']) + bytes.fromhex(
                    sample['commandHex']) + b'\0'
                frame = {key: sample[key] for key in ('sequence', 'connection', 'relativeMs')}
                frame.update(buildHash=DEC04.build_hash, logical=data, world={'entityEndOffset': 0,
                             'epoch': sample['epoch'], 'tick': sample['tick']})
                rows = world_commands(frame)
                self.assertEqual(len(rows), 1)
                self.assertNotIn('error', rows[0])
                self.assertNotIn('stopped', rows[0])
                for key in ('command', 'handle', 'kind', 'amount', 'source', 'target'):
                    if key in sample:
                        self.assertEqual(rows[0][key], sample[key])


if __name__ == '__main__':
    unittest.main()
