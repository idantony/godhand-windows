"""Read-only QA observer contract, compiled against the real service types."""
import os
from pathlib import Path
import subprocess
import json
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
COMPILER = Path(".tools/zig-x86_64-windows-0.17.1/zig.exe")
PROJECT = next((p for p in (ROOT, *ROOT.parents) if (p / COMPILER).is_file()), ROOT)
ZIG = Path(os.environ.get("GH_TEST_ZIG") or PROJECT / COMPILER)

@unittest.skipUnless(os.name == "nt" and ZIG.is_file(), "Windows project Zig toolchain unavailable")
class DoorObservation(unittest.TestCase):
    def test_real_observer_is_read_only_and_trace_gated(self):
        source = (ROOT / "src/platform/game_services.c").read_text()
        start = source.index("static void qa_door_event(const gh_game_services *s,")
        end = source.index("#define QA_DOOR_EVENT", start)
        helper = source[start:end]
        guard_start = source.index("static int room_jump_locked_002c2078(")
        guard_end = source.index("\n}", guard_start) + 2
        helper += source[guard_start:guard_end]
        # Include the real service definitions but discard unrelated functions.
        read_end = source.index("\n", source.index("static uint32_t u32"))
        prefix = source[:read_end + 1]
        work = Path(os.environ.get("GODHAND_WORK_ROOT") or PROJECT / ".work")
        scratch = work / "tool-tests"
        scratch.mkdir(exist_ok=True, parents=True)
        with tempfile.TemporaryDirectory(prefix="qa-door-", dir=scratch) as directory:
            tmp = Path(directory)
            unit = tmp / "observer.c"
            unit.write_text(prefix + helper + r"""
int main(void) {
 gh_boot_work w={0};gh_screen_fade f={0};gh_game_services s={0};
 s.b.work=&w;s.b.fade=&f;w.room=0x102;
 s.door.target_room=0x103;s.door.begin_stage=3;
 f.state=1;f.count=7;f.time=30;
 gh_boot_work before=w;gh_screen_fade fade_before=f;gh_game_services service_before=s;
 static const unsigned rooms[]={0x101,0x102,0x103,0x200};
 for(unsigned i=0;i<4;i++)for(unsigned flags=0;flags<16;flags++){
  w.room=rooms[i];w.flags=flags;
  gh_boot_work saved=w;
  if(room_jump_locked_002c2078(&w)!=((flags&8u)!=0)||memcmp(&saved,&w,sizeof(w)))return 2;
 }
 w=before;
 qa_door_event(&s,"request_result",0);
 if(memcmp(&before,&w,sizeof(w))||memcmp(&fade_before,&f,sizeof(f))||memcmp(&service_before,&s,sizeof(s)))return 1;
 return 0;
}
""")
            # Relative project includes in the copied prefix resolve at its source directory.
            env = dict(os.environ)
            env.update({key: directory for key in ("TEMP", "TMP", "TMPDIR")})
            env["ZIG_GLOBAL_CACHE_DIR"] = str(work / "cache/zig-global")
            env["ZIG_LOCAL_CACHE_DIR"] = str(tmp / "local")
            exe = tmp / "observer.exe"
            compiled = subprocess.run([str(ZIG), "cc", "-target", "x86_64-windows-gnu",
                "-DGH_NATIVE_STARTUP_QA", "-ffunction-sections", "-Wl,--gc-sections",
                "-I", str(ROOT / "src/platform"), str(unit), "-o", str(exe)],
                env=env, capture_output=True, text=True, timeout=90)
            self.assertEqual(compiled.returncode, 0, compiled.stderr)
            for setting in (None, "0", "1"):
                run_env = dict(env)
                run_env.pop("GODHAND_TRACE_NATIVE_INPUT", None)
                if setting is not None:
                    run_env["GODHAND_TRACE_NATIVE_INPUT"] = setting
                result = subprocess.run([str(exe)], env=run_env, capture_output=True, text=True, check=True, timeout=10)
                self.assertEqual(result.stdout, "")
                if setting == "1":
                    row = json.loads(result.stderr.removeprefix("QA_DOOR_EVENT "))
                    self.assertEqual((row["target_room"],row["begin_stage"],row["fade_count"],row["fade_time"]),(259,3,7,30))
                else:
                    self.assertEqual(result.stderr, "")

if __name__ == "__main__":
    unittest.main()

