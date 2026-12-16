"""Exercise the real Windows QA pad tape parser without game media."""

import os
from pathlib import Path
import subprocess
import tempfile
import unittest


PROJECT = Path(__file__).resolve().parents[2]
HEADER = "tick,move,buttons,left_x,left_y,right_x,right_y,connected"
SAMPLE = "100,32768,-32768,32767,4,-9,1"
DRIVER = r'''
#include "src/platform/startup_qa_r100_pad_tape.h"
#include <filesystem>

int wmain(int argc, wchar_t **argv)
{
    if (argc != 12) return 1;
    QAR100PadTape legacy, extended, routed;
    if (!routed.load(std::filesystem::path(argv[3]))) return 6;
    if (!legacy.load(std::filesystem::path(argv[1])) ||
        !extended.load(std::filesystem::path(argv[2]))) return 2;
    for (int index = 4; index < argc; ++index) {
        QAR100PadTape malformed;
        if (malformed.load(std::filesystem::path(argv[index]))) return 3;
    }

    gh_startup_snapshot state = {};
    state.current_room = 0x100;
    state.game_state = 4;
    state.event_number = 1;
    state.event_state = 1;
    state.player_updates_completed = 100;
    legacy.sample(state);
    routed.sample(state);
    extended.sample(state);
    state.event_state = 0;

    const auto old_pad = legacy.sample(state);
    if (old_pad.buttons != 32768 || old_pad.left_x != -32768 || old_pad.left_y != 32767 ||
        old_pad.right_x != 4 || old_pad.right_y != -9 || old_pad.connected != 1 ||
        old_pad.left_trigger || old_pad.right_trigger) return 4;
    const unsigned left[] = {31, 0, 0, 255};
    const unsigned right[] = {255, 0, 0, 64};
    for (unsigned index = 0; index < 4; ++index) {
        const auto pad = extended.sample(state);
        if (pad.left_trigger != left[index] || pad.right_trigger != right[index]) return 5;
    }
    state.current_room = 0x105;
    state.player_hp = 18;
    state.player_updates_completed = 102;
    if (routed.sample(state).buttons) return 7;  // No R100 gameplay sampled yet.
    state.current_room = 0x100;
    state.player_updates_completed = 100;
    if (routed.sample(state).buttons != 32768) return 8;
    state.player_updates_completed = 102;
    state.current_room = 3;
    if (routed.sample(state).buttons) return 9;
    state.current_room = 0x105;
    state.event_state = 1;
    if (routed.sample(state).buttons) return 10;
    state.event_state = 0;
    state.player_hp = 0;
    if (routed.sample(state).buttons) return 11;
    state.player_hp = 18;
    state.player_state[0] = 2;
    if (routed.sample(state).buttons) return 12;
    state.player_state[0] = 0;
    for (unsigned index = 0; index < 4; ++index) {
        auto pad = routed.sample(state);
        if (pad.buttons != 512 || pad.left_trigger != left[index] || pad.right_trigger != right[index]) return 13;
    }
    if (extended.sample(state).buttons) return 14;
    ++state.player_updates_completed;
    if (routed.sample(state).buttons) return 15;
    state.player_updates_completed = 104;
    state.current_room = 2;
    state.event_state = 1;
    if (routed.sample(state).buttons) return 16;
    state.save_map_active = 1;
    state.save_map_phase = 4;
    state.scene_frame_ready = 1;
    if (routed.sample(state).buttons) return 17;
    state.save_map_phase = 5;
    state.scene_frame_ready = 0;
    if (routed.sample(state).buttons) return 18;
    state.scene_frame_ready = 1;
    if (routed.sample(state).buttons != 2 || routed.sample(state).buttons) return 19;
    state.save_map_selected = 1;
    if (routed.sample(state).buttons != 4096 || routed.sample(state).buttons) return 20;
    ++state.player_updates_completed;
    if (routed.sample(state).buttons) return 21;
    return 0;
}
'''


class PadTapeTests(unittest.TestCase):
    @unittest.skipUnless(os.name == "nt", "requires the native Windows QA parser build")
    def test_trigger_tape_width_range_and_same_move_sampling(self):
        work = (PROJECT / ".tools").resolve().parent / ".work"
        scratch = work / "tests/qa-pad-tape"
        scratch.mkdir(parents=True, exist_ok=True)
        with tempfile.TemporaryDirectory(dir=scratch, prefix="pad-tape-") as directory:
            folder = Path(directory).resolve()
            self.assertIn(scratch.resolve(), folder.parents)
            source = folder / "driver.cpp"
            source.write_text(DRIVER, encoding="utf-8")
            exe = folder / "driver.exe"
            compiler = PROJECT / ".tools/zig-x86_64-windows-0.17.1/zig.exe"
            built = subprocess.run([str(compiler), "c++", "-target", "x86_64-windows-gnu",
                "-std=c++17", "-Wall", "-Wextra", "-Werror", "-municode",
                "-I", str(PROJECT), str(source), "-o", str(exe)],
                cwd=folder, capture_output=True, text=True, timeout=60, env={
                    **os.environ, "ZIG_GLOBAL_CACHE_DIR": str(work / "cache/zig-global"),
                    "ZIG_LOCAL_CACHE_DIR": str(folder / "zig-local"),
                })
            self.assertEqual(built.returncode, 0, built.stderr)

            extended = HEADER + ",left_trigger,right_trigger"
            extended_rows = [f"{tick},{SAMPLE},{left},{right}"
                             for tick, left, right in ((10, 31, 255), (11, 0, 0), (12, 0, 0), (13, 255, 64))]
            row = f"10,{SAMPLE}"
            routed = extended + ",room"
            opening = row + ",0,0,256"
            continuation = [f"{tick},102,512,0,0,0,0,1,{left},{right},261"
                            for tick, left, right in ((15, 31, 255), (16, 0, 0), (17, 0, 0), (18, 255, 64))]
            menu = [f"{tick},104,{buttons},0,0,0,0,1,0,0,2"
                    for tick, buttons in ((20, 2), (21, 0), (22, 4096), (23, 0))]
            rows = [
                ("legacy.csv", HEADER, [row]),
                ("扳机.csv", extended, extended_rows),
                ("route.csv", routed, [opening, *continuation, *menu]),
                ("no-start.csv", routed, continuation),
                ("same-move.csv", routed, [opening, continuation[0].replace(",102,", ",100,")]),
                ("negative-room.csv", routed, [opening, continuation[0].replace(",261", ",-1")]),
                ("overflow-room.csv", routed, [opening, continuation[0].replace(",261", ",65536")]),
                ("overflow.csv", extended, [row + ",256,0"]),
                ("negative.csv", extended, [row + ",0,-1"]),
                ("missing.csv", extended, [row + ",1"]),
                ("extra.csv", HEADER, [row + ",1,2"]),
            ]
            inputs = []
            for name, header, records in rows:
                path = folder / name
                path.write_text("\n".join([header, *records, ""]), encoding="utf-8")
                inputs.append(str(path))
            result = subprocess.run([str(exe), *inputs], capture_output=True, text=True, timeout=10)
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertEqual(result.stderr.count("QA_ROOM_PAD_STATE "), 8)
            self.assertEqual(result.stderr.count("QA_ROOM_MENU "), 3)
            self.assertEqual(result.stderr.count("QA_R100_PAD_STATE "), 3)


if __name__ == "__main__":
    unittest.main()
