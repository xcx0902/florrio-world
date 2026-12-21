import base64
from collections import Counter
import json
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest

from tools.recording.entities import full_record
from tools.recording.protocol import Codec
from tools.recording.specification import recording_spec


ROOT = Path(__file__).resolve().parents[2]
BUILD = '52618cae'


def read_json(relative_path):
    return json.loads((ROOT / relative_path).read_text())


@unittest.skipUnless(shutil.which('wasm2wat'), 'WABT wasm2wat required for original Wasm test')
class RecognitionTests(unittest.TestCase):
    def test_held_out_original_recovers_wire_facts_and_codec(self):
        output = subprocess.check_output([
            sys.executable, '-m', 'tools.protocol.recognize',
            f'reference/{BUILD}/client.wasm', '--strict', '--snapshot-date', '2026-12-07',
        ], cwd=ROOT)
        extracted = json.loads(output)
        archived = read_json(f'protocol/builds/{BUILD}.json')
        archived['transport'].update(server_compressed=2, snapshot_command_footer_prefix_bytes=1)
        # Additional names in the archive are reviewed native UI mappings;
        # the structural recognizer retains its own baseline vocabulary. Compare
        # their merged result without weakening any original group equality.
        social = read_json(f'docs/protocol/social-{BUILD}.json')
        pyramid = read_json('docs/protocol/evidence/pyramid-protocol-audit.json')
        npc = read_json(f'docs/protocol/npcs-{BUILD}.json')
        shop = read_json(f'docs/protocol/shop-{BUILD}.json')
        projection = read_json('docs/protocol/projection-fields.json')
        self.assertEqual(social['buildHash'], extracted['buildHash'])
        self.assertEqual(social['source']['wasmSha256'], extracted['evidence']['wasmSha256'])
        self.assertEqual(pyramid['buildHash'], extracted['buildHash'])
        self.assertEqual(pyramid['source']['sha256'], extracted['evidence']['wasmSha256'])
        self.assertEqual(npc['buildHash'], extracted['buildHash'])
        self.assertEqual(npc['source']['wasmSha256'], extracted['evidence']['wasmSha256'])
        self.assertEqual(shop['buildHash'], extracted['buildHash'])
        self.assertEqual(shop['source']['wasmSha256'], extracted['evidence']['wasmSha256'])
        self.assertEqual(projection['buildHash'], extracted['buildHash'])
        self.assertEqual(projection['wasmSha256'], extracted['evidence']['wasmSha256'])
        self.assertEqual(extracted['unnamedFieldTypes']['69'], 'indexed_string')
        self.assertEqual(extracted['unnamedFieldTypes']['79'], 'indexed_u32')
        for group in ('clientCommands', 'clientPayloads', 'serverCommands',
                      'entityFields', 'entityComponents'):
            extracted[group].update(social[group])
        for field in social['entityFields'].values():
            extracted['unnamedFieldTypes'].pop(str(field['id']), None)
        for group in ('serverCommands', 'serverPayloads', 'entityFields'):
            extracted[group].update(pyramid[group])
        for name, identity in pyramid['serverCommands'].items():
            self.assertEqual(extracted['unnamedServerPayloads'].pop(str(identity)),
                             pyramid['serverPayloads'][name])
        for field in pyramid['entityFields'].values():
            self.assertEqual(extracted['unnamedFieldTypes'].pop(str(field['id'])), field['type'])
        for identity in ('23', '25', '74'):
            self.assertEqual(extracted['unnamedServerPayloads'][identity], ['packed_bool'])
        for group in ('clientCommands', 'clientPayloads', 'serverCommands', 'serverPayloads',
                      'entityFields', 'entityComponents', 'profile'):
            extracted[group].update(npc[group])
        for name, identity in npc['serverCommands'].items():
            payload = extracted['unnamedServerPayloads'].pop(str(identity), None)
            if payload is not None:
                self.assertEqual(payload, npc['serverPayloads'][name])
        for field in npc['entityFields'].values():
            extracted['unnamedFieldTypes'].pop(str(field['id']), None)
        for group in ('clientCommands', 'clientPayloads', 'entityFields', 'profile'):
            extracted[group].update(shop[group])
        for field in shop['entityFields'].values():
            extracted['unnamedFieldTypes'].pop(str(field['id']), None)
        reload_field = next(field for field in projection['fields']
                            if field['name'] == 'petal_reload_multiplier')
        extracted['entityFields']['petal_reload_multiplier'] = {
            'id': reload_field['id'], 'type': reload_field['wireType'],
        }
        extracted['unnamedFieldTypes'].pop(str(reload_field['id']), None)
        for path in (f'plinko-{BUILD}.json', 'evidence/hel-teleport-transform.json',
                     f'hel-scoreboard-{BUILD}.json', f'selected-loadout-{BUILD}.json'):
            reviewed = read_json(f'docs/protocol/{path}')
            self.assertEqual(reviewed['buildHash'], extracted['buildHash'])
            digest = reviewed.get('wasmSha256') or reviewed['source']['wasmSha256']
            self.assertEqual(digest, extracted['evidence']['wasmSha256'])
            for group in ('clientCommands', 'clientPayloads', 'serverCommands', 'serverPayloads',
                          'entityComponents'):
                additions = reviewed.get(group, {})
                self.assertFalse(extracted[group].keys() & additions.keys())
                extracted[group].update(additions)
            for name, identity in reviewed.get('serverCommands', {}).items():
                payload = extracted['unnamedServerPayloads'].pop(str(identity), None)
                if payload is not None:
                    self.assertEqual(payload, reviewed['serverPayloads'][name])
            for name, field in reviewed.get('entityFields', {}).items():
                self.assertEqual(extracted['unnamedFieldTypes'].pop(str(field['id'])), field['type'])
                extracted['entityFields'][name] = {'id': field['id'], 'type': field['type']}
        self.assertEqual(extracted['recognition']['unresolved'], {})
        for group in ('buildHash', 'snapshotDate', 'codec', 'reserved', 'transport', 'tags',
                      'reliableKeyHex', 'reliableKeySha256', 'fixedInteger', 'clientCommands',
                      'serverCommands', 'clientPayloads', 'serverPayloads', 'profile',
                      'entityHeader', 'entityComponents', 'entityFields', 'fullGeometry'):
            self.assertEqual(extracted[group], archived[group], group)
        component_readers = {row['id']: row for row in extracted['fullComponentReaders']}
        self.assertEqual(component_readers[3]['members'], [
            {'name': 'petal_flags', 'type': 'B'},
            {'name': 'petal_descriptor', 'type': 'descriptor'},
        ])
        self.assertTrue(component_readers[14]['withoutExtended'])
        self.assertEqual(component_readers[5]['members'][-1],
                         {'name': 'slot_petals', 'type': 'I', 'count': 8})
        golden = read_json('docs/protocol/fixtures/codec-original.json')
        self.assertEqual(extracted['evidence']['wasmSha256'], golden['wasmSha256'])
        spec = recording_spec(extracted)
        counts = Counter()
        for sample in golden['samples']:
            if not sample['acceptedByLocalPolicy']:
                continue
            operation = sample['operation']
            direction = 'client-to-server' if operation.endswith('_client') else 'server-to-client'
            codec = Codec(sample['before'], build=spec)
            result = codec.transform(bytes.fromhex(sample['inputHex']), direction,
                                     inverse=operation.startswith('decode'))
            self.assertEqual(result.hex(), sample['outputHex'], operation)
            self.assertEqual(codec.states, sample['after'], operation)
            counts[operation] += 1
        self.assertEqual(counts, dict(encode_client=119, decode_client=119,
                                      encode_server=119, decode_server=119))

    def test_extracted_historical_readers_decode_recorded_compounds(self):
        extracted = json.loads(subprocess.check_output([
            sys.executable, '-m', 'tools.protocol.recognize', 'reference/8446a535/client.wasm',
        ], cwd=ROOT))
        spec = recording_spec(extracted)
        fixture = read_json('tests/recording/fixtures/petal-attraction-2-records.json')
        self.assertEqual(fixture['clientBuild'], spec.build_hash)
        for sample in fixture['samples']:
            with self.subTest(sample=sample['name']):
                record = full_record(bytes.fromhex(sample['recordAndFollowingHex']), 0, spec)
                self.assertEqual(record['endOffset'], sample['recordBytes'])
                expected = sample['expected']
                for key in ('handle', 'x', 'y', 'radius', 'parent', 'mob', 'petal'):
                    self.assertEqual(record.get(key), expected.get(key), key)
                if 'slot' in expected:
                    self.assertEqual(record['namedFields']['slot_petals'], expected['slot']['petals'])
                    self.assertEqual(record['namedFields']['slot_recharge'], expected['slot']['recharge'])


