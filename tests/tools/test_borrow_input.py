"""Borrowed input links preserve strict input pins, including NT ChangeTime."""
import concurrent.futures
import importlib.util
import json
import os
from pathlib import Path
import stat
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

TOOLS = Path(__file__).resolve().parents[2] / 'tools'


def load(name, filename):
    spec = importlib.util.spec_from_file_location(name, TOOLS / filename)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


BORROW = load('borrow_input', 'borrow-input.py')
PINS = load('borrow_input_pins', 'replay-r100-newgame-cpu-case.py')


def metadata(path):
    with path.open('rb') as stream:
        stat = os.fstat(stream.fileno())
        return dict(identity=PINS.identity(stat), changed=PINS.change_time(stream),
                    attributes=getattr(stat, 'st_file_attributes', None), links=stat.st_nlink)


class BorrowInputTests(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory(dir=os.environ.get('GH_TEST_SCRATCH'))
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name).resolve()
        self.source = self.root / 'small.iso'
        self.source.write_bytes(b'small fixture input')
        self.destination = self.root / 'borrowed.iso'

    def pins(self):
        pins = PINS.InputPins()
        self.addCleanup(pins.close)
        return pins

    def test_symlink_preserves_source_metadata_active_pins_and_cached_hash(self):
        pins = self.pins()
        expected = pins.pin(self.source, static=True)
        before = metadata(self.source)
        result = BORROW.borrow_input(self.source, self.destination)
        self.assertEqual(metadata(self.source), before)
        self.assertTrue(pins.unchanged())
        self.assertTrue(self.destination.is_symlink())
        self.assertTrue(os.path.samefile(self.source, self.destination))
        self.assertEqual(result['method'], 'file-symlink')
        self.assertFalse(result['content_authenticated'])
        cached = self.pins()
        self.assertEqual(cached.pin(self.source, static=True,
                                   prior=pins.static_inputs[str(self.source)]), expected)
        self.assertEqual(cached.bytes_read, 0)
        self.assertTrue(cached.unchanged())

    def test_existing_file_or_broken_link_is_never_overwritten(self):
        self.destination.write_bytes(b'keep')
        with self.assertRaises(FileExistsError):
            BORROW.borrow_input(self.source, self.destination)
        self.assertEqual(self.destination.read_bytes(), b'keep')
        self.destination.unlink()
        self.destination.symlink_to(self.root / 'absent')
        original_link = os.readlink(self.destination)
        with self.assertRaises(FileExistsError):
            BORROW.borrow_input(self.source, self.destination)
        self.assertEqual(os.readlink(self.destination), original_link)

    def test_failed_symlink_never_falls_back_or_changes_source(self):
        before = metadata(self.source)
        with patch.object(BORROW.os, 'symlink', side_effect=PermissionError('fixture denied')), \
                patch.object(BORROW.os, 'link') as hardlink:
            with self.assertRaisesRegex(OSError, 'No hardlink/copy fallback'):
                BORROW.borrow_input(self.source, self.destination)
            hardlink.assert_not_called()
        self.assertFalse(os.path.lexists(self.destination))
        self.assertEqual(metadata(self.source), before)
        with self.assertRaises(ValueError):
            BORROW.borrow_input(self.root, self.destination)

    def test_read_only_source_attributes_are_preserved(self):
        os.chmod(self.source, stat.S_IREAD)
        self.addCleanup(os.chmod, self.source, stat.S_IREAD | stat.S_IWRITE)
        before = metadata(self.source)
        BORROW.borrow_input(self.source, self.destination)
        self.assertEqual(metadata(self.source), before)
        self.assertEqual(self.destination.read_bytes(), b'small fixture input')

    def test_hardlink_reproduces_change_time_cache_invalidation_without_attribute_write(self):
        pins = self.pins()
        pins.pin(self.source, static=True)
        before = metadata(self.source)
        os.link(self.source, self.destination)
        after = metadata(self.source)
        self.assertEqual(after['attributes'], before['attributes'])
        self.assertEqual(after['links'], before['links'] + 1)
        # NT ChangeTime may collide: link count is an independent identity check.
        self.assertFalse(pins.unchanged())
        cached = self.pins()
        cached.pin(self.source, static=True, prior=pins.static_inputs[str(self.source)])
        self.assertEqual(cached.bytes_read, self.source.stat().st_size)

    def test_same_change_time_hardlink_invalidates_held_pin_and_cached_digest(self):
        # Deterministically model Windows creation time plus a ChangeTime collision;
        # all other identity fields, including the real link count, remain observed.
        original_identity = PINS.identity
        creation = self.source.stat().st_ctime_ns
        def fixed_creation(stat):
            result = original_identity(stat)
            result['st_ctime_ns'] = creation
            return result
        with patch.object(PINS, 'identity', side_effect=fixed_creation), \
                patch.object(PINS, 'change_time', return_value=123456):
            pins = self.pins()
            digest = pins.pin(self.source, static=True)
            prior = pins.static_inputs[str(self.source)]
            before = metadata(self.source)
            os.link(self.source, self.destination)
            after = metadata(self.source)
            self.assertEqual(after['changed'], before['changed'])
            self.assertEqual({k: v for k, v in after['identity'].items() if k != 'st_nlink'},
                             {k: v for k, v in before['identity'].items() if k != 'st_nlink'})
            self.assertFalse(pins.unchanged())
            cached = self.pins()
            self.assertEqual(cached.pin(self.source, static=True, prior=prior), digest)
            self.assertEqual(cached.bytes_read, self.source.stat().st_size)
            self.assertEqual(cached.static_inputs[str(self.source)]['source'], 'hashed-this-run')
            self.assertTrue(cached.unchanged())
            self.destination.unlink()
            self.assertFalse(cached.unchanged())

    def test_legacy_identity_without_link_count_rehashes_then_reuses(self):
        pins = self.pins()
        digest = pins.pin(self.source, static=True)
        prior = dict(pins.static_inputs[str(self.source)])
        prior['identity'] = dict(prior['identity'])
        del prior['identity']['st_nlink']
        updated = self.pins()
        self.assertEqual(updated.pin(self.source, static=True, prior=prior), digest)
        self.assertEqual(updated.bytes_read, self.source.stat().st_size)
        self.assertEqual(updated.static_inputs[str(self.source)]['source'], 'hashed-this-run')
        reused = self.pins()
        self.assertEqual(reused.pin(self.source, static=True,
                                   prior=updated.static_inputs[str(self.source)]), digest)
        self.assertEqual(reused.bytes_read, 0)
        self.assertTrue(reused.unchanged())

    def test_parallel_freezes_do_not_modify_borrowed_inputs_or_invalidate_pins(self):
        for name in ('.tools', 'reference', 'analysis', 'src'):
            (self.root / name).mkdir()
        iso = self.root / 'reference/disc.iso'
        codec = self.root / '.tools/ffmpeg.exe'
        iso.write_bytes(b'fake ISO');codec.write_bytes(b'fake FFmpeg')
        (self.root / 'analysis/disc-baseline.json').write_text('{}')
        (self.root / 'src/main.c').write_text('int main(void) { return 0; }\n')
        (self.root / '.gitignore').write_text('/.work/\n/.tools/\n/reference/\n/analysis/\n')
        subprocess.run(['git', 'init', '-q', str(self.root)], check=True)
        pins = self.pins()
        for path in (iso, codec):
            pins.pin(path, static=True)
        before = {str(path): metadata(path) for path in (iso, codec)}
        # Separate CLI processes exercise the real freezer/junction calls.
        script = (
            "import sys,importlib.util;from pathlib import Path;"
            "sys.path.insert(0,sys.argv[1]);"
            "s=importlib.util.spec_from_file_location('freeze',Path(sys.argv[1])/'freeze-source.py');"
            "m=importlib.util.module_from_spec(s);s.loader.exec_module(m);"
            "m.PROJECT=Path(sys.argv[2]);m.SCRATCH=m.PROJECT/'.work';"
            "sys.argv=['freeze-source.py','--destination',sys.argv[3]];m.main()")
        command = [sys.executable, '-B', '-c', script, str(TOOLS), str(self.root)]
        with concurrent.futures.ThreadPoolExecutor(2) as pool:
            results = list(pool.map(lambda n: subprocess.run(
                command + [str(self.root / '.work' / str(n))],
                capture_output=True, text=True), range(2)))
        for result in results:
            self.assertEqual(result.returncode, 0, result.stderr)
            receipt = json.loads((Path(result.stdout.strip()) / 'analysis/source-snapshot.json').read_bytes())
            self.assertNotIn('reference/disc.iso', receipt['source_sha256'])
            self.assertNotIn('.tools/ffmpeg.exe', receipt['source_sha256'])
        self.assertEqual({str(path): metadata(path) for path in (iso, codec)}, before)
        self.assertTrue(pins.unchanged())
        for path in (iso, codec):
            BORROW.borrow_input(path, self.root / path.name)
            cached = self.pins()
            cached.pin(path, static=True, prior=pins.static_inputs[str(path)])
            self.assertEqual(cached.bytes_read, 0)
        self.assertTrue(pins.unchanged())


if __name__ == '__main__':
    unittest.main()
