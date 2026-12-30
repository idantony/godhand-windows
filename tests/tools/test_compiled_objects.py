from pathlib import Path
import sys
import hashlib
from unittest.mock import Mock
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from compiled_objects import ObjectCache, c_driver, compilation_key, module_warnings, project_inputs, toolchain_key, publish_module_candidates


class CompiledObjectsTests(unittest.TestCase):
    def setUp(self):
        self.scratch = Path(__file__).resolve().parents[2] / ".work/tests/tools"
        self.scratch.mkdir(parents=True, exist_ok=True)

    def test_early_publication_rechecks_inputs_toolchain_and_payload(self):
        with tempfile.TemporaryDirectory(dir=self.scratch) as directory:
            root = Path(directory)
            cache = ObjectCache(root / 'cache', 'compiler')
            obj = root / 'module.o';obj.write_bytes(b'production module')
            digest = hashlib.sha256(obj.read_bytes()).digest()
            candidate = [('a' * 64, obj, digest)]
            inputs = {'a.c': 'source', 'a.h': 'header'}
            current = Mock(return_value=inputs.copy())
            tool = Mock(return_value=cache)
            ready = publish_module_candidates(cache, candidate, inputs, current, tool)
            self.assertEqual(ready, dict(status='ready', published=['a' * 64], tests_passed=False))
            current.assert_called_once_with()
            tool.assert_called_once_with()
            restored = root / 'restore.o'
            self.assertTrue(cache.restore('a' * 64, restored))
            self.assertEqual(restored.read_bytes(), b'production module')
            for key, changed, compiler in [('b', {'a.c': 'changed'}, cache),
                                           ('c', inputs, ObjectCache(root / 'cache', 'other'))]:
                denied = publish_module_candidates(cache, [(key * 64, obj, digest)], inputs,
                    lambda: changed, lambda: compiler)
                self.assertEqual(denied['status'], 'not-ready')
                self.assertEqual(denied['published'], [])
                self.assertFalse(cache.entry(key * 64).exists())
            obj.write_bytes(b'changed object')
            denied = publish_module_candidates(cache, [('d' * 64, obj, digest)], inputs,
                lambda: inputs, lambda: cache)
            self.assertEqual(denied['published'], [])
            self.assertFalse(cache.entry('d' * 64).exists())

    def test_early_publication_never_signals_cache_io_failure(self):
        cache = Mock(root=Path('cache'), toolchain='compiler')
        cache.store.return_value = False
        denied = publish_module_candidates(cache, [('a' * 64, Path('module.o'), b'hash')],
            {'source': 'hash'}, lambda: {'source': 'hash'}, lambda: cache)
        self.assertEqual(denied, dict(status='not-ready', published=[], tests_passed=False))
        cache.store.assert_called_once_with('a' * 64, Path('module.o'), expected_sha256=b'hash')

    def test_shadow_checks_for_damage_and_move(self):
        for name in ("game_enemy_damage", "game_enemy_move"):
            self.assertIn("-Wshadow", module_warnings(name))
        self.assertEqual(module_warnings("game_enemy_entry"), ())

    def test_compile_keys_change_only_with_reachable_inputs(self):
        hashes = {"a.c": "a", "b.h": "b", "c.h": "c", "other.c": "other"}
        includes = {"a.c": ["b.h"], "b.h": ["c.h"], "c.h": ["b.h"]}
        flags = ["cc", "-target", "x86_64-windows-gnu", "-std=c11"]

        def key(recipe=flags, compiler="compiler", volatile=()):
            return compilation_key(compiler, recipe, "a.c", hashes, includes, volatile)

        initial = key()
        hashes["other.c"] = "modified"
        self.assertEqual(key(), initial)
        self.assertNotEqual(key(recipe=[*flags, "-O0"]), initial)
        self.assertNotEqual(key(compiler="other compiler"), initial)
        hashes["c.h"] = "modified"
        self.assertNotEqual(key(), initial)
        self.assertIsNone(key(volatile={"c.h"}))

    def test_nested_inc_tracks_only_reachable_inputs_even_when_separately_hashed(self):
        with tempfile.TemporaryDirectory(dir=self.scratch) as directory:
            root = Path(directory).resolve()
            (root / "main.c").write_bytes(b'#include "outer.inc"\n')
            (root / "outer.inc").write_bytes(b'#include "inner.inc"\n')
            inner = root / "inner.inc"
            inner.write_bytes(b'#include "leaf.h"\n')
            leaf = root / "leaf.h"
            leaf.write_bytes(b'#include "outer.inc"\n#define SIZE 1\n')
            (root / "other.c").write_bytes(b'int x;\n')

            def keys():
                inputs = project_inputs(root, ["main.c", "other.c"], ["inner.inc", "leaf.h"])
                return [compilation_key("tool", ["cc"], name, *inputs)
                        for name in ("main.c", "other.c")]

            initial, unrelated = keys()
            leaf.write_bytes(b'#include "outer.inc"\n#define SIZE 2\n')
            self.assertNotEqual(keys()[0], initial)
            self.assertEqual(keys()[1], unrelated)
            inner.write_bytes(b'const char *date = __DATE__;\n')
            self.assertEqual(keys(), [None, unrelated])
            inner.write_bytes(b'#include "missing.h"\n')
            with self.assertRaisesRegex(SystemExit, "Unresolved project include: inner.inc"):
                keys()

    def test_object_restore_checks_content_before_replacing_output(self):
        with tempfile.TemporaryDirectory(dir=self.scratch) as directory:
            root = Path(directory)
            cache = ObjectCache(root / "cache")
            key = "a" * 64
            built = root / "original.o"
            output = root / "restored.o"
            built.write_bytes(b"object bytes")
            cache.store(key, built)
            self.assertTrue(cache.restore(key, output))
            self.assertEqual(output.read_bytes(), built.read_bytes())
            cache.entry(key).write_bytes(cache.entry(key).read_bytes() + b"corruption")
            self.assertFalse(cache.restore(key, output))
            self.assertEqual(output.read_bytes(), built.read_bytes())

    def test_object_recipe_shares_across_source_and_output_locations(self):
        with tempfile.TemporaryDirectory(dir=self.scratch) as directory:
            root = Path(directory)
            compiler = root / "zig.exe"
            cache = ObjectCache(root / "cache", "fixed-toolchain")

            def prepare(project, extra_flags=(), tracked="fixture"):
                (project / "include").mkdir(parents=True, exist_ok=True)
                (project / "entry.c").write_text('#include "include/first.h"\n', encoding="utf-8")
                (project / "include/first.h").write_text('#include "../shared.h"\n', encoding="utf-8")
                (project / "shared.h").write_text("#define VALUE 1\n", encoding="utf-8")
                (project / "test.c").write_text(tracked, encoding="utf-8")
                inputs = project_inputs(project, ["entry.c"], ["test.c"])
                command = c_driver(compiler) + [*extra_flags, "-c", "entry.c", "-o", project / "entry.o"]
                key, actual = cache.prepare(project, command, "entry.c", *inputs)
                self.assertIn(f"-ffile-prefix-map={project}=.", actual)
                self.assertEqual(set(inputs[0]), {"entry.c", "include/first.h", "shared.h", "test.c"})
                return key, inputs[0]

            windows_key, windows_hashes = prepare(root / "windows")
            native_key, native_hashes = prepare(root / "native", tracked="other test input")
            self.assertEqual(windows_key, native_key)
            self.assertNotEqual(windows_hashes["test.c"], native_hashes["test.c"])
            recording_key, _ = prepare(root / "native", ("-Dvoice=recording_voice",))
            self.assertNotEqual(recording_key, native_key)

    def test_toolchain_layout_and_override_affect_reuse(self):
        with tempfile.TemporaryDirectory(dir=self.scratch) as directory:
            root = Path(directory)
            compiler = root / "zig.exe"
            compiler.write_bytes(b"compiler")
            library = root / "lib"
            library.mkdir()
            first = toolchain_key(compiler, {})
            self.assertIsNotNone(first)
            self.assertIsNone(toolchain_key(compiler, {"CPATH": "external include directory"}))
            header = library / "header.h"
            header.write_text("int first;", encoding="utf-8")
            second = toolchain_key(compiler, {})
            self.assertNotEqual(second, first)
            header.write_text("int replacement;", encoding="utf-8")
            self.assertNotEqual(toolchain_key(compiler, {}), second)


if __name__ == "__main__":
    unittest.main()
