"""Candidate rejection and privacy boundaries for Factory evidence exports."""

import math
from types import SimpleNamespace
import unittest
from unittest.mock import patch

from tools.recording.audit.factory_wire import observations, sanitized_entity, valid_geometry
from tools.recording.protocol import DecodeError


class FactoryWireTests(unittest.TestCase):
    def test_recovered_descriptors_require_registry_membership_and_valid_rarity(self):
        registries = {'mob': {71, 72, 74, 75, 76}, 'petal': {1, 95}}
        base = {'radius': 35, 'x': 12000, 'y': 43000,
                'mob': {'type': 74, 'rarity': 6}}
        self.assertTrue(valid_geometry(base, registries))
        for row in (
                base | {'mob': {'type': 1479018, 'rarity': 4}},
                base | {'petal': {'type': 95, 'rarity': 220}},
                base | {'x': math.nan},
                base | {'y': math.inf},
                base | {'radius': 0},
                base | {'radius': 1e6}):
            self.assertFalse(valid_geometry(row, registries))

    def test_entity_export_omits_raw_names_and_nested_social_strings(self):
        row = {
            'handle': 123, 'recordHex': 'secret-raw-bytes',
            'fields': {'71': 'private-name', '6': 15,
                       '56': {'1': {'inviter': 'private-account'}},
                       '14': {'1': {'type': 95, 'rarity': 5}}},
            'namedFields': {'name': 'private-name', 'position_x': 15},
        }
        clean = sanitized_entity(row)
        self.assertNotIn('recordHex', clean)
        self.assertEqual(clean['fields'], {'6': 15, '14': {'1': {'type': 95, 'rarity': 5}}})
        self.assertEqual(clean['namedFields'], {'position_x': 15})

    def test_scanned_full_cannot_replace_or_contaminate_a_proven_span(self):
        spec = SimpleNamespace(header_xor=0, full_flag=1, arriving_flag=2,
                               skip_components_flag=4, component_bitmask_flag=8,
                               extended_header_flag=16, decode_u32=lambda value: value)
        data = bytearray(100)
        data[9] = data[24] = 1
        proven = dict(offset=10, endOffset=40, handle=32769)
        crossing = dict(offset=5, endOffset=25, handle=32770, radius=20, x=1, y=2,
                        mob=dict(type=71, rarity=0))
        frame = dict(logical=bytes(data), world=dict(entityOffset=0, entityEndOffset=100))
        known = set()
        with (patch('tools.recording.audit.factory_wire.walk_records', return_value=[proven]),
              patch('tools.recording.audit.factory_wire.full_record', return_value=crossing) as full,
              patch('tools.recording.audit.factory_wire._following_header'),
              patch('tools.recording.audit.factory_wire.sparse_record',
                    side_effect=DecodeError('not a sparse record'))):
            rows, _, _ = observations(frame, spec, known, {'mob': {71}, 'petal': set()})
        self.assertEqual(rows, [proven])
        self.assertEqual(known, {32769})
        self.assertEqual([call.args[1] for call in full.call_args_list], [5])


if __name__ == '__main__':
    unittest.main()
