from types import SimpleNamespace
import unittest

from tools.protocol.recognizer.commands import _bonus_command, _profile_bonus, client_write_sites
from tools.protocol.recognizer.consumers import (
    NORMALIZE_BYTE, _mana_role, _orbit_role, _player_resource_roles,
)
from tools.protocol.recognizer.instructions import component_load
from tools.protocol.recognizer.signatures import load_catalog, semantic_catalog


def component_pointer(native, pointer):
    return ('local.get 3', f'i32.load offset={native}', f'local.set {pointer}')


def cached_getter(slot, pointer=3):
    return (
        'local.get 0', f'i32.load offset={slot}', f'local.tee {pointer}',
        'if (result i32)', f'local.get {pointer}', 'else',
        'block', 'local.get 0', 'call 22', 'local.set 5', 'end',
        'local.get 0', 'local.get 5', f'i32.store offset={slot}',
        'local.get 0', f'i32.load offset={slot}', 'end',
    )


def mana_consumer(source, output, pointer=7):
    return ('local.get 0', f'local.get {pointer}', f'i32.load8_u offset={source}',
            *NORMALIZE_BYTE, f'f32.store offset={output}')


def orbit_consumer(native, source, pointer=7, state=8000, clobber=()):
    raw, smooth, speed, phase = 10, 11, 12, 13
    return (
        *component_pointer(native, pointer), 'block',
        f'local.get {pointer}', f'f32.load offset={source}', 'f64.promote_f32',
        f'local.tee {raw}', 'drop', *clobber,
        'local.get 14', f'local.get {raw}', 'call 77', f'local.set {smooth}', 'end',
        f'i32.const {state}', f'local.get {smooth}', 'f32.demote_f64',
        f'local.tee {speed}', 'f32.store',
        f'i32.const {state+8}', f'local.get {speed}', 'f64.promote_f32', 'local.get 15',
        'f64.const 0x1.f4p+9', 'f64.div', 'f64.mul',
        f'i32.const {state+8}', 'f64.load', 'f64.add', f'local.tee {phase}', 'f64.store',
        *(op for angle in ('0x0p+0', '0x1.41b2f769cf0ep+0', '0x1.41b2f769cf0ep+1',
                           '0x1.e28c731eb695p+1', '0x1.41b2f769cf0ep+2')
          for op in (f'local.get {phase}', f'f64.const {angle}', 'f64.add',
                     'f32.demote_f64', 'call 90', 'drop')),
    )


def empty_packet(opcode, packet=3, buffer=8):
    return (
        f'local.get {packet}', 'i32.const 64', 'i32.store offset=24',
        f'local.get {packet}', 'i32.const 64', 'i32.store offset=20',
        f'local.get {buffer}', f'i32.const {opcode}', 'i32.store8',
        f'local.get {packet}', 'i32.const 1', 'i32.store offset=16',
        'local.get 0', 'local.get 0', 'i32.load offset=1420', 'local.tee 9',
        'i32.const 1', 'i32.add', 'i32.store offset=1420',
    )


def orbit_loop_consumer(native, source, count=5):
    body = orbit_consumer(native, source)
    end = body.index('local.tee 13')
    return body[:end] + (
        'f64.store', 'i32.const 0', 'local.set 16', 'loop',
        'i32.const 8008', 'f64.load', 'local.set 13',
        'local.get 13', 'local.get 16', 'f64.convert_i32_u',
        'f64.const 0x1.41b2f769cf0ep+0', 'f64.mul', 'f64.add',
        'f32.demote_f64', 'call 90', 'drop',
        'local.get 16', 'i32.const 1', 'i32.add', 'local.tee 16',
        f'i32.const {count}', 'i32.ne', 'br_if 0', 'end',
    )


def bonus_guard(sender, activated=6000, clock=8000):
    return (
        'block', f'i32.const {activated+8}', 'i32.load8_u', 'if',
        f'i32.const {activated}', 'f64.load', 'f64.const 0x1.437p+16', 'f64.add',
        f'i32.const {clock}', 'f64.load', 'f64.sub', 'f64.const 0x0p+0',
        'f64.le', 'i32.eqz', 'br_if 1', 'end', *sender, 'end',
    )


def bonus_command(functions):
    pool = {(fn, point, opcode): None for fn, body in functions.items()
            for point, opcode in client_write_sites(body)}
    return _bonus_command(SimpleNamespace(functions=functions), pool)


