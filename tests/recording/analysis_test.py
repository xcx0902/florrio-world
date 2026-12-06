import base64
import json
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/recording'))

from analyze import api_frames, cdp_frames, decoded_frames, entity_rows, radii_report, read_events
from entities import full_record, scan_records, sparse_record, world_header
from protocol import Codec, DecodeError, Reader, decompress_lz4, unpack_server
from versions import DEC04, DEC06, LEGACY, LEGACY_BUILD


def vu(value):
    result = bytearray()
    while value >= 128:
        result.append((value & 127) | 128)
        value >>= 7
    result.append(value)
    return bytes(result)


def frame_event(sequence, connection, data, direction='server-to-client'):
    return {'kind': 'websocket', 'sequence': sequence, 'relativeMs': sequence * 10,
            'connection': connection, 'method': 'Network.webSocketFrame' + (
                'Sent' if direction == 'client-to-server' else 'Received'),
            'params': {'timestamp': sequence / 10, 'response': {
                'opcode': 2, 'payloadData': base64.b64encode(data).decode()}}}


def created(connection):
    return {'kind': 'websocket', 'sequence': 1, 'connection': connection,
            'method': 'Network.webSocketCreated', 'params': {'url': 'wss://test.s.m28n.net/'}}


def api_part(sequence, ordinal, part, pieces, data, size):
    return {'kind': 'websocket-api-send', 'sequence': sequence, 'target': 'page',
            'executionContextId': 1, 'apiSocketId': 'a', 'sendOrdinal': ordinal,
            'url': 'wss://test.s.m28n.net/', 'dataType': 'Blob', 'part': part,
            'parts': pieces, 'totalByteLength': size,
            'payloadData': base64.b64encode(data).decode()}


class CodecTests(unittest.TestCase):
    def test_all_1428_original_wasm_golden_samples_from_three_builds(self):
        fixtures = ((LEGACY, 'reference/2026-12-04/evidence/client-update/'
                             'baseline-fixtures/codec-original.json'),
                    (DEC04, 'reference/2026-12-06/evidence/client-update/protocol-old-codec-fixture.json'),
                    (DEC06, 'reference/2026-12-06/evidence/client-update/protocol-codec-samples.json'))
        for spec, path in fixtures:
            fixture = json.loads((ROOT / path).read_text())
            count = 0
            for sample in fixture['samples']:
                if not sample['acceptedByLocalPolicy']:
                    continue
                operation = sample['operation']
                direction = 'client-to-server' if operation.endswith('_client') else 'server-to-client'
                codec = Codec(sample['before'], build=spec)
                result = codec.transform(bytes.fromhex(sample['inputHex']), direction,
                                         inverse=operation.startswith('decode'))
                self.assertEqual(result.hex(), sample['outputHex'], (spec.build_hash, operation))
                self.assertEqual(codec.states, sample['after'], (spec.build_hash, operation))
                count += 1
            self.assertEqual(count, 476)

    def test_invalid_frame_does_not_advance_state(self):
        codec = Codec(build=LEGACY)
        before = codec.states.copy()
        for data in (b'', b'\xff'):
            with self.assertRaises(DecodeError):
                codec.transform(data, 'server-to-client')
            self.assertEqual(before, codec.states)

    def test_lz4_literals_overlap_extensions_and_bounds(self):
        self.assertEqual(decompress_lz4(b'\x32abc\x03\x00', 9), b'abcabcabc')
        literals = bytes(range(20))
        self.assertEqual(decompress_lz4(b'\xf0\x05' + literals, 20), literals)
        for data, size in ((b'\x20x', 2), (b'\x00\x00\x00', 4),
                           (b'\x10a\x02\x00', 5), (b'\x10a', 2), (b'\xf0', 20)):
            with self.assertRaises(DecodeError):
                decompress_lz4(data, size)
        with self.assertRaises(DecodeError):
            decompress_lz4(b'', 10**9)
        raw = b'\x01\x00\x01'
        envelope = b'\x02' + struct.pack('<I', len(raw)) + b'\x30' + raw
        self.assertEqual(unpack_server(envelope), (raw, 1))

    def test_truncated_varuint_rolls_back_and_checks_u32(self):
        for data in (b'\x80', b'\xff\xff\xff\xff\x10'):
            reader = Reader(data)
            with self.assertRaises(DecodeError):
                reader.varuint()
            self.assertEqual(reader.offset, 0)
        self.assertEqual(Reader(vu(0xffffffff)).varuint(), 0xffffffff)


