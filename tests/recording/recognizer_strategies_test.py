from types import SimpleNamespace
import math
import unittest

from tools.protocol.recognizer.commands import (
    _environment_payload, _loadout_width, _packet_payload, _renderer_state_payload,
    _server_commands,
)
from tools.protocol.recognizer.entity import _full_geometry, _header
from tools.protocol.recognizer.instructions import if_ranges, sparse_switch, switches
from tools.protocol.recognizer.transport import _initial_states, _rounds, identify_handshake


def initializer(offset, tx, rx, local=3):
    return (
        f'i32.store8 offset={offset+112}',
        f'local.get {local}', f'i32.const {rx}', f'i32.store offset={offset+8}',
        f'local.get {local}', f'i64.const {tx << 32}', f'i64.store offset={offset}',
    )


def packet_call(opcode):
    return (
        f'i32.const {opcode}', 'local.get 0', 'i32.load', 'i32.load offset=28',
        'call_indirect (type 0)',
    )


def handshake_body(address, copies=1):
    return (
        tuple(op for _ in range(copies) for offset in range(0, 40, 8)
              for op in (f'i32.const {address+offset}', 'i64.load align=1', 'drop'))
        + packet_call(7) + packet_call(9)
    )


def sequential_switch(base, branches):
    labels = list(range(1, len(branches))) + [0]
    body = ['block'] * len(branches)
    body += ['local.get 1', f'i32.const {base}', 'i32.sub',
             'br_table ' + ' '.join(map(str, labels))]
    for branch in branches:
        body += ['end', *branch]
    return tuple(body)


def installer_call():
    return (
        'local.get 6', 'i32.const 64', 'i32.and', 'i32.eqz', 'if',
        'local.get 0', 'local.get 1', 'local.get 6', 'call 7', 'end',
    )


def header_body(xor, comparison):
    arriving = (
        'local.get 6', 'i32.const 8', 'i32.and', 'if', 'local.get 0', 'local.get 0',
        'i32.load8_u offset=56', 'i32.const 1', 'i32.or', 'i32.store8 offset=56', 'end',
    )
    test = (
        'local.get 9', f'i32.const {xor}', 'i32.xor', 'i32.const 255', 'i32.and',
        'local.set 6', 'local.get 9', 'i32.const 24', 'i32.shl', 'i32.const 24',
        'i32.shr_s', 'i32.const 0', comparison, 'if',
    )
    extended = ('local.get 6', 'i32.const 16', 'i32.and', 'i32.eqz', 'br_if 0')
    full_in_true_arm = (comparison == 'i32.lt_s') != bool(xor & 128)
    full = installer_call() + extended
    sparse = installer_call() + ('nop',) * 120
    first, second = (full, sparse) if full_in_true_arm else (sparse, full)
    body = arriving + test + first + ('else',) + second + ('end',)
    selected_call = len(arriving) + len(test) + 8
    if not full_in_true_arm:
        selected_call += len(first) + 1
    return body, selected_call


