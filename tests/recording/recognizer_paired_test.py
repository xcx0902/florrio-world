"""Component roles require agreement between independent readers or consumers."""

from types import SimpleNamespace
import unittest

from tools.protocol.recognizer.entity import _link_roles
from tools.protocol.recognizer.full import component_storage, paired_reader_roles


def reference(slot, guard):
    return (
        'block', 'local.get 6', *guard, 'if', 'end',
        'i32.load8_u', 'i32.const 24', 'i32.shl', 'i32.or',
        'local.get 6', f'i32.load offset={slot+4}', 'local.set 3',
        'local.get 6', f'i32.load offset={slot+8}', 'local.get 6',
        'local.get 4', f'i32.store offset={slot+4}', 'br 2', 'end',
    )


def composition(fn, slot, guard, pointer=92):
    return ('local.get 0', 'i32.load', 'local.tee 4', *guard, 'if', 'f64.const 0x0p+0',
            'br 1', 'end', 'f64.const 0x0p+0', 'local.get 4', f'i32.load offset={slot}',
            'local.tee 8', 'i32.eqz', 'br_if 0', 'drop', 'local.get 8', f'i32.load offset={pointer}',
            'local.tee 5', 'i32.load8_u offset=40', 'i32.eqz', 'if', 'local.get 5', f'call {fn}', 'end')


class PresenceTests(unittest.TestCase):
    def test_signed_high_bit_and_masked_presence_share_a_key(self):
        direct = ('local.get 0', 'i32.load8_s offset=82', 'local.tee 6',
                  'i32.const 0', 'i32.lt_s', 'br_if 1')
        test = ('local.get 0', 'i32.load8_u offset=82', 'i32.const 128', 'i32.and', 'if', 'end')
        install = ('local.get 0', 'local.get 0', 'i32.load8_u offset=82',
                   'i32.const 128', 'i32.or', 'i32.store8 offset=82')
        module = SimpleNamespace(functions={17: ('nop',) * 100 + test + install})
        indirect = ('local.get 0', 'call 17', 'drop')
        self.assertEqual(component_storage(module, {9: indirect}), {(82, 128): 9})
        self.assertFalse(component_storage(module, {2: direct, 9: indirect}))
        module.functions[17] = module.functions[17][:-1] + ('i32.store8 offset=83',)
        self.assertEqual(component_storage(module, {2: direct, 9: indirect}), {(82, 128): 2})

    def test_reference_follows_recursive_transform_not_slot_or_field_order(self):
        for source, owner, guard, absent in (
            (204, 252, ('i32.load8_u offset=84', 'local.tee 5', 'i32.const 8', 'i32.and'),
             ('i32.load8_u offset=84', 'i32.const 8', 'i32.and', 'i32.eqz')),
            (308, 148, ('i32.load8_s offset=73', 'local.tee 7', 'i32.const 0', 'i32.lt_s'),
             ('i32.load8_s offset=73', 'i32.const 0', 'i32.ge_s')),
        ):
            module = SimpleNamespace(functions={
                7: ('local.get 0', 'i32.load offset=92'),
                3: ('nop',) * 300 + composition(3, source, absent),
                8: composition(8, owner, absent, pointer=96),
            })
            branches = {12: reference(owner, guard), 71: reference(source, guard)}
            self.assertEqual(_link_roles(module, branches, 7), {'attached_source': 71, 'petal_owner': 12})
            module.functions[8] = composition(8, owner, absent)
            self.assertFalse(_link_roles(module, branches, 7))
            del module.functions[8]
            module.functions[3] = tuple('local.get 9' if op == 'local.get 4' else op
                                        for op in module.functions[3])
            self.assertFalse(_link_roles(module, branches, 7))


def sparse(getter, code):
    return ('local.get 8', f'call {getter}', 'local.set 2', *code, 'br 4', 'end')


def paired(full, branches, components, fields=None):
    code, ranges = (), []
    for identity, body in full:
        ranges.append((identity, len(code), len(code) + len(body)))
        code += body
    sections = code, 'local.get 1', 'local.get 7', {}, ranges
    getters = {identity+100: identity for identity, _ in full}
    field_getters = {field: int(branch[1].split()[1]) for field, branch in branches.items()}
    return paired_reader_roles(sections, branches, fields or {}, getters, field_getters, components, 16)


