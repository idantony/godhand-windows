"""Source guard checks; C++ compilation remains in the shared build workflow."""
from pathlib import Path
import re
import unittest

SOURCE = (Path(__file__).resolve().parents[2] / "src/platform/startup_host.c").read_text()
START = SOURCE.index('    const int qa_wheel_saved_errno=errno;')
END = SOURCE.index('\n#endif', START)
BLOCK = SOURCE[START:END]

class RouletteObservation(unittest.TestCase):
    def test_explicit_qa_opt_in_preserves_legacy_room(self):
        self.assertEqual(SOURCE.rfind('#ifdef GH_NATIVE_STARTUP_QA',0,START),SOURCE.rfind('#if',0,START))
        self.assertIn('getenv("GODHAND_QA_R103_ROULETTE_TRACE")',BLOCK)
        self.assertIn('!strcmp(qa_r103_wheel_setting,"1")',BLOCK)
        self.assertIn('h->work.room==0x103&&qa_r103_wheel_setting',BLOCK)
        self.assertIn('(h->work.room==0x100||qa_r103_wheel)&&h->game_loop.game_state[0]==4',BLOCK)
        self.assertIn('if(h->work.room==0x100&&s.title_player',BLOCK)
        self.assertIn('qa_r103_wheel?"QA_R103_ROULETTE":"QA_R100_ROULETTE"',BLOCK)

    def test_wheel_reads_only_existing_original_fields_and_result(self):
        wheel = BLOCK[BLOCK.index('        const uint64_t qa_wheel_epoch='):]
        calls = set(re.findall(r'\b(gh_[A-Za-z0-9_]+)\s*\(',wheel))
        self.assertEqual(calls,{'gh_game_services_ui_resource_epoch','gh_game_cockpit_fields','gh_game_cockpit_roulette_result_001451e0'})
        self.assertNotIn('fprintf(stdout',wheel)
        self.assertNotIn('memcpy(wheel',wheel)
        self.assertIn('count<=35&&(!count||cursor<count)',wheel)
        self.assertIn('((cursor+1u)%count)',wheel)
        self.assertIn('confirmed,(unsigned long long)qa_wheel_epoch',wheel)
        self.assertIn('h->qa_r100_roulette_observed=0;',wheel)
        self.assertIn('h->qa_roulette_ui_epoch!=qa_wheel_epoch',wheel)
        self.assertIn('errno=qa_wheel_saved_errno;',wheel)
        self.assertIn('fesetenv(&qa_wheel_env)',wheel)

if __name__ == '__main__': unittest.main()
