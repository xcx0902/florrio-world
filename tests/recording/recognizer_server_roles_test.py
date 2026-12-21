"""Dispatcher variants with reader errors, shared setup and temporary copies."""

from types import SimpleNamespace
import unittest

from tests.recording import recognizer_strategies_test as strategies
from tools.protocol.recognizer.commands import (
    _checked_command, _extended_hit_flash, _identity_reader, _initialization_reader,
    recognize_commands,
)
from tools.protocol.recognizer.signatures import describe, load_catalog


def checked_effect(effect, *, reader=(), cleanup=(), error=8, offset=16):
    return (*reader, 'block', 'local.get 3', f'i32.load8_u offset={offset}', f'local.tee {error}',
            'br_if 0', 'local.get 2', 'br_if 0', *effect, 'end', *cleanup, 'i32.const 0',
            'local.set 9', f'local.get {error}', 'i32.eqz', 'br_if 5', 'br 6', 'end')


class CheckedDispatchTests(unittest.TestCase):
    def test_checked_transitions_reach_status_writer(self):
        def send(status):
            return (*strategies.CommandVariantTests.packet, f'i32.const {status << 8 | 59}',
                    'i32.store16 align=1', 'local.get 3', 'i32.const 2', 'i32.store offset=16',
                    *strategies.CommandVariantTests.queue)

        catalog = load_catalog()
        roles = {'client': {'exit_status': catalog['client']['exit_status']},
                 'server': {'passkey_failed': catalog['server']['passkey_failed']}}
        arms = [('nop',)] * 64
        arms[7] = checked_effect(('i32.const 4600', 'i32.const 0', 'i32.store8', 'call 81'))[:-1]
        arms[4] = checked_effect(('i32.const 4600', 'i32.const 1', 'i32.store8',
                                  'call 79', 'call 81'), error=13, offset=24)[:-1]
        arms[13] = checked_effect(('call 58',))[:-1]
        for base in (1, 42):
            body = strategies.sequential_switch(base, arms)
            module = SimpleNamespace(functions={51: body, 79: send(2) + send(7)})
            result = recognize_commands(module, {'dispatcher': 51}, None, roles)
            self.assertEqual(result['serverCommands'], {
                'warp_end': base+6, 'warp_start': base+3, 'passkey_failed': base+12,
            })
            self.assertEqual(result['clientCommands'], {'exit_status': 59})

    def test_guard_must_reuse_unmodified_error_byte(self):
        arm = checked_effect(('call 7',))
        for broken in (arm[:-5] + ('local.get 4',) + arm[-4:],
                       checked_effect(('local.set 8', 'call 7')),
                       checked_effect(('call 7',), error=9),
                       arm[:-2] + ('br 5', 'end'),
                       arm[:4] + ('br_if 1',) + arm[5:]):
            self.assertEqual(_checked_command(broken), broken)

    def test_checked_string_reader_retains_cleanup_and_key_check(self):
        helper = ('i32.store offset=8', 'local.get 6', 'local.get 5', 'i32.add', 'i32.load8_u', 'i32.eqz')
        module = SimpleNamespace(functions={19: helper},
                                 data_at=lambda addr, size: b'cp6_player_id\0' if addr == 9012 else b'')
        for addr in (9012, 8000):
            arm = checked_effect((f'i32.const {addr}', 'i32.lt_s', 'select', 'call 22'),
                                 reader=('call 19',), cleanup=('call 27',))
            normalized = _checked_command(arm)
            self.assertIn('call 27', normalized)
            self.assertEqual(_identity_reader(module, normalized), addr == 9012)

    def test_shared_lazy_setup_is_not_the_settings_ready_flag(self):
        setup = ('call 17', 'i32.const 3300', 'i32.load8_u', 'i32.eqz', 'if',
                 'i32.const 3300', 'i32.const 1', 'i32.store8', 'end')
        ready = ('i32.const 4601', 'i32.load8_u')
        settings = setup + ready + ('i32.eqz', 'if', 'nop', 'end')
        init = setup + ready + ('if', 'nop', 'end', 'i32.const 4601', 'i32.const 1', 'i32.store8')
        self.assertEqual(_initialization_reader({57: setup, 6: init}, settings, ()), [6])
        self.assertEqual(_initialization_reader({57: setup}, settings, ()), [])

    def test_packed_flash_follows_relocated_copy_and_requires_unique_effect(self):
        frame = 'local.get 18'
        byte = ('i32.load8_u', 'i32.store offset=8')
        for src, dst in ((72, 32), (28, 144)):
            bit = ('i32.load8_u', 'local.set 7', 'local.get 3', 'local.get 3', 'i32.load offset=12',
                   'local.tee 5', 'i32.const 1', 'i32.add', 'local.tee 4', 'i32.store offset=12',
                   'i32.const 1', 'local.get 5', 'i32.shl', 'local.get 7', 'i32.and', 'local.set 6',
                   frame, 'local.get 6', f'i32.store8 offset={src+5}')
            fixed = (frame, 'block (result i32)', *byte * 4, 'i32.const 24', 'i32.shl', 'i32.or',
                     'end', f'i32.store offset={src}', frame, *byte, f'i32.store8 offset={src+4}')
            copy = (frame, frame, f'i32.load16_u offset={src+4}', f'i32.store16 offset={dst+4}',
                    frame, frame, f'i32.load offset={src}', f'i32.store offset={dst}')
            effect = (frame, f'i32.load offset={dst}',
                      frame, f'i32.load8_u offset={dst+5}', 'if', 'end',
                      frame, f'i32.load8_u offset={dst+4}', 'f64.convert_i32_u',
                      'f64.const 0x1.fep+7', 'f64.div')
            sample = describe(('local.get 2', 'br_if 0', *effect, 'br 0', 'end'))
            examples = [{part: list(sample[part]) for part in ('shape', 'detail')}]
            arm = _checked_command(checked_effect(effect, reader=bit + fixed + copy))
            self.assertEqual(_extended_hit_flash({43: arm}, examples), (43, ['packed_bool', 'I', 'B']))
            self.assertIsNone(_extended_hit_flash({43: arm, 15: arm}, examples))
            clobbered = arm[:16] + ('i32.const 1', 'local.set 6') + arm[16:]
            self.assertIsNone(_extended_hit_flash({43: clobbered}, examples))
            for old, new in (('local.get 5', 'local.get 12'), (copy[2], 'i32.load16_u offset=4'),
                             (effect[1], 'i32.load8_u offset=4'), ('i32.shl', 'i32.shr_u')):
                changed = tuple(new if op == old else op for op in arm)
                self.assertIsNone(_extended_hit_flash({43: changed}, examples))
            for old, new in ((f'i32.load8_u offset={dst+5}', f'i32.load8_u offset={dst+6}'),
                             (f'i32.load8_u offset={dst+4}', f'i32.load8_u offset={dst+6}')):
                changed = tuple(new if op == old else op for op in arm)
                self.assertIsNone(_extended_hit_flash({43: changed}, examples))
