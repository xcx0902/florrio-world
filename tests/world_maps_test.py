import importlib.util
import json
from pathlib import Path
import shutil
import tempfile
import unittest


ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location("world_maps", ROOT / "tools/maps/compile_world.py")
MAPS = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(MAPS)
SNAPSHOT = ROOT / "reference" / json.loads((ROOT / "data/client.json").read_text())["build"][:8]


class FrozenWorldMapsTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.temporary = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temporary.cleanup)
        cls.directory = Path(cls.temporary.name)
        cls.output = cls.directory / "first"
        cls.index = MAPS.compile_snapshot(SNAPSHOT, cls.output)

    def compiled(self, entry):
        data = (self.output / entry["compiled"]).read_bytes()
        self.assertEqual(MAPS.TILED.sha(data), entry["sha256"])
        return json.loads(data)

    def test_every_raw_object_and_its_property_type_is_preserved(self):
        self.assertEqual(len(self.index["maps"]), 29)
        for entry in self.index["maps"]:
            with self.subTest(map=entry["mapId"]):
                raw = json.loads((ROOT / entry["source"]).read_bytes())
                expected = {}

                def visit(layers):
                    for layer in layers:
                        for obj in layer.get("objects", []):
                            expected[obj["id"]] = obj
                        visit(layer.get("layers", []))

                visit(raw["layers"])
                compiled = self.compiled(entry)
                self.assertEqual(len(expected), entry["counts"]["objects"])
                self.assertEqual(set(expected), {o["objectId"] for o in compiled["objects"]})
                self.assertEqual(len(compiled["objects"]), len({o["id"] for o in compiled["objects"]}))
                for obj in compiled["objects"]:
                    self.assertEqual(obj["properties"], expected[obj["objectId"]].get("properties", []))
                    self.assertEqual(obj["raw"]["x"], expected[obj["objectId"]]["x"])

    def test_static_routes_resolve_by_name_without_inventing_reverse_edges(self):
        edges = self.index["staticWarps"]
        self.assertEqual(len(edges), 41)
        self.assertEqual(sum(e["enabled"] for e in edges), 24)
        self.assertEqual({e["targetMap"] for e in edges if e["status"] == "dynamic-map-unresolved"},
                         {"br/pyramid"})
        pyramid = next(e for e in edges if e["targetMap"] == "pyramid")
        self.assertTrue(pyramid["enabled"])
        self.assertEqual(pyramid["status"], "runtime-generated")
        self.assertEqual((pyramid["sourceId"], pyramid["targetName"]), (458, "to_desert"))
        by_id = {e["mapId"]: self.compiled(e) for e in self.index["maps"]}
        for edge in edges:
            source = next(o for o in by_id[edge["sourceMap"]]["warps"]
                          if o["objectId"] == edge["sourceId"])
            self.assertEqual((source["map"], source["warpPoint"]),
                             (edge["targetMap"], edge["targetName"]))
            if edge["status"] == "resolved":
                target = next(o for o in by_id[edge["targetMap"]]["warps"]
                              if o["objectId"] == edge["targetId"])
                self.assertEqual(target["name"], edge["targetName"])
        self.assertTrue(any(e["sourceMap"] == "training_grounds" and e["targetMap"] == "garden"
                            for e in edges))
        self.assertFalse(any(e["sourceMap"] == "garden" and e["targetMap"] == "training_grounds"
                             for e in edges))

    def test_historical_resources_route_names_and_implemented_maps_are_independent(self):
        entries = {e["mapId"]: e for e in self.index["maps"]}
        self.assertEqual(set(self.index["enabledMaps"]), MAPS.ENABLED | MAPS.ENABLED_DYNAMIC)
        dynamic = {e["mapId"]: e for e in self.index["dynamicMaps"]}
        self.assertTrue(dynamic["pyramid"]["enabled"])
        self.assertTrue(dynamic["pyramid"]["implemented"])
        self.assertFalse(dynamic["pyramid"]["present"])
        self.assertFalse(dynamic["br/pyramid"]["enabled"])
        self.assertTrue(entries["crystal_room"]["status"]["routeConfigured"])
        self.assertTrue(entries["crystal_room"]["enabled"])
        for name in ["a", "b", "pvp1", "pvp2", "pvp3", "battle_royale"]:
            self.assertFalse(entries[name]["enabled"])
            self.assertFalse(entries[name]["status"]["routeConfigured"])
        self.assertEqual(entries["garden"]["routeGroup"], "map-0")
        self.assertEqual(entries["training_grounds"]["routeGroup"], "map-0")
        self.assertFalse(any(e["status"]["liveObserved"] for e in entries.values()))

    def test_spatial_projection_matches_frozen_garden_and_keeps_point_spawns(self):
        entries = {e["mapId"]: e for e in self.index["maps"]}
        garden = self.compiled(entries["garden"])
        self.assertEqual(garden["source"]["sha256"], entries["garden"]["sourceSha256"])
        self.assertEqual(len(garden["collision"]), 3345)
        self.assertEqual(garden["spawn"], [20736, 24320])
        self.assertEqual(garden["grid"]["tileWidth"], 512)
        self.assertEqual(len(garden["checkpoints"]), 20)
        self.assertEqual(len(garden["spawnAreas"]), 41)
        self.assertTrue(any(l.get("virtualEntityLayer") for l in garden["layers"]))
        jungle = self.compiled(entries["jungle"])
        fixed = [o for o in jungle["spawnAreas"] if o["point"]]
        self.assertEqual({o["forceRarity"] for o in fixed}, {*range(8), 9})
        training = self.compiled(entries["training_grounds"])
        self.assertEqual({o["maxRarity"] for o in training["spawnAreas"] if o["maxRarity"] is not None}, {1})
        self.assertTrue(any(o["difficulty"] < 0 for o in garden["spawnAreas"]))

    def test_repeat_compilation_has_identical_bytes(self):
        other = self.directory / "repeated"
        MAPS.compile_snapshot(SNAPSHOT, other)
        for path in self.output.rglob("*.json"):
            self.assertEqual(path.read_bytes(), (other / path.relative_to(self.output)).read_bytes())

    def test_factory_calibrated_pool_survives_regeneration(self):
        entries = {e["mapId"]: e for e in self.index["maps"]}
        factory = self.compiled(entries["factory"])
        self.assertEqual(sum(o["mobs"] == "factory" for o in factory["spawnAreas"]), 8)
        self.assertTrue(any(o["mobs"] == "assembler:1;" for o in factory["spawnAreas"]))
        for name in ("garden", "br/factory"):
            self.assertFalse(any(o["mobs"] == "factory"
                                 for o in self.compiled(entries[name])["spawnAreas"]))

    def test_bad_original_dependency_fails_and_preserves_last_published_index(self):
        snapshot = self.directory / "damaged"
        shutil.copytree(SNAPSHOT / "embedded", snapshot / "embedded")
        (snapshot / "analysis").mkdir()
        shutil.copyfile(SNAPSHOT / "analysis/embedded-files.json", snapshot / "analysis/embedded-files.json")
        # One corrupt map must not overwrite artifacts from the other 28 valid
        # maps while retaining their old index hashes.
        (snapshot / "embedded/maps/a.tmj").write_text("{broken")
        old_index = (self.output / "index.json").read_bytes()
        failed_output = self.directory / "failed"
        failed_output.mkdir()
        (failed_output / "index.json").write_bytes(old_index)
        previous_asset = (self.output / "world/garden.compiled.json").read_bytes()
        (failed_output / "world").mkdir()
        (failed_output / "world/garden.compiled.json").write_bytes(previous_asset)
        with self.assertRaises(ValueError):
            MAPS.compile_snapshot(snapshot, failed_output)
        self.assertEqual((failed_output / "index.json").read_bytes(), old_index)
        self.assertEqual((failed_output / "world/garden.compiled.json").read_bytes(), previous_asset)
        image = snapshot / "embedded/tiles/water_l_0.svg"
        image.unlink()
        with self.assertRaises(ValueError):
            MAPS.compile_snapshot(snapshot, failed_output)
        errors = json.loads((failed_output / "report.json").read_bytes())["errors"]
        self.assertTrue(any("missing dependency" in e["error"] for e in errors))

    def test_numeric_coercion_rejects_missing_or_malformed_required_values(self):
        self.assertEqual(MAPS.numeric(" -5.0 ", "difficulty"), -5)
        for invalid in ["", "hello", "nan", "Infinity", True, {}, []]:
            with self.subTest(value=invalid), self.assertRaises(ValueError):
                MAPS.numeric(invalid, "difficulty")
        self.assertEqual(MAPS.rarity("unusual", "max"), 1)
        with self.assertRaises(ValueError):
            MAPS.rarity("obsolete-rarity", "max")


if __name__ == "__main__":
    unittest.main()