class TransportStrategyTests(unittest.TestCase):
    def test_initializer_follows_relative_storage_at_multiple_offsets(self):
        for offset in (16, 208, 704):
            with self.subTest(offset=offset):
                body = initializer(32, 0, 0) + initializer(offset, 123, 456)
                module = SimpleNamespace(functions={1: body, 2: initializer(offset, 123, 456)})
                self.assertEqual(_initial_states(module), (123, 456))

    def test_initializer_rejects_conflicting_candidates_and_zero_storage(self):
        self.assertIsNone(_initial_states(SimpleNamespace(functions={1: initializer(64, 0, 0)})))
        module = SimpleNamespace(functions={
            1: initializer(64, 123, 456), 2: initializer(256, 789, 456),
        })
        self.assertIsNone(_initial_states(module))

    def test_initializer_requires_both_states_to_belong_to_one_object(self):
        body = list(initializer(128, 123, 456))
        body[4] = 'local.get 4'
        self.assertIsNone(_initial_states(SimpleNamespace(functions={1: tuple(body)})))

    def test_handshake_allows_one_or_shared_build_copy(self):
        build = '12ab' * 10
        for copies in (1, 2, 3):
            with self.subTest(copies=copies):
                module = SimpleNamespace(segments=[(5000, build.encode() + b'\0')],
                                         functions={2: handshake_body(5000, copies)})
                self.assertEqual(identify_handshake(module), (build, 7, 9, 2))

    def test_handshake_requires_complete_build_and_unique_producer(self):
        build = '12ab' * 10
        body = handshake_body(5000)
        for functions in ({2: body[3:]}, {2: body, 3: body}, {2: body + packet_call(11)}):
            with self.subTest(functions=functions.keys()):
                module = SimpleNamespace(segments=[(5000, build.encode() + b'\0')],
                                         functions=functions)
                self.assertIsNone(identify_handshake(module))

    def test_single_codec_round_updates_either_direction(self):
        arithmetic = ('i64.const 3', 'i64.mul', 'i64.const 5', 'i64.add',
                      'i64.const 257', 'i64.rem_u')
        for store in ('i64.store32', 'i64.store32 offset=4'):
            with self.subTest(store=store):
                self.assertEqual(_rounds(arithmetic + (store, 'end'), 0), 1)
        self.assertIsNone(_rounds(arithmetic + ('i64.store32 offset=8', 'end'), 0))


class EntityHeaderStrategyTests(unittest.TestCase):
    def test_terminal_sparse_case_stops_before_full_reader_else(self):
        final = ('local.get 0', 'if', 'i32.const 17', 'else', 'i32.const 19', 'end',
                 'drop', 'br 0')
        branches = [('nop',)] * 63 + [final]
        switch = sequential_switch(7, branches)
        selector = ('local.get 1', 'local.get 2', 'i32.add', 'local.tee 3',
                    'i32.const 7', 'i32.sub')
        switch = switch[:64] + selector + switch[67:]
        for outer in (None, 'loop', 'if'):
            with self.subTest(outer=outer):
                scope = (outer,) if outer else ()
                close = ('end',) if outer else ()
                body = ('if',) + scope + switch + close + ('else', 'call 999', 'end', 'call 1000')
                dispatch, ranges = sparse_switch(body)
                self.assertEqual(body[dispatch].split()[0], 'br_table')
                self.assertEqual(len(ranges), 64)
                start, end = max(ranges.values())
                self.assertEqual(body[start:end], final + close)
                self.assertNotIn('call 999', body[start:end])
                self.assertNotIn('call 1000', body[start:end])

    def test_if_ranges_excludes_nested_else_and_missing_end(self):
        body = ('if', 'block', 'if', 'nop', 'else', 'nop', 'end', 'end',
                'else', 'nop', 'end')
        self.assertEqual(if_ranges(body, 0), ((1, 8), (9, 10)))
        self.assertIsNone(if_ranges(body[:-1], 0))

    def test_full_header_follows_raw_sign_polarity_and_xor(self):
        installer = (
            'local.get 2', 'i32.const 2', 'i32.and', 'i32.eqz', 'if', 'nop', 'end',
        ) + sequential_switch(2, [('nop',)] * 20)
        module = SimpleNamespace(functions={7: installer})
        for xor in (1, 129):
            for comparison in ('i32.lt_s', 'i32.ge_s'):
                with self.subTest(xor=xor, comparison=comparison):
                    body, selected_call = header_body(xor, comparison)
                    header, function, installation, flags, components = _header(module, body)
                    self.assertEqual(header, dict(xor_mask=xor, full=128, arriving=8,
                                                  skip_component_list=64,
                                                  component_bitmask=2, extended=16))
                    self.assertEqual((function, installation, flags),
                                     (7, selected_call, 'local.get 6'))
                    self.assertEqual(set(components), set(range(1, 21)))

    def test_full_header_rejects_ambiguous_extension_bits(self):
        installer = (
            'local.get 2', 'i32.const 2', 'i32.and', 'i32.eqz', 'if', 'nop', 'end',
        ) + sequential_switch(2, [('nop',)] * 20)
        module = SimpleNamespace(functions={7: installer})
        body, _ = header_body(129, 'i32.lt_s')
        extra = ('local.get 6', 'i32.const 32', 'i32.and', 'i32.eqz', 'br_if 0')
        self.assertEqual(_header(module, body[:-1] + extra + ('end',))[0], {})