class ComponentGetterTests(unittest.TestCase):
    def test_player_resources_follow_a_cache_after_unrelated_loads(self):
        prologue = ('local.get 0', 'i32.load offset=32', 'drop') + ('nop',) * 90
        module = SimpleNamespace(functions={91: prologue + cached_getter(128, 9)})
        branches = {
            81: ('i32.load8_u', 'else', 'i32.const 0', 'end', 'i32.store8 offset=24', 'br 1', 'end'),
            76: ('f32.load align=1', 'f32.const inf', 'f32.store offset=88', 'br 2', 'end'),
        }
        hud = component_pointer(128, 7) + mana_consumer(24, 48)
        self.assertEqual(_player_resource_roles(module, branches, branches.keys(), 91,
                                                (hud, None), [orbit_consumer(128, 88)]),
                         {'mana': 81, 'orbit_speed': 76})

    def test_unrelated_loads_and_conflicting_caches_are_rejected(self):
        self.assertIsNone(component_load(('local.get 0', 'i32.load offset=68', 'drop')))
        self.assertIsNone(component_load(cached_getter(68) + ('drop',) + cached_getter(72)))
        self.assertIsNone(component_load(('local.get 1', 'local.set 0') + cached_getter(72)))

    def test_cache_hit_install_and_reload_must_agree(self):
        body = cached_getter(68)
        for index, change in ((4, 'local.get 2'), (-6, 'local.get 1'),
                              (-4, 'i32.store offset=72'), (-2, 'i32.load offset=72')):
            with self.subTest(index=index):
                changed = list(body)
                changed[index] = change
                self.assertIsNone(component_load(tuple(changed)))
        self.assertIsNone(component_load(body[:-3] + body[-6:]))


class ManaRecognitionTests(unittest.TestCase):
    def test_tracks_player_storage_across_moved_ids_offsets_and_output(self):
        for native, source, output, pointer, field in ((68, 32, 28, 7, 11), (188, 217, 112, 9, 81)):
            with self.subTest(field=field):
                body = component_pointer(native, pointer) + mana_consumer(source, output, pointer)
                self.assertEqual(_mana_role(body, {field: source, field+1: source+1},
                                            f'i32.load offset={native}', 44), field)

    def test_equal_offsets_from_another_component_are_not_mana(self):
        body = component_pointer(72, 7) + mana_consumer(32, 28)
        self.assertIsNone(_mana_role(body, {11: 32}, 'i32.load offset=68', 44))

    def test_aliases_preserve_the_component_source(self):
        body = (component_pointer(68, 7) + ('local.get 7', 'local.set 9')
                + mana_consumer(32, 28, 9))
        self.assertEqual(_mana_role(body, {11: 32}, 'i32.load offset=68', 44), 11)

    def test_a_conditional_pointer_clobber_rejects_the_field(self):
        body = (component_pointer(68, 7) + ('local.get 1', 'if')
                + component_pointer(72, 7) + ('end',) + mana_consumer(32, 28))
        self.assertIsNone(_mana_role(body, {11: 32}, 'i32.load offset=68', 44))

    def test_loop_backedges_cannot_hide_a_pointer_clobber(self):
        body = (component_pointer(68, 7) + ('loop',) + mana_consumer(32, 28)
                + component_pointer(72, 7) + ('local.get 1', 'br_if 0', 'end'))
        self.assertIsNone(_mana_role(body, {11: 32}, 'i32.load offset=68', 44))

    def test_conflicting_consumers_and_duplicate_destinations_are_ambiguous(self):
        body = component_pointer(68, 7) + mana_consumer(32, 28)
        self.assertIsNone(_mana_role(body, {11: 32, 12: 32}, 'i32.load offset=68', 44))
        body += mana_consumer(40, 36)
        self.assertIsNone(_mana_role(body, {11: 32, 12: 40}, 'i32.load offset=68', 44))

    def test_missing_appearance_or_normalization_stays_unresolved(self):
        self.assertIsNone(_mana_role(None, {11: 32}, 'i32.load offset=68', 44))
        body = component_pointer(68, 7) + mana_consumer(32, 28)
        body = tuple('f64.const 0x1p+8' if op == NORMALIZE_BYTE[1] else op for op in body)
        self.assertIsNone(_mana_role(body, {11: 32}, 'i32.load offset=68', 44))


