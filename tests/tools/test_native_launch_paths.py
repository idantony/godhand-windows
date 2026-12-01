"""Exercise only zero-argument platform discovery; no renderer or game is linked."""
import os
from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
WORK = (ROOT / ".tools").resolve().parent / ".work"


@unittest.skipUnless(os.name == "nt", "Windows executable and card-directory APIs")
class NativeLaunchPathsTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        scratch = WORK / "tests/native-launch-paths"
        scratch.mkdir(parents=True, exist_ok=True)
        cls.temporary = tempfile.TemporaryDirectory(dir=scratch)
        cls.addClassCleanup(cls.temporary.cleanup)
        cls.folder = Path(cls.temporary.name)
        source = cls.folder / "probe.cpp"
        cls.executable = cls.folder / "platform-path-probe.exe"
        helper = (ROOT / "src/platform/native_launch_paths.h").as_posix()
        utf8 = (ROOT / "src/platform/windows_utf8_argument.h").as_posix()
        source.write_text(f'#include "{helper}"\n#include "{utf8}"\n' + r'''
#include <cstdio>
#include <cstdlib>
#include <memory>
static void print(const std::filesystem::path &path) {
    std::unique_ptr<char, decltype(&std::free)> text(
        gh_windows_utf8_argument(path.c_str()), &std::free);
    if (text) std::puts(text.get());
}
int wmain(int argc, wchar_t **argv) {
    if (argc != 2) return 2;
    std::wstring error;
    if (std::wstring(argv[1]) == L"--module") {
        std::filesystem::path executable;
        if (!gh_native_executable_path(executable, error)) return 2;
        print(executable);
        return 0;
    }
    gh_native_launch_paths paths;
    if (!gh_native_default_launch(argv[1], paths, error)) return 2;
    print(paths.iso);
    print(paths.ffmpeg);
    print(paths.profile);
    return 0;
}
''', encoding="utf-8")
        environment = dict(os.environ)
        environment.update(
            ZIG_GLOBAL_CACHE_DIR=str(WORK / "cache/zig-global"),
            ZIG_LOCAL_CACHE_DIR=str(cls.folder / "compiler-cache"),
            TEMP=str(cls.folder), TMP=str(cls.folder),
        )
        compiler = (ROOT / ".tools").resolve() / "zig-x86_64-windows-0.17.1/zig.exe"
        result = subprocess.run([
            str(compiler), "c++", "-std=c++17", "-Wall", "-Wextra", "-Werror",
            "-municode", str(source), "-o", str(cls.executable),
        ], env=environment, capture_output=True, text=True)
        if result.returncode:
            raise AssertionError(result.stdout + result.stderr)

    def setUp(self):
        temporary = tempfile.TemporaryDirectory(dir=self.folder)
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name)
        self.unrelated = self.root / "unrelated working directory"
        self.unrelated.mkdir()

    def file(self, path, content=b"fixture"):
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(content)
        return path

    def portable(self, directory):
        executable = self.file(directory / "godhand-windows.exe")
        self.file(directory / "original.ISO")
        self.file(directory / "ffmpeg.exe")
        return executable

    def project(self):
        root = self.root / "project"
        executable = self.file(root / ".work/builds/main/build/windows-native/godhand-windows.exe")
        self.file(root / "original.iso")
        self.file(root / ".tools/ffmpeg-one/bin/ffmpeg.exe")
        return root, executable

    def launch(self, executable):
        return subprocess.run([str(self.executable), str(executable)], cwd=self.unrelated,
                              capture_output=True, encoding="utf-8")

    def test_portable_unicode_is_cwd_independent_and_creates_only_empty_card(self):
        directory = self.root / "便携 游戏目录"
        executable = self.portable(directory)
        result = self.launch(executable)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stdout.splitlines(), [str(directory / "original.ISO"),
                         str(directory / "ffmpeg.exe"), str(directory / "saves/slot0")])
        self.assertEqual(list((directory / "saves/slot0").iterdir()), [])
        self.assertFalse((self.unrelated / "saves").exists())
        saved = self.file(directory / "saves/slot0/existing-card", b"preserve")
        self.assertEqual(self.launch(executable).returncode, 0)
        self.assertEqual(saved.read_bytes(), b"preserve")

    def test_exact_project_layout_and_complete_portable_override(self):
        root, executable = self.project()
        self.file(root / "nested/ignored.iso")
        result = self.launch(executable)
        self.assertEqual(result.returncode, 0)
        self.assertEqual(result.stdout.splitlines(), [str(root / "original.iso"),
                         str(root / ".tools/ffmpeg-one/bin/ffmpeg.exe"), str(root / "saves/slot0")])
        self.portable(executable.parent)
        result = self.launch(executable)
        self.assertEqual(result.returncode, 0)
        self.assertEqual(result.stdout.splitlines()[0], str(executable.parent / "original.ISO"))
        self.assertEqual(result.stdout.splitlines()[2], str(executable.parent / "saves/slot0"))

    def test_ambiguous_missing_and_empty_resources_fail_without_creating_card(self):
        for failure in ("two-isos", "empty-iso", "missing-ffmpeg", "empty-ffmpeg", "nested-only"):
            with self.subTest(failure=failure):
                directory = self.root / failure
                executable = self.portable(directory)
                if failure == "two-isos":
                    self.file(directory / "second.iso")
                elif failure == "empty-iso":
                    self.file(directory / "original.ISO", b"")
                elif failure == "empty-ffmpeg":
                    self.file(directory / "ffmpeg.exe", b"")
                elif failure == "missing-ffmpeg":
                    (directory / "ffmpeg.exe").unlink()
                else:
                    (directory / "original.ISO").rename(directory / "nested.iso.tmp")
                    self.file(directory / "nested/original.iso")
                self.assertEqual(self.launch(executable).returncode, 2)
                self.assertFalse((directory / "saves").exists())

    def test_project_ambiguous_tools_or_iso_and_other_build_layout_are_rejected(self):
        root, executable = self.project()
        packaged = root / ".tools/ffmpeg-one/bin/ffmpeg.exe"
        packaged.unlink()
        self.assertEqual(self.launch(executable).returncode, 2)
        self.file(packaged)
        extra = self.file(root / ".tools/ffmpeg-two/bin/ffmpeg.exe")
        self.assertEqual(self.launch(executable).returncode, 2)
        extra.unlink()
        self.file(root / "second.iso")
        self.assertEqual(self.launch(executable).returncode, 2)
        other = self.file(root / ".work/builds/test-tools/build/windows-native/program.exe")
        self.assertEqual(self.launch(other).returncode, 2)
        self.assertFalse((root / "saves").exists())

    def test_file_at_card_directory_is_preserved_and_rejected(self):
        for name in ("saves", "saves/slot0"):
            with self.subTest(name=name):
                directory = self.root / name.replace("/", "-")
                executable = self.portable(directory)
                blocker = self.file(directory / name, b"keep existing file")
                self.assertEqual(self.launch(executable).returncode, 2)
                self.assertEqual(blocker.read_bytes(), b"keep existing file")

    def test_default_card_reparse_point_is_rejected_without_following_it(self):
        directory = self.root / "portable"
        executable = self.portable(directory)
        target = self.root / "other directory"
        target.mkdir()
        junction = subprocess.run([
            os.environ["COMSPEC"], "/d", "/c", "mklink", "/J",
            str(directory / "saves"), str(target),
        ], capture_output=True)
        self.assertEqual(junction.returncode, 0, junction.stdout + junction.stderr)
        self.assertEqual(self.launch(executable).returncode, 2)
        self.assertEqual(list(target.iterdir()), [])

    def test_concurrent_empty_card_creation_succeeds(self):
        executable = self.portable(self.root / "concurrent")
        command = [str(self.executable), str(executable)]
        first = subprocess.Popen(command, cwd=self.unrelated, stdout=subprocess.PIPE)
        second = subprocess.Popen(command, cwd=self.unrelated, stdout=subprocess.PIPE)
        first.communicate(timeout=10)
        second.communicate(timeout=10)
        self.assertEqual((first.returncode, second.returncode), (0, 0))
        self.assertEqual(list((executable.parent / "saves/slot0").iterdir()), [])

    def test_invalid_executable_paths_and_actual_module_path(self):
        for path in ("", "relative.exe", str(self.root / "absent.exe"), str(self.root)):
            with self.subTest(path=path):
                self.assertEqual(self.launch(path).returncode, 2)
        result = self.launch("--module")
        self.assertEqual(result.returncode, 0)
        self.assertEqual(Path(result.stdout.strip()).resolve(), self.executable.resolve())


if __name__ == "__main__":
    unittest.main()
