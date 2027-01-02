"""Run after build.py: parser checks plus complete rebuilt ABI/provenance checks."""

import json
import unittest

from build import REFERENCE_SHA, REPOSITORY, ROOT, digest, restore_abi
from wasm import Module, Reader, Section, leb


class BinaryFormatTests(unittest.TestCase):
    def test_leb_round_trip(self):
        for signed in (False, True):
            values = [0, 1, 63, 64, 127, 128, 16384, 2**31 - 1, 2**32 - 1]
            if signed:
                values += [-1, -64, -65, -128, -(2**31)]
            for value in values:
                with self.subTest(value=value, signed=signed):
                    reader = Reader(leb(value, signed))
                    self.assertEqual(reader.integer(signed), value)
                    reader.finish()

    def test_invalid_input_is_rejected(self):
        with self.assertRaises(ValueError):
            leb(-1)
        for invalid in [b"", b"\x80", b"\x80" * 11]:
            with self.assertRaises(ValueError):
                Reader(invalid).integer()
        with self.assertRaises(ValueError):
            Module(b"not wasm")
        with self.assertRaises(ValueError):
            Module(b"\0asm\1\0\0\0" + b"\x01\x02\0")
        with self.assertRaises(ValueError):
            Module(b"\0asm\1\0\0\0" + Section(1, b"\0").encode() * 2)

    def test_missing_element_section_is_inserted_before_code(self):
        source = Module(b"\0asm\1\0\0\0" + Section(10, b"\0").encode())
        rebuilt = Module(source.encode({9: b"\0", 11: b"\0"}))
        self.assertEqual([s.id for s in rebuilt.sections], [9, 10, 11])


class RebuildTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.output = ROOT / "build/rebuilt"
        cls.report = json.loads((cls.output / "build-report.json").read_text())
        cls.reference_bytes = (REPOSITORY / "reference/52618cae/client.wasm").read_bytes()
        cls.reference = Module(cls.reference_bytes)
        cls.bytes = (cls.output / "client.wasm").read_bytes()
        cls.rebuilt = Module(cls.bytes)
        cls.compiled = Module((ROOT / "build/objects/linked.wasm").read_bytes())
        cls.mapping = {int(old): new for old, new in cls.report["function_mapping"].items()}

    def test_frozen_inputs_and_report(self):
        self.assertEqual(digest(self.reference_bytes), REFERENCE_SHA)
        self.assertEqual(digest(self.bytes), self.report["wasm"]["sha256"])
        self.assertEqual((self.output / "client.js").read_bytes(),
                         (ROOT / "web/client.js").read_bytes())
        self.assertEqual(self.report["translation_units"], 194)

    def test_every_original_function_has_matching_compiled_signature(self):
        original, rebuilt = self.reference.signatures(), self.rebuilt.signatures()
        self.assertEqual(set(self.mapping), set(range(len(original))))
        self.assertEqual(len(self.mapping), 7934)
        for old, new in self.mapping.items():
            self.assertEqual(original[old], rebuilt[new], f"function {old}")

    def test_named_exports_and_imports(self):
        original = self.reference
        rebuilt = self.rebuilt
        self.assertEqual(rebuilt.exports(), [
            (name, kind, self.mapping[index] if kind == 0 else index)
            for name, kind, index in original.exports()
        ])
        signatures = rebuilt.signatures()
        original_signatures = original.signatures()
        self.assertEqual(sorted((module, name, signatures[index])
                                for index, (module, name, _) in enumerate(rebuilt.imports())),
                         sorted((module, name, original_signatures[index])
                                for index, (module, name, _) in enumerate(original.imports())))

    def test_every_function_table_slot(self):
        start, functions = self.reference.elements()
        self.assertEqual(self.rebuilt.elements(),
                         (start, [self.mapping[index] for index in functions]))
        self.assertEqual(len(functions), 18301)

    def test_code_is_the_newly_linked_code_section(self):
        self.assertEqual(self.rebuilt.section(10), self.compiled.section(10))
        self.assertNotEqual(self.rebuilt.section(10), self.reference.section(10))

    def test_original_memory_and_static_data(self):
        for kind in (4, 5, 6, 11):
            self.assertEqual(self.rebuilt.section(kind), self.reference.section(kind))
        self.assertEqual(self.rebuilt.memory(), (4096, 4096))
        self.assertEqual(len(self.rebuilt.data_segments()), 5669)

    def test_restore_is_deterministic(self):
        wasm, mapping, slots = restore_abi(self.compiled, self.reference)
        self.assertEqual(wasm, self.bytes)
        self.assertEqual(mapping, self.mapping)
        self.assertEqual(slots, 18301)


if __name__ == "__main__":
    unittest.main(verbosity=2)
