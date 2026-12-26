"""The voice TU is shared; recorder differences belong to a small link adapter."""
import ast
import runpy
from pathlib import Path
import sys
import unittest

PROJECT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(PROJECT / "tools"))
from compiled_objects import compilation_key, project_inputs


class SeVoiceTransportTests(unittest.TestCase):
    def test_complete_typed_forwarders_and_local_voice_aliases(self):
        names = (
            "output_play", "output_active", "output_stop", "output_voice_gain",
            "output_voice_pitch_ratio", "output_play_stereo", "output_play_q12",
            "output_play_reverb", "get_program", "sample_at",
            "decode_ps_adpcm", "decode_ps_adpcm_loop",
        )
        adapter = (PROJECT / "src/core/se_voice_transport.c").read_text(encoding="utf-8")
        header = (PROJECT / "src/core/se_voice_transport.h").read_text(encoding="utf-8")
        voice = (PROJECT / "src/core/se_voice.c").read_text(encoding="utf-8")
        for name in names:
            with self.subTest(name=name):
                fixed = "gh_se_voice_transport_" + name
                self.assertEqual(adapter.count(fixed + "("), 1)
                self.assertEqual(header.count(fixed + "("), 1)
                self.assertEqual(adapter.count("return gh_audio_" + name + "("), 1)
                self.assertEqual(voice.count("#define gh_audio_" + name + " " + fixed + "\n"), 1)
        # A single immutable ABI, not a shared runtime callback table.
        self.assertNotIn("#if", adapter)
        self.assertNotIn("se_voice.h", header)

    def test_all_recorder_builds_compile_only_adapter_and_default_is_archived(self):
        source = (PROJECT / "tools/build-native.py").read_text(encoding="utf-8")
        calls = []
        for node in ast.walk(ast.parse(source)):
            if (isinstance(node, ast.Call) and isinstance(node.func, ast.Name)
                    and node.func.id == "compile_object" and len(node.args) >= 2
                    and isinstance(node.args[1], ast.Constant)
                    and node.args[1].value in ("src/core/se_voice.c", "src/core/se_voice_transport.c")):
                calls.append(node.args[1].value)
        # Boundary loop supplies two variants; the other three calls supply
        # base recording, sequence recording and R801 recording.
        self.assertEqual(calls, ["src/core/se_voice_transport.c"] * 4)
        modules = runpy.run_path(str(PROJECT / "tools/native_modules.py"))["NATIVE_MODULES"]
        self.assertEqual(modules.count(("se_voice", "src/core/se_voice.c")), 1)
        self.assertEqual(modules.count(("se_voice_transport", "src/core/se_voice_transport.c")), 1)

    def test_adapter_cache_tracks_header_flags_and_toolchain_but_not_voice_logic(self):
        adapter = "src/core/se_voice_transport.c"
        hashes, includes, volatile = project_inputs(PROJECT, [adapter])
        self.assertIn("src/core/se_voice_transport.h", hashes)
        self.assertNotIn("src/core/se_voice.c", hashes)
        recipe = ["cc", "-O2", "-c", adapter,
                  "-Dgh_audio_output_play=__wrap_gh_audio_output_play"]
        def key(values=hashes, flags=recipe, compiler="test-compiler"):
            return compilation_key(compiler, flags, adapter, values, includes, volatile)
        baseline = key()
        self.assertIsNotNone(baseline)
        irrelevant = dict(hashes, **{"src/core/se_voice.c": "changed-game-logic"})
        self.assertEqual(baseline, key(irrelevant))
        changed_header = dict(hashes)
        changed_header["src/core/se_voice_transport.h"] = "changed-ABI"
        self.assertNotEqual(baseline, key(changed_header))
        self.assertNotEqual(baseline, key(flags=[*recipe, "-Dgh_audio_output_stop=other_stop"]))
        self.assertNotEqual(baseline, key(compiler="different-compiler"))


if __name__ == "__main__":
    unittest.main()
