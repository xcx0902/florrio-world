from types import SimpleNamespace
import unittest

from tools.protocol.recognizer.entity import _descriptor_roles


def descriptor_wrapper(getter, reader, stack, destination):
    return (
        'local.get 11', f'call {getter}', 'local.set 2',
        'local.get 14', f'i32.const {stack}', 'i32.add', 'local.get 3', f'call {reader}',
        'local.get 2', 'local.get 14', f'i32.load16_u offset={stack}',
        f'i32.store16 offset={destination} align=1', 'br 19', 'end',
    )


class DescriptorReaderTests(unittest.TestCase):
    def fixture(self):
        module = SimpleNamespace(functions={
            1001: ('local.get 0', 'i32.load8_u'),
            1002: ('local.get 0', 'i32.load8_s'),
            2001: ('local.get 1', 'call 3000', 'call 1002', 'call 3000'),
        })
        branches = {
            9: descriptor_wrapper(91, 1002, 40, 13),
            87: descriptor_wrapper(92, 1001, 16, 12),
            21: ('local.get 7', 'call 93', 'call 1001'),
            44: ('local.get 7', 'call 94', 'call 2001'),
        }
        getters = {9: 91, 87: 92, 21: 93, 44: 94}
        fields = {'equipment': 21, 'death_source': 44}
        return module, branches, fields, getters

    def test_role_follows_reader_identity_across_permuted_fields_and_layouts(self):
        self.assertEqual(_descriptor_roles(*self.fixture()),
                         {'petal_descriptor': 87, 'mob_descriptor': 9})

    def test_an_unanchored_remaining_wrapper_does_not_imply_mob(self):
        module, branches, fields, getters = self.fixture()
        del fields['death_source']
        self.assertEqual(_descriptor_roles(module, branches, fields, getters),
                         {'petal_descriptor': 87})

    def test_shared_semantic_reader_keeps_both_roles_unresolved(self):
        module, branches, fields, getters = self.fixture()
        module.functions[2001] = ('call 3000', 'call 1001')
        self.assertEqual(_descriptor_roles(module, branches, fields, getters), {})

    def test_duplicate_wrappers_with_the_same_reader_are_ambiguous(self):
        module, branches, fields, getters = self.fixture()
        branches[8] = descriptor_wrapper(95, 1002, 8, 28)
        getters[8] = 95
        self.assertEqual(_descriptor_roles(module, branches, fields, getters),
                         {'petal_descriptor': 87})

    def test_death_source_with_both_descriptor_types_does_not_imply_mob(self):
        module, branches, fields, getters = self.fixture()
        module.functions[2001] = ('call 1002', 'call 1001')
        self.assertEqual(_descriptor_roles(module, branches, fields, getters),
                         {'petal_descriptor': 87})

    def test_a_non_descriptor_call_site_is_not_a_candidate(self):
        module, branches, fields, getters = self.fixture()
        branches[9] = tuple('i32.load8_u' if op == 'i32.load16_u offset=40' else op
                            for op in branches[9])
        self.assertEqual(_descriptor_roles(module, branches, fields, getters),
                         {'petal_descriptor': 87})

    def test_a_conflicting_preexisting_assignment_is_preserved(self):
        module, branches, fields, getters = self.fixture()
        fields['other_role'] = 9
        self.assertEqual(_descriptor_roles(module, branches, fields, getters),
                         {'petal_descriptor': 87})


if __name__ == '__main__':
    unittest.main()
