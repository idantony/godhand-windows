"""Ordinary observation exports use existing QA readers without QA controls."""
import importlib.util
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

PROJECT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(PROJECT / "tools"))
from workspace_paths import work_root


@unittest.skipUnless(os.name == "nt", "Windows platform compilation")
class OrdinaryMediaObservationTests(unittest.TestCase):
    def test_compilation_and_observed_protocol(self):
        toolchain_project = next(
            (root for root in (PROJECT, *PROJECT.parents)
             if (root / ".tools/zig-x86_64-windows-0.17.1/zig.exe").is_file()),
            None,
        )
        if toolchain_project is None:
            self.skipTest("Project Zig toolchain is not installed")
        compiler = (toolchain_project / ".tools").resolve() / "zig-x86_64-windows-0.17.1/zig.exe"
        work = work_root(toolchain_project)
        scratch = work / "tool-tests"
        scratch.mkdir(parents=True, exist_ok=True)
        with tempfile.TemporaryDirectory(prefix="ordinary-media-", dir=scratch) as temporary:
            folder = Path(temporary)
            env = os.environ.copy()
            env["ZIG_GLOBAL_CACHE_DIR"] = str(
                Path(env.get("ZIG_GLOBAL_CACHE_DIR", work / "cache/zig-global")).resolve()
            )
            env["ZIG_LOCAL_CACHE_DIR"] = str(folder / "cache")
            for key in ("TEMP", "TMP", "TMPDIR"):
                env[key] = temporary
            fixture = folder / "fixture.c"
            executable = folder / "fixture.exe"
            fixture.write_text(
                '#include "native_media_observation.h"\n'
                "int main(void) {\n"
                "    unsigned long polls[91];\n"
                "    for (unsigned i = 0; i < 91; i++) polls[i] = i * 2;\n"
                "    if (gh_native_media_observation_enabled()) {\n"
                "        gh_native_media_observe_wait(459, 1, 0, 256, 5, 2, 1, 5, 0);\n"
                "        gh_native_media_observe_wait(471, 1, 0, 256, 5, 2, 1, 0, 1);\n"
                "        gh_native_media_observe_movie(polls, 91);\n"
                "    }\n"
                "    return 0;\n"
                "}\n",
                encoding="utf-8",
            )

            def compile_source(arguments):
                result = subprocess.run(
                    [str(compiler), "cc", "-Wall", "-Werror=format", *arguments],
                    env=env, capture_output=True, text=True, timeout=60,
                )
                self.assertEqual(result.returncode, 0, result.stderr)

            compile_source([
                "-I", str(PROJECT / "src/platform"), str(fixture), "-o", str(executable),
            ])
            for mode in ([], ["-DGH_NATIVE_STARTUP_QA=1"]):
                for name in ("startup_host", "video_player"):
                    compile_source([
                        *mode, "-c", str(PROJECT / f"src/platform/{name}.c"),
                        "-o", str(folder / (name + str(len(mode)) + ".obj")),
                    ])
            for name in ("startup_host", "video_player"):
                result = subprocess.run(
                    [str(compiler), "cc", "-E", str(PROJECT / f"src/platform/{name}.c")],
                    env=env, capture_output=True, text=True, timeout=60,
                )
                self.assertEqual(result.returncode, 0, result.stderr)
                self.assertNotIn("GODHAND_QA_SOUND_EXIT_TAPE", result.stdout)
                self.assertNotIn("GODHAND_QA_MOVIE0_POLL_SCHEDULE", result.stdout)
            for value in (None, "0", "true", "1"):
                runenv = env.copy()
                runenv.pop("GODHAND_TRACE_NATIVE_INPUT", None)
                # Even injected QA paths must not be read by the ordinary observer.
                runenv["GODHAND_QA_SOUND_EXIT_TAPE"] = "missing-file"
                runenv["GODHAND_QA_MOVIE0_POLL_SCHEDULE"] = "missing-file"
                if value is not None:
                    runenv["GODHAND_TRACE_NATIVE_INPUT"] = value
                result = subprocess.run(
                    [str(executable)], env=runenv, capture_output=True, timeout=10,
                )
                self.assertEqual(result.returncode, 0, result.stderr)
                if value != "1":
                    self.assertEqual(result.stderr, b"")
                    continue
                log = folder / "observed.log"
                log.write_bytes(result.stderr)
                spec = importlib.util.spec_from_file_location(
                    "sound_exit", PROJECT / "tools/sound_exit_schedule.py",
                )
                module = importlib.util.module_from_spec(spec)
                spec.loader.exec_module(module)
                self.assertEqual(module.records(log), [
                    (459, 1, 0, 256, 5, 2, 1, 5, 0),
                    (471, 1, 0, 256, 5, 2, 1, 0, 1),
                ])
                spec = importlib.util.spec_from_file_location(
                    "movie0", PROJECT / "tools/movie0_polls.py",
                )
                movie = importlib.util.module_from_spec(spec)
                spec.loader.exec_module(movie)
                self.assertEqual(
                    movie.recorded_movie_polls(log),
                    "".join(f"{n}\n" for n in range(0, 182, 2)).encode(),
                )


if __name__ == "__main__":
    unittest.main()