class ExternalSpecTests(unittest.TestCase):
    def test_cli_uses_external_wire_facts_and_validates_boundaries(self):
        raw = read_json(f'protocol/builds/{BUILD}.json')
        raw['buildHash'] = 'ab' * 20
        raw['fullGeometry']['layout'] = raw['buildHash'][:8]
        raw['transport'].update(server_compressed=6, snapshot_command_footer_prefix_bytes=1)
        raw['tags'] = {'xor_mask': 2, 'end': 2}
        raw['serverCommands']['warp_start'] = 125
        raw['unnamedServerPayloads'] = {'126': ['packed_bool']}
        raw['entityFields']['health']['id'] = 128
        raw['fullComponentReaders'] = [
            {'id': 1, 'members': [{'name': 'health', 'type': 'B'}]},
            {'id': 4, 'members': raw['fullGeometry']['members'][:2]},
            {'id': 7, 'members': raw['fullGeometry']['members'][2:]},
        ]
        spec = recording_spec(raw)
        pack_handle = lambda value: struct.pack('<I', spec.encode_u32(value))
        handle = 32769
        full = (pack_handle(handle) + bytes([spec.header_xor ^ spec.full_flag]) +
                # Component deltas 1, 3, 3 and zero, XOR 2.
                bytes([3, 1, 1, 2, 225, 3]) + struct.pack('<fff', 22.5, -41.25, 102.5)
                + pack_handle(32771) + struct.pack('<H', 54321))
        sparse = (pack_handle(handle) + bytes([spec.header_xor ^ spec.skip_components_flag])
                  + bytes([0x82, 1, 220, 2]))
        unknown = (pack_handle(32770) + bytes([spec.header_xor ^ spec.skip_components_flag])
                   + bytes([0x83, 1, 200, 2]))

        def snapshot(records):
            entity_block = b'\0\0\0' + records + bytes(4)
            return (bytes([1, 1, 1, 0, len(entity_block)]) + entity_block
                    + bytes([0, 0, 11, 126, 1, 12, 125, 0, 0, 0]))

        def compressed(data):
            # One raw LZ4 literals-only block.
            return b'\x06' + struct.pack('<I', len(data)) + bytes([0xf0, len(data)-15]) + data

        def event(sequence, payload):
            return dict(kind='websocket', method='Network.webSocketFrameReceived',
                        connection='fixture', sequence=sequence,
                        params={'response': {'opcode': 2, 'payloadData': base64.b64encode(payload).decode()}})

        codec = Codec(build=spec)
        events = [dict(kind='websocket', method='Network.webSocketCreated', sequence=1,
                       connection='fixture', params={'url': 'wss://test.s.m28n.net/'})]
        for index, records in enumerate((full + sparse, sparse + unknown + sparse), start=2):
            payload = codec.transform(compressed(snapshot(records)), 'server-to-client', inverse=False)
            events.append(event(index, payload))
        with tempfile.TemporaryDirectory() as directory:
            spec_path = Path(directory, 'spec.json')
            events_path = Path(directory, 'events.ndjson')
            spec_path.write_text(json.dumps(raw))
            events_path.write_text(''.join(json.dumps(e) + '\n' for e in events))

            def analyze(command, *args):
                output = subprocess.check_output([
                    sys.executable, '-m', 'tools.recording.analyze', command,
                    str(events_path), '--spec', str(spec_path), *args,
                ], cwd=ROOT)
                return [json.loads(line) for line in output.splitlines()]

            frames = analyze('frames')
            self.assertEqual([f['compressionLayers'] for f in frames], [1, 1])
            self.assertTrue(all(f['buildHash'] == raw['buildHash'] for f in frames))
            self.assertTrue(all(f['worldCommands']['complete'] for f in frames))
            boolean, warp = frames[0]['worldCommands']['records']
            self.assertEqual(boolean['values'], [True])
            self.assertEqual(boolean['endOffset'], warp['offset'])
            self.assertEqual(warp['commandName'], 'warp_start')
            rows = analyze('entities', '--walk')
            self.assertEqual(len(rows), 4)
            self.assertEqual(rows[0]['namedFields']['health'], 225)
            self.assertEqual(rows[0]['x'], -41.25)
            self.assertEqual(rows[0]['endOffset'], rows[1]['offset'])
            self.assertEqual(rows[1]['fields'], {'128': 220})
            self.assertEqual(rows[-1]['endOffset'], rows[-1]['opaqueTailOffset'])
            self.assertIn('unknown sparse field 129', rows[-1]['error'])