class RecordingTests(unittest.TestCase):
    def test_connection_isolation_and_text_not_decoded(self):
        a, b = Codec(build=LEGACY), Codec(build=LEGACY)
        logical = [b'\x01\0\x01', b'\x05\0\x02']
        events = [created('a'), created('b')]
        events.extend([frame_event(3, 'a', a.transform(logical[0], 'server-to-client', False)),
                       frame_event(4, 'b', b.transform(logical[0], 'server-to-client', False)),
                       frame_event(5, 'a', a.transform(logical[1], 'server-to-client', False))])
        frames = list(decoded_frames(events, build=LEGACY))
        self.assertEqual([frame['logical'] for frame in frames], [logical[0], logical[0], logical[1]])
        self.assertEqual(frames[0]['codecAfter'], frames[1]['codecAfter'])
        text = frame_event(6, 'a', b'hello')
        text['params']['response'].update(opcode=1, payloadData='你好')
        result = list(decoded_frames([created('a'), text], build=LEGACY))[0]
        self.assertFalse(result['decoded'])
        self.assertEqual(result['data'], '你好'.encode())

    def test_missing_payload_stops_only_affected_codec_direction(self):
        codec = Codec(build=LEGACY)
        encoded = codec.transform(b'\x03x\0', 'server-to-client', False)
        events = [created('a'), frame_event(2, 'a', b'', 'client-to-server'),
                  frame_event(3, 'a', b'\x01xx', 'client-to-server'), frame_event(4, 'a', encoded)]
        frames = list(decoded_frames(events, build=LEGACY))
        self.assertIn('empty frame', frames[0]['error'])
        self.assertIn('earlier missing', frames[1]['error'])
        self.assertEqual(frames[2]['logical'], b'\x03x\0')

    def test_api_parts_and_blob_completion_reordering(self):
        events = [api_part(1, 1, 1, 2, b'cd', 4), api_part(2, 2, 0, 1, b'z', 1),
                  api_part(3, 1, 0, 2, b'ab', 4)]
        frames = list(api_frames(events))
        self.assertEqual([frame['data'] for frame in frames], [b'abcd', b'z'])
        self.assertEqual([frame['sendOrdinal'] for frame in frames], [1, 2])
        self.assertTrue(all(frame['source'] == 'api' for frame in frames))
        self.assertIn('incomplete', list(api_frames(events[:1]))[0]['warning'])
        self.assertIn('ordinal gap', list(api_frames(events[1:2]))[0]['warning'])
        with self.assertRaises(DecodeError):
            list(api_frames([events[0], events[0]]))
        with self.assertRaises(DecodeError):
            list(api_frames([events[1], events[1]]))

    def test_handshake_timestamp_mapping(self):
        handshake = {'kind': 'websocket', 'sequence': 2, 'connection': 'a',
                     'method': 'Network.webSocketWillSendHandshakeRequest',
                     'params': {'timestamp': 2, 'wallTime': 1000}}
        events = [created('a'), handshake, frame_event(30, 'a', b'\x00')]
        self.assertEqual(list(cdp_frames(events))[0]['wallTimeMs'], 1001000)

    def test_cli_window_decodes_preceding_frames(self):
        codec = Codec(build=LEGACY)
        events = [created('a')]
        for sequence in (2, 3):
            data = codec.transform(b'\x03x\0', 'server-to-client', False)
            events.append(frame_event(sequence, 'a', data))
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'events.ndjson'
            path.write_text(''.join(json.dumps(event) + '\n' for event in events))
            result = subprocess.run([sys.executable, str(ROOT / 'tools/recording/analyze.py'),
                                     'frames', directory, '--from-ms', '30', '--hex',
                                     '--build', LEGACY_BUILD],
                                    check=True, capture_output=True, text=True)
            rows = [json.loads(line) for line in result.stdout.splitlines()]
            self.assertEqual(len(rows), 1)
            self.assertEqual(rows[0]['logicalHex'], '037800')
            path.write_text('{bad json}\n')
            with self.assertRaisesRegex(DecodeError, 'events.ndjson:1'):
                list(read_events(path))

    def test_wrong_build_is_reported_and_stops_the_connection(self):
        events = [created('a'), frame_event(2, 'a', b'\x30other-build\0token\0other-build\0',
                                           'client-to-server'), frame_event(3, 'a', b'\x03token\0')]
        frames = list(decoded_frames(events))
        self.assertIn('build does not match', frames[0]['error'])
        self.assertIn('codec state unavailable', frames[1]['error'])

    def test_output_cannot_overwrite_original_recording(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'events.ndjson'
            original = json.dumps(created('a')) + '\n'
            path.write_text(original)
            result = subprocess.run([sys.executable, str(ROOT / 'tools/recording/analyze.py'),
                                     'summary', directory, '--output', str(path)],
                                    capture_output=True, text=True)
            self.assertNotEqual(result.returncode, 0)
            self.assertIn('must not overwrite', result.stderr)
            self.assertEqual(path.read_text(), original)


class EntityTests(unittest.TestCase):
    def test_worm_effect_flags_from_recorded_transition(self):
        evidence = json.loads((ROOT / 'docs/protocol/evidence/worm-cycle.json').read_text())
        for tick, expected in ((45676429, 8), (45676470, 0)):
            sample = next(endpoint for interval in evidence['intervals']
                          for endpoint in (interval['begin'], interval['end'])
                          if endpoint['handle'] == 0x3daeb424 and endpoint['tick'] == tick)
            data = bytes.fromhex(sample['recordHex'])
            record = sparse_record(data, 0, build=LEGACY)
            self.assertNotIn('error', record)
            self.assertEqual(record['fields']['96'], expected)
            self.assertEqual(record['endOffset'], len(data))

    def test_eight_radii_from_real_recording_bytes(self):
        fixture = json.loads((ROOT / 'tests/fixtures/target-dummy-records.json').read_text())
        self.assertEqual(len(fixture['samples']), 8)
        for sample in fixture['samples']:
            record = full_record(bytes.fromhex(sample['recordAndFollowingHex']), 0, build=LEGACY)
            self.assertEqual(record['mob']['type'], 57)
            self.assertEqual(record['mob']['rarity'], sample['rarity'])
            self.assertEqual(record['radius'], sample['expectedRadius'])
            self.assertEqual(record['radiusOffset'], 10)
            self.assertEqual(record['endOffset'], 46)
            self.assertTrue(record['followingBoundaryChecked'])
            self.assertEqual(record['boundary'], 'scan-candidate')

    def test_snapshot_length_is_not_a_seek_over_entity_records(self):
        transform = (struct.pack('<IB', 32769, 25) + b'\x03\x03\x01'
                     + struct.pack('<BfIffH', 0, 25, 32771, 2, 3, 0))
        frame = b'\x01\0\x01\0' + vu(len(transform) + 7) + b'\0\x21\x37' + transform + b'\0' * 9
        self.assertEqual(world_header(frame)['entityOffset'], 8)
        _, records = scan_records(frame, build=LEGACY)
        self.assertEqual(len(records), 1)
        self.assertEqual((records[0]['radius'], records[0]['x'], records[0]['y']), (25, 3, 2))

    def test_sparse_unknown_field_retains_prefix_without_guessing(self):
        record = struct.pack('<IB', 32769, 26) + vu(15 ^ 1) + struct.pack('<f', 25) + vu(1 ^ 1) + b'\x99'
        result = sparse_record(record, 0, build=LEGACY)
        self.assertEqual(result['fields'], {'15': 25})
        self.assertIn('unknown sparse field 16', result['error'])
        result = sparse_record(record + b'\x01', 0, {16: 'B'}, build=LEGACY)
        self.assertEqual(result['fields']['16'], 153)
        self.assertNotIn('error', result)

    def test_empty_radius_report_does_not_invent_unobserved_tiers(self):
        report = radii_report([], 57)
        self.assertEqual(report['tiers'], [])
        self.assertEqual(len(report['unobservedRarities']), 10)
        report = radii_report(entity_rows([{'sequence': 3, 'warning': 'recording interrupted'}]), 57)
        self.assertEqual(report['diagnostics'][0]['diagnostic'], 'recording interrupted')


if __name__ == '__main__':
    unittest.main()
