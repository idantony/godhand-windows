"""CPU identity-only fixtures; no compiler or program execution."""
import importlib.util
import json
from pathlib import Path
import unittest


def load(name, filename):
    spec = importlib.util.spec_from_file_location(name, Path(__file__).with_name(filename))
    value = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(value)
    return value


fixture = load('cpu_identity_fixture', 'test_verify_build_source.py')
tool = load('cpu_execution_equivalence', 'verify-cpu-execution-equivalence.py')


class EquivalenceTests(unittest.TestCase):
    def setUp(self):
        self.current = fixture.VerifyBuildSourceTests()
        self.executed = fixture.VerifyBuildSourceTests()
        for case in (self.current, self.executed):
            case.setUp()
            self.addCleanup(case.doCleanups)

    def verify(self, native=()):
        a, b = self.current, self.executed
        return tool.verify(a.snapshot, a.receipt_path, b.snapshot, b.receipt_path,
                           [b.launch_path], native)

    def test_same_bytes_keep_original_execution_and_authored_difference(self):
        a, b = self.current, self.executed
        note = a.snapshot / 'notes.txt'
        note.write_text('not a CPU compile input')
        a.write(a.snapshot / 'analysis/source-snapshot.json', dict(snapshot=str(a.snapshot),
            status='copied-exact-bytes; not-yet-built-or-tested',
            source_sha256=dict(a.hashes, **{'notes.txt': tool.identity.digest(note)})))
        result = self.verify()
        self.assertTrue(result['no_new_run'])
        self.assertEqual(result['authored_diff'][0]['path'], 'notes.txt')
        self.assertEqual(result['executed_source']['build']['executable'], str(b.exe))
        self.assertNotEqual(result['executed_source']['build']['executable'], str(a.exe))

    def test_changed_executable_rejects(self):
        self.current.exe.write_bytes(b'changed EXE')
        with self.assertRaisesRegex(ValueError, 'hash differs'):
            self.verify()

    def test_individually_valid_different_compile_map_rejects(self):
        a = self.current
        a.source.write_text('different actual authored source')
        a.hashes['src/a.c'] = tool.identity.digest(a.source)
        a.write(a.snapshot / 'analysis/source-snapshot.json', dict(snapshot=str(a.snapshot),
            status='copied-exact-bytes; not-yet-built-or-tested', source_sha256=a.hashes))
        a.flush()
        with self.assertRaisesRegex(ValueError, 'compile-source maps differ'):
            self.verify()

    def test_other_target_rejects(self):
        a = self.current
        receipt = json.loads(a.receipt_path.read_text())
        receipt['target'] = 'startup-waypoint-qa'
        a.write(a.receipt_path, receipt)
        with self.assertRaisesRegex(ValueError, 'Only startup-cpu-qa'):
            self.verify()

    def test_equal_byte_launch_at_new_path_is_not_old_execution(self):
        a, b = self.current, self.executed
        b.write(b.launch_path, dict(argv=[str(a.exe)], exe_sha256=a.sha))
        with self.assertRaisesRegex(ValueError, 'bind a supplied'):
            self.verify()

    def test_legacy_receipt_hash_and_path_are_bound(self):
        a, b = self.current, self.executed
        launch = dict(command=[str(b.exe)], input_sha256={str(b.exe): b.sha},
                      receipt=str(b.receipt_path), receipt_sha256=tool.identity.digest(b.receipt_path))
        b.write(b.launch_path, launch)
        self.assertEqual(self.verify()['original_launches'][0]['schema'], 'legacy-command')
        launch['receipt_sha256'] = tool.identity.digest(a.receipt_path)
        b.write(b.launch_path, launch)
        with self.assertRaisesRegex(ValueError, 'receipt hash differs'):
            self.verify()
        launch['receipt_sha256'] = tool.identity.digest(b.receipt_path)
        launch['receipt'] = str(a.receipt_path)
        b.write(b.launch_path, launch)
        with self.assertRaisesRegex(ValueError, 'receipt path differs'):
            self.verify()

    def test_native_suite_status_is_not_promoted(self):
        a, b = self.current, self.executed
        b.native['status'] = 'failed'
        b.flush()
        old_bytes = b.native_path.read_bytes()
        result = self.verify([a.native_path])
        self.assertTrue(result['historical_native_suite_status_not_reclassified'])
        self.assertEqual(old_bytes, b.native_path.read_bytes())
        a.native['status'] = 'failed'
        a.flush()
        with self.assertRaisesRegex(ValueError, 'Native suite did not pass'):
            self.verify([a.native_path])


if __name__ == '__main__':
    unittest.main()