class OrbitRecognitionTests(unittest.TestCase):
    def test_tracks_integrated_player_speed_across_ids_and_layout_changes(self):
        for native, source, pointer, state, field in ((68, 48, 7, 8000, 13), (148, 216, 9, 64000, 91)):
            with self.subTest(field=field):
                body = orbit_consumer(native, source, pointer, state)
                self.assertEqual(_orbit_role([body], {field: source, field+1: source+8},
                                             f'i32.load offset={native}', 44), field)

    def test_accepts_the_retained_five_dot_loop(self):
        body = orbit_loop_consumer(68, 48)
        self.assertEqual(_orbit_role([body], {13: 48}, 'i32.load offset=68', 44), 13)
        self.assertIsNone(_orbit_role([orbit_loop_consumer(68, 48, 6)], {13: 48},
                                      'i32.load offset=68', 44))

    def test_an_unrelated_component_with_the_same_member_offset_is_rejected(self):
        self.assertIsNone(_orbit_role([orbit_consumer(72, 48)], {13: 48},
                                      'i32.load offset=68', 44))

    def test_overwriting_the_raw_speed_breaks_its_link_to_the_dial(self):
        body = orbit_consumer(68, 48, clobber=('f64.const 0x0p+0', 'local.set 10'))
        self.assertIsNone(_orbit_role([body], {13: 48}, 'i32.load offset=68', 44))

    def test_integration_and_five_dot_rendering_must_share_the_phase(self):
        body = orbit_consumer(68, 48)
        for before, after in (('f64.const 0x1.f4p+9', 'f64.const 0x1p+0'),
                              ('i32.const 8008', 'i32.const 8016'),
                              ('f64.const 0x1.41b2f769cf0ep+2', 'f64.const 0x1p+2'),
                              ('local.get 13', 'local.get 14')):
            with self.subTest(change=before):
                changed = list(body)
                changed[changed.index(before)] = after
                self.assertIsNone(_orbit_role([tuple(changed)], {13: 48},
                                              'i32.load offset=68', 44))

    def test_conflicting_dials_and_duplicate_native_fields_are_ambiguous(self):
        body = orbit_consumer(68, 48)
        self.assertIsNone(_orbit_role([body], {13: 48, 14: 48}, 'i32.load offset=68', 44))
        self.assertIsNone(_orbit_role([body, orbit_consumer(68, 56)], {13: 48, 14: 56},
                                      'i32.load offset=68', 44))

    def test_a_phase_clobber_or_reload_from_another_state_is_rejected(self):
        body = orbit_consumer(68, 48)
        start = body.index('local.get 13')
        changed = body[:start] + ('f64.const 0x0p+0', 'local.set 13') + body[start:]
        self.assertIsNone(_orbit_role([changed], {13: 48}, 'i32.load offset=68', 44))
        body = list(orbit_loop_consumer(68, 48))
        body[body.index('loop')+1] = 'i32.const 8016'
        self.assertIsNone(_orbit_role([tuple(body)], {13: 48}, 'i32.load offset=68', 44))


class BonusRecognitionTests(unittest.TestCase):
    def test_cooldown_controls_an_empty_packet_with_a_moved_opcode(self):
        for opcode, activated, clock in ((0, 6000, 8000), (119, 18000, 44000)):
            with self.subTest(opcode=opcode):
                body = bonus_guard(empty_packet(opcode, 4, 6), activated, clock)
                self.assertEqual(bonus_command({1: body}), opcode)

    def test_follows_an_outlined_sender(self):
        functions = {1: bonus_guard(('local.get 0', 'call 77')), 77: empty_packet(92)}
        self.assertEqual(bonus_command(functions), 92)

    def test_ignores_commands_after_the_cooldown_scope(self):
        body = bonus_guard(empty_packet(19)) + empty_packet(91)
        self.assertEqual(bonus_command({1: body}), 19)
        self.assertIsNone(bonus_command({1: bonus_guard(()) + empty_packet(91)}))

    def test_the_cooldown_constant_alone_cannot_name_a_command(self):
        body = ('f64.const 0x1.437p+16', 'drop') + empty_packet(19)
        self.assertIsNone(bonus_command({1: body}))

    def test_nonempty_payloads_and_the_wrong_packet_owner_are_rejected(self):
        packet = list(empty_packet(19))
        packet[10] = 'i32.const 2'
        self.assertIsNone(bonus_command({1: bonus_guard(tuple(packet))}))
        packet = list(empty_packet(19))
        packet[9] = 'local.get 7'
        self.assertIsNone(bonus_command({1: bonus_guard(tuple(packet))}))

    def test_conflicting_guarded_opcodes_and_multipacket_helpers_are_ambiguous(self):
        self.assertIsNone(bonus_command({1: bonus_guard(empty_packet(19)),
                                         2: bonus_guard(empty_packet(91))}))
        functions = {1: bonus_guard(('local.get 0', 'call 77')),
                     77: empty_packet(19) + empty_packet(91)}
        self.assertIsNone(bonus_command(functions))


