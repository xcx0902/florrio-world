"""Separate guest protocol and resource identities stay independently verified."""

import json
from pathlib import Path
from types import SimpleNamespace
import unittest

from tools.protocol.recognizer.transport import (
    handshake_protocol_identifier, identify_handshake,
)
from tools.recording.analyze import decoded_frames, public_frame
from tools.recording.protocol import Codec
from tools.recording.specification import recording_spec
from tests.recording.recognizer_strategies_test import packet_call
from tests.recording.versions_test import created, event, hello


ROOT = Path(__file__).resolve().parents[2]


def copied_literal(address, length):
    result = []
    for offset in range(0, length - 6, 8):
        result.extend((f'i32.const {address+offset}', 'i64.load align=1',
                       f'i64.store offset={offset} align=1'))
    offset = length - 3
    result.extend((f'i32.const {address+offset}', 'i32.load align=1',
                   f'i32.store offset={offset} align=1'))
    return tuple(result)


def external_raw():
    raw = json.loads((ROOT / 'protocol/builds/367f7f58.json').read_text())
    raw['transport'] = {
        'server_compressed': 2, 'snapshot_trailer_bytes': 1,
        'snapshot_entity_prefix_bytes': 1, 'snapshot_deletion_prefix_bytes': 1,
        **raw['transport'],
    }
    raw.setdefault('fixedInteger', {'u32DecodeRotateRight': 0})
    raw['fullGeometry']['layout'] = raw['buildHash'][:8]
    raw['fullGeometry']['acceptedMasks'] = [raw['fullGeometry']['componentMask']]
    return raw


class HandshakeProtocolTests(unittest.TestCase):
    def test_protocol_identifier_comes_from_first_complete_guest_literal_copy(self):
        protocol, build = '7-' + 'ab12' * 10, 'cd34' * 10
        body = (packet_call(48) + copied_literal(1000, len(protocol))
                + copied_literal(2000, len(build)) + packet_call(49))
        module = SimpleNamespace(
            segments=[(1000, protocol.encode() + b'\0'), (2000, build.encode() + b'\0')],
            functions={17: body},
        )
        handshake = identify_handshake(module)
        self.assertEqual(handshake, (build, 48, 49, 17))
        self.assertEqual(handshake_protocol_identifier(module, handshake), protocol)
        self.assertIsNone(handshake_protocol_identifier(module, None))

    def test_explicit_spec_checks_both_protocol_and_asset_identity(self):
        raw = external_raw()
        raw['handshakeProtocolIdentifier'] = '2-reviewed-wire-version'
        spec = recording_spec(raw)
        for protocol, resource, accepted in (
                (spec.handshake_protocol_identifier, spec.build_hash, True),
                ('forged-wire-version', spec.build_hash, False),
                (spec.handshake_protocol_identifier, '0' * 40, False)):
            with self.subTest(protocol=protocol, resource=resource):
                packet = hello(protocol, resource)
                packet = bytes([spec.transport['guest_hello']]) + packet[1:]
                logical = bytes([spec.transport['connection_token']]) + b'token\0'
                wire = Codec(build=spec).transform(logical, 'server-to-client', False)
                frames = list(decoded_frames([
                    created('a'), event(2, 'a', packet, 'client-to-server'),
                    event(3, 'a', wire),
                ], build=spec))
                self.assertEqual(frames[0]['decoded'], accepted)
                self.assertEqual(frames[1]['decoded'], accepted)
                if accepted:
                    self.assertEqual(frames[0]['recordedBuildHash'], spec.build_hash)
                    self.assertEqual(frames[0]['recordedProtocolIdentifier'], protocol)
                    self.assertEqual(frames[1]['logical'], logical)
                else:
                    self.assertIn('codec state unavailable', frames[1]['error'])
                self.assertNotIn('secret-account-token',
                                 json.dumps([public_frame(frame) for frame in frames]))

    def test_external_spec_rejects_unbounded_or_non_identifier_protocol(self):
        raw = external_raw()
        for value in ('', 'bad\0identifier', 'x' * 129, 17):
            with self.subTest(value=value):
                with self.assertRaisesRegex(ValueError, 'handshakeProtocolIdentifier'):
                    recording_spec(raw | {'handshakeProtocolIdentifier': value})


if __name__ == '__main__':
    unittest.main()