class FullGeometryStrategyTests(unittest.TestCase):
    @staticmethod
    def geometry_packet(radius_first=True):
        radius = (
            'local.get 1', 'i32.load8_u', 'if (result i32)', 'local.get 1', 'i32.load8_u',
            'else', 'i32.const 0', 'end', 'i32.store8 offset=88', 'f32.store offset=80',
        )
        transform = (
            'f32.store offset=120', 'local.get 4', 'local.get 4', 'f32.load offset=120',
            'f64.promote_f32', 'f64.store offset=240',
            'i32.load8_u', 'i32.const 24', 'i32.shl', 'i32.or',
        ) + ('nop',) * 300 + (
            f'f64.const {(math.tau/65535).hex()}',
            'f32.store offset=124', 'local.get 4', 'local.get 4', 'f32.load offset=124',
            'f64.promote_f32', 'f64.store offset=248',
        )
        component_code = {
            2: ('local.get 0', 'i32.load offset=100'),
            5: ('local.get 0', 'i32.load offset=104'),
        }
        pieces = [(100, radius), (104, transform)]
        if not radius_first:
            pieces.reverse()
        body = ('local.get 0', 'local.get 1', 'local.get 2', 'call 7', 'end')
        for offset, code in pieces:
            body += ('local.get 0', f'i32.load offset={offset}', 'if') + code + ('end',)
        body += ('else',)
        return body, component_code, radius, transform

    @staticmethod
    def geometry(body, component_code):
        return _full_geometry(
            SimpleNamespace(functions={}), body, 3,
            {1: ('f32.store offset=80',)},
            dict(radius=1, position_x=2, position_y=3, angle=4),
            dict(x=240, y=248), dict(radius=2, transform=5), None, component_code,
        )

    def test_geometry_uses_component_guards_and_packet_store_order(self):
        for radius_first in (True, False):
            with self.subTest(radius_first=radius_first):
                body, component_code, _, _ = self.geometry_packet(radius_first)
                result = self.geometry(body, component_code)
                expected = (['radius_flags', 'radius', 'x', 'parent', 'angle', 'y']
                            if radius_first else
                            ['x', 'parent', 'angle', 'y', 'radius_flags', 'radius'])
                self.assertEqual([member['name'] for member in result['members']], expected)
                self.assertEqual(result['components'], [2, 5])
                self.assertEqual(result['componentMask'], 18)

    def test_geometry_rejects_duplicate_guards_and_missing_packet_stores(self):
        body, component_code, radius, transform = self.geometry_packet()
        for offset, code in ((100, radius), (104, transform)):
            with self.subTest(offset=offset):
                duplicate = body[:-1] + ('local.get 0', f'i32.load offset={offset}', 'if') + code + ('end', 'else')
                self.assertEqual(self.geometry(duplicate, component_code), {})
        missing = tuple(op for op in body if op != 'f32.store offset=124')
        self.assertEqual(self.geometry(missing, component_code), {})


