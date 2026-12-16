import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
ZIG = Path(os.environ.get("GH_TEST_ZIG") or shutil.which("zig") or "__no_zig__")

@unittest.skipUnless(ZIG.is_file(), "set GH_TEST_ZIG to run the native observer regression")
class WaveTrace(unittest.TestCase):
    def test_completed_results_epoch_unknown_dedup_and_no_game_mutation(self):
        source = (ROOT / "src/platform/game_services.c").read_text()
        prefix = source[:source.index("\n", source.index("static uint32_t u32")) + 1]
        observer = (ROOT / "src/platform/game_services_r103_wave_trace.inc").read_text()
        with tempfile.TemporaryDirectory(prefix="r103-observer-") as directory:
            tmp = Path(directory)
            unit = tmp / "observer.c"
            unit.write_text(prefix + observer + r"""
int main(void){
 gh_boot_work w={0};gh_game_services s={0};s.b.work=&w;w.room=0x103;
 s.module.bound=1;s.module.room=0x103;s.r103_initialized=1;s.observation_room_epoch=7;
 s.r103_initialized=0;qa_r103_wave_result(&s,"incomplete_owner",-1,-1,0);
 if(s.qa_r103_epoch)return 4;
 s.r103_initialized=1;
 gh_boot_work before=w;gh_game_services service_before=s;
 errno=EDOM;fesetround(FE_DOWNWARD);feraiseexcept(FE_INVALID);
 int exceptions=fetestexcept(FE_ALL_EXCEPT);
 qa_r103_wave_result(&s,"room_ready",-1,-1,0);
 qa_r103_wave_result(&s,"wave_begin",0,-1,0);
 qa_r103_wave_result(&s,"dead_poll",-1,2,0);
 qa_r103_wave_result(&s,"dead_poll",-1,2,0); /* stable poll emits nothing */
 for(int stamp=2;stamp<8;stamp++)qa_r103_wave_result(&s,"dead_poll",-1,stamp,1);
 qa_r103_wave_result(&s,"boss_ready",3,-1,0);
 qa_r103_wave_result(&s,"dead_poll",-1,0,0);
 qa_r103_wave_result(&s,"dead_poll",-1,1,0);
 qa_r103_wave_result(&s,"reinforcements_ready",4,-1,0);
 qa_r103_wave_result(&s,"dead_poll",-1,8,0);
 qa_r103_wave_result(&s,"dead_poll",-1,8,0);
 qa_r103_wave_result(&s,"dead_poll",-1,8,1);
 qa_r103_wave_result(&s,"dead_poll",-1,9,0);
 s.observation_room_epoch=8;
 qa_r103_wave_result(&s,"room_ready",-1,-1,0);
 for(int stamp=2;stamp<8;stamp++)qa_r103_wave_result(&s,"dead_poll",-1,stamp,0);
 if(errno!=EDOM||fegetround()!=FE_DOWNWARD||fetestexcept(FE_ALL_EXCEPT)!=exceptions)return 3;
 s.qa_r103_epoch=0;s.qa_r103_known=s.qa_r103_dead=s.qa_r103_waves=0;s.observation_room_epoch=7;
 if(memcmp(&service_before,&s,sizeof(s))||memcmp(&before,&w,sizeof(w)))return 1;
 return 0;
}
""")
            env = dict(os.environ)
            env["ZIG_LOCAL_CACHE_DIR"] = str(tmp / "local")
            exe = tmp / "observer.exe"
            subprocess.run([str(ZIG),"cc","-DGH_NATIVE_STARTUP_QA","-I",str(ROOT / "src/platform"),str(unit),"-o",str(exe)],env=env,check=True,capture_output=True)
            for setting in (None,"0","1"):
                run_env = dict(env); run_env.pop("GODHAND_QA_R103_WAVE_TRACE",None)
                if setting is not None: run_env["GODHAND_QA_R103_WAVE_TRACE"] = setting
                result = subprocess.run([str(exe)],env=run_env,check=True,capture_output=True,text=True)
                self.assertEqual(result.stdout,"")
                if setting != "1":
                    self.assertEqual(result.stderr,""); continue
                rows = [json.loads(line.removeprefix("QA_R103_WAVE_TRACE ")) for line in result.stderr.splitlines()]
                self.assertEqual(len(rows),23)
                self.assertIsNone(rows[0]["six_registered"])
                self.assertEqual(rows[2]["known_stamps_mask"],4)
                self.assertIs(rows[2]["dead"],False)
                self.assertEqual(rows[8]["six_registered"],6)
                self.assertIsNone(rows[9]["both_bosses_dead"])
                self.assertIs(rows[11]["both_bosses_dead"],False)
                self.assertEqual(rows[12]["observed_wave_calls_mask"],25)
                self.assertEqual(rows[13]["stamp"],8)
                self.assertEqual(rows[14]["dead_stamps_mask"],0x1fc)
                self.assertEqual(rows[15]["known_stamps_mask"],0x3ff)
                self.assertEqual(rows[15]["six_registered"],6)
                self.assertEqual(rows[16]["room_epoch"],8)
                self.assertEqual(rows[16]["known_stamps_mask"],0)
                self.assertIsNone(rows[16]["six_registered"])
                self.assertEqual(rows[-1]["six_registered"],0)

if __name__ == "__main__": unittest.main()
