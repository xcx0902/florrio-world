import unittest

from tools.protocol.recognizer.consumers import _view_ready_flags


def ready_writer(opcode, offset, requested=0, pointer=3, buffer=8):
    return (
        'block', 'block (result i32)', 'block',
        f'local.get {pointer}', f'i32.load8_u offset={offset}', 'i32.const 2', 'i32.and',
        'br 1', 'end', 'i32.const 0', 'end',
        'i32.const 255', 'i32.and', 'i32.const 0', 'i32.ne',
        f'local.get {requested}', 'i32.eq', 'br_if 0',
        f'local.get {buffer}', 'i32.const 64', 'i32.store offset=24',
        f'local.get {buffer}', 'i32.const 64', 'i32.store offset=20',
        f'local.get {buffer}', f'local.get {requested}', 'i32.store8 offset=1',
        f'local.get {buffer}', f'i32.const {opcode}', 'i32.store8',
        f'local.get {buffer}', 'i64.const 8589934593', 'i64.store offset=12 align=4',
        'end',
    )


class ViewReadyFlagTests(unittest.TestCase):
    def test_tracks_comparison_to_ready_payload_across_layout_and_opcode_changes(self):
        for opcode, offset, requested, pointer, buffer in ((29, 13, 0, 3, 8), (91, 173, 2, 6, 4)):
            with self.subTest(opcode=opcode, offset=offset):
                body = ready_writer(opcode, offset, requested, pointer, buffer)
                self.assertEqual(_view_ready_flags({41: offset, 9: offset+7}, [body], opcode), 41)

    def test_an_unknown_ready_command_cannot_anchor_the_field(self):
        self.assertIsNone(_view_ready_flags({41: 13}, [ready_writer(29, 13)], None))
        self.assertIsNone(_view_ready_flags({41: 13}, [ready_writer(29, 13)], 30))

    def test_comparison_must_use_the_boolean_written_to_the_packet(self):
        body = list(ready_writer(29, 13))
        body[15] = 'local.get 1'
        self.assertIsNone(_view_ready_flags({41: 13}, [tuple(body)], 29))

    def test_masked_load_must_supply_the_compared_block_result(self):
        body = list(ready_writer(29, 13))
        body[7] = 'br 0'
        self.assertIsNone(_view_ready_flags({41: 13}, [tuple(body)], 29))

    def test_a_byte_outside_the_view_owner_is_not_a_candidate(self):
        self.assertIsNone(_view_ready_flags({41: 14}, [ready_writer(29, 13)], 29))

    def test_duplicate_native_destinations_are_ambiguous(self):
        self.assertIsNone(_view_ready_flags({41: 13, 9: 13}, [ready_writer(29, 13)], 29))

    def test_conflicting_ready_producers_keep_the_field_unresolved(self):
        bodies = [ready_writer(29, 13), ready_writer(29, 173)]
        self.assertIsNone(_view_ready_flags({41: 13, 9: 173}, bodies, 29))


if __name__ == '__main__':
    unittest.main()