class CommandStrategyTests(unittest.TestCase):
    def test_switch_cases_stop_at_enclosing_scope_before_later_targets(self):
        nested = ('local.get 2', 'if', 'nop', 'else', 'nop', 'end')
        for alternate in (False, True):
            with self.subTest(alternate=alternate):
                suffix = ('else', 'unreachable', 'end') if alternate else ('end',)
                body = (
                    'block', 'block', 'local.get 0', 'if', 'block',
                    'local.get 1', 'br_table 0 2 3', 'end',
                ) + nested + suffix + ('unreachable', 'end', 'nop', 'end', 'nop')
                _, _, ranges = next(switches(body))
                expected = nested if alternate else nested + ('end',)
                self.assertEqual(body[slice(*ranges[0])], expected)

    @staticmethod
    def environment_packet(order=('B', 'B', 'string', 'string', 'string'),
                            extra_calls=()):
        before = ('local.get 4', 'i32.load offset=12', 'local.tee 5',
                  'local.get 4', 'i32.const 64', 'call 370', 'local.tee 2',
                  'i32.store offset=24', 'local.get 2', 'i32.const 83', 'i32.store8')
        body = list(before)
        string_writer = 536
        byte_index = 0
        for item in order:
            if item == 'string':
                body.extend(('local.get 2', 'local.get 3', f'call {string_writer}'))
            elif item == 'B':
                body.extend(('local.get 3', f'i32.load8_u offset={80+byte_index}', 'local.set 6',
                             'local.get 2', 'local.get 6', 'i32.store8 offset=1'))
                byte_index += 1
            elif item == 'packed_bool':
                body.extend(('local.get 2', 'local.get 2', 'i32.load8_u', 'local.get 6',
                             'local.get 7', 'i32.shl', 'i32.or', 'i32.store8'))
            elif item == 'helper':
                body.extend(('local.get 2', 'call 370'))
            elif item == 'copy':
                body.extend(('local.get 2', 'local.get 4', 'i32.load8_u', 'i32.store8'))
            elif item == 'float':
                body.extend(('local.get 2', 'f32.store'))
            elif item == 'word':
                body.extend(('local.get 2', 'i64.store align=1'))
        if extra_calls:
            body.extend(extra_calls)
        body.extend(('local.get 4', 'local.get 4', 'i32.load offset=300',
                     'local.tee 10', 'i32.const 1', 'i32.add', 'i32.store offset=300'))
        return tuple(body), 9, string_writer

    def test_environment_payload_recovers_old_prefix_and_interleaved_bytes(self):
        for order, expected in (
            (('B', 'string', 'string', 'string'), ['B', 'string', 'string', 'string']),
            (('B', 'B', 'string', 'string', 'string'), ['B', 'B', 'string', 'string', 'string']),
            (('B', 'packed_bool', 'B', 'string', 'string', 'string'),
             ['B', 'B', 'string', 'string', 'string']),
            (('B', 'string', 'B', 'string', 'string'), ['B', 'string', 'B', 'string', 'string']),
            (('B', 'string', 'string', 'B', 'string'), ['B', 'string', 'string', 'B', 'string']),
        ):
            with self.subTest(order=order):
                body, point, helper = self.environment_packet(order)
                module = SimpleNamespace(functions={helper: ()})
                self.assertEqual(_environment_payload(module, body, point, helper), expected)

    def test_environment_allows_only_known_helper_callees_and_rejects_unknown_writes(self):
        body, point, helper = self.environment_packet(order=('B', 'helper', 'string', 'string', 'string'))
        module = SimpleNamespace(functions={helper: ('call 370',), 370: ('nop',)})
        self.assertEqual(_environment_payload(module, body, point, helper),
                         ['B', 'string', 'string', 'string'])
        body, point, helper = self.environment_packet(extra_calls=('local.get 2', 'call 371'))
        module = SimpleNamespace(functions={helper: ('call 370',), 370: ('nop',)})
        self.assertIsNone(_environment_payload(module, body, point, helper))
        for item in ('float', 'word', 'copy'):
            with self.subTest(item=item):
                body, point, helper = self.environment_packet(order=('B', item, 'string', 'string', 'string'))
                module = SimpleNamespace(functions={helper: ()})
                self.assertIsNone(_environment_payload(module, body, point, helper))

    def test_environment_rejects_duplicate_and_unresolved_packed_bits(self):
        body, point, helper = self.environment_packet()
        duplicate = tuple('i32.load8_u offset=80' if op == 'i32.load8_u offset=81' else op
                          for op in body)
        self.assertIsNone(_environment_payload(SimpleNamespace(functions={helper: ()}),
                                              duplicate, point, helper))
        for order in (
            ('B', 'B', 'B', 'string', 'string', 'string'),
            ('packed_bool', 'B', 'string', 'string', 'string'),
            ('B', 'packed_bool', 'packed_bool', 'string', 'string', 'string'),
        ):
            with self.subTest(order=order):
                body, point, helper = self.environment_packet(order)
                module = SimpleNamespace(functions={helper: ()})
                self.assertIsNone(_environment_payload(module, body, point, helper))

    def test_environment_requires_three_strings_and_live_byte_provenance(self):
        for strings in (2, 4):
            body, point, helper = self.environment_packet(('B',) + ('string',) * strings)
            self.assertIsNone(_environment_payload(SimpleNamespace(functions={helper: ()}),
                                                  body, point, helper))
        body, point, helper = self.environment_packet(('B', 'string', 'string', 'string'))
        at = body.index('local.get 6')
        clobbered = body[:at] + ('i32.const 0', 'local.set 6') + body[at:]
        self.assertIsNone(_environment_payload(SimpleNamespace(functions={helper: ()}),
                                              clobbered, point, helper))

    def test_environment_packed_alternative_requires_reaching_byte_source(self):
        body, point, helper = self.environment_packet(('B', 'string', 'string', 'string'))
        start = body.index('local.get 2', point+2)
        alternative = (
            'block', 'local.get 7', 'if',
            *body[start:start+3], 'i32.const 0', 'local.set 6', 'br 1', 'end',
            'local.get 2', 'local.get 2', 'i32.load8_u',
            'local.get 6', 'local.get 7', 'i32.shl', 'i32.or', 'i32.store8', 'end',
        )
        changed = body[:start] + alternative + body[start+3:]
        module = SimpleNamespace(functions={helper: ()})
        self.assertEqual(_environment_payload(module, changed, point, helper),
                         ['B', 'string', 'string', 'string'])
        falls_through = tuple(op for op in changed if op != 'br 1')
        self.assertIsNone(_environment_payload(module, falls_through, point, helper))
        unknown = tuple('local.get 8' if i > start and op == 'local.get 6' else op
                        for i, op in enumerate(changed))
        self.assertIsNone(_environment_payload(module, unknown, point, helper))

    def test_renderer_accepts_word_rotation_with_31_bit_shift(self):
        body, point, _ = self.renderer_packet()
        at = body.index('i32.store offset=1 align=1')
        changed = body[:at] + ('i32.const 31', 'i32.rotr') + body[at:]
        self.assertEqual(_renderer_state_payload(changed, point), ['I', 'B'])

    @staticmethod
    def renderer_packet(word_first=True):
        before = (
            'local.get 4', 'i32.load8_u offset=16', 'local.set 5',
            'local.get 4', 'i32.load8_u offset=17', 'local.set 6', 'local.get 2',
        )
        word = (('local.get 2', 'local.get 7', 'i32.store offset=1 align=1')
                if word_first else
                ('local.get 8', 'local.get 2', 'i32.add', 'local.get 7', 'i32.store align=1'))
        flags = ('local.get 2', 'local.get 5',
                 f'i32.store8 offset={5 if word_first else 1}',
                 'local.get 6', 'i32.const 1', 'i32.shl', 'local.get 5', 'i32.or', 'drop')
        payload = word + flags if word_first else flags + word
        queue = ('local.get 9', 'local.get 9', 'i32.load offset=300', 'local.tee 10',
                 'i32.const 1', 'i32.add', 'i32.store offset=300')
        body = before + ('i32.const 44', 'i32.store8') + payload + queue
        return body, len(before), payload

    def test_renderer_payload_tracks_word_and_flag_order(self):
        for word_first in (True, False):
            with self.subTest(word_first=word_first):
                body, point, _ = self.renderer_packet(word_first)
                self.assertEqual(_renderer_state_payload(body, point),
                                 ['I', 'B'] if word_first else ['B', 'I'])

    def test_renderer_requires_distinct_flags_from_one_component(self):
        body, point, _ = self.renderer_packet()
        for replacement in (
            ('local.get 4', 'i32.load8_u offset=17', 'local.set 6'),
            ('local.get 4', 'i32.load8_u offset=16', 'local.set 6',
             'local.get 4', 'i32.load8_u offset=16', 'local.set 5'),
            ('local.get 4', 'i32.load8_u offset=16', 'local.set 5',
             'local.get 4', 'i32.load8_u offset=17', 'local.set 5'),
            ('local.get 4', 'i32.load8_u offset=16', 'local.set 5',
             'local.get 3', 'i32.load8_u offset=17', 'local.set 6'),
        ):
            with self.subTest(replacement=replacement):
                changed = replacement + body[6:]
                self.assertIsNone(_renderer_state_payload(changed, point-6+len(replacement)))

    def test_renderer_rejects_unrelated_or_duplicate_word_stores(self):
        body, point, payload = self.renderer_packet()
        for word in (
            ('local.get 3', 'local.get 7', 'i32.store offset=1 align=1'),
            ('local.get 2', 'local.get 7', 'i32.store offset=7 align=1'),
            ('local.get 2', 'local.get 7', 'i32.store offset=1 align=1') * 2,
            ('local.get 8', 'local.get 3', 'i32.add', 'local.get 7', 'i32.store align=1'),
        ):
            with self.subTest(word=word):
                changed = body[:point+2] + word + body[point+5:]
                self.assertIsNone(_renderer_state_payload(changed, point))
        self.assertIsNone(_renderer_state_payload(body[:point+2] + payload, point))

    def test_payload_boundary_excludes_queue_and_following_packets(self):
        body, point, payload = self.renderer_packet()
        following, _, _ = self.renderer_packet(False)
        self.assertEqual(_packet_payload(body + following, point), payload)
        decoy = ('local.get 9', 'local.get 8', 'i32.load offset=300', 'local.tee 10',
                 'i32.const 1', 'i32.add', 'i32.store offset=300')
        changed = body[:point+2] + decoy + body[point+2:]
        self.assertEqual(_packet_payload(changed, point), decoy + payload)

    def test_default_transition_uses_zero_only_when_it_reaches_default(self):
        close = ('local.get 2', 'br_if 0', 'i32.const 8000', 'i32.const 0',
                 'i32.store8', 'nop')
        for base in (0, 11):
            with self.subTest(base=base):
                body = sequential_switch(base, [close] + [('nop',)] * 63)
                module = SimpleNamespace(functions={1: body})
                commands, payloads, _, _ = _server_commands(module, 1, {})
                self.assertEqual(commands, {'warp_end': 0} if base else {})
                self.assertEqual(payloads, {'warp_end': []} if base else {})

    def test_loadout_width_is_derived_from_descriptor_writer(self):
        def helper(width):
            return ('local.get 1', 'local.get 0', 'call 8') + tuple(
                instruction for slot in range(1, width)
                for instruction in ('local.get 1', f'i32.const {slot*2}', 'i32.add',
                                    'local.get 0', 'call 8'))

        writer = ('i32.const 37', 'i32.store8', 'local.get 1', 'local.get 0', 'call 3')
        for width in (3, 10, 20, 28):
            with self.subTest(width=width):
                module = SimpleNamespace(functions={3: helper(width)})
                self.assertEqual(_loadout_width(module, [(writer, 0)]), width)
        conflicting = writer + ('call 4',)
        module = SimpleNamespace(functions={3: helper(10), 4: helper(20)})
        self.assertIsNone(_loadout_width(module, [(conflicting, 0)]))
        malformed = list(helper(10))
        malformed[4] = 'i32.const 3'
        self.assertIsNone(_loadout_width(SimpleNamespace(functions={3: tuple(malformed)}),
                                        [(writer, 0)]))


if __name__ == '__main__':
    unittest.main()