def flags(slot, tmp=5, extra=()):
    return ('i32.const 0', f'local.set {tmp}', 'i32.add', 'i32.load8_u', 'i32.const 3', 'i32.and',
            f'local.set {tmp}', *extra, 'local.get 2', f'local.get {tmp}', f'i32.store8 offset={slot}')


def talents(slot, frame, adjustment=0):
    return ('local.get 2', f'i32.const {-adjustment}', 'i32.sub', 'local.set 4',
            'local.tee 9', 'i64.load align=1', f'i64.store offset={frame}',
            'local.get 8', 'local.get 9', 'i64.load offset=6 align=1', f'i64.store offset={frame+6}',
            'i32.const 14', 'local.get 4', 'local.get 8', f'i64.load offset={frame+6}',
            f'i64.store offset={slot+6}', 'local.get 4', 'local.get 8',
            f'i64.load offset={frame}', f'i64.store offset={slot}')


def effects(slot, frame):
    return ('local.get 1', 'i32.load offset=12', 'i32.store offset=8', 'i32.const 2',
            'i32.load16_u align=1', 'local.tee 8', f'i32.store16 offset={frame}', 'i32.const 2',
            'local.get 8', 'i32.const 8', 'i32.shr_u', 'local.set 6', 'i32.store offset=8',
            'local.get 3', 'local.get 6', 'i32.const 3', 'i32.and', f'i32.store8 offset={frame+1}',
            'local.get 2', 'local.get 3', f'i32.load16_u offset={frame}', f'i32.store16 offset={slot}')


class PairedMemberTests(unittest.TestCase):
    def test_identical_flag_layouts_require_owners_and_matching_destinations(self):
        owners = {'recharge': 23, 'mob': 8}
        full = [(8, flags(41)), (23, flags(41, 3)), (6, flags(41))]
        branches = {5: sparse(123, flags(41)), 18: sparse(108, flags(41)), 9: sparse(106, flags(41))}
        self.assertEqual(paired(full, branches, owners), {'slot_flags': 5, 'mob_flags': 18})
        self.assertEqual(paired(full, branches, {'mob': 23}), {'mob_flags': 5})
        self.assertFalse(paired(full, branches, {}))
        self.assertFalse(paired([(8, flags(42)), (23, flags(40))], branches, owners))

    def test_duplicate_clobbered_or_already_named_fields_do_not_vote(self):
        full, owners = [(7, flags(51))], {'mob': 7}
        branches = {22: sparse(107, flags(51))}
        self.assertFalse(paired(full * 2, branches, owners))
        self.assertFalse(paired(full, {**branches, 23: branches[22]}, owners))
        self.assertFalse(paired(full, branches, owners, {'other': 22}))
        self.assertFalse(paired(full, {22: sparse(107, flags(51, extra=('local.set 5',)))}, owners))

    def test_overlapping_talent_words_must_reach_the_same_player_span(self):
        full, owners = [(11, talents(72, 40))], {'player': 11}
        code = talents(8, 56, adjustment=64)
        self.assertEqual(paired(full, {4: sparse(111, code)}, owners), {'talents': 4})
        for old, new in (('i32.const -64', 'i32.const -65'), ('i32.const 14', 'i32.const 15'),
                         ('i64.load offset=62', 'i64.load offset=60'),
                         ('i64.store offset=14', 'i64.store offset=16')):
            changed = tuple(new if op == old else op for op in code)
            self.assertFalse(paired(full, {4: sparse(111, changed)}, owners))

    def test_effect_owner_needs_matching_mask_and_nonextended_prefix(self):
        prefix = effects(48, 16)
        boundary = ('local.get 7', 'i32.const 16', 'i32.and', 'i32.eqz', 'br_if 0')
        full = [(8, prefix + boundary)]
        branches = {17: sparse(108, effects(48, 24))}
        self.assertEqual(paired(full, branches, {}), {'effect_flags': 17})
        self.assertFalse(paired(full, branches, {'player': 8}))
        self.assertFalse(paired([(8, prefix)], branches, {}))
        self.assertFalse(paired(full, {17: sparse(108, effects(50, 24))}, {}))
        wrong = tuple('i32.const 7' if op == 'i32.const 3' else op for op in prefix)
        self.assertFalse(paired([(8, wrong + boundary)], branches, {}))