class SemanticCatalogTests(unittest.TestCase):
    def test_new_roles_have_types_and_ownership_without_training_examples(self):
        catalog = load_catalog()
        self.assertEqual(catalog['client']['activate_bonus'], {'payload': [], 'examples': []})
        for role, kind in (('mana', 'B'), ('orbit_speed', 'f')):
            self.assertEqual(catalog['entities'][role],
                             {'type': kind, 'component': 'player', 'examples': []})

    def test_overlay_preserves_the_supplied_catalog(self):
        catalog = {'client': {'input': {'payload': ['B']}}, 'entities': {}, 'other': {}}
        result = semantic_catalog(catalog)
        self.assertNotIn('activate_bonus', catalog['client'])
        self.assertEqual(result['client']['input'], catalog['client']['input'])
        self.assertIs(result['other'], catalog['other'])


class BonusProfileRecognitionTests(unittest.TestCase):
    def fixture(self, activated=18000, source=64, timestamp_tag=31, streak_tag=49, copy_bytes=64):
        prefix = (
            'global.get 0', 'i32.const 1024', 'i32.sub', 'local.tee 5', 'global.set 0',
            'local.get 5', f'i32.const {source}', 'i32.add', 'local.set 10',
            'local.get 5', f'i32.const {source+24}', 'i32.add', 'local.set 16',
        )
        reads = ('local.get 6', 'local.get 10', 'call 100',
                 'local.get 6', 'local.get 16', 'call 101')
        copy = (f'i32.const {activated}', 'local.get 10', f'i32.const {copy_bytes}', 'call 200', 'drop')
        body = prefix + reads + copy
        ranges = {timestamp_tag: (len(prefix), len(prefix)+3),
                  streak_tag: (len(prefix)+3, len(prefix)+6)}
        functions = {
            99: ('block (result i32)', 'i32.const 0', f'i32.const {activated}', 'f64.load',
                 'f64.const 0x1.437p+16', 'f64.add', 'f64.const 0x1.437p+16', 'f64.add',
                 'i32.const 44000', 'f64.load', 'f64.sub', 'f64.const 0x0p+0', 'f64.le',
                 'br_if 0', 'drop', f'i32.const {activated+24}', 'i32.load',
                 'i32.const 7', 'i32.rem_u', 'end', 'drop'),
            100: ('f64.load offset=1 align=1', 'f64.const inf', 'f64.store', 'i32.store8 offset=8'),
            101: ('i32.const 127',) * 4 + ('i32.store',),
            200: ('local.get 0', 'local.get 1', 'local.get 2', 'memory.copy', 'local.get 0'),
        }
        return SimpleNamespace(functions=functions), body, ranges

    def test_profile_tags_follow_the_decoder_copy_and_reward_consumers(self):
        for activated, source, timestamp_tag, streak_tag in ((18000, 64, 31, 49), (64000, 304, 61, 9)):
            with self.subTest(timestamp_tag=timestamp_tag):
                self.assertEqual(_profile_bonus(*self.fixture(activated, source, timestamp_tag, streak_tag)),
                                 dict(bonus_activated_at=timestamp_tag, bonus_streak=streak_tag))

    def test_unknown_copy_or_incompatible_scalar_reader_is_rejected(self):
        module, body, ranges = self.fixture()
        module.functions[200] = ('local.get 0',)
        self.assertEqual(_profile_bonus(module, body, ranges), {})
        module, body, ranges = self.fixture()
        module.functions[100] = module.functions[101]
        self.assertEqual(_profile_bonus(module, body, ranges), {'bonus_streak': 49})

    def test_values_outside_the_copied_range_cannot_borrow_the_reward_meaning(self):
        self.assertEqual(_profile_bonus(*self.fixture(copy_bytes=24)), {'bonus_activated_at': 31})

    def test_conflicting_tags_keep_the_shared_role_unresolved(self):
        module, body, ranges = self.fixture()
        ranges[71] = ranges[31]
        self.assertEqual(_profile_bonus(module, body, ranges), {'bonus_streak': 49})

    def test_a_conditional_stack_pointer_clobber_rejects_the_streak(self):
        module, body, ranges = self.fixture()
        clobber = ('local.get 1', 'if', 'local.get 5', 'i32.const 96',
                   'i32.add', 'local.set 16', 'end')
        start = min(span[0] for span in ranges.values())
        body = body[:start] + clobber + body[start:]
        ranges = {tag: (left+len(clobber), right+len(clobber)) for tag, (left, right) in ranges.items()}
        self.assertEqual(_profile_bonus(module, body, ranges), {'bonus_activated_at': 31})


if __name__ == '__main__':
    unittest.main()
