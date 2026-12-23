import json
import struct
import unittest

from tools.recording.inference.commands import infer_commands
from tools.recording.versions import CURRENT, DEC04


def reliable(direction, body):
    return {
        "direction": direction,
        "reliable": {"epoch": 1, "bodyHex": body.hex(), "records": []},
        "relativeMs": 1000,
        "connection": "test",
    }


class CommandInferenceTest(unittest.TestCase):
    def test_input_is_recovered_from_wire_shape(self):
        body = bytes((1, 113, 3)) + struct.pack("<ffBf", 0.5, 12.0, 255, 1.0)
        other = bytes((2, 113, 128, 1)) + struct.pack("<ffBf", 0.6, 13.0, 255, 1.0)
        frames = [reliable("client-to-server", body), reliable("client-to-server", other)]
        patch, report = infer_commands(frames, CURRENT)
        self.assertEqual(patch["clientCommands"].get("input"), 113)
        self.assertEqual(patch["clientPayloads"]["input"],
                         ["varuint", "f", "f", "B", "f"])
        self.assertEqual(report["client"]["113"]["status"], "named")

    def test_retransmissions_do_not_supply_independent_evidence(self):
        body = bytes((1, 113, 3)) + struct.pack("<ffBf", 0.5, 12.0, 255, 1.0)
        first = reliable("client-to-server", body)
        retry = dict(first, relativeMs=1200)
        patch, report = infer_commands([first, retry], CURRENT)
        self.assertNotIn("input", patch["clientCommands"])
        self.assertEqual(report["client"]["113"]["status"], "insufficient")

    def test_server_zero_sequence_messages_are_distinguished_by_receipt(self):
        frames = []
        for receipt in (21, 21, 23):
            frame = reliable("server-to-client", bytes((0, 55, 1)))
            frame["reliable"]["receipt"] = receipt
            frames.append(frame)
        patch, report = infer_commands(frames, DEC04)
        self.assertEqual(patch["unnamedServerPayloads"]["55"], ["packed_bool"])
        self.assertEqual(report["server"]["55"]["observations"], 2)

    def test_rare_conflict_is_reported_and_excluded_from_evidence(self):
        frames = [
            reliable("client-to-server", bytes((seq, 113, 3)) +
                     struct.pack("<ffBf", 0.5, 12.0, 255, 1.0))
            for seq in range(1, 100)
        ]
        frames.append(reliable("client-to-server", bytes((100, 113)) + struct.pack("<f", 2.0)))
        patch, report = infer_commands(frames, CURRENT)
        self.assertEqual(patch["clientCommands"]["input"], 113)
        self.assertEqual(report["client"]["113"]["observations"], 99)
        self.assertEqual(report["client"]["113"]["conflictingSamples"], 1)
        patch, report = infer_commands(frames[1:], CURRENT)
        self.assertFalse(patch["clientCommands"])
        self.assertEqual(report["client"]["113"]["status"], "conflict")

    def test_world_footer_must_close_the_section_with_zero_opcode(self):
        frames = [{
            "world": {"tick": tick, "epoch": 1, "commandOffset": 0},
            "worldCommands": {},
            "logical": bytes((tick, 0)) + struct.pack("<IBf", 0x12345678, 2, 23.4) + b"\x00",
        } for tick in (12, 13)]
        patch, _ = infer_commands(frames, CURRENT)
        self.assertEqual(patch["serverCommands"].get("combat_number"), 0)
        for frame in frames:
            frame["logical"] += b"\x09"
        patch, report = infer_commands(frames, CURRENT)
        self.assertFalse(patch["serverCommands"])
        self.assertEqual(report["stops"]["noCompletePath"], 2)

    def test_competing_commands_are_not_assigned_the_same_name(self):
        frames = [
            reliable("client-to-server", bytes((seq, op, 3)) +
                     struct.pack("<ffBf", 0.5, 12.0, 255, 1.0))
            for seq, op in enumerate((113, 113, 116, 116), 1)
        ]
        patch, _ = infer_commands(frames, CURRENT)
        self.assertNotIn("input", patch["clientCommands"])
        self.assertEqual(set(patch["unnamedClientPayloads"]), {"113", "116"})

    def test_craft_requires_paired_descriptors_on_the_same_connection(self):
        frames = []
        for seq, number in enumerate((b"\x1e", b"\x80\x01", b"\x80\x80\x01"), 1):
            descriptor = bytes((seq + 1, 2))
            frames.append(reliable("client-to-server", bytes((seq, 88)) + number +
                                   b"\x03" + descriptor))
            frames.append(reliable("server-to-client", bytes((seq, 14, 1)) + descriptor +
                                   b"\x25" + number))
        patch, report = infer_commands(frames, CURRENT)
        self.assertEqual(patch["clientCommands"]["craft"], 88)
        self.assertEqual(patch["serverCommands"]["craft_result"], 14)
        self.assertEqual(report["server"]["14"]["matchedDescriptors"], 3)
        for frame in frames[1::2]:
            frame["connection"] = "other"
        patch, _ = infer_commands(frames, CURRENT)
        self.assertNotIn("craft", patch["clientCommands"])
        self.assertNotIn("craft_result", patch["serverCommands"])

    def test_packed_bool_is_retained_without_false_name(self):
        body = bytes((1, 55, 1))
        other = bytes((2, 55, 0))
        patch, report = infer_commands(
            [reliable("server-to-client", body), reliable("server-to-client", other)], DEC04)
        self.assertEqual(patch["unnamedServerPayloads"]["55"], ["packed_bool"])
        self.assertEqual(report["server"]["55"]["status"], "anonymous")
        self.assertNotIn(55, patch["serverCommands"].values())

    def test_non_boolean_bits_are_preserved(self):
        frames = [reliable("server-to-client", bytes((seq, 55, seq))) for seq in (1, 2, 3)]
        patch, _ = infer_commands(frames, DEC04)
        self.assertEqual(patch["unnamedServerPayloads"]["55"], ["B"])

    def test_same_width_byte_and_varuint_stays_ambiguous(self):
        body = bytes((1, 54, 0))
        patch, report = infer_commands([reliable("client-to-server", body)], CURRENT)
        self.assertNotIn("54", patch["unnamedClientPayloads"])
        self.assertEqual(report["client"]["54"]["status"], "ambiguous")

    def test_anonymous_string_values_are_not_in_json(self):
        payload = b"private-data\x00x\x00"
        frames = [reliable("server-to-client", bytes((seq, 36)) + payload) for seq in (1, 2)]
        patch, report = infer_commands(frames, CURRENT)
        self.assertEqual(patch["unnamedServerPayloads"]["36"], ["string", "string"])
        serialized = json.dumps((patch, report), sort_keys=True)
        self.assertNotIn("private-data", serialized)
        self.assertNotIn(payload.hex(), serialized)
