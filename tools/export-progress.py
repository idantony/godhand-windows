"""Publish an allowlisted progress summary, without local data or code dumps."""
import argparse
import datetime
import hashlib
import importlib.util
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def write_progress(target, progress):
    """Keep this early-R100 exporter from replacing later curated milestones."""
    def has_unhandled_fields(old, new):
        return isinstance(old, dict) and (
            not isinstance(new, dict) or any(
                key not in new or has_unhandled_fields(value, new[key])
                for key, value in old.items()))

    if target.exists():
        existing = json.loads(target.read_text(encoding="utf-8-sig"))
        # Later public summaries are curated independently of these early receipts.
        # Refuse rather than merge old execution facts into a newer milestone.
        stages = {
            "native-windows-original-title-scene",
            "native-windows-new-game-R100-construction",
            "native-windows-R100-object-updates",
            "native-windows-R100-player-child-update",
            "native-windows-R100-update-entry",
            "native-windows-R100-first-visible-room-frame",
            "native-windows-R100-first-player-hit",
            "native-windows-R100-world-layer-opening-fade",
        }
        if (not isinstance(existing, dict)
                or existing.get("schema_version") != progress["schema_version"]
                or existing.get("stage") not in stages
                or has_unhandled_fields(existing, progress)):
            raise SystemExit("Refusing to overwrite later or extended curated progress with the early-R100 exporter; existing progress is unchanged")
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_text(json.dumps(progress, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")


def read(name):
    return json.loads((ROOT / "analysis" / name).read_text(encoding="utf-8-sig"))


def world_layer_summary(path, source_root, execution, window_build):
    """Validate private observed pixels, exporting only a few public facts."""
    if path is None:
        return None
    observation = json.loads(Path(path).read_text(encoding="utf-8-sig"))
    if Path(observation["snapshot"]).resolve() != source_root or not observation.get("native_whole_verified"):
        raise ValueError("World observation must match the fully verified source snapshot")
    files = observation["files"]
    for name, fact in files.items():
        data = Path(name).read_bytes()
        if len(data) != fact["bytes"] or hashlib.sha256(data).hexdigest() != fact["sha256"]:
            raise ValueError("World observation file changed: " + name)
    raw = [Path(n) for n in files if n.endswith(".world.rgba")]
    composite = [Path(n) for n in files if n.endswith(".rgba") and not n.endswith(".world.rgba")]
    process = [Path(n) for n in files if n.endswith("startup-process.json")]
    if len(raw) != 1 or len(composite) != 1 or len(process) != 1:
        raise ValueError("World observation needs one raw world surface and launch receipt")
    launch = json.loads(process[0].read_text(encoding="utf-8-sig"))
    if (Path(launch["command"][0]).resolve() != Path(window_build["executable"]).resolve()
            or launch.get("executable_sha256_before") != window_build["executable_sha256"]):
        raise ValueError("World observation comes from another executable")
    pixels = raw[0].read_bytes()
    final = composite[0].read_bytes()
    nonblack = sum(pixels[i:i+3] != b"\0\0\0" for i in range(0, len(pixels), 4))
    final_nonblack = sum(final[i:i+3] != b"\0\0\0" for i in range(0, len(final), 4))
    if (len(pixels) != 512*448*4 or len(final) != len(pixels) or not nonblack or observation["packet_count"] <= 0
            or observation["packet_count"] != execution.get("world_packets_submitted")
            or observation["capture_metadata"]["scene_serial"] != execution.get("scene_frame_serial")
            or any(execution.get(k) != 0 for k in ("renderer_error", "world_gpu_error", "window_error"))):
        raise ValueError("World pixels/counters do not establish a matching error-free world layer")
    return {"scope": "original R100 world layer before UI/opening fade; not playable gameplay",
            "frame_serial": observation["capture_metadata"]["scene_serial"],
            "nonblack_world_pixels": nonblack,
            "nonblack_composite_pixels": final_nonblack,
            "opening_fade_rgba": observation["capture_metadata"]["fade_rgba"],
            "final_composite": "opaque opening fade; continuous scene frames remain unfinished" if not final_nonblack and observation["capture_metadata"].get("fade_visible") == 1 and observation["capture_metadata"]["fade_rgba"] == "FF000000" else "world-layer evidence only; final display requires separate visual verification"}


def presented_scene_summary(scratch, source_root, execution, window_build):
    """Revalidate original captures and accept only frames submitted to the window."""
    spec = importlib.util.spec_from_file_location("startup_frontier", ROOT / "tools/record-startup-frontier.py")
    startup = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(startup)
    frontier = f"{execution['frontier_module']}:{execution['frontier']}"
    proof, _ = startup.validate(source_root, scratch, expected_frontier=frontier, capture_series=True)
    observed = proof["observation"]
    if (proof["artifacts"]["executable"]["sha256"] != window_build["executable_sha256"]
            or any(observed[key] != execution[key] for key in (
                "ticks", "room", "scene_frame_serial", "scene_frames_presented", "world_packets_submitted"))):
        raise ValueError("Presented scene proof does not match the exported execution")
    if observed["room"] != "0100" or observed["game_state"] != 4:
        raise ValueError("Presented scene proof did not reach the R100 room loop")
    for frame in proof["captures"]:
        if not frame["presented"] or not frame["composite"]["nonblack_rgb_pixels"]:
            continue
        summary = {
            "scope": "original R100 room and HUD" + (" during the opening fade" if frame["fade_visible"] else ""),
            "frame_serial": frame["scene_serial"],
            "nonblack_world_pixels": frame["world"]["nonblack_rgb_pixels"],
            "nonblack_composite_pixels": frame["composite"]["nonblack_rgb_pixels"],
            "opening_fade_rgba": frame["fade_rgba"],
            "fade_active": bool(frame["fade_visible"]),
        }
        control = observed.get("control_probe")
        if control and control["motion_presented"]:
            summary["synthetic_control"] = {
                "mode": control["mode"], "first_motion_presented_frame": control["presented_motion"]["scene_serial"],
            }
        if "presented_player_damage" in observed:
            summary["presented_player_damage"] = observed["presented_player_damage"]
        return summary
    raise ValueError("No nonblack R100 composite reached the window")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, default=ROOT / "docs/progress.json",
                        help="Export this early R100 evidence to a separate JSON file if later milestones exist")
    parser.add_argument("--verified-source-root", type=Path,
                        help="Validate a recorded immutable source copy while workers continue editing")
    parser.add_argument("--world-layer-proof", type=Path,
                        help="Private hash-linked world-layer observation; exports no local images/paths")
    parser.add_argument("--presented-scene-scratch", type=Path,
                        help="Revalidate actual R100 window presentation from the captured startup run")
    args = parser.parse_args()
    source_root = args.verified_source_root.resolve() if args.verified_source_root else ROOT
    frozen = source_root != ROOT
    if frozen:
        receipt = json.loads((source_root / "analysis/source-snapshot.json").read_text(encoding="utf-8"))
        if Path(receipt["source_project"]).resolve() != ROOT or Path(receipt["snapshot"]).resolve() != source_root:
            raise SystemExit("Source snapshot receipt does not identify this project and copy")
    native = read("native-verification.json")
    differential = read("rng-differential.json")
    assets = read("asset-layout.json")
    baseline = read("disc-baseline.json")
    window = read("native-startup-window-verification.json")
    window_build = read(window["build_report"])
    if native["status"] != "passed" or differential["status"] != "passed":
        raise SystemExit("Refusing to publish a passing milestone from failed verification")
    if not native.get("source_sha256"):
        raise SystemExit("Rebuild native modules to record source fingerprints before exporting progress")
    for name, expected in native["source_sha256"].items():
        if hashlib.sha256((source_root / name).read_bytes()).hexdigest() != expected:
            raise SystemExit("Native verification is stale for changed source: " + name)
        if frozen and receipt["source_sha256"].get(name) != expected:
            raise SystemExit("Native input is not in the original immutable copy: " + name)
    if window["status"] != "passed" or hashlib.sha256((ROOT / "analysis" / window["build_report"]).read_bytes()).hexdigest() != window["build_report_sha256"]:
        raise SystemExit("Native window execution proof does not match its build")
    for name, expected in window_build["source_sha256"].items():
        if hashlib.sha256((source_root / name).read_bytes()).hexdigest() != expected:
            raise SystemExit("Window verification is stale for changed source: " + name)
        if frozen and receipt["source_sha256"].get(name) != expected:
            raise SystemExit("Window input is not in the original immutable copy: " + name)
    if hashlib.sha256(Path(window_build["executable"]).read_bytes()).hexdigest() != window["executable_sha256"]:
        raise SystemExit("Window execution binary changed after verification")
    current_dll = Path(differential["native_dll"])
    if hashlib.sha256(current_dll.read_bytes()).hexdigest() != differential["native_sha256"]:
        raise SystemExit("RNG differential report is stale for the rebuilt DLL")
    world_layer = world_layer_summary(args.world_layer_proof, source_root, window["execution"], window_build)
    presented_scene = (presented_scene_summary(args.presented_scene_scratch, source_root, window["execution"], window_build)
                       if args.presented_scene_scratch else None)
    progress = {
        "schema_version": 1,
        "verified_utc": datetime.datetime.now(datetime.timezone.utc).isoformat(),
        "stage": "native-windows-R100-object-updates" if window["execution"].get("room")=="0100" and window["execution"].get("om_updates_completed",0)>0 else ("native-windows-R100-player-child-update" if window["execution"].get("player_updates_completed", 0) > 0 and window["execution"].get("child_updates_completed", 0) > 0 else ("native-windows-R100-update-entry" if window["execution"].get("game_state") == 4 else "native-windows-new-game-R100-construction") if window["execution"].get("room") == "0100" else "native-windows-original-title-scene"),
        "playable": False,
        "original_game_scene_observed_in_native_port": presented_scene is not None,
        "presented_scene_observation": presented_scene,
        "original_world_layer_observed_before_UI": world_layer is not None or presented_scene is not None,
        "world_layer_observation": world_layer,
        "original_title_UI_scene_observed_in_native_port": window["execution"].get("scene_frames_presented", 0) > 0,
        "source_verification": "immutable authored source copy" if frozen else "current authored source",
        "strategy": "Recover readable original logic and implement native platform dependencies",
        "input": {"serial": "SLUS-21503", "version": "1.00", "region": "NTSC-U",
                  "variant": "User-provided Uncensor Patch v1.0",
                  "iso_sha256": baseline["source_iso"]["sha256"], "boot_elf_sha256": baseline["boot"]["sha256"],
                  "retail_elf_identity": False},
        "assets": {"indexed": assets["afs"]["named_file_count"], "overlays": assets["afs"]["overlay_count"],
                   "overlays_matching_upstream_manifest": assets["upstream_overlay_comparison"]["matching"],
                   "native_read_only_access_tested": True},
        "native_modules": {
            "rng": {"original_functions": ["0x0031CF78", "0x0031CF30"], "numeric_policy": "EE chop adaptation, independent of host FEnv"},
            "boot": {"original_function": "0x0030B298", "platform_callbacks_required": 12, "real_platform_adapters_complete": False},
            "room_r207": {"source_functions_recovered": 9, "scope": "Allocation/release, initialization, original empty move and verified empty-table lifecycle", "crt_helpers_pending": 0},
            "memory": {"native_allocation_tested": True, "r207_uses_real_host_backend_in_test": True,
                       "original_cHeap_capacity_and_fragmentation_verified": False},
            "tasks": {"original_functions": ["0x002D5B30", "0x002D5440", "0x002D52A0"],
                      "scope": "Slot choice, attribute inheritance, filtered visitation and native serial fiber start/sleep/exit",
                      "native_serial_backend_tested": True, "full_EE_kernel_emulated": False},
            "dvd_jobs": {"original_functions": ["0x00200CB0", "0x00201098", "0x00201108"],
                         "scope": "Real allocation/sector reads, original priority order, pressure drain and task waits"},
            "startup_task": {"original_function": "0x0030D358", "real_native_backends_connected": True,
                             "scope": "Sound-bank commit, core/language DVD reads, font/menu/ID initialization",
                             "normal_path_next_entry": "0x002AE8A8", "next_entry_available": True,
                             "current_frontier": {"module": window["execution"].get("frontier_module", "main ELF"), "address": window["execution"]["frontier"], "operation": "Bounded running title scene" if window["execution"]["frontier"] == "00000000" else "Original unresolved consumer"},
                             "alternate_original_branch": {"GameMain_case0_and_parallel_asset_loader_tested": True,
                                                           "full_native_services_tested": True,
                                                           "next_unavailable_entry": "0x" + window["execution"]["frontier"]},
                             "earlier_boot_and_complete_main_loop_run": False},
            "font": {"initializer": "0x002A4970", "scope": "Bounded MST/MSA views, glyph metrics and restricted atlas/glyph RGBA"},
            "menu_id": {"original_functions": ["0x002AE990", "0x002ACC70"],
                        "scope": "Original MSD/IDD/TBL binding, reset and global identity"},
            "game_assets": {"original_function": "0x0030D5C8", "object_table_records": 41,
                            "scope": "Actual core/room-jump/object/player reads with original branch and task waits",
                            "integrated_from_complete_game_boot": False},
            "game_gates": {"original_functions": ["0x002A6CA8", "0x002A6DA8"],
                           "scope": "Disc-change countdown and modal input conditions; draw dependencies remain mandatory"},
            "memory_card": {"scope": "Original67-entry visible UI, absent/empty-profile Control, native input mapping, real SFX, normal exit and same-slot Movie tail restart",
                            "full_Main_UI_or_save_load_complete": False},
            "id_base": {"scope": "Bounded table lookup, typed640-entry/100-job pool, actual67-entry MC initialization/link/reset and packed-message environment",
                        "full_UI_rendering_complete": False, "original_MC_boot_prompts_rendered": True},
            "id_jobs": {"scope": "Actual MC zero-rotation layout/move/color animation, ordered visible consumers, T32 indexed8 decoding and restricted original texture quads",
                        "complete_MC_window_rendered": True},
            "game_init": {"original_function": "0x002A5B18", "scope": "Concrete world/camera/enemy/object/heat/input/save initialization and separate MT generator",
                          "scene_loading_or_combat_complete": False},
            "sound": {"startup": "0x002CA798", "scope": "Owned banks, AFD-to-AFS indexes and actual MC SFX through native ADPCM/XAudio2; explicit reference DSP",
                      "ready_flags": ["0x7F", "0x7F", "0x0F"], "real_device_voice_execution_tested": True, "QA_muted": True, "full_game_audio_complete": False},
            "asset_views": {"scope": "Bounded original bundles, TIM2/TM3, static mesh and dynamic model vertex streams, native encrypted ADX decoding",
                            "complete_animation_and_rendering": False},
            "actor_model_construction": {"scope": "Original149738 parts, ordered nodes and semantic skin packet construction for actual OM00/PL00/PL01; shared149EB8 initial hierarchy and child100420/springs",
                                         "GPU_skinning_animation_or_gameplay_verified": False}},
        "native_windows_execution": {
            "scope": window["scope"], "hidden": True, "muted": True,
            "synthetic_input_fixture": True, "actual_user_input_observed": False,
            "ticks": window["execution"]["ticks"],
            "original_MC_frames_presented": window["execution"]["mc_frames_presented"],
            "Movie0_frames_presented": window["execution"]["movie_frames_presented"],
            "video_EOF_and_audio_done": window["execution"]["movie_complete"],
            "original_GameMain_state": window["execution"]["game_state"],
            "current_room": window["execution"].get("room"),
            "next_room": window["execution"].get("next_room"),
            "assets_loaded": window["execution"]["assets_loaded"],
            "original_title_scene_frames_presented": window["execution"].get("scene_frames_presented", 0),
            "bounded_execution_running": window["execution"]["host_phase"] == 0,
            "frontier": window["execution"]["frontier"],
            "frontier_module": window["execution"].get("frontier_module", "main ELF"),
            "original_world_packets_submitted": window["execution"].get("world_packets_submitted", 0),
            "player_updates_completed": window["execution"].get("player_updates_completed", 0),
            "child_updates_completed": window["execution"].get("child_updates_completed", 0),
            "object_updates_completed": window["execution"].get("om_updates_completed",0),
            "emitter_slots_active": window["execution"].get("emitter_active",0),
            "particle_slots_active": window["execution"].get("esp_active",0),
            "scene_update_stage": window["execution"].get("scene_stage"),
            "last_move_entry": window["execution"].get("last_move_entry"),
            "full_game_scene_or_gameplay_observed": False},
        "tests": {"native_build": native["status"],
                  "built_modules": native["module_names"],
                  "passed_steps": [step["name"] for step in native["steps"] if step["name"].startswith("test-") and step["returncode"] == 0],
                  "rng_differential": {"distinct_seeds": differential["distinct_seeds"], "calls_compared": differential["function_calls_compared"],
                                       "comparison": differential["comparison"], "hardware_capture": False}},
        "remaining": ["Advance original object states and continuous frames beyond the opening fade; execute R100 Scenario/Event flows" if world_layer or presented_scene else "Finish first-frame model visibility and drawing; execute original R100 Scenario/Event flows", "Earlier subsystem initialization and full main-loop integration", "Continuous dynamic animation and actor behavior",
                      "Native rendering, audio, input and save adapters", "Full game progression and timing validation"],
        "progress_policy": "Upstream PS2 matching coverage is not native port coverage; no synthetic completion percentage",
        "sources": {"upstream": "https://github.com/LucasPicoli/god-hand-decomp", "upstream_commit": "eaae18d0dfab1f9a0df276ae5ca1581ad326faf3",
                    "method": "https://opengoal.dev/docs/developing/decompiling/getting_started/"}}
    if presented_scene:
        progress["stage"] = "native-windows-R100-first-visible-room-frame"
        if presented_scene.get("presented_player_damage"):
            progress["stage"] = "native-windows-R100-first-player-hit"
            progress["remaining"][0] = "Advance original combat, object retirement and R100 progression beyond the first hit"
    elif world_layer:
        progress["stage"] = "native-windows-R100-world-layer-opening-fade"
    target = args.output.resolve()
    write_progress(target, progress)
    print("Curated progress exported: " + str(target))


if __name__ == "__main__":
    main()
