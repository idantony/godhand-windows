"""Shared module order/copy and builder source-fingerprint boundaries; no compilation."""
import ast
from pathlib import Path
import runpy
import shutil
import subprocess
import sys
import tempfile
import unittest

PROJECT = Path(__file__).resolve().parents[2]
TOOLS = PROJECT / "tools"
sys.path.insert(0, str(TOOLS))
from compiled_objects import project_inputs, source_hashes


def assigned(path, name):
    tree = ast.parse(path.read_text(encoding="utf-8"))
    matches = [node for node in ast.walk(tree) if isinstance(node, ast.Assign)
               and any(isinstance(target, ast.Name) and target.id == name for target in node.targets)]
    if name == "modules":
        matches = [node for node in matches if any(isinstance(value, ast.Name) and
                   value.id == "NATIVE_MODULES" for value in ast.walk(node.value))]
    if len(matches) != 1:
        raise AssertionError(f"expected one {name} assignment in {path}")
    return matches[0].value


def windows_inputs(project):
    # Execute the real builder's common manifest expression without SDK or compiler work.
    expression = ast.Expression(assigned(project / "tools/build-windows.py", "inputs"))
    return eval(compile(expression, "windows-inputs", "eval"), dict(cpp_sources=[], modules=[]))


class NativeModulesTests(unittest.TestCase):
    def test_both_builders_import_and_copy_the_same_ordered_tuple_list(self):
        modules = runpy.run_path(str(TOOLS / "native_modules.py"))["NATIVE_MODULES"]
        self.assertIs(type(modules), list)
        self.assertTrue(modules)
        self.assertTrue(all(type(row) is tuple and len(row) == 2 and
                            all(type(value) is str for value in row) for row in modules))
        self.assertEqual(len({name for name, _ in modules}), len(modules))
        for filename in ("build-native.py", "build-windows.py"):
            with self.subTest(builder=filename):
                tree = ast.parse((TOOLS / filename).read_text(encoding="utf-8"))
                self.assertTrue(any(isinstance(node, ast.ImportFrom) and
                                    node.module == "native_modules" and
                                    any(alias.name == "NATIVE_MODULES" for alias in node.names)
                                    for node in tree.body))
                expression = ast.Expression(assigned(TOOLS / filename, "modules"))
                selected = eval(compile(expression, filename, "eval"), dict(NATIVE_MODULES=modules))
                self.assertEqual(selected, modules)
                self.assertIsNot(selected, modules)
                selected.append(("target-only", "target.c"))
                self.assertNotIn(("target-only", "target.c"), modules)

    def test_source_manifests_keep_native_tests_out_of_windows(self):
        windows = windows_inputs(PROJECT)
        native = ast.literal_eval(assigned(TOOLS / "build-native.py", "source_inputs"))
        self.assertIn("tools/native_modules.py", windows)
        self.assertIn("tools/native_modules.py", native)
        self.assertIn("tools/build-native.py", native)
        self.assertNotIn("tools/build-native.py", windows)

    def test_test_registration_edits_leave_windows_fingerprint_unchanged(self):
        with tempfile.TemporaryDirectory() as name:
            project = Path(name)
            (project / "tools").mkdir()
            for filename in {*(Path(path).name for path in windows_inputs(PROJECT)), "build-native.py"}:
                shutil.copy2(TOOLS / filename, project / "tools" / filename)
            names = windows_inputs(project)
            before = project_inputs(project, names)[0]
            native_names = {"tools/build-native.py", "tools/native_modules.py"}
            native_before = source_hashes(project, native_names)
            builder = project / "tools/build-native.py"
            text = builder.read_text(encoding="utf-8")
            marker = '    extra_tests = ['
            self.assertIn(marker, text)
            builder.write_text(text.replace(marker, marker +
                '\n        ("test-registration-only", "tests/core/test_registration_only.c", None),', 1),
                encoding="utf-8")
            self.assertEqual(project_inputs(project, names)[0], before)
            self.assertNotEqual(source_hashes(project, native_names), native_before)
            shared = project / "tools/native_modules.py"
            shared.write_text(shared.read_text(encoding="utf-8") +
                              '\nNATIVE_MODULES.append(("new-module", "src/new-module.c"))\n', encoding="utf-8")
            self.assertNotEqual(project_inputs(project, names)[0], before)
            self.assertNotEqual(source_hashes(project, native_names)["tools/native_modules.py"],
                                native_before["tools/native_modules.py"])

    def test_both_builder_help_commands_import_normally_without_building(self):
        for filename in ("build-native.py", "build-windows.py"):
            with self.subTest(builder=filename):
                result = subprocess.run([sys.executable, "-B", str(TOOLS / filename), "--help"],
                                        cwd=PROJECT, capture_output=True, text=True)
                self.assertEqual(result.returncode, 0, result.stderr)
                self.assertIn("--object-cache", result.stdout)


if __name__ == "__main__":
    unittest.main()
