"""Build and run the native source-port modules; intermediates stay under the active work root."""
import argparse
import concurrent.futures
import datetime
import hashlib
import json
import os
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess
import sys
import time
import threading
import shutil
from native_modules import NATIVE_MODULES
from test_contracts import check_contracts, TestContractError, MODE_ARGC
from native_test_executables import NativeTestExecutables, dependencies
from native_build_evidence import NativeBuildEvidence
from compiler_response import write_response_file
from windows_link_inputs import BuildDirectoryLock
from compiled_objects import OBJECT_CACHE_DIRECTORY, ObjectCache, c_driver, module_warnings, project_inputs, source_hashes, publish_module_candidates

from workspace_paths import (default_object_cache, native_build_report, overlaps_authored_tree,
                             retry_windows_file_operation,
                             work_root, write_verification_reports)

PROJECT = Path(__file__).resolve().parents[1]
SCRATCH = work_root(PROJECT)


# The full suite consumes these private fixtures unconditionally. A worktree's
# reference directory can exist yet contain only the ELF; do not discover that
# after compiling/linking the entire suite. Keep the selected source's binding
# unchanged rather than copying data or falling back to another developer tree.
FULL_SUITE_REFERENCES = (
    "SLUS_215.03", "render/face_hm00.tm2", "model/om0e.scr", "overlays/r207.rel",
)

# Historical cost ranking for private FocusPrecompile only. Ordinary registered
# C fixtures automatically use the locked dependency/object-cache path below.
SPLIT_TEST_SOURCES = {
    # Repeated core fixtures from three complete test builds. Rank by
    # their minimum compile/link cost across all three, avoiding cold outliers.
    # Keep fresh compiler dependencies, current archive/transport and every run.
    "r202-melee-fx": "tests/core/test_r202_melee_fx.c",
    "r202-projectile": "tests/core/test_r202_projectile.c",
    "r202-run-fx": "tests/core/test_r202_run_fx.c",
    "r702-ordinary-audio": "tests/core/test_r702_ordinary_audio.c",
    "r607-melee-fx": "tests/core/test_r607_melee_fx.c",
    "r703-em1f-audio": "tests/core/test_r703_em1f_audio.c",
    "mixed-audio": "tests/core/test_mixed_audio.c",
    "r206-entry": "tests/core/test_r206_entry.c",
    "game-r302-death-pcm": "tests/core/test_game_r302_death_pcm.c",
    "r607-landing": "tests/core/test_r607_landing.c",
    "r202-hold-fx": "tests/core/test_r202_hold_fx.c",
    "r206-evade": "tests/core/test_r206_evade.c",
    "r804-entry-audio": "tests/core/test_r804_entry_audio.c",
    "r202-dual-warning": "tests/core/test_r202_dual_warning.c",
    "r400-drop": "tests/core/test_r400_drop.c",
    "r402-melee": "tests/core/test_r402_melee.c",
    "r202-attack-contact": "tests/core/test_r202_attack_contact.c",
    "r202-brace-fx": "tests/core/test_r202_brace_fx.c",
    "r202-selector22-fx": "tests/core/test_r202_selector22_fx.c",
    "r607-recovery-audio": "tests/core/test_r607_recovery_audio.c",
    # Repeated full-suite misses in native115 spent 9.17s on these three
    # compile/link steps. Cache only their compiler-resolved TUs; retain
    # the original transport/archive inputs and authenticated relink.
    "game-effect-create": "tests/core/test_game_effect_create.c",
    "game-em27-retired-escape": "tests/core/test_game_em27_retired_escape.c",
    "game-event-actor-create": "tests/core/test_game_event_actor_create.c",
    "game-enemy-first-damage": "tests/core/test_game_enemy_first_damage.c",
    "game-enemy-6b-sound": "tests/core/test_game_enemy_6b_sound.c",
    # These fixture-heavy tests spent 6.73s combined in native43f.
    # The sequence recording transport still links before native-modules.a.
    "r103-registered-take": "tests/core/test_r103_registered_take.c",
    "game-om309": "tests/core/test_game_om309.c",
    "game-ol-door2": "tests/core/test_game_ol_door2.c",
    "r601-props": "tests/core/test_r601_props.c",
    "r604-props": "tests/core/test_r604_props.c",
    "r604-zippo": "tests/core/test_r604_zippo.c",
    "game-services-r604-actor": "tests/platform/test_game_services_r604_actor.c",
    "game-services-r604-zippo": "tests/platform/test_game_services_r604_zippo.c",
    "game-services-r604-props": "tests/platform/test_game_services_r604_props.c",
    "r600-41d": "tests/core/test_r600_41d.c",
    "game-r500-402": "tests/core/test_game_r500_402.c",
    "r600-props": "tests/core/test_r600_props.c",
    "r600-3dd": "tests/core/test_r600_3dd.c",
    "game-services-r701": "tests/platform/test_game_services_r701.c",
    "game-services-r702-performance": "tests/platform/test_game_services_r702_performance.c",
    "game-services-r605": "tests/platform/test_game_services_r605.c",
    "r802-377": "tests/core/test_r802_377.c",
    "game-r700-403": "tests/core/test_game_r700_403.c",
    "game-r608-props": "tests/core/test_game_r608_props.c",
    "game-r803-prop": "tests/core/test_game_r803_prop.c",
    "game-r404-31f-retire": "tests/core/test_game_r404_31f_retire.c",
    "se-adx-sequence": "tests/core/test_se_adx_sequence.c",
    # These shared actor and room service fixtures had a median compile and
    # link time above four seconds across three runs. Cache only their test
    # objects. Recheck includes and link the current game modules on every miss.
    "game-enemy-actor": "tests/core/test_game_enemy_actor.c",
    "game-services-r021-count-confirm": "tests/platform/test_game_services_r021_count_confirm.c",
    "game-services-r501-ship-slot": "tests/platform/test_game_services_r501_ship_slot.c",
    "game-services-r506": "tests/platform/test_game_services_r506.c",
    "game-services-r600": "tests/platform/test_game_services_r600.c",
    "game-services-r600-slide": "tests/platform/test_game_services_r600_slide.c",
    "game-services-r601": "tests/platform/test_game_services_r601.c",
    "game-services-r601-sound": "tests/platform/test_game_services_r601_sound.c",
    "game-services-r603": "tests/platform/test_game_services_r603.c",
    "game-services-r604": "tests/platform/test_game_services_r604.c",
    "game-services-r606": "tests/platform/test_game_services_r606.c",
    "game-services-r607": "tests/platform/test_game_services_r607.c",
    "game-services-r608": "tests/platform/test_game_services_r608.c",
    "game-services-r608-bridge": "tests/platform/test_game_services_r608_bridge.c",
    "game-services-r608-float": "tests/platform/test_game_services_r608_float.c",
    "game-services-r700": "tests/platform/test_game_services_r700.c",
    "game-services-r702": "tests/platform/test_game_services_r702.c",
    "game-services-r804": "tests/platform/test_game_services_r804.c",
    # Arena focuses 51..55 rebuilt this fixture against different archives
    # with the same 158 project dependencies. Keep fresh -M and relink.
    "game-enemy-motion": "tests/core/test_game_enemy_motion.c",
}


def compiled_object_artifacts(steps):
    """Collect only successful object outputs requested by this build.

    Compile receipts cover fresh, restored and privately precompiled objects.
    Never scan the shared output directory: unrelated focuses leave files there.
    Call after compiler workers have joined, before sealing the manifest.
    """
    result = set()
    for step in steps:
        command = list(map(str, step.get("command", ())))
        if step.get("returncode") != 0 or "-c" not in command or command.count("-o") != 1:
            continue
        output_index = command.index("-o") + 1
        if output_index < len(command):
            target = Path(command[output_index])
            if target.suffix.lower() in (".o", ".obj"):
                result.add(target)
    return result


def compiler_link_command(command, compiler):
    return (len(command) > 1 and command[0] == compiler and command[1] in ("cc", "c++")
            and not any(flag in command for flag in ("-c", "-fsyntax-only", "-E", "-M", "-MM")))


def test_object_inputs(project, library, source, depfile):
    """Use the compiler's fresh graph, including nested/macro .inc includes."""
    project, library = project.resolve(), library.resolve()
    hashes, volatile = {}, set()
    for value in dependencies(depfile.read_bytes()):
        path = (project / value).resolve()
        try:
            name = path.relative_to(project).as_posix()
        except ValueError:
            if not path.is_relative_to(library):
                raise ValueError("Test dependency outside authenticated source/toolchain: " + str(path))
            continue
        data = path.read_bytes()
        hashes[name] = hashlib.sha256(data).hexdigest()
        if any(token in data for token in (b"__DATE__", b"__TIME__", b"__TIMESTAMP__")):
            volatile.add(name)
    if source not in hashes:
        raise ValueError("Test dependency graph omits its source")
    return hashes, {source: sorted(hashes.keys() - {source})}, volatile


def test_object_dependencies(project, library, source, depfile, initial):
    hashes, graph, volatile = test_object_inputs(project, library, source, depfile)
    for name, digest in hashes.items():
        if initial.get(name) != digest:
            raise ValueError("Test dependency differs from build snapshot: " + name)
    return graph, volatile



# These reviewed programs use CRT/header code or define their own observer stub.
# A new production-symbol dependency must fail their standalone link for review.
STANDALONE_QA_SOURCES = {
    "native-test-assertions": "tests/platform/test_native_assertions.c",
    "window-capture-request": "tests/platform/test_window_capture_request.c",
    "model-readback-audit": "tests/test-model-readback-audit.cpp",
    "qa-draw-skip": "tests/platform/test_qa_draw_skip.cpp",
    "qa-waypoint-pad": "tests/platform/test_qa_waypoint_pad.cpp",
    "qa-route-pad": "tests/platform/test_qa_route_pad.cpp",
    "qa-enemy-observation": "tests/platform/test_startup_qa_enemy_observation.cpp",
    "qa-warp-trace": "tests/platform/test_startup_qa_warp_trace.cpp",
    "qa-actor-draw-trace": "tests/platform/test_startup_qa_actor_draw_trace.cpp",
    "qa-world-draw-trace": "tests/platform/test_startup_qa_world_draw_trace.cpp",
    "qa-capture-scenes": "tests/test-qa-capture-scenes.cpp",
    "qa-tick-cap": "tests/platform/test_qa_tick_cap.cpp",
}


def extra_test_link_inputs(name, source, transport, archive):
    if name in STANDALONE_QA_SOURCES:
        if source != STANDALONE_QA_SOURCES[name] or transport:
            raise ValueError("Standalone QA source/transport changed; review its link contract: " + name)
        return [source]
    return ["-Isrc/core", "-Isrc/platform", "-Isrc/rooms", "-Isrc/assets",
            source, *transport, archive]


def extra_test_object_source(name, source, registered):
    """Cache a manifest-bound ordinary C TU, never an independent QA/C++ link."""
    case = registered.get(name)
    if (not case or case[1] != source or name in STANDALONE_QA_SOURCES
            or not source.startswith("tests/") or not source.endswith(".c")
            or "\\" in source or any(part in ("", ".", "..") for part in source.split("/"))):
        return None
    return source


def test_object_target(output, label, source):
    """Separate fixtures from modules and disambiguate concurrent manifest cases."""
    identity = hashlib.sha256((label + "\0" + source).encode("utf-8")).hexdigest()
    return output / (".test-object-" + identity + ".o")


class FocusPrecompile:
    """A single private candidate. Only the normal locked build can publish it."""
    def __init__(self):
        self.report = {"status": "uncontended", "used": False}
        self.payload = None

    def prepare(self, names, scratch, compiler, compiler_cache, cache_root):
        started = time.perf_counter()
        try:
            name = max(names, key=lambda n: (PROJECT / SPLIT_TEST_SOURCES[n]).stat().st_size)
            source = SPLIT_TEST_SOURCES[name]
            self.report.update(test=name, source=source)
            root = scratch / "cache/tmp"
            root.mkdir(parents=True, exist_ok=True)
            with TemporaryDirectory(prefix="focus-", dir=root) as tmp:
                env = dict(os.environ, TEMP=tmp, TMP=tmp, TMPDIR=tmp, PYTHONDONTWRITEBYTECODE="1",
                           ZIG_GLOBAL_CACHE_DIR=str(compiler_cache), ZIG_LOCAL_CACHE_DIR=str(Path(tmp) / "local"))
                cache = ObjectCache.for_build(cache_root, compiler, env)
                if not cache:
                    self.report.update(status="uncacheable-toolchain")
                    return
                # Derive the same test prefix as compile_extra_test. No link inputs
                # are read, and a changed driver will miss the locked recipe check.
                inputs = extra_test_link_inputs(name, source, [], None)
                driver = c_driver(compiler)
                driver.insert(2, "-UNDEBUG")
                driver.extend(inputs[:inputs.index(source)])
                depfile = Path(tmp) / "test.d"
                target = Path(tmp) / (Path(source).stem + ".o")
                dep = [*driver, "-ffile-prefix-map=" + str(PROJECT) + "=.", "-M", "-MT",
                       "gh-test-output", "-MF", depfile, source]
                subprocess.run(dep, cwd=PROJECT, env=env, capture_output=True, check=True)
                hashes, graph, volatile = test_object_inputs(PROJECT, compiler.parent / "lib", source, depfile)
                key, command = cache.prepare(PROJECT, [*driver, "-c", source, "-o", target],
                                             source, hashes, graph, volatile)
                if not key or cache.entry(key).is_file():
                    self.report.update(status="cache-present" if key else "volatile")
                    return
                self.report.update(key=key, command=list(map(str, command)), cwd=str(PROJECT),
                                   dependencies=list(map(str, dep)))
                before = time.perf_counter()
                result = subprocess.run(command, cwd=PROJECT, env=env, stdout=subprocess.PIPE,
                                        stderr=subprocess.STDOUT, text=True, errors="replace", check=True)
                self.report["compile_seconds"] = round(time.perf_counter() - before, 6)
                payload = target.read_bytes()
                if not payload or source_hashes(PROJECT, hashes) != hashes:
                    raise ValueError("Missing object or changed precompile inputs")
                self.report.update(sha256=hashlib.sha256(payload).hexdigest(), size=len(payload))
            # Drop every private file before attempting the writer lock again.
            self.payload = payload
            self.output = result.stdout
            self.report.update(status="unused")
        except (OSError, ValueError, subprocess.SubprocessError) as error:
            self.report.update(status="fallback", error=str(error))
        finally:
            self.report["seconds"] = round(time.perf_counter() - started, 6)

    def restore(self, key, command):
        # key is rebuilt from the normal fresh -M, authenticated source
        # manifest and toolchain under the lock. Only -o's path may differ.
        if self.payload is None or not key:
            return False
        started = time.perf_counter()
        if (key != self.report["key"] or list(map(str, command[:-1])) != self.report["command"][:-1]
                or hashlib.sha256(self.payload).hexdigest() != self.report["sha256"]):
            self.report.update(status="mismatch")
            return False
        try:
            target = Path(command[-1])
            target.write_bytes(self.payload)
            if target.read_bytes() != self.payload:
                raise ValueError("Installed precompile bytes changed")
        except (OSError, ValueError) as error:
            self.report.update(status="fallback", error=str(error))
            return False
        self.report.update(status="used", used=True, install_seconds=round(time.perf_counter() - started, 6))
        return True


def standalone_focused_tests(focused):
    """Only an entirely reviewed standalone selection can omit the archive."""
    if not focused or any(name not in STANDALONE_QA_SOURCES for name, _, _ in focused):
        return False
    for name, source, _ in focused:
        # Reuse the exact existing source/transport link contract; changing a
        # reviewed name's source must fail rather than silently narrow inputs.
        extra_test_link_inputs(name, source, [], Path("native-modules.a"))
    return True


def missing_full_suite_references(project):
    reference = project / "reference"
    return [reference / name for name in FULL_SUITE_REFERENCES
            if not (reference / name).is_file()]


# Reviewed process-isolated fixtures: heap/registry/model state is process-local;
# ISO/ELF reads are read-only (disc opens rb). Included .inc fixtures were audited
# too. Registry/decode/recording-transport checks here do not open audio devices.
# This is an exact manifest contract, NOT a prefix or input-type allow rule.
# Re-review changed fixtures for external effects before extending this list.
# Both actor-matrix (optional rotation corpus) and player-springs can
# write external files. OM309 opens audio_output,
# enemy-resources can opt into hardware; scratch/movie/other platform/QA/audio and all
# unknown tests remain serial. Serial tests are barriers, not merely one worker.
PARALLEL_EXTRA_TESTS = frozenset({
    # Leaf/pixel differential fixtures; see docs/native-parallel-extra-tests.md.
    ('game-scene-at-point', 'tests/core/test_game_scene_at_point.c', 'none'),
    ('game-heat-gain', 'tests/core/test_game_heat_gain.c', 'none'),
    ('game-stage-shadow', 'tests/core/test_game_stage_shadow.c', 'iso'),
    ('game-player-factory', 'tests/core/test_game_player_factory.c', 'iso'),
    ('game-player-postfactory', 'tests/core/test_game_player_postfactory.c', 'iso'),
    ('game-player-init', 'tests/core/test_game_player_init.c', 'iso'),
    ('game-actor-model', 'tests/core/test_game_actor_model.c', 'iso'),
    ('game-actor-packets', 'tests/core/test_game_actor_packets.c', 'iso'),
    ('game-actor-model-nodes', 'tests/core/test_game_actor_model_nodes.c', 'iso'),
    ('game-actor-motion', 'tests/core/test_game_actor_motion.c', 'iso'),
    ('game-actor-motion-call', 'tests/core/test_game_actor_motion_call.c', 'iso'),
    ('game-actor-motion-ik', 'tests/core/test_game_actor_motion_ik.c', 'iso'),
    ('game-actor-motion-step', 'tests/core/test_game_actor_motion_step.c', 'iso'),
    ('game-actor-blend', 'tests/core/test_game_actor_blend.c', 'elf'),
    ('game-actor-motion-blend', 'tests/core/test_game_actor_motion_blend.c', 'iso'),
    ('game-actor-motion-solve', 'tests/core/test_game_actor_motion_solve.c', 'iso'),
    ('game-actor-two-bone', 'tests/core/test_game_actor_two_bone.c', 'iso'),
    ('game-actor-finish-model', 'tests/core/test_game_actor_finish_model.c', 'iso'),
    ('game-actor-palette', 'tests/core/test_game_actor_palette.c', 'iso'),
    ('game-effect-release', 'tests/core/test_game_effect_release.c', 'iso'),
    ('game-player-node-cache', 'tests/core/test_game_player_node_cache.c', 'both'),
    ('game-player-motion-request', 'tests/core/test_game_player_motion_request.c', 'both'),
    ('game-player-post-init', 'tests/core/test_game_player_post_init.c', 'none'),
    ('game-player-spawn', 'tests/core/test_game_player_spawn.c', 'iso'),
    ('game-player-abort', 'tests/core/test_game_player_abort.c', 'iso'),
    ('game-om-door-geometry', 'tests/core/test_game_om_door_geometry.c', 'elf'),
    ('game-om-initialize', 'tests/core/test_game_om_initialize.c', 'both'),
    ('game-om303', 'tests/core/test_game_om303.c', 'both'),
    ('game-om304', 'tests/core/test_game_om304.c', 'both'),
    ('game-om305', 'tests/core/test_game_om305.c', 'both'),
    ('game-om307', 'tests/core/test_game_om307.c', 'both'),
    ('game-om30a', 'tests/core/test_game_om30a.c', 'both'),
    ('game-om30e', 'tests/core/test_game_om30e.c', 'both'),
    ('game-om310', 'tests/core/test_game_om310.c', 'both'),
    ('game-om320', 'tests/core/test_game_om320.c', 'both'),
    ('game-om322', 'tests/core/test_game_om322.c', 'both'),
    ('game-om323', 'tests/core/test_game_om323.c', 'both'),
    ('game-om324', 'tests/core/test_game_om324.c', 'both'),
    ('game-om346', 'tests/core/test_game_om346.c', 'both'),
    ('game-om354', 'tests/core/test_game_om354.c', 'both'),
    ('game-om35d', 'tests/core/test_game_om35d.c', 'both'),
    ('game-om3eb', 'tests/core/test_game_om3eb.c', 'iso'),
    ('game-enemy-placements', 'tests/core/test_game_enemy_placements.c', 'iso'),
    ('game-player-child', 'tests/core/test_game_player_child.c', 'iso'),
    ('game-player-child-attach', 'tests/core/test_game_player_child_attach.c', 'iso'),
    ('game-player-child-tail', 'tests/core/test_game_player_child_tail.c', 'both'),
    ('game-player-shadow', 'tests/core/test_game_player_shadow.c', 'iso'),
    ('game-player-init-tail', 'tests/core/test_game_player_init_tail.c', 'iso'),
    ('game-player-hitarea-tail', 'tests/core/test_game_player_hitarea_tail.c', 'both'),
    ('game-om-factory', 'tests/core/test_game_om_factory.c', 'iso'),
    ('game-actor-scroll-links', 'tests/core/test_game_actor_scroll_links.c', 'iso'),
    ('game-effect-r200-em0c-producer', 'tests/core/test_game_effect_r200_em0c_producer.c', 'iso'),
    ('game-effect-r200-part15', 'tests/core/test_game_effect_r200_part15.c', 'iso'),
    ('game-enemy-em0c-near', 'tests/core/test_game_enemy_em0c_near.c', 'iso'),
    ('game-effect-r200-esp24', 'tests/core/test_game_effect_r200_esp24.c', 'iso'),
    ('game-enemy-model', 'tests/core/test_game_enemy_model.c', 'iso'),
    ('game-enemy-hp', 'tests/core/test_game_enemy_hp.c', 'iso'),
    ('game-enemy-behavior', 'tests/core/test_game_enemy_behavior.c', 'both'),
    ('game-enemy-hitareas', 'tests/core/test_game_enemy_hitareas.c', 'both'),
    ('game-enemy-finalize', 'tests/core/test_game_enemy_finalize.c', 'both'),
    ('game-enemy-attack-select', 'tests/core/test_game_enemy_attack_select.c', 'none'),
    ('game-enemy-r200-alias', 'tests/core/test_game_enemy_r200_alias.c', 'iso'),
    ('game-enemy-factory', 'tests/core/test_game_enemy_factory.c', 'none'),
    ('game-enemy-entry', 'tests/core/test_game_enemy_entry.c', 'iso'),
    ('game-enemy-manager', 'tests/core/test_game_enemy_manager.c', 'none'),
    ('game-enemy-random', 'tests/core/test_game_enemy_random.c', 'none'),
    ('game-enemy-timer-math', 'tests/core/test_game_enemy_timer_math.c', 'none'),
    ('game-enemy-ems', 'tests/core/test_game_enemy_ems.c', 'iso'),
    ('game-enemy-near', 'tests/core/test_game_enemy_near.c', 'iso'),
    ('game-enemy-r200-live-recoil', 'tests/core/test_game_enemy_r200_live_recoil.c', 'none'),
    # game-enemy-first-damage opens an audio device in its voice fixtures.
    ('game-enemy-r102-rear-collateral', 'tests/core/test_game_enemy_r102_rear_collateral.c', 'elf'),
    ('game-enemy-r104-ordinary', 'tests/core/test_game_enemy_r104_ordinary.c', 'iso'),
    ('game-enemy-motion', 'tests/core/test_game_enemy_motion.c', 'iso'),
    ('game-enemy-2ad', 'tests/core/test_game_enemy_2ad.c', 'iso'),
    ('game-enemy-weapon', 'tests/core/test_game_enemy_weapon.c', 'iso'),
    ('game-enemy-2a2-init', 'tests/core/test_game_enemy_2a2_init.c', 'iso'),
    ('game-enemy-row2-actor', 'tests/core/test_game_enemy_row2_actor.c', 'iso'),
    ('game-player-frame', 'tests/core/test_game_player_frame.c', 'elf'),
    ('game-player-targets', 'tests/core/test_game_player_targets.c', 'both'),
    ('game-player-idle-input', 'tests/core/test_game_player_idle_input.c', 'iso'),
    ('game-player-idle-target', 'tests/core/test_game_player_idle_target.c', 'iso'),
    ('game-player-square-input', 'tests/core/test_game_player_square_input.c', 'iso'),
    ('game-player-square-attack', 'tests/core/test_game_player_square_attack.c', 'iso'),
    ('game-player-square-frame', 'tests/core/test_game_player_square_frame.c', 'iso'),
    ('game-player-attack-hitarea', 'tests/core/test_game_player_attack_hitarea.c', 'both'),
    ('game-player-walk', 'tests/core/test_game_player_walk.c', 'iso'),
    ('game-player-run', 'tests/core/test_game_player_run.c', 'iso'),
    ('game-player-post-state', 'tests/core/test_game_player_post_state.c', 'none'),
    ('game-player-terrain', 'tests/core/test_game_player_terrain.c', 'iso'),
    ('game-player-ground-pose', 'tests/core/test_game_player_ground_pose.c', 'elf'),
    ('game-om-frame', 'tests/core/test_game_om_frame.c', 'iso'),
    ('game-om-damage', 'tests/core/test_game_om_damage.c', 'none'),
    ('game-om-reaction', 'tests/core/test_game_om_reaction.c', 'none'),
    ('game-om-damage-frame', 'tests/core/test_game_om_damage_frame.c', 'iso'),
    ('game-effect-exp', 'tests/core/test_game_effect_exp.c', 'none'),
    ('game-effect-node', 'tests/core/test_game_effect_node.c', 'both'),
    ('game-effect-sprite', 'tests/core/test_game_effect_sprite.c', 'both'),
    ('static-mesh-signed-w', 'tests/assets/test_static_mesh_signed_w.c', 'iso'),
    ('game-actor-model-trans', 'tests/core/test_game_actor_model_trans.c', 'iso'),
    ('game-actor-shadow-draw', 'tests/core/test_game_actor_shadow_draw.c', 'iso'),
    ('game-actor-model-draw', 'tests/core/test_game_actor_model_draw.c', 'iso'),
    ('game-actor-model-material', 'tests/core/test_game_actor_model_material.c', 'iso'),
    ('game-actor-model-program2', 'tests/core/test_game_actor_model_program2.c', 'iso'),
    ('game-actor-model-program30', 'tests/core/test_game_actor_model_program30.c', 'iso'),
    ('game-actor-render', 'tests/core/test_game_actor_render.c', 'iso'),
    ('game-actor-aux', 'tests/core/test_game_actor_aux.c', 'iso'),
    ('game-actor-model-light', 'tests/core/test_game_actor_model_light.c', 'iso'),
    ('game-actor-light-normalize', 'tests/core/test_game_actor_light_normalize.c', 'none'),
    ('game-actor-node-unlit', 'tests/core/test_game_actor_node_unlit.c', 'iso'),
    ('game-actor-light-ambient', 'tests/core/test_game_actor_light_ambient.c', 'none'),
    ('game-actor-model-draw-queue', 'tests/core/test_game_actor_model_draw_queue.c', 'iso'),
    ('game-om-fragments-frame', 'tests/core/test_game_om_fragments_frame.c', 'iso'),
    ('game-om-wait-frame', 'tests/core/test_game_om_wait_frame.c', 'iso'),
    ('game-om-segments-frame', 'tests/core/test_game_om_segments_frame.c', 'iso'),
    ('game-om35d-frame', 'tests/core/test_game_om35d_frame.c', 'iso'),
    ('game-om3eb-frame', 'tests/core/test_game_om3eb_frame.c', 'iso'),
    ('game-player-opacity', 'tests/core/test_game_player_opacity.c', 'iso'),
    ('game-player-frame-tail', 'tests/core/test_game_player_frame_tail.c', 'none'),
    ('game-player-child-wind-update', 'tests/core/test_game_player_child_wind_update.c', 'both'),
    ('game-om324-attached-pending', 'tests/core/test_game_om324_attached_pending.c', 'both'),
    ('game-player-terrain-frame', 'tests/core/test_game_player_terrain_frame.c', 'iso'),
    ('game-player-child-step', 'tests/core/test_game_player_child_step.c', 'none'),
    ('game-player-child-move', 'tests/core/test_game_player_child_move.c', 'both'),
    ('game-player-child-update', 'tests/core/test_game_player_child_update.c', 'both'),
    ('game-player-door-probe', 'tests/core/test_game_player_door_probe.c', 'iso'),
    ('game-effect-create', 'tests/core/test_game_effect_create.c', 'both'),
    ('game-player-frame-physics', 'tests/core/test_game_player_frame_physics.c', 'both'),
    ('static-mesh', 'tests/assets/test_static_mesh.c', 'iso'),
    ('static-mesh-transform', 'tests/assets/test_static_mesh_transform.c', 'iso'),
    ('static-model-constants', 'tests/assets/test_static_model_constants.c', 'none'),
    ('static-mesh-program10', 'tests/assets/test_static_mesh_program10.c', 'iso'),
    ('static-mesh-clip10', 'tests/assets/test_static_mesh_clip10.c', 'none'),
    ('static-mesh-program10-packets', 'tests/assets/test_static_mesh_program10_packets.c', 'iso'),
    ('static-world-queue', 'tests/platform/test_static_world_queue.c', 'iso'),
})


def execute_extra_tests(tests, command_for, run, skipped, *, test_jobs=1):
    """Use the unchanged per-test runner; join every batch before serial work.

    The caller admits jobs>1 only for full keep-going runs. No cancellation or
    aggregation can omit a test after an ordinary nonzero process exit; run()
    retains its identity checks, raw output, failure audit and final status.
    Unexpected Python exceptions propagate after workers have been joined.
    """
    if not 1 <= test_jobs <= 4:
        raise ValueError("--test-jobs must be in 1..4")
    pending = []
    def drain():
        # Retain all futures until the barrier, including fast failures.
        for future in pending:
            future.result()
        pending.clear()
    with concurrent.futures.ThreadPoolExecutor(max_workers=test_jobs) as workers:
        for test in tests:
            label = "test-" + test[0]
            command = command_for(test)
            if command is None:
                skipped(label)
            elif test_jobs > 1 and tuple(test) in PARALLEL_EXTRA_TESTS:
                pending.append(workers.submit(run, label, command))
            else:
                drain()
                run(label, command)
        drain()


def audio_test_option(name):
    if name == "audio-session-volume":
        return "--device-muted"
    if name in ("enemy-se-banks", "game-object-sounds", "game-enemy-resources", "game-event-audio",
                "sound-spatial-step", "audio-reverb-bus", "game-om309", "game-om33f"):
        return "--hardware-audio"
    return None


def execute_native_pipeline(cases, compile_one, path_for, command_for, run, skipped, evidence, jobs,
                            *, focused=False, hardware_audio=False):
    """One serial consumer, in manifest order. Join all links before sealing or unwinding."""
    commands, targets, deferred = {}, set(), []
    for name, source, mode in cases:
        case = (name, source, mode)
        target = path_for(name)
        command = command_for(case)
        # Extra tests consume their own executable and existing fixture inputs.
        # Reject new input contracts and aliases before any link can overwrite a peer.
        if (target.is_symlink() or target.resolve() != target or target in targets or
                str(target) in evidence.compiled or source not in evidence.initial):
            raise ValueError("Unsafe pipeline output or source: " + name)
        option = audio_test_option(name) if focused and hardware_audio else None
        if focused and command is None:
            raise ValueError("Missing focused pipeline command: " + name)
        if command is not None and (mode not in ("none", "iso", "elf", "both", "scratch", "scratch-iso") or
                len(command) != MODE_ARGC[mode] + bool(option) or (option and command[-1] != option) or
                command[0] != target or
                any(Path(arg).suffix.lower() in (".exe", ".dll") for arg in command[1:])):
            raise ValueError("Unsupported pipeline dependency: " + name)
        targets.add(target)
        commands[name] = command

    failed = concurrent.futures.Future()

    def link(case):
        if failed.done():
            return
        name, source, _ = case
        try:
            step = compile_one(case)
            target = str(path_for(name))
            built = step.get("compiled_executable")
            reuse = step.get("test_executable_reuse", {})
            with evidence.lock:
                current = evidence.compiled.get(target)
            if (step["name"] != "compile-" + name + "-tests" or step["returncode"] or
                    not (step["process_executed"] or
                         (reuse.get("reused") is True and reuse.get("fingerprint") and reuse.get("receipt"))) or
                    not built or built != current or built["path"] != target or
                    len(built["sources"]) != 1 or built["sources"][0]["path"] != str(evidence.project / source) or
                    built["sources"][0]["sha256"] != evidence.initial[source]):
                raise ValueError("No verified pipeline link for " + name)
        except BaseException as error:
            with evidence.lock:
                if not failed.done():
                    failed.set_exception(error)
            raise

    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as workers:
        pending = {case[0]: workers.submit(link, case) for case in cases}
        try:
            for case in cases:
                name = case[0]
                command = commands[name]
                if not focused and command is not None and tuple(case) in PARALLEL_EXTRA_TESTS:
                    deferred.append(case)
                    continue
                pending[name].result()
                if failed.done():
                    failed.result()
                if command is None:
                    skipped("test-" + name)
                else:
                    # run() re-hashes the EXE against this build just before launch.
                    run("test-" + name, command)
            for case in deferred:
                pending[case[0]].result()
            return deferred
        except BaseException:
            for future in pending.values():
                future.cancel()
            raise


def prepare_private_test_commands(cases, command_for, evidence, root):
    """Copy only reviewed, current-build authenticated EXEs to a fresh namespace."""
    artifacts = []
    root.mkdir(exist_ok=False)
    commands = []
    created = []
    try:
        for case in cases:
            if tuple(case) not in PARALLEL_EXTRA_TESTS:
                raise ValueError('Unreviewed private test: '+case[0])
            command = command_for(case)
            details = evidence.before('test-'+case[0],command)
            if details.get('identity_error') or not details.get('compiled_executable'):
                raise ValueError('Private test has no authenticated linked executable')
            target = root / Path(command[0]).name
            created.append(target)
            shutil.copyfile(command[0],target)
            built = details['compiled_executable']
            digest = hashlib.sha256(target.read_bytes()).hexdigest()
            if target.stat().st_size != built['size'] or digest != built['sha256']:
                raise ValueError('Private executable copy differs')
            copied = dict(built,path=str(target.resolve()),private_copy_of=dict(built))
            with evidence.lock:
                evidence.compiled[copied['path']] = copied
            artifacts.append(dict(path=copied['path'],size=copied['size'],sha256=digest))
            commands.append([target,*command[1:]])
    except BaseException:
        for target in created:
            target.unlink(missing_ok=True)
        raise
    return commands, artifacts


def cleanup_private_test_commands(commands, copies, root):
    removed = 0
    for command in commands:
        target = Path(command[0])
        if target.parent != root or target.suffix.lower() != ".exe":
            raise ValueError("Private cleanup target escaped its owned directory")
        retry_windows_file_operation(lambda: target.unlink(missing_ok=True))
        removed += 1
    return dict(removed_executables=removed, removed_bytes=sum(x["size"] for x in copies), retained_executable_bytes=0)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--skip-tests", action="store_true")
    parser.add_argument("--keep-going", action="store_true",
                        help="Run remaining independent tests after a failure and fail the final report")
    parser.add_argument("--focus", action="append", default=[], metavar="TEST",
                        help="Run only this manifest test after the native module build; repeat for more tests")
    parser.add_argument("--jobs", type=int, default=4, help="Independent compiler processes (1..16); device tests remain serial")
    parser.add_argument("--test-jobs", type=int, default=1,
                        help="Reviewed independent extra-test processes (1..4); >1 requires full --keep-going")
    parser.add_argument("--private-independent-tests", action="store_true",
                        help="Run reviewed tests from private archive copies after releasing the shared build lock")
    parser.add_argument("--pipeline-native-tests", action="store_true",
                        help="Overlap serial extra tests with later links under the shared writer lock")
    parser.add_argument("--publish-modules-after-link", action="store_true",
                        help="Opt in to a pending-test production-module cache signal after the first verified focused link")
    parser.add_argument("--precompile-focus-on-wait", action="store_true",
                        help="On writer contention, privately compile the largest focused split C test source")
    parser.add_argument("--hardware-audio", action="store_true", help="Run muted real-device voice, ADX, BGM and scene-flow checks")
    parser.add_argument("--adx-reference-wave", type=Path, help="Independent vgmstream WAV for the full native ADX sample comparison")
    parser.add_argument("--event-adx-reference-wave", type=Path,
                        help="Independent vgmstream WAV for the EV01 compact ADX comparison")
    parser.add_argument("--movie-codec", type=Path, help="Also run the muted Movie0 native codec/device check")
    parser.add_argument("--compiler", type=Path, default=PROJECT / ".tools" / "zig-x86_64-windows-0.17.1" / "zig.exe", help="Zig executable; permits reusing an installed toolchain")
    parser.add_argument("--scratch", type=Path, default=SCRATCH, help="External build/cache root")
    parser.add_argument("--compiler-cache", type=Path, default=SCRATCH / "cache/zig-global",
                        help="Shared Zig toolchain cache")
    parser.add_argument("--object-cache", type=Path, default=default_object_cache(PROJECT, OBJECT_CACHE_DIRECTORY),
                        help="Share unchanged compiled objects with Windows and native verification builds")
    parser.add_argument("--no-object-cache", action="store_true", help="Compile every object afresh")
    reuse_options = parser.add_mutually_exclusive_group()
    reuse_options.add_argument("--reuse-test-executables", action="store_true",
                              help="Opt in to verified in-place test EXE reuse; every test still runs")
    reuse_options.add_argument("--reuse-frozen-test-executables", action="store_true",
                              help="Opt in to authenticated clean-freeze equivalence; adds exact file prefix mapping")
    reuse_options.add_argument("--no-test-executable-reuse", action="store_true",
                              help="Explicitly retain the default compile/link path")
    parser.add_argument("--archive-report", type=Path,
                        help="Also preserve report updates and the final result at a fresh experiment path")
    args = parser.parse_args()
    if args.publish_modules_after_link and (not args.focus or args.no_object_cache or not args.archive_report or args.skip_tests):
        parser.error("--publish-modules-after-link requires executed --focus tests, --archive-report and the object cache")
    candidates = [name for name in args.focus if name in SPLIT_TEST_SOURCES]
    if args.precompile_focus_on_wait and (not candidates or args.no_object_cache):
        parser.error("--precompile-focus-on-wait requires a split --focus test and the object cache")
    if args.private_independent_tests and (not args.archive_report or not args.keep_going or args.skip_tests):
        parser.error("--private-independent-tests requires --archive-report, --keep-going and executed tests")
    if args.pipeline_native_tests:
        focused_pipeline = (args.focus and args.keep_going and args.archive_report and
                            not args.private_independent_tests)
        full_pipeline = args.private_independent_tests and not args.focus and not args.hardware_audio
        if (not (focused_pipeline or full_pipeline) or not 2 <= args.jobs <= 4 or
                args.movie_codec or args.adx_reference_wave or args.event_adx_reference_wave):
            parser.error("--pipeline-native-tests requires 2..4 jobs, no movie/WAV inputs and either "
                         "--focus --keep-going --archive-report without private tests or "
                         "a full non-device --private-independent-tests run")
    if not 1 <= args.test_jobs <= 4:
        parser.error("--test-jobs must be in 1..4")
    if args.test_jobs > 1 and (not args.keep_going or args.focus or args.skip_tests):
        parser.error("--test-jobs >1 requires a full --keep-going test run")
    if not args.skip_tests and not args.focus:
        missing = missing_full_suite_references(PROJECT)
        if missing:
            parser.error("Full native suite is missing private reference fixtures in "
                         + str((PROJECT / "reference").resolve()) + ": "
                         + ", ".join(str(path.relative_to(PROJECT / "reference")) for path in missing)
                         + "; supply the complete selected reference directory before building")
    archive_report = args.archive_report.resolve() if args.archive_report else None
    if archive_report:
        if archive_report.exists():
            parser.error("--archive-report must be a new file; existing evidence is preserved")
        if overlaps_authored_tree(archive_report, PROJECT):
            parser.error("Archived reports must stay outside authored source directories")
        archive_report.parent.mkdir(parents=True, exist_ok=True)
    if not 1 <= args.jobs <= 16:
        parser.error("--jobs must be in 1..16")
    if args.focus and args.skip_tests:
        parser.error("--focus runs selected tests and cannot be combined with --skip-tests")
    scratch = args.scratch.resolve()
    compiler_cache = args.compiler_cache.resolve()
    if overlaps_authored_tree(compiler_cache, PROJECT):
        parser.error("Compiler cache must stay outside authored source directories")
    cache_root = args.object_cache.resolve()
    if not args.no_object_cache and overlaps_authored_tree(cache_root, PROJECT):
        parser.error("Object cache must stay outside authored source directories")
    if overlaps_authored_tree(scratch, PROJECT):
        parser.error("Build scratch must stay outside authored source directories")
    precompile = FocusPrecompile() if args.precompile_focus_on_wait else None
    def on_wait():
        precompile.prepare(candidates, scratch, args.compiler.resolve(), compiler_cache, cache_root)
    lock_started = time.monotonic()
    with BuildDirectoryLock(scratch / "locks/native-tests", wait=True, on_wait=on_wait if precompile else None) as build_lock:
        lock_wait = time.monotonic() - lock_started
        if archive_report and archive_report.exists():
            parser.error("Archived report appeared while waiting for the shared build directory")
        return build_native(args, parser, scratch, compiler_cache, cache_root, archive_report,
                            build_lock=build_lock, lock_wait=lock_wait, precompile=precompile)


def build_native(args, parser, scratch, compiler_cache, cache_root, archive_report, *,
                 build_lock=None, lock_wait=0, precompile=None):
    build_started = time.monotonic()
    execution_cwd = PROJECT
    sealed_artifacts = None
    private_artifacts = []
    inputs_sealed = False
    module_ready_requested = args.publish_modules_after_link
    module_ready_checked = False
    early_published_keys = set()
    compiler = args.compiler.resolve()
    wave_inputs = {"adx-reference": args.adx_reference_wave,
                   "event-adx-reference": args.event_adx_reference_wave}
    output = scratch / "build" / "native"
    logs = scratch / "logs" / "native"
    (PROJECT / "analysis").mkdir(parents=True, exist_ok=True)
    card_scratch = scratch / "build" / "memory-card-tests" / "scratch"
    for path in (output, logs, card_scratch, scratch / "cache" / "tmp", compiler_cache, scratch / "cache" / "zig-local"):
        path.mkdir(parents=True, exist_ok=True)
    env = os.environ.copy()
    temporary = str(scratch / "cache" / "tmp")
    env.update({"TEMP": temporary, "TMP": temporary, "TMPDIR": temporary,
                "ZIG_GLOBAL_CACHE_DIR": str(compiler_cache),
                "ZIG_LOCAL_CACHE_DIR": str(scratch / "cache" / "zig-local"), "PYTHONDONTWRITEBYTECODE": "1"})
    test_env = {**env, "GODHAND_TEST_VOLUME_PERCENT": "10"}
    manifest = {"created_utc": datetime.datetime.now(datetime.timezone.utc).isoformat(),
                "compiler": str(compiler), "compiler_version": subprocess.check_output([str(compiler), "version"], text=True).strip(),
                "compiler_cache": str(compiler_cache),
                "target": "x86_64-windows-gnu", "status": "running", "steps": [],
                "test_audio_session_percent_requested": 10,
                "is_playable_game": False, "purpose": "Verify recovered game functions and native original-disc resource access"}
    manifest['timing'] = dict(lock_wait_seconds=round(lock_wait,6))
    if precompile:
        manifest["focus_precompile"] = precompile.report
    report = logs / "focused-verification.json" if args.focus else native_build_report(scratch)
    latest_report = PROJECT / "analysis/native-verification.json"

    def save_report(*, terminal=False):
        data = json.dumps(manifest, indent=2, ensure_ascii=False) + "\n"
        # A failing parallel worker can be followed by another report update.
        # Mirror every publication so the archive retains that later evidence.
        write_verification_reports(report, data, latest=None if args.focus or inputs_sealed else latest_report,
                                   archive=archive_report, terminal=terminal)

    report_lock = threading.Lock()
    last_report = 0.0

    executable_reuse = None
    evidence = None

    def install_precompile(key, command):
        with report_lock:
            return precompile.restore(key, command)

    def run(label, command, *, test_object=None, split_key=None):
        nonlocal last_report, module_ready_checked
        started = time.monotonic()
        started_utc = datetime.datetime.now(datetime.timezone.utc).isoformat()
        plan = None
        # Zig's optimized C driver implicitly defines NDEBUG. Keep fixture
        # assertions active without changing any production module's flags.
        if (len(command)>1 and command[0]==compiler and command[1] in ("cc", "c++")
                and any(str(item).replace("\\", "/").startswith("tests/")
                        and str(item).endswith((".c", ".cpp")) for item in command[2:])):
            if "-UNDEBUG" not in command:
                command = [*command[:2], "-UNDEBUG", *command[2:]]
            if args.reuse_frozen_test_executables:
                mapping = "-ffile-prefix-map="+str(PROJECT)+"=."
                if mapping not in command:
                    command.append(mapping)
        build_command = list(command)
        if test_object and cache:
            mapping = "-ffile-prefix-map=" + str(PROJECT) + "=."
            if mapping not in command:
                command = [*command, mapping]
            build_command = list(command)
        compiler_recipe = None
        if compiler_link_command(command, compiler):
            command = command + ["-lwinmm"]
            if executable_reuse:
                plan = executable_reuse.plan(command)
                if plan and not plan['hit'] and not test_object:
                    command = executable_reuse.compiler_command(plan,command)
            if test_object and cache and not (plan and plan['hit']):
                source = test_object
                target = test_object_target(output, label, source)
                depfile = plan['depfile'] if plan else target.with_suffix('.d')
                depfile.unlink(missing_ok=True)
                prefix = command[:command.index(source)]
                mapping = "-ffile-prefix-map=" + str(PROJECT) + "=."
                if mapping not in prefix:
                    prefix = [*prefix, mapping]
                run(label + "-dependencies", [*prefix, "-M", "-MT", "gh-test-output",
                                             "-MF", depfile, source])
                try:
                    graph, volatile = test_object_dependencies(PROJECT, compiler.parent / 'lib',
                                                               source, depfile, initial_sources)
                except (OSError, ValueError) as error:
                    with report_lock:
                        manifest['status'] = 'failed-test-object-dependencies'
                        manifest.update(evidence.failure(label + '-dependencies', str(error)))
                        save_report(terminal=True)
                    raise SystemExit(str(error))
                compile_object(label + "-object", source, target,
                               driver=[item for item in prefix if item != mapping],
                               dependency_graph=graph, volatile=volatile)
                command = [target if item == source else item for item in command]
                # Dependency discovery/object compilation have their own steps.
                # Keep this step's duration about the actual link only.
                started = time.monotonic()
                started_utc = datetime.datetime.now(datetime.timezone.utc).isoformat()
            compiler_recipe = [str(item) for item in command]
            response = write_response_file(output / (label + ".rsp"), command[2:])
            with report_lock:
                manifest.setdefault("response_files", []).append(response)
            command = command[:2] + ["@" + response["path"]]
        process_executed = False
        raw_output = None
        details = {}
        try:
            details = evidence.before(label, build_command) if evidence else {}
            child_env = test_env if label.startswith("test-") else env
            if details.get('identity_error'):
                result = subprocess.CompletedProcess(command, 1, details['identity_error'] + "\n")
            elif plan and plan['hit']:
                result = subprocess.CompletedProcess(command,0,"Reused verified existing test executable " + plan['fingerprint'] + "\n")
            elif split_key and install_precompile(split_key, command):
                details["precompiled_object"] = split_key
                result = subprocess.CompletedProcess(command, 0, precompile.output)
            else:
                if args.pipeline_native_tests and compiler_recipe and "-o" in compiler_recipe:
                    # A successful process without a new output must never
                    # authenticate a leftover binary from a previous build.
                    target = Path(compiler_recipe[compiler_recipe.index("-o")+1])
                    if target.parent == output and target.match("test_*.exe"):
                        target.unlink(missing_ok=True)
                capture = {} if label.startswith("test-") else dict(text=True, errors="replace")
                result = subprocess.run([str(item) for item in command], cwd=execution_cwd, env=child_env,
                                        stdout=subprocess.PIPE, stderr=subprocess.STDOUT, **capture)
                if isinstance(result.stdout, bytes):
                    raw_output = result.stdout
                    result.stdout = raw_output.decode("utf-8", errors="replace").replace("\r\n", "\n").replace("\r", "\n")
                process_executed = True
                if plan and result.returncode == 0:
                    executable_reuse.record(plan)
            if evidence and result.returncode == 0 and label.startswith('compile-'):
                built = evidence.compiled_output(build_command, details['compiled_sources'])
                if built:
                    details['compiled_executable'] = built
        except OSError as error:
            result = subprocess.CompletedProcess(command, 1, "Compiler launch failed: " + str(error))
        log = logs / (label + ".log")
        log.write_text(result.stdout, encoding="utf-8")
        step = {"name": label, "command": [str(item) for item in command], "returncode": result.returncode,
                "started_utc": started_utc,
                "seconds": round(time.monotonic() - started, 3), "log": str(log), "output": result.stdout[-8000:],
                "process_executed": process_executed}
        step.update(details)
        step['cwd'] = str(execution_cwd)
        if compiler_recipe is not None:step["compiler_recipe"] = compiler_recipe
        if plan:
            step['test_executable_reuse'] = dict(reused=plan['hit'],reason=plan['reason'],receipt=str(plan['receipt']),
                                                 fingerprint=plan.get('fingerprint'))
            for field in ('previous_receipt_sha256','previous_project','mismatch'):
                if field in plan:step['test_executable_reuse'][field]=plan[field]
        terminal_failure = result.returncode != 0 and (not args.keep_going or not label.startswith("test-"))
        with report_lock:
            if evidence and raw_output is not None:
                step.update(evidence.test_output(step, raw_output))
            if result.returncode and evidence:
                step.update(evidence.failure(label, result.stdout))
            manifest["steps"].append(step)
            if (module_ready_requested and cache and not module_ready_checked and result.returncode == 0 and
                    step.get('compiled_executable')):
                # All production compilers joined before this link. Test TU
                # workers can still run, but never enter module_candidates.
                module_ready_checked = True
                ready = publish_module_candidates(cache, tuple(module_candidates), initial_sources,
                    lambda: source_hashes(PROJECT, initial_sources),
                    lambda: ObjectCache.for_build(cache_root, compiler, env))
                early_published_keys.update(ready['published'])
                manifest['module_cache_ready'] = {**ready, 'cache_path': str(cache_root),
                    'link': label, 'toolchain': cache.toolchain,
                    'inputs_sha256': hashlib.sha256(json.dumps(initial_sources,sort_keys=True,
                        separators=(',', ':')).encode('utf-8')).hexdigest(),
                    'scope': 'production module cache misses only'}
                # Use the existing atomic report/archive path; no new signal
                # directory or executable-success claim is introduced.
                save_report()
                if ready['status'] == 'ready':
                    print('Production module cache ready (tests pending)', flush=True)
            if result.returncode:
                manifest["status"] = "failed"
                if terminal_failure and label.startswith("test-") and process_executed and module_candidates:
                    publish_failed_test_modules()
            # Every step already has a durable log. Keep the live receipt
            # current without rewriting its growing history for every worker.
            now = time.monotonic()
            if result.returncode or now - last_report >= 1:
                save_report(terminal=terminal_failure)
                last_report = now
            print(label + ": " + ("PASS" if result.returncode == 0 else "FAIL"), flush=True)
        if result.returncode:
            print(result.stdout, flush=True)
            if terminal_failure:
                raise SystemExit(result.returncode)
        return step

    common = c_driver(compiler)
    modules = NATIVE_MODULES.copy()
    extra_tests = [
        ("game-heat-gain", "tests/core/test_game_heat_gain.c", "none"),
        ("game-start", "tests/core/test_game_start.c", "both"),
        ("task-threads", "tests/platform/test_task_threads.c", "none"),
        ("peripheral-input", "tests/platform/test_peripheral_input.c", "iso"),
        ("soft-reset-disc", "tests/platform/test_soft_reset_disc.c", "iso"),
        ("arena-default", "tests/platform/test_arena_default.c", "iso"),
        ("id-view-diagnostic", "tests/platform/test_id_view_diagnostic.c", "none"),
        ("disc-partition", "tests/platform/test_disc_partition.c", "scratch-iso"),
        ("native-test-assertions", "tests/platform/test_native_assertions.c", "none"),
        ("window-capture-request", "tests/platform/test_window_capture_request.c", "none"),
        ("model-readback-audit", "tests/test-model-readback-audit.cpp", "none"),
        ("nested-tasks", "tests/platform/test_nested_tasks.c", "none"),
        ("id-path", "tests/core/test_id_path.c", "iso"),
        ("mc-error", "tests/core/test_mc_error.c", "iso"),
        ("mc-task", "tests/core/test_mc_task.c", "iso"),
        ("mc-file-load", "tests/core/test_mc_file_load.c", "none"),
        ("memory-card", "tests/platform/test_memory_card.c", "scratch-iso"),
        ("mc-file-save", "tests/platform/test_mc_file_save.c", "scratch"),
        ("mc-save-control", "tests/core/test_mc_save_control.c", "scratch-iso"),
        ("game-save-roundtrip", "tests/core/test_game_save_roundtrip.c", "scratch-iso"),
        ("game-cockpit", "tests/core/test_game_cockpit.c", "both"),
        ("game-cockpit-middle616", "tests/core/test_game_cockpit_middle616.c", "iso"),
        ("r801-scroll", "tests/core/test_r801_scroll.c", "both"),
        ("game-children", "tests/core/test_game_children.c", "elf"),
        ("game-objects", "tests/core/test_game_objects.c", "both"),
        ("game-prepare", "tests/core/test_game_prepare.c", "none"),
        ("game-room-state", "tests/core/test_game_room_state.c", "elf"),
        ("game-room-pack", "tests/core/test_game_room_pack.c", "iso"),
        ("game-room-pools", "tests/core/test_game_room_pools.c", "iso"),
        ("game-room-arena", "tests/core/test_game_room_arena.c", "iso"),
        ("game-player-factory", "tests/core/test_game_player_factory.c", "iso"),
        ("game-player-postfactory", "tests/core/test_game_player_postfactory.c", "iso"),
        ("game-player-init", "tests/core/test_game_player_init.c", "iso"),
        ("game-actor-model", "tests/core/test_game_actor_model.c", "iso"),
        ("game-actor-packets", "tests/core/test_game_actor_packets.c", "iso"),
        ("game-actor-model-nodes", "tests/core/test_game_actor_model_nodes.c", "iso"),
        ("qa-cpu-actor-timing", "tests/core/test_qa_cpu_actor_timing.c", "none"),
        ("game-actor-matrix", "tests/core/test_game_actor_matrix.c", "none"),
        ("motion", "tests/assets/test_motion.c", "iso"),
        ("game-actor-motion", "tests/core/test_game_actor_motion.c", "iso"),
        ("game-actor-motion-call", "tests/core/test_game_actor_motion_call.c", "iso"),
        ("game-event-player-reset", "tests/core/test_game_event_player_reset.c", "iso"),
        ("game-actor-motion-ik", "tests/core/test_game_actor_motion_ik.c", "iso"),
        ("game-actor-motion-step", "tests/core/test_game_actor_motion_step.c", "iso"),
        ("game-actor-blend", "tests/core/test_game_actor_blend.c", "elf"),
        ("game-actor-motion-blend", "tests/core/test_game_actor_motion_blend.c", "iso"),
        ("game-actor-motion-solve", "tests/core/test_game_actor_motion_solve.c", "iso"),
        ("game-actor-two-bone", "tests/core/test_game_actor_two_bone.c", "iso"),
        ("game-actor-finish-model", "tests/core/test_game_actor_finish_model.c", "iso"),
        ("game-actor-palette", "tests/core/test_game_actor_palette.c", "iso"),
        ("game-effect-release", "tests/core/test_game_effect_release.c", "iso"),
        ("skinned-mesh-blend", "tests/assets/test_skinned_mesh_blend.c", "iso"),
        ("game-player-node-cache", "tests/core/test_game_player_node_cache.c", "both"),
        ("game-player-motion-request", "tests/core/test_game_player_motion_request.c", "both"),
        ("game-player-post-init", "tests/core/test_game_player_post_init.c", "none"),
        ("game-player-spawn", "tests/core/test_game_player_spawn.c", "iso"),
        ("game-event-environment", "tests/core/test_game_event_environment.c", "elf"),
        ("game-event-start", "tests/core/test_game_event_start.c", "iso"),
        ("game-event-clear", "tests/core/test_game_event_clear.c", "iso"),
        ("game-event-module", "tests/core/test_game_event_module.c", "iso"),
        ("game-event-resource", "tests/core/test_game_event_resource.c", "iso"),
        ("game-event-components", "tests/core/test_game_event_components.c", "iso"),
        ("game-event-create", "tests/core/test_game_event_create.c", "iso"),
        ("game-event-data-prefix", "tests/core/test_game_event_data_prefix.c", "iso"),
        ("game-event-play-env", "tests/core/test_game_event_play_env.c", "iso"),
        ("game-event-quit", "tests/core/test_game_event_quit.c", "iso"),
        ("game-event-camera-quit", "tests/core/test_game_event_camera_quit.c", "iso"),
        ("game-scenario-end-soft-event", "tests/core/test_game_scenario_end_soft_event.c", "iso"),
        ("game-event-actor-create", "tests/core/test_game_event_actor_create.c", "iso"),
        ("game-event-env-frame", "tests/core/test_game_event_env_frame.c", "iso"),
        ("game-event-wait-vib", "tests/core/test_game_event_wait_vib.c", "iso"),
        ("game-event-effect-play", "tests/core/test_game_event_effect_play.c", "iso"),
        ("game-event-light-filter", "tests/core/test_game_event_light_filter.c", "iso"),
        ("game-event-additional-light", "tests/core/test_game_event_additional_light.c", "iso"),
        ("game-event-side-play", "tests/core/test_game_event_side_play.c", "iso"),
        ("game-event-se-playback", "tests/core/test_game_event_se_playback.c", "iso"),
        ("game-scene-message-create", "tests/core/test_game_scene_message_create.c", "iso"),
        ("game-event-audio", "tests/core/test_game_event_audio.c", "iso"),
        ("game-event-link", "tests/core/test_game_event_link.c", "iso"),
        ("startup-event-module-release", "tests/platform/test_startup_event_module_release.c", "iso"),
        ("startup-render-warm", "tests/platform/test_startup_render_warm.c", "none"),
        ("startup-display-init", "tests/platform/test_startup_display_init.c", "elf"),
        ("render-warm-build", "tests/platform/test_render_warm_build.cpp", "none"),
        ("startup-event-stage2", "tests/platform/test_startup_event_stage2.c", "iso"),
        ("startup-arena-owners", "tests/platform/test_startup_arena_owners.c", "scratch-iso"),
        ("r100-scripts", "tests/core/test_r100_scripts.c", "iso"),
        ("r100-roof-task", "tests/core/test_r100_roof_task.c", "iso"),
        ("r100-counter-task", "tests/core/test_r100_counter_task.c", "iso"),
        ("r100-init-tail", "tests/core/test_r100_init_tail.c", "iso"),
        ("game-cockpit-tutorial", "tests/core/test_game_cockpit_tutorial.c", "iso"),
        ("game-player-abort", "tests/core/test_game_player_abort.c", "iso"),
        ("game-scene-dynamic", "tests/core/test_game_scene_dynamic.c", "both"),
        ("game-scene-dynamic-geometry", "tests/core/test_game_scene_dynamic_geometry.c", "both"),
        ("game-ray-dynamic", "tests/core/test_game_ray_dynamic.c", "elf"),
        ("game-ray-mixed", "tests/core/test_game_ray_mixed.c", "both"),
        ("enemy-se-banks", "tests/core/test_enemy_se_banks.c", "iso"),
        ("game-object-sounds", "tests/core/test_game_object_sounds.c", "iso"),
        ("game-enemy-resources", "tests/core/test_game_enemy_resources.c", "iso"),
        ("game-om-door-geometry", "tests/core/test_game_om_door_geometry.c", "elf"),
        ("game-om-initialize", "tests/core/test_game_om_initialize.c", "both"),
        ("game-om303", "tests/core/test_game_om303.c", "both"),
        ("game-om304", "tests/core/test_game_om304.c", "both"),
        ("game-om305", "tests/core/test_game_om305.c", "both"),
        ("game-om307", "tests/core/test_game_om307.c", "both"),
        ("game-om30a", "tests/core/test_game_om30a.c", "both"),
        ("game-om30e", "tests/core/test_game_om30e.c", "both"),
        ("game-om310", "tests/core/test_game_om310.c", "both"),
        ("game-om320", "tests/core/test_game_om320.c", "both"),
        ("game-om322", "tests/core/test_game_om322.c", "both"),
        ("game-om323", "tests/core/test_game_om323.c", "both"),
        ("game-om324", "tests/core/test_game_om324.c", "both"),
        ("r003-om339", "tests/core/test_r003_om339.c", "both"),
        ("r105-om339-break", "tests/core/test_r105_om339_break.c", "both"),
        ("r703-om42f-break", "tests/core/test_r703_om42f_break.c", "both"),
        ("r803-om381-break", "tests/core/test_r803_om381_break.c", "both"),
        ("r102-om338", "tests/core/test_r102_om338.c", "both"),
        ("r101-om303-break", "tests/core/test_r101_om303_break.c", "both"),
        ("r102-om336-break", "tests/core/test_r102_om336_break.c", "both"),
        ("r102-om31b-break", "tests/core/test_r102_om31b_break.c", "both"),
        ("r101-om309-break", "tests/core/test_r101_om309_break.c", "both"),
        ("r102-om311", "tests/core/test_r102_om311.c", "both"),
        ("r102-room-prefix", "tests/core/test_r102_room.c", "both"),
        ("game-om33f", "tests/core/test_game_om33f.c", "both"),
        ("game-om346", "tests/core/test_game_om346.c", "both"),
        ("game-om354", "tests/core/test_game_om354.c", "both"),
        ("game-om3b0", "tests/core/test_game_om3b0.c", "both"),
        ("game-om3b0-physics-prefix", "tests/core/test_game_om3b0_physics_prefix.c", "both"),
        ("r003-om355", "tests/core/test_r003_om355.c", "both"),
        ("game-om35d", "tests/core/test_game_om35d.c", "both"),
        ("game-om301", "tests/core/test_game_om301.c", "both"),
        ("game-om309", "tests/core/test_game_om309.c", "both"),
        ("game-ol-door2", "tests/core/test_game_ol_door2.c", "both"),
        ("r601-props", "tests/core/test_r601_props.c", "both"),
        ("r600-41d", "tests/core/test_r600_41d.c", "both"),
        ("game-r500-402", "tests/core/test_game_r500_402.c", "both"),
        ("r600-props", "tests/core/test_r600_props.c", "both"),
        ("r600-3dd", "tests/core/test_r600_3dd.c", "both"),
        ("game-services-r701", "tests/platform/test_game_services_r701.c", "both"),
        ("game-services-r702-performance", "tests/platform/test_game_services_r702_performance.c", "both"),
        ("r802-377", "tests/core/test_r802_377.c", "both"),
        ("game-r700-403", "tests/core/test_game_r700_403.c", "both"),
        ("game-r608-props", "tests/core/test_game_r608_props.c", "both"),
        ("game-r803-prop", "tests/core/test_game_r803_prop.c", "both"),
        ("r700-40e", "tests/core/test_r700_40e.c", "both"),
        ("r606-3a8", "tests/core/test_r606_3a8.c", "both"),
        ("r802-363", "tests/core/test_r802_363.c", "both"),
        ("game-r404-31f-retire", "tests/core/test_game_r404_31f_retire.c", "both"),
        ("game-om3eb", "tests/core/test_game_om3eb.c", "iso"),
        ("game-enemy-placements", "tests/core/test_game_enemy_placements.c", "iso"),
        ("game-collision-pair-step", "tests/core/test_game_collision_pair_step.c", "elf"),
        ("game-collision-pair-queries", "tests/core/test_game_collision_pair_queries.c", "none"),
        ("game-collision-sphere-box", "tests/core/test_game_collision_sphere_box.c", "elf"),
        ("game-collision-cylinder-cylinder", "tests/core/test_game_collision_cylinder_cylinder.c", "none"),
        ("game-collision-cylinder-box", "tests/core/test_game_collision_cylinder_box.c", "none"),
        ("game-collision-pair-dispatch", "tests/core/test_game_collision_pair_dispatch.c", "elf"),
        ("game-collision-kind2-pair", "tests/core/test_game_collision_kind2_pair.c", "none"),
        ("game-collision-kind2-box", "tests/core/test_game_collision_kind2_box.c", "none"),
        ("game-collision-box-box", "tests/core/test_game_collision_box_box.c", "none"),
        ("game-camera-follow", "tests/core/test_game_camera_follow.c", "iso"),
        ("game-camera-envelope", "tests/core/test_game_camera_envelope.c", "iso"),
        ("game-camera-shake", "tests/core/test_game_camera_shake.c", "none"),
        ("game-player-child", "tests/core/test_game_player_child.c", "iso"),
        ("game-player-child-attach", "tests/core/test_game_player_child_attach.c", "iso"),
        ("game-player-child-tail", "tests/core/test_game_player_child_tail.c", "both"),
        ("game-math-globals", "tests/core/test_game_math_globals.c", "elf"),
        ("game-player-springs", "tests/core/test_game_player_springs.c", "both"),
        ("game-player-shadow", "tests/core/test_game_player_shadow.c", "iso"),
        ("game-collision-solid-units", "tests/core/test_game_collision_solid_units.c", "none"),
        ("game-player-init-tail", "tests/core/test_game_player_init_tail.c", "iso"),
        ("game-hitarea-objects", "tests/core/test_game_hitarea_objects.c", "none"),
        ("game-hitarea-shapes", "tests/core/test_game_hitarea_shapes.c", "elf"),
        ("game-player-hitarea-tail", "tests/core/test_game_player_hitarea_tail.c", "both"),
        ("game-scene-at-native", "tests/core/test_game_scene_at_native.c", "iso"),
        ("game-scene-at-point", "tests/core/test_game_scene_at_point.c", "none"),
        ("game-om-factory", "tests/core/test_game_om_factory.c", "iso"),
        ("game-object-acquire", "tests/core/test_game_object_acquire.c", "none"),
        ("game-object-resources", "tests/core/test_game_object_resources.c", "iso"),
        ("game-actor-scroll-links", "tests/core/test_game_actor_scroll_links.c", "iso"),
        ("game-ray-static", "tests/core/test_game_ray_static.c", "iso"),
        ("movie-task", "tests/core/test_movie_task.c", "none"),
        ("game-camera", "tests/core/test_game_camera.c", "elf"),
        ("game-movie-pool", "tests/core/test_game_movie_pool.c", "none"),
        ("game-services", "tests/platform/test_game_services.c", "iso"),
        ("game-services-enemy-gate", "tests/platform/test_game_services_enemy_gate.c", "iso"),
        ("game-services-deferred", "tests/platform/test_game_services_deferred.c", "none"),
        ("game-services-r101-deferred", "tests/platform/test_game_services_r101_deferred.c", "none"),
        ("game-services-r206", "tests/platform/test_game_services_r206.c", "both"),
        ("game-services-r022-tally", "tests/platform/test_game_services_r022_tally.c", "iso"),
        ("game-services-r021-count-confirm", "tests/platform/test_game_services_r021_count_confirm.c", "iso"),
        ("game-services-r501-ship-slot", "tests/platform/test_game_services_r501_ship_slot.c", "iso"),
        ("game-services-r700", "tests/platform/test_game_services_r700.c", "both"),
        ("game-services-r022-reset", "tests/platform/test_game_services_r022_reset.c", "iso"),
        ("game-services-r302", "tests/platform/test_game_services_r302.c", "both"),
        ("game-services-event-reentry", "tests/platform/test_game_services_event_reentry.c", "iso"),
        ("game-services-r400", "tests/platform/test_game_services_r400.c", "both"),
        ("game-services-r404", "tests/platform/test_game_services_r404.c", "both"),
        ("game-services-r408", "tests/platform/test_game_services_r408.c", "both"),
        ("game-services-r409", "tests/platform/test_game_services_r409.c", "both"),
        ("game-services-r506", "tests/platform/test_game_services_r506.c", "both"),
        ("game-services-r702", "tests/platform/test_game_services_r702.c", "both"),
        ("game-services-r802", "tests/platform/test_game_services_r802.c", "both"),
        ("game-services-r600", "tests/platform/test_game_services_r600.c", "both"),
        ("game-services-r601", "tests/platform/test_game_services_r601.c", "both"),
        ("game-services-r601-sound", "tests/platform/test_game_services_r601_sound.c", "both"),
        ("game-services-r600-slide", "tests/platform/test_game_services_r600_slide.c", "both"),
        ("game-services-r606", "tests/platform/test_game_services_r606.c", "both"),
        ("game-services-r607", "tests/platform/test_game_services_r607.c", "both"),
        ("game-services-r603", "tests/platform/test_game_services_r603.c", "both"),
        ("game-services-r604", "tests/platform/test_game_services_r604.c", "both"),
        ("r604-props", "tests/core/test_r604_props.c", "both"),
        ("game-services-r604-props", "tests/platform/test_game_services_r604_props.c", "both"),
        ("r604-zippo", "tests/core/test_r604_zippo.c", "both"),
        ("game-services-r604-zippo", "tests/platform/test_game_services_r604_zippo.c", "both"),
        ("game-services-r604-actor", "tests/platform/test_game_services_r604_actor.c", "both"),
        ("game-services-r605", "tests/platform/test_game_services_r605.c", "both"),
        ("game-services-r608", "tests/platform/test_game_services_r608.c", "both"),
        ("game-services-r608-float", "tests/platform/test_game_services_r608_float.c", "both"),
        ("game-services-r608-bridge", "tests/platform/test_game_services_r608_bridge.c", "both"),
        ("r203-arrival", "tests/core/test_r203_arrival.c", "iso"),
        ("r206-evade", "tests/core/test_r206_evade.c", "iso"),
        ("r202-ambient", "tests/core/test_r202_ambient.c", "iso"),
        ("r202-attack-contact", "tests/core/test_r202_attack_contact.c", "iso"),
        ("r202-brace-fx", "tests/core/test_r202_brace_fx.c", "iso"),
        ("r202-hold-fx", "tests/core/test_r202_hold_fx.c", "iso"),
        ("r202-selector22-fx", "tests/core/test_r202_selector22_fx.c", "iso"),
        ("r202-ranged-fx", "tests/core/test_r202_ranged_fx.c", "iso"),
        ("r202-escort-death", "tests/core/test_r202_escort_death.c", "iso"),
        ("r202-dual-warning", "tests/core/test_r202_dual_warning.c", "iso"),
        ("r202-projectile", "tests/core/test_r202_projectile.c", "iso"),
        ("r202-melee-fx", "tests/core/test_r202_melee_fx.c", "iso"),
        ("r202-run-fx", "tests/core/test_r202_run_fx.c", "iso"),
        ("r202-run-pcm", "tests/core/test_r202_run_pcm.c", "iso"),
        ("r202-opening-pcm", "tests/core/test_r202_opening_pcm.c", "iso"),
        ("r302-walk05", "tests/core/test_r302_walk05.c", "iso"),
        ("r302-esp08", "tests/core/test_r302_esp08.c", "iso"),
        ("r302-ev14-type0", "tests/core/test_ev14_el5a_sparks.c", "iso"),
        ("r302-ev13-type7", "tests/core/test_ev13_distortion7.c", "iso"),
        ("r302-ev14-type12", "tests/core/test_ev14_world12.c", "iso"),
        ("r302-esp08-draw", "tests/core/test_r302_esp08_draw.c", "iso"),
        ("r202-escort11", "tests/core/test_r202_escort11.c", "iso"),
        ("r202-escort29", "tests/core/test_r202_escort29.c", "iso"),
        ("r202-charge", "tests/core/test_r202_charge.c", "iso"),
        ("r202-death", "tests/core/test_r202_death.c", "iso"),
        ("r206-entry", "tests/core/test_r206_entry.c", "iso"),
        ("r400-drop", "tests/core/test_r400_drop.c", "iso"),
        ("r402-melee", "tests/core/test_r402_melee.c", "iso"),
        ("r607-landing", "tests/core/test_r607_landing.c", "iso"),
        ("r607-melee-fx", "tests/core/test_r607_melee_fx.c", "iso"),
        ("r607-recovery-audio", "tests/core/test_r607_recovery_audio.c", "iso"),
        ("mixed-audio", "tests/core/test_mixed_audio.c", "iso"),
        ("r702-ordinary-audio", "tests/core/test_r702_ordinary_audio.c", "iso"),
        ("r703-em1f-audio", "tests/core/test_r703_em1f_audio.c", "iso"),
        ("r804-entry-audio", "tests/core/test_r804_entry_audio.c", "iso"),
        ("game-r206-stone-voice", "tests/core/test_r206_stone_voice.c", "iso"),
        ("game-services-r800", "tests/platform/test_game_services_r800.c", "both"),
        ("game-services-r804", "tests/platform/test_game_services_r804.c", "both"),
        ("game-services-r406-slopes", "tests/platform/test_game_services_r406_slopes.c", "both"),
        ("game-services-r407-shutter", "tests/platform/test_game_services_r407_shutter.c", "both"),
        ("game-services-r404-press", "tests/platform/test_game_services_r404_press.c", "both"),
        ("game-services-r305", "tests/platform/test_game_services_r305.c", "both"),
        ("game-om371-motion", "tests/core/test_game_om371_motion.c", "both"),
        ("game-services-observation", "tests/platform/test_game_services_observation.c", "none"),
        ("game-enemy-actor", "tests/core/test_game_enemy_actor.c", "iso"),
        ("game-r500-drinking-effect", "tests/core/test_game_r500_drinking_effect.c", "iso"),
        ("game-effect-r200-em0c-producer", "tests/core/test_game_effect_r200_em0c_producer.c", "iso"),
        ("game-effect-r200-part15", "tests/core/test_game_effect_r200_part15.c", "iso"),
        ("game-enemy-em0c-near", "tests/core/test_game_enemy_em0c_near.c", "iso"),
        ("game-effect-r200-esp24", "tests/core/test_game_effect_r200_esp24.c", "iso"),
        ("game-enemy-model", "tests/core/test_game_enemy_model.c", "iso"),
        ("game-enemy-hp", "tests/core/test_game_enemy_hp.c", "iso"),
        ("game-enemy-behavior", "tests/core/test_game_enemy_behavior.c", "both"),
        ("game-enemy-hitareas", "tests/core/test_game_enemy_hitareas.c", "both"),
        ("game-enemy-finalize", "tests/core/test_game_enemy_finalize.c", "both"),
        ("game-registered-em0a-wide", "tests/core/test_game_registered_em0a_wide.c", "iso"),
        ("game-enemy-attack-select", "tests/core/test_game_enemy_attack_select.c", "none"),
        ("game-enemy-r200-alias", "tests/core/test_game_enemy_r200_alias.c", "iso"),
        ("game-r102-hold-voice", "tests/core/test_game_r102_hold_voice.c", "iso"),
        ("game-registered-seq-sound", "tests/core/test_game_registered_seq_sound.c", "iso"),
        ("r801-next", "tests/core/test_r801_next.c", "iso"),
        ("r801-wait-audio", "tests/core/test_r801_wait_audio.c", "iso"),
        ("game-r302-attack-voice", "tests/core/test_game_r302_attack_voice.c", "iso"),
        ("game-r302-death", "tests/core/test_game_r302_death.c", "iso"),
        ("game-r302-death-fx", "tests/core/test_game_r302_death_fx.c", "iso"),
        ("game-r302-death-pcm", "tests/core/test_game_r302_death_pcm.c", "iso"),
        ("game-r500-drinking-voice", "tests/core/test_game_r500_drinking_voice.c", "iso"),
        ("game-registered-seq-a0", "tests/core/test_game_registered_seq_a0.c", "iso"),
        ("game-registered-seq-turn", "tests/core/test_game_registered_seq_turn.c", "iso"),
        ("game-registered-seq-core-attack", "tests/core/test_game_registered_seq_core_attack.c", "iso"),
        ("game-registered-seq-aa", "tests/core/test_game_registered_seq_aa.c", "iso"),
        ("game-enemy-factory", "tests/core/test_game_enemy_factory.c", "none"),
        ("game-enemy-entry", "tests/core/test_game_enemy_entry.c", "iso"),
        ("game-enemy-entry-tail", "tests/core/test_game_enemy_entry_tail.c", "iso"),
        ("r801-em6a-entry", "tests/core/test_r801_em6a_entry.c", "iso"),
        ("r801-em6a-hitarea", "tests/core/test_r801_em6a_hitarea.c", "iso"),
        ("r801-em6a-lights", "tests/core/test_r801_em6a_lights.c", "iso"),
        ("r504-em60-entry", "tests/core/test_r504_em60_entry.c", "iso"),
        ("r602-ev25-cut14", "tests/core/test_r602_ev25_cut14.c", "iso"),
        ("r602-ev25-final", "tests/core/test_r602_ev25_final.c", "iso"),
        ("late-boss-choice", "tests/core/test_late_boss_choice.c", "iso"),
        ("game-enemy-manager", "tests/core/test_game_enemy_manager.c", "none"),
        ("game-enemy-random", "tests/core/test_game_enemy_random.c", "none"),
        ("game-enemy-timer-math", "tests/core/test_game_enemy_timer_math.c", "none"),
        ("game-enemy-ems", "tests/core/test_game_enemy_ems.c", "iso"),
        ("game-em27-retired-escape", "tests/core/test_game_em27_retired_escape.c", "iso"),
        ("game-enemy-near", "tests/core/test_game_enemy_near.c", "iso"),
        ("game-enemy-r200-live-recoil", "tests/core/test_game_enemy_r200_live_recoil.c", "none"),
        ("r103-registered-take", "tests/core/test_r103_registered_take.c", "iso"),
        ("game-enemy-first-damage", "tests/core/test_game_enemy_first_damage.c", "iso"),
        ("game-enemy-r102-rear-collateral", "tests/core/test_game_enemy_r102_rear_collateral.c", "elf"),
        ("game-r103-counter-timer", "tests/core/test_game_r103_counter_timer.c", "iso"),
        ("game-enemy-r104-ordinary", "tests/core/test_game_enemy_r104_ordinary.c", "iso"),
        ("game-enemy-motion", "tests/core/test_game_enemy_motion.c", "iso"),
        ("game-enemy-2ad", "tests/core/test_game_enemy_2ad.c", "iso"),
        ("game-enemy-weapon", "tests/core/test_game_enemy_weapon.c", "iso"),
        ("game-weapon-effect-release", "tests/core/test_game_weapon_effect_release.c", "iso"),
        ("r003-om382", "tests/core/test_r003_om382.c", "both"),
        ("game-enemy-2a2-init", "tests/core/test_game_enemy_2a2_init.c", "iso"),
        ("game-enemy-row2-actor", "tests/core/test_game_enemy_row2_actor.c", "iso"),
        ("mc-exit", "tests/core/test_mc_exit.c", "iso"),
        ("memory-card-end", "tests/platform/test_memory_card_end.c", "none"),
        ("mc-control-flow", "tests/core/test_mc_control_flow.c", "iso"),
        ("audio-events", "tests/platform/test_audio_events.c", "iso"),
        ("audio-effect-config", "tests/platform/test_audio_effect_config.c", "elf"),
        ("audio-reverb-route", "tests/platform/test_audio_reverb_route.c", "iso"),
        ("audio-reverb-bus", "tests/platform/test_audio_reverb_bus.c", "iso"),
        ("se-reverb-consumer", "tests/platform/test_se_reverb_consumer.c", "iso"),
        ("audio-session-volume", "tests/platform/test_audio_session_volume.c", "none"),
        ("audio-session-volume-sink", "tests/platform/test_audio_session_volume_sink.c", "none"),
        ("qa-sound-exit-tape", "tests/platform/test_qa_sound_exit_tape.c", "none"),
        ("qa-finite-audio-wait", "tests/platform/test_qa_finite_audio_wait.c", "none"),
        ("se-voice", "tests/core/test_se_voice.c", "iso"),
        ("se-stop", "tests/core/test_se_stop.c", "iso"),
        ("se-bank2", "tests/core/test_se_bank2.c", "iso"),
        ("sound-control", "tests/core/test_sound_control.c", "iso"),
        ("video-player", "tests/platform/test_video_player.c", "movie"),
        ("video-pause", "tests/platform/test_video_pause.c", "none"),
        ("native-input", "tests/platform/test_native_input.c", "iso"),
        ("game-pad-analog", "tests/core/test_game_pad_analog.c", "none"),
        ("frame-state", "tests/core/test_frame_state.c", "none"),
        ("screen-fade", "tests/core/test_screen_fade.c", "none"),
        ("game-scene-setup", "tests/core/test_game_scene_setup.c", "none"),
        ("sound-scene", "tests/core/test_sound_scene.c", "iso"),
        ("game-collision-pairs", "tests/core/test_game_collision_pairs.c", "none"),
        ("game-room-module", "tests/core/test_game_room_module.c", "iso"),
        ("game-effects", "tests/core/test_game_effects.c", "iso"),
        ("game-scene-filters", "tests/core/test_game_scene_filters.c", "iso"),
        ("bgm-requests", "tests/core/test_bgm_requests.c", "iso"),
        ("bgm-title-output-mode", "tests/core/test_bgm_title_output_mode.c", "iso"),
        ("bgm-automatic", "tests/core/test_bgm_automatic.c", "iso"),
        ("se-voice-stop-bank", "tests/core/test_se_voice_stop_bank.c", "iso"),
        ("title-texture", "tests/core/test_title_texture.c", "iso"),
        ("adx", "tests/assets/test_adx.c", "adx-reference"),
        ("adx-compact", "tests/assets/test_adx_compact.c", "event-adx-reference"),
        ("adx-mono", "tests/assets/test_adx_mono.c", "iso"),
        ("adx-core-stereo", "tests/assets/test_adx_core_stereo.c", "iso"),
        ("se-adx-sequence", "tests/core/test_se_adx_sequence.c", "iso"),
        ("r8-boss-audio", "tests/core/test_r8_boss_audio.c", "iso"),
        ("adx-stream", "tests/platform/test_adx_stream.c", "iso"),
        ("sound-scene-tick", "tests/core/test_sound_scene_tick.c", "iso"),
        ("game-world-light", "tests/core/test_game_world_light.c", "iso"),
        ("game-world-light-r100", "tests/core/test_game_world_light_r100.c", "iso"),
        ("game-world-light-step", "tests/core/test_game_world_light_step.c", "iso"),
        ("game-model-packets", "tests/core/test_game_model_packets.c", "none"),
        ("game-collision-solids", "tests/core/test_game_collision_solids.c", "none"),
        ("game-scene-tables", "tests/core/test_game_scene_tables.c", "iso"),
        ("game-environment", "tests/core/test_game_environment.c", "iso"),
        ("title-level-texture", "tests/core/test_title_level_texture.c", "iso"),
        ("game-title-player", "tests/core/test_game_title_player.c", "none"),
        ("game-checkpoint", "tests/core/test_game_checkpoint.c", "none"),
        ("game-scene-at", "tests/core/test_game_scene_at.c", "iso"),
        ("game-action-buttons", "tests/core/test_game_action_buttons.c", "none"),
        ("game-scene-spawns", "tests/core/test_game_scene_spawns.c", "none"),
        ("game-scene-placements", "tests/core/test_game_scene_placements.c", "iso"),
        ("game-scene-ui", "tests/core/test_game_scene_ui.c", "iso"),
        ("game-event", "tests/core/test_game_event.c", "elf"),
        ("display-state", "tests/core/test_display_state.c", "elf"),
        ("display-field", "tests/platform/test_display_field.c", "none"),
        ("qa-display-refresh", "tests/platform/test_qa_display_refresh.cpp", "scratch"),
        ("qa-draw-skip", "tests/platform/test_qa_draw_skip.cpp", "none"),
        ("qa-waypoint-pad", "tests/platform/test_qa_waypoint_pad.cpp", "none"),
        ("qa-route-pad", "tests/platform/test_qa_route_pad.cpp", "none"),
        ("qa-warp-trace", "tests/platform/test_startup_qa_warp_trace.cpp", "none"),
        ("qa-enemy-observation", "tests/platform/test_startup_qa_enemy_observation.cpp", "none"),
        ("qa-actor-draw-trace", "tests/platform/test_startup_qa_actor_draw_trace.cpp", "none"),
        ("qa-world-draw-trace", "tests/platform/test_startup_qa_world_draw_trace.cpp", "none"),
        ("qa-capture-scenes", "tests/test-qa-capture-scenes.cpp", "none"),
        ("qa-tick-cap", "tests/platform/test_qa_tick_cap.cpp", "none"),
        ("startup-display-field", "tests/platform/test_startup_display_field.c", "none"),
        ("game-camera-step", "tests/core/test_game_camera_step.c", "iso"),
        ("game-camera-projection", "tests/core/test_game_camera_projection.c", "both"),
        ("game-scene-finish", "tests/core/test_game_scene_finish.c", "iso"),
        ("game-scene-step", "tests/core/test_game_scene_step.c", "iso"),
        ("game-nearcheck", "tests/core/test_game_nearcheck.c", "iso"),
        ("game-object-move-live", "tests/core/test_game_object_move_live.c", "both"),
        ("game-scene-aux", "tests/core/test_game_scene_aux.c", "none"),
        ("ui-order", "tests/core/test_ui_order.c", "none"),
        ("game-object-step", "tests/core/test_game_object_step.c", "iso"),
        ("game-render-projection", "tests/core/test_game_render_projection.c", "iso"),
        ("game-render-steps", "tests/core/test_game_render_steps.c", "iso"),
        ("game-children-step", "tests/core/test_game_children_step.c", "none"),
        ("game-children-draw", "tests/core/test_game_children_draw.c", "none"),
        ("game-ray-query", "tests/core/test_game_ray_query.c", "iso"),
        ("game-scene-at-step", "tests/core/test_game_scene_at_step.c", "iso"),
        ("game-scene-at-age", "tests/core/test_game_scene_at_age.c", "iso"),
        ("game-hitarea-frame", "tests/core/test_game_hitarea_frame.c", "both"),
        ("game-player-frame", "tests/core/test_game_player_frame.c", "elf"),
        ("game-player-targets", "tests/core/test_game_player_targets.c", "both"),
        ("game-player-idle-input", "tests/core/test_game_player_idle_input.c", "iso"),
        ("game-player-idle-target", "tests/core/test_game_player_idle_target.c", "iso"),
        ("game-player-square-input", "tests/core/test_game_player_square_input.c", "iso"),
        ("game-player-square-attack", "tests/core/test_game_player_square_attack.c", "iso"),
        ("game-player-square-frame", "tests/core/test_game_player_square_frame.c", "iso"),
        ("game-player-attack-hitarea", "tests/core/test_game_player_attack_hitarea.c", "both"),
        ("game-player-walk", "tests/core/test_game_player_walk.c", "iso"),
        ("game-player-run", "tests/core/test_game_player_run.c", "iso"),
        ("game-player-post-state", "tests/core/test_game_player_post_state.c", "none"),
        ("game-collision-solid-step", "tests/core/test_game_collision_solid_step.c", "both"),
        ("game-player-terrain", "tests/core/test_game_player_terrain.c", "iso"),
        ("game-player-ground-pose", "tests/core/test_game_player_ground_pose.c", "elf"),
        ("game-ee-acos", "tests/core/test_game_ee_acos.c", "none"),
        ("game-om-frame", "tests/core/test_game_om_frame.c", "iso"),
        ("game-r100-door-sound", "tests/core/test_game_r100_door_sound.c", "both"),
        ("game-om-damage", "tests/core/test_game_om_damage.c", "none"),
        ("game-om-reaction", "tests/core/test_game_om_reaction.c", "none"),
        ("game-om-damage-frame", "tests/core/test_game_om_damage_frame.c", "iso"),
        ("game-object-opacity", "tests/core/test_game_object_opacity.c", "none"),
        ("game-effects-frame", "tests/core/test_game_effects_frame.c", "both"),
        ("r607-ambient", "tests/core/test_r607_ambient.c", "both"),
        ("game-esp07", "tests/core/test_game_esp07.c", "iso"),
        ("game-esp14", "tests/core/test_game_esp14.c", "iso"),
        ("game-effect-exp", "tests/core/test_game_effect_exp.c", "none"),
        ("game-effect-node", "tests/core/test_game_effect_node.c", "both"),
        ("game-esp-update", "tests/core/test_game_esp_update.c", "both"),
        ("game-effects-trans", "tests/core/test_game_effects_trans.c", "both"),
        ("esp16-trans", "tests/core/test_esp16_trans.c", "both"),
        ("game-effect-sprite", "tests/core/test_game_effect_sprite.c", "both"),
        ("game-effects-two-frames", "tests/core/test_game_effects_two_frames.c", "both"),
        ("effect-postprocess-reference", "tests/platform/test_effect_postprocess_reference.c", "iso"),
        ("effect-warp-source-known", "tests/platform/test_effect_warp_source_known.c", "none"),
        ("static-mesh-signed-w", "tests/assets/test_static_mesh_signed_w.c", "iso"),
        ("game-esp-1a", "tests/core/test_game_esp_1a.c", "both"),
        ("game-actor-model-trans", "tests/core/test_game_actor_model_trans.c", "iso"),
        ("game-actor-shadow-draw", "tests/core/test_game_actor_shadow_draw.c", "iso"),
        ("game-actor-model-draw", "tests/core/test_game_actor_model_draw.c", "iso"),
        ("game-actor-model-material", "tests/core/test_game_actor_model_material.c", "iso"),
        ("game-actor-model-program2", "tests/core/test_game_actor_model_program2.c", "iso"),
        ("game-actor-model-program30", "tests/core/test_game_actor_model_program30.c", "iso"),
        ("skinned-mesh-transform2", "tests/assets/test_skinned_mesh_transform2.c", "iso"),
        ("skinned-mesh-transform30", "tests/assets/test_skinned_mesh_transform30.c", "iso"),
        ("game-actor-render", "tests/core/test_game_actor_render.c", "iso"),
        ("game-actor-aux", "tests/core/test_game_actor_aux.c", "iso"),
        ("game-actor-model-light", "tests/core/test_game_actor_model_light.c", "iso"),
        ("game-actor-light-normalize", "tests/core/test_game_actor_light_normalize.c", "none"),
        ("game-actor-node-unlit", "tests/core/test_game_actor_node_unlit.c", "iso"),
        ("game-actor-light-ambient", "tests/core/test_game_actor_light_ambient.c", "none"),
        ("game-scene-visibility", "tests/core/test_game_scene_visibility.c", "iso"),
        ("game-scene-box-visibility", "tests/core/test_game_scene_box_visibility.c", "iso"),
        ("id-tick", "tests/core/test_id_tick.c", "none"),
        ("game-cockpit-gameplay", "tests/core/test_game_cockpit_gameplay.c", "iso"),
        ("game-cockpit-heat", "tests/core/test_game_cockpit_heat.c", "iso"),
        ("game-cockpit-widgets", "tests/core/test_game_cockpit_widgets.c", "iso"),
        ("skinned-mesh-clip", "tests/assets/test_skinned_mesh_clip.c", "iso"),
        ("game-actor-model-draw-queue", "tests/core/test_game_actor_model_draw_queue.c", "iso"),
        ("shadow-world-packet", "tests/platform/test_shadow_world_packet.c", "none"),
        ("game-stage-shadow", "tests/core/test_game_stage_shadow.c", "iso"),
        ("actor-world-queue", "tests/platform/test_actor_world_queue.c", "iso"),
        ("game-om-fragments-frame", "tests/core/test_game_om_fragments_frame.c", "iso"),
        ("game-om-wait-frame", "tests/core/test_game_om_wait_frame.c", "iso"),
        ("game-om-segments-frame", "tests/core/test_game_om_segments_frame.c", "iso"),
        ("game-om35d-frame", "tests/core/test_game_om35d_frame.c", "iso"),
        ("game-om3eb-frame", "tests/core/test_game_om3eb_frame.c", "iso"),
        ("game-object-live-trans", "tests/core/test_game_object_live_trans.c", "iso"),
        ("game-player-opacity", "tests/core/test_game_player_opacity.c", "iso"),
        ("game-player-frame-tail", "tests/core/test_game_player_frame_tail.c", "none"),
        ("game-cloth-wind", "tests/core/test_game_cloth_wind.c", "both"),
        ("game-player-child-wind-update", "tests/core/test_game_player_child_wind_update.c", "both"),
        ("game-actor-attached-sound", "tests/core/test_game_actor_attached_sound.c", "iso"),
        ("game-om324-attached-pending", "tests/core/test_game_om324_attached_pending.c", "both"),
        ("game-om324-started-pitch", "tests/core/test_game_om324_started_pitch.c", "both"),
        ("game-enemy-started-pitch", "tests/core/test_game_enemy_started_pitch.c", "iso"),
        ("game-ema2-impact-sound", "tests/core/test_game_ema2_impact_sound.c", "iso"),
        ("game-enemy-impact-sound", "tests/core/test_game_enemy_impact_sound.c", "iso"),
        ("game-enemy-state71-sound", "tests/core/test_game_enemy_state71_sound.c", "iso"),
        ("game-enemy-6b-sound", "tests/core/test_game_enemy_6b_sound.c", "iso"),
        ("se-pitch", "tests/assets/test_se_pitch.c", "iso"),
        ("game-actor-attached-pitch", "tests/core/test_game_actor_attached_pitch.c", "iso"),
        ("game-terrain-sphere", "tests/core/test_game_terrain_sphere.c", "iso"),
        ("game-terrain-quad", "tests/core/test_game_terrain_quad.c", "iso"),
        ("game-player-terrain-frame", "tests/core/test_game_player_terrain_frame.c", "iso"),
        ("game-action-button-step", "tests/core/test_game_action_button_step.c", "iso"),
        ("game-cloth-templates", "tests/core/test_game_cloth_templates.c", "elf"),
        ("game-cloth-geometry", "tests/core/test_game_cloth_geometry.c", "both"),
        ("game-player-child-step", "tests/core/test_game_player_child_step.c", "none"),
        ("game-cloth-runtime", "tests/core/test_game_cloth_runtime.c", "both"),
        ("game-player-child-move", "tests/core/test_game_player_child_move.c", "both"),
        ("game-cloth-forces", "tests/core/test_game_cloth_forces.c", "both"),
        ("game-axis-angle", "tests/core/test_game_axis_angle.c", "none"),
        ("game-cloth-angles", "tests/core/test_game_cloth_angles.c", "both"),
        ("game-cloth-collision", "tests/core/test_game_cloth_collision.c", "none"),
        ("game-cloth-collision-iso", "tests/core/test_game_cloth_collision_iso.c", "both"),
        ("game-cloth-point", "tests/core/test_game_cloth_point.c", "none"),
        ("game-cloth-distances", "tests/core/test_game_cloth_distances.c", "both"),
        ("game-cloth-finish", "tests/core/test_game_cloth_finish.c", "both"),
        ("game-player-child-update", "tests/core/test_game_player_child_update.c", "both"),
        ("game-player-door-probe", "tests/core/test_game_player_door_probe.c", "iso"),
        ("game-action-button-set", "tests/core/test_game_action_button_set.c", "none"),
        ("game-effect-create", "tests/core/test_game_effect_create.c", "both"),
        ("game-actor-sequence-sound", "tests/core/test_game_actor_sequence_sound.c", "iso"),
        ("game-player-frame-physics", "tests/core/test_game_player_frame_physics.c", "both"),
        ("game-scene-at-damage", "tests/core/test_game_scene_at_damage.c", "iso"),
        ("sdk-rotation-trig", "tests/core/test_sdk_rotation_trig.c", "none"),
        ("game-scene-post", "tests/core/test_game_scene_post.c", "iso"),
        ("game-cockpit-frame", "tests/core/test_game_cockpit_frame.c", "iso"),
        ("game-door", "tests/core/test_game_door.c", "iso"),
        ("game-subscreen-save", "tests/core/test_game_subscreen_save.c", "iso"),
        ("save-map-sound", "tests/core/test_save_map_sound.c", "iso"),
        ("r101-live-mono-gain", "tests/core/test_r101_live_mono_gain.c", "iso"),
        ("game-message-step", "tests/core/test_game_message_step.c", "iso"),
        ("game-objects-update", "tests/core/test_game_objects_update.c", "none"),
        ("sound-spatial-step", "tests/core/test_sound_spatial_step.c", "iso"),
        ("game-system-menu", "tests/core/test_game_system_menu.c", "iso"),
        ("game-scene-exit", "tests/core/test_game_scene_exit.c", "iso"),
        ("game-room-death-dispatch", "tests/core/test_game_room_death_dispatch.c", "both"),
        ("scene-exit-cleanup", "tests/core/test_scene_exit_cleanup.c", "iso"),
        ("game-scene-meshes", "tests/core/test_game_scene_meshes.c", "iso"),
        ("static-mesh", "tests/assets/test_static_mesh.c", "iso"),
        ("tm3", "tests/assets/test_tm3.c", "iso"),
        ("static-mesh-transform", "tests/assets/test_static_mesh_transform.c", "iso"),
        ("static-model-constants", "tests/assets/test_static_model_constants.c", "none"),
        ("static-mesh-program10", "tests/assets/test_static_mesh_program10.c", "iso"),
        ("static-mesh-clip10", "tests/assets/test_static_mesh_clip10.c", "none"),
        ("static-mesh-program10-packets", "tests/assets/test_static_mesh_program10_packets.c", "iso"),
        ("game-object-static", "tests/core/test_game_object_static.c", "iso"),
        ("scene-at-units", "tests/core/test_scene_at_units.c", "iso"),
        ("r608-area", "tests/core/test_r608_area.c", "iso"),
        ("game-collision-scroll", "tests/core/test_game_collision_scroll.c", "iso"),
        ("game-scenario-exec", "tests/core/test_game_scenario_exec.c", "none"),
        ("game-scenario-soft-event", "tests/core/test_game_scenario_soft_event.c", "none"),
        ("game-scenario-soft-kind0", "tests/core/test_game_scenario_soft_kind0.c", "iso"),
        ("r100-watch-geometry", "tests/core/test_r100_watch_geometry.c", "iso"),
        ("r003-event", "tests/core/test_r003_event.c", "iso"),
        ("r003-flag", "tests/core/test_r003_flag.c", "both"),
        ("r105-room-init", "tests/core/test_r105_room.c", "iso"),
        ("r105-paper", "tests/core/test_r105_paper.c", "iso"),
        ("r105-gate", "tests/core/test_r105_gate.c", "both"),
        ("r105-room", "tests/core/test_r105_room.c", "iso"),
        ("r003-om31a", "tests/core/test_r003_om31a.c", "both"),
        ("r100-init", "tests/rooms/test_r100_init.c", "iso"),
        ("r100-exit", "tests/rooms/test_r100_exit.c", "iso"),
        ("r100-jump-exit", "tests/core/test_r100_jump_exit.c", "iso"),
        ("static-world-queue", "tests/platform/test_static_world_queue.c", "iso"),
        ("game-object-sound", "tests/core/test_game_object_sound.c", "iso"),
        ("sound-scene-exit", "tests/core/test_sound_scene_exit.c", "iso"),
        ("id-entry-reset", "tests/core/test_id_entry_reset.c", "iso"),
        ("id-layout-rotation", "tests/core/test_id_layout_rotation.c", "iso"),
        ("id-animation", "tests/core/test_id_animation.c", "iso"),
        ("id-text", "tests/core/test_id_text.c", "iso"),
        ("id-number", "tests/core/test_id_number.c", "iso"),
        ("id-alignment", "tests/core/test_id_alignment.c", "iso"),
        ("r020-title", "tests/rooms/test_r020_title.c", "iso"),
        ("r100", "tests/rooms/test_r100.c", "iso"),
    ]
    by_name = {case[0]: case for case in extra_tests}
    missing_focus = set(args.focus).difference(by_name)
    if missing_focus:
        parser.error("Unknown manifest test: " + ", ".join(sorted(missing_focus)))
    focused = [by_name[name] for name in dict.fromkeys(args.focus)]
    standalone_focus = standalone_focused_tests(focused)
    prepared_modules = [] if standalone_focus else modules
    manifest["native_module_preparation"] = dict(
        mode="reviewed-standalone-focus" if standalone_focus else "complete-native-archive",
        catalog_modules=len(modules), prepared_modules=len(prepared_modules),
        archive_required=not standalone_focus)

    recording_transport_tests = {
        "game-om324-started-pitch", "game-enemy-started-pitch", "game-ema2-impact-sound", "game-enemy-impact-sound",
        "game-enemy-state71-sound",
        "save-map-sound", "r101-live-mono-gain", "game-enemy-r200-alias", "game-r102-hold-voice",
        "game-services-r604-actor",
        "game-r206-stone-voice",
        "game-registered-seq-sound", "game-registered-seq-aa",
    }
    # Select, compile and archive the same audio recorder for each fixture.
    sequence_transport_tests = {
        "r202-escort-death",
        "r202-dual-warning",
        "r202-projectile",
        "game-om309",
        "r202-attack-contact",
        "r202-melee-fx",
        "r202-run-fx",
        "r202-run-pcm",
        "r202-opening-pcm",
        "r202-death",
        "game-services-r603",
        "r8-boss-audio",
        "se-adx-sequence", "game-enemy-6b-sound", "game-r302-attack-voice", "game-r302-death-pcm", "game-r302-death-fx", "game-r500-drinking-voice",
        "game-services-r407-shutter",
        "game-services-r600-slide",
    }
    boundary_transport_tests = {
        "game-registered-seq-a0", "game-registered-seq-turn", "game-registered-seq-core-attack",
    }
    recording_transport_tests.update(sequence_transport_tests | boundary_transport_tests)
    recording_voice_object = output / "se_voice_recording_transport.o"
    recording_a0_voice_object = output / "se_voice_recording_a0_boundary.o"
    recording_core_attack_voice_object = output / "se_voice_recording_core_attack_boundary.o"
    recording_sequence_voice_object = output / "se_voice_recording_sequence.o"
    r801_wait_voice_object = output / "se_voice_r801_wait_audio.o"
    source_inputs = {"tools/build-native.py", "tools/native_modules.py", "tools/test_contracts.py", "tools/compiler_response.py", "tools/workspace_paths.py",
                     "tools/compiled_objects.py", "tools/native_test_executables.py", "tools/native_build_evidence.py", "tools/windows_link_inputs.py",
                     "tests/test_cpp_abi.cpp", "tests/core/test_rng.c",
                     "tests/core/test_boot.c", "tests/platform/test_disc.c", "tests/rooms/test_r207.c",
                     "tests/platform/test_memory.c", "tests/core/test_tasks.c",
                     "tests/platform/test_task_threads.c", "tests/platform/test_scratch.h",
                     "tests/assets/test_tim2.c", "tools/decode-tim2.c",
                     "tests/assets/test_model.c", "tests/core/test_startup_task.c", "tests/core/test_dvd_jobs.c",
                     "tests/assets/test_core_bundle.c", "tests/assets/test_sound_bank.c",
                     "tests/core/test_font_state.c", "tests/core/test_menu_state.c",
                     "tests/platform/test_audio_startup.c", "tests/platform/test_startup_host.c", "tools/run-startup.c",
                     "tests/assets/test_font_texture.c", "tools/font-texture-qa.c", "tests/core/test_game_start.c",
                     "tests/core/test_mc_boot_id.c",
                     "tests/core/test_font_draw.c", "tests/core/test_game_gate.c",
                     "tests/core/test_id_base.c", "tests/core/test_packed_message.c", "tests/core/test_game_init.c",
                     "tests/core/test_id_jobs.c", "tests/core/test_id_texture.c",
                     "tests/core/test_mc_control.c", "tests/core/test_game_stage.c", "tests/core/test_game_children.c"}
    shared_headers = {"game_scene_dynamic_quad": "src/core/game_scene_dynamic_geometry.h","game_cloth_geometry": "src/core/game_cloth_templates.h","game_room_arena": "src/core/game_room_pools.h","game_object_static": "src/core/game_object_step.h","id_jobs_texture": "src/core/id_jobs.h", "id_jobs_primitive": "src/core/id_jobs.h",
                      "game_enemy_placements": "src/core/game_scene_placements.h", "game_enemy_weapon_init": "src/core/game_enemy_weapon.h",
                      "game_scene_meshes_finish": "src/core/game_scene_meshes.h",
                      "game_actor_hierarchy": "src/core/game_actor_model.h",
                      "game_world_light_select": "src/core/game_world_light.h",
                      "game_scene_meshes_material": "src/core/game_scene_meshes.h"}
    source_inputs.update(source for _, source, _ in extra_tests)
    # Capture transitive/shared ABI inputs too: a module's public header can
    # borrow a second owner's layout without sharing its source filename.
    source_inputs.update(path.relative_to(PROJECT).as_posix() for path in (PROJECT / "src").rglob("*.h"))
    source_inputs.update(path.relative_to(PROJECT).as_posix() for path in (PROJECT / "src").rglob("*.inc"))
    for pattern in ("*.h", "*.inc"):
        source_inputs.update(path.relative_to(PROJECT).as_posix() for path in (PROJECT / "tests").rglob(pattern))
    source_inputs.update({"tests/assets/oracle_static_mesh_transform.py",
                          "tests/assets/oracle_actor_bind_pose.py",
                          "tests/assets/oracle_player_springs.py",
                          "tests/assets/oracle_static_mesh_program10.py",
                          "tests/assets/oracle_static_mesh_clip10.py"})
    for name, source in modules:
        source_inputs.add(source)
        source_inputs.add(shared_headers.get(name, str(Path(source).with_suffix(".h")).replace("\\", "/")))
    initial_sources, includes, time_sensitive = project_inputs(
        PROJECT, (source for _, source in modules), source_inputs)
    evidence = NativeBuildEvidence(PROJECT, archive_report, manifest, initial_sources, source_hashes)
    try:
        manifest["test_contracts"] = check_contracts(PROJECT, extra_tests)
    except TestContractError as error:
        manifest.update(status="failed", error=str(error))
        manifest.update(evidence.failure('test-contracts', str(error)))
        save_report(terminal=True)
        raise SystemExit(str(error))
    cache = None if args.no_object_cache else ObjectCache.for_build(cache_root, compiler, env)
    cache_writes = []
    module_candidates = []
    if cache and (args.reuse_test_executables or args.reuse_frozen_test_executables):
        executable_reuse = NativeTestExecutables(PROJECT,output,compiler,env,cache,initial_sources,
                                                 frozen_equivalence=args.reuse_frozen_test_executables)
    manifest['test_executable_reuse_policy'] = dict(requested=args.reuse_test_executables or args.reuse_frozen_test_executables,
        frozen_equivalence_requested=args.reuse_frozen_test_executables,
        enabled=executable_reuse is not None,default='compile/link; explicit opt-in required')
    save_report()
    last_report = time.monotonic()

    def compile_object(label, source, target, extra_flags=(), *, native_module=False, driver=None,
                       dependency_graph=None, volatile=None):
        command = (common if driver is None else driver) + [*extra_flags, "-c", source, "-o", target]
        key = None
        if cache:
            key, command = cache.prepare(PROJECT, command, source, initial_sources,
                includes if dependency_graph is None else dependency_graph,
                time_sensitive if volatile is None else volatile)
        if driver is not None and not key:
            # Volatile inputs disable caching, not the requested __FILE__ map.
            command = [*command[:-2], "-ffile-prefix-map=" + str(PROJECT) + "=.", *command[-2:]]
        started = time.monotonic()
        if key and cache.restore(key, target):
            log = logs / (label + ".log")
            log.write_text(f"Restored verified object from cache {key}\n", encoding="utf-8")
            with report_lock:
                manifest["steps"].append({"name": label, "command": [str(item) for item in command],
                    "returncode": 0, "seconds": round(time.monotonic() - started, 3),
                    "log": str(log), "object_cache": key})
                print(label + ": PASS (cache)", flush=True)
            return
        candidate = driver is not None and precompile and source == precompile.report.get("source")
        run(label, command, split_key=key if candidate else None)
        if key:
            # A failed focused fixture can exit before finish_build. Only retain
            # identities for ordinary module misses, never test TUs or shims.
            candidate = None
            # Module warning flags are part of the compilation key. Only
            # compile_module can opt in, so shims and fixture TUs stay out.
            if args.focus and native_module:
                try:
                    candidate = (key, target, hashlib.sha256(target.read_bytes()).digest())
                except OSError:
                    pass  # Optional failure-path caching cannot block the normal build.
            with report_lock:
                cache_writes.append((key, target))
                if candidate:
                    module_candidates.append(candidate)

    def publish_failed_test_modules():
        # All focused compilers have joined. evidence.failure has just
        # re-read the source manifest under the same writer lock. Do not
        # finalize EXE receipts or change the original failure and exit code.
        if manifest.get("failure_source_changed") is not False:
            return
        current = ObjectCache.for_build(cache_root, compiler, env)
        if not current or current.toolchain != cache.toolchain:
            return
        try:
            if any(hashlib.sha256(path.read_bytes()).digest() != sha for _, path, sha in module_candidates):
                return
        except OSError:
            return
        for key, path, _ in module_candidates:
            if key not in early_published_keys:
                cache.store(key, path)
        manifest["failed_test_module_cache"] = dict(store_attempts=len(module_candidates), path=str(cache_root))

    def finish_build(status, artifacts=None, *, pending=False):
        nonlocal inputs_sealed, sealed_artifacts
        failed = [step["name"] for step in manifest["steps"] if step["returncode"]]
        manifest["status"] = "failed" if failed else status
        final_sources = source_hashes(PROJECT, initial_sources)
        if initial_sources != final_sources:
            manifest["status"] = "failed-source-changed-during-build"
            manifest.update(evidence.failure('source-changed', 'Source changed during compilation/testing'))
            save_report(terminal=True)
            raise SystemExit("Source changed during compilation/testing; rebuild the stabilized inputs")
        if executable_reuse and not inputs_sealed:
            try:
                manifest['test_executable_reuse'] = executable_reuse.finish(final_sources)
            except (OSError,ValueError) as error:
                manifest['status'] = 'failed-test-build-input-changed'
                manifest['test_executable_reuse_error'] = str(error)
                save_report(terminal=True)
                raise SystemExit(str(error))
        if cache and not inputs_sealed:
            for key, target in cache_writes:
                # Source/toolchain/bytes were checked at early publication.
                # Keep all final source, EXE and artifact checks below intact;
                # rewriting the same immutable cache payload adds no evidence.
                if key not in early_published_keys:
                    cache.store(key, target)
            manifest["object_cache"] = {
                "path": str(cache_root), "hits": sum("object_cache" in step for step in manifest["steps"]),
                "compiled": len(cache_writes),
            }
            print(f"Object cache: {manifest['object_cache']['hits']} reused, {len(cache_writes)} compiled", flush=True)
        manifest["source_sha256"] = final_sources
        manifest["module_names"] = [name for name, _ in prepared_modules]
        if not inputs_sealed:
            if artifacts is None:
                current_objects = compiled_object_artifacts(manifest["steps"])
                artifacts = {path for path in output.iterdir() if path.is_file() and
                             (path.suffix.lower() not in (".o", ".obj") or path in current_objects)}
                artifacts.update(current_objects)
            sealed_artifacts = [{"path": str(path), "size": path.stat().st_size,
                                  "sha256": hashlib.sha256(path.read_bytes()).hexdigest()}
                                 for path in sorted(artifacts)]
        manifest["artifacts"] = sealed_artifacts + private_artifacts
        manifest['timing']['elapsed_without_lock_wait_seconds'] = round(time.monotonic()-build_started,6)
        manifest['timing']['test_step_seconds_sum'] = round(sum(s['seconds'] for s in manifest['steps'] if s['name'].startswith('test-')),6)
        manifest['timing']['link_step_seconds_sum'] = round(sum(s['seconds'] for s in manifest['steps'] if s['name'].startswith('compile-') and 'compiled_executable' in s),6)
        if not inputs_sealed and not pending:
            manifest['timing']['lock_held_seconds'] = round(time.monotonic()-build_started,6)
        save_report(terminal=not pending)
        if pending:
            inputs_sealed = True
            return
        print("Report: " + str(report), flush=True)
        if failed:
            print("Failed checks: " + ", ".join(failed), flush=True)
            raise SystemExit(1)

    def private_tail(cases, command_for, artifacts=None):
        try:
            return run_private_tail(cases,command_for,artifacts)
        except (OSError,ValueError) as error:
            manifest['status'] = 'failed-private-test-execution'
            manifest.update(evidence.failure('private-test-execution',str(error)))
            save_report(terminal=True)
            raise SystemExit(str(error))

    def run_private_tail(cases, command_for, artifacts=None):
        nonlocal execution_cwd, logs, report, test_env
        if not cases:
            return
        if not archive_report or build_lock is None:
            raise ValueError('Private execution requires an owned OS lock and archive')
        root = Path(str(archive_report) + '.run')
        commands, copies = prepare_private_test_commands(cases,command_for,evidence,root)
        # Copies are temporary execution storage, never retained build artifacts.
        try:
            # Complete cache publication and all mutable shared-input/EXE checks
            # while still owning the writer lock. Never reread those paths later.
            manifest['private_test_execution'] = dict(tests=[x[0] for x in cases],directory=str(root),
                shared_inputs_sealed=True,lock_released=False,temporary_executable_count=len(copies),temporary_executable_bytes=sum(x['size'] for x in copies))
            finish_build('private-tests-pending',artifacts,pending=True)
            logs = root / 'logs';logs.mkdir()
            temporary = root / 'tmp';temporary.mkdir()
            execution_cwd = root
            test_env = {**test_env,'TEMP':str(temporary),'TMP':str(temporary),'TMPDIR':str(temporary)}
            report = root / 'verification.json'
            manifest['timing']['lock_held_seconds'] = round(time.monotonic()-build_started,6)
            build_lock.__exit__(None,None,None)
            manifest['private_test_execution']['lock_released'] = True
            manifest['private_test_execution']['lock_released_utc'] = datetime.datetime.now(datetime.timezone.utc).isoformat()
            save_report()
            print('Shared build lock released; running reviewed private test copies',flush=True)
            started = time.monotonic()
            by_name = {case[0]:command for case,command in zip(cases,commands)}
            execute_extra_tests(cases,lambda case:by_name[case[0]],run,lambda label:None,test_jobs=args.test_jobs)
            manifest['timing']['private_test_wall_seconds'] = round(time.monotonic()-started,6)
        finally:
            manifest.setdefault("private_test_execution", {})["cleanup"] = cleanup_private_test_commands(commands,copies,root)

    def extra_test_path(name):
        return output / ("test_" + name.replace("-", "_") + ".exe")

    native_archive = output / "native-modules.a"

    def compile_extra_test(test):
        name, source, _ = test
        if name in ("r801-wait-audio", "r801-next"):
            transport = [r801_wait_voice_object]
        elif name in sequence_transport_tests:
            transport = [recording_sequence_voice_object]
        elif name == "game-registered-seq-core-attack":
            transport = [recording_core_attack_voice_object]
        elif name in ("game-registered-seq-a0", "game-registered-seq-turn"):
            transport = [recording_a0_voice_object]
        else:
            transport = [recording_voice_object] if name in recording_transport_tests else []
        # A fixture's own transport symbols precede the archive, so the linker
        # selects only production modules still needed by that fixture.
        test_driver = common
        if source.endswith(".cpp"):
            test_driver = [compiler, "c++", *["-std=c++17" if arg == "-std=c11" else arg for arg in common[2:]]]
        return run("compile-" + name + "-tests", test_driver +
            extra_test_link_inputs(name, source, transport, native_archive) +
            ["-o", extra_test_path(name)],
            test_object=extra_test_object_source(name, source, by_name) if cache else None)

    baseline_path = PROJECT / "analysis" / "disc-baseline.json"
    original_iso = None

    def require_original_iso(context):
        nonlocal original_iso
        if original_iso is None:
            try:
                baseline = json.loads(baseline_path.read_text(encoding="utf-8-sig"))
                iso = Path(baseline["source_iso"]["path"])
            except FileNotFoundError:
                parser.error(f"{context} requires an original ISO. Missing private disc baseline at "
                             f"{baseline_path}. Run tools/prepare-inputs.py --iso PATH first.")
            except (OSError, ValueError, KeyError, TypeError) as error:
                parser.error(f"{context} requires a valid private disc baseline at {baseline_path}: {error}")
            if not iso.is_file():
                parser.error(f"{context} requires an original ISO. The file recorded in {baseline_path} "
                             f"is unavailable at {iso}. Run tools/prepare-inputs.py --iso PATH to update it.")
            original_iso = iso
        return original_iso

    def extra_test_command(test):
        name, _, inputs = test
        requires_audio = name in ("game-event-create", "startup-event-stage2", "se-voice", "se-stop", "se-bank2", "se-voice-stop-bank", "se-reverb-consumer", "r801-wait-audio", "r801-next",
                                  "mc-control-flow", "bgm-requests", "bgm-automatic", "adx-stream", "video-pause", "r020-title",
                                  "game-services", "game-scene-exit", "scene-exit-cleanup", "game-object-sound", "sound-scene-exit")
        if ((requires_audio and not args.hardware_audio) or (inputs == "movie" and not args.movie_codec)
                or (inputs in wave_inputs and not wave_inputs[inputs])):
            return None
        arguments = [extra_test_path(name)]
        if inputs in ("iso", "both", "movie") or inputs in wave_inputs:
            arguments.append(require_original_iso(name))
        if inputs in ("elf", "both"):
            arguments.append(PROJECT / "reference" / "SLUS_215.03")
        if inputs == "movie":
            arguments.append(args.movie_codec.resolve())
        if inputs in ("scratch", "scratch-iso"):
            arguments.append(card_scratch)
        if inputs == "scratch-iso":
            arguments.append(require_original_iso(name))
        if inputs in wave_inputs:
            arguments.append(wave_inputs[inputs].resolve())
        option = audio_test_option(name) if args.hardware_audio else None
        if option:
            arguments.append(option)
        return arguments

    if focused:
        manifest["focused_tests"] = [case[0] for case in focused]
        focused_commands = [(case, extra_test_command(case)) for case in focused]
        for case, command in focused_commands:
            if command is None:
                parser.error(case[0] + " requires its hardware, codec or reference WAV option")
    elif not args.skip_tests:
        require_original_iso("The full native regression suite")
    # Host headers must also parse when the real Windows SDK was included
    # first. Its legacy far/near macros previously erased new actor fields.
    run("check-windows-public-headers", [compiler,"c++","-target","x86_64-windows-gnu",
        "-std=c++17","-Wall","-Wextra","-Werror","-c","tests/test_cpp_abi.cpp",
        "-o",output/"windows-public-headers.o"])
    fixture_failure = None

    def compile_module(module):
        name, source = module
        target = output / (name + ".o")
        compile_object("compile-" + name, source, target, module_warnings(name), native_module=True)
        return name, target
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as workers:
        objects = dict(workers.map(compile_module, prepared_modules))
        if not standalone_focus:
            with TemporaryDirectory(prefix="native-archive-", dir=output) as directory:
                fresh_archive = Path(directory) / native_archive.name
                response = write_response_file(output / "native-modules.rsp",
                                               ["rcs", fresh_archive, *objects.values()])
                manifest.setdefault("response_files", []).append(response)
                run("archive-native-modules", [compiler, "ar", "@" + response["path"]])
                fresh_archive.replace(native_archive)
        if any(case[0] in ("r801-wait-audio", "r801-next") for case in (focused or extra_tests)):
            compile_object("compile-se-voice-r801-wait-audio", "src/core/se_voice_transport.c",
                           r801_wait_voice_object,
                           ["-Dgh_audio_output_play=r801_wait_record_play",
                            "-Dgh_audio_output_play_reverb=r801_wait_record_reverb"])
        recorded = recording_transport_tests.intersection(case[0] for case in (focused or extra_tests))
        if recorded:
            # Compile only the small external-call adapter with recorder names.
            # The shared voice object is identical for every fixture; explicit
            # transport objects precede the archive, including its normal adapter.
            functions = ("play", "active", "stop", "voice_gain", "voice_pitch_ratio")
            symbols = ["-Dgh_audio_output_" + name + "=__wrap_gh_audio_output_" + name
                       for name in functions]
            if recorded - sequence_transport_tests - boundary_transport_tests:
                compile_object("compile-se-voice-recording-transport",
                               "src/core/se_voice_transport.c", recording_voice_object, symbols)
            if recorded.intersection(boundary_transport_tests):
                boundary_symbols = ("gh_audio_get_program", "gh_audio_sample_at",
                                    "gh_audio_decode_ps_adpcm", "gh_audio_decode_ps_adpcm_loop")
                for test_name, target_object in (("game-registered-seq-a0", recording_a0_voice_object),
                                                  ("game-registered-seq-core-attack", recording_core_attack_voice_object)):
                    if test_name in recorded or (test_name == "game-registered-seq-a0" and "game-registered-seq-turn" in recorded):
                        stereo = ["-Dgh_audio_output_play_stereo=__wrap_gh_audio_output_play_stereo"] if test_name == "game-registered-seq-core-attack" else []
                        compile_object("compile-se-voice-" + test_name + "-data-boundary", "src/core/se_voice_transport.c",
                                       target_object,
                                       [*symbols, *stereo, *("-D" + name + "=__wrap_" + name for name in boundary_symbols)])
            if recorded.intersection(sequence_transport_tests):
                compile_object("compile-se-voice-recording-sequence", "src/core/se_voice_transport.c",
                               recording_sequence_voice_object,
                               [*symbols,
                                "-Dgh_audio_output_play_stereo=__wrap_gh_audio_output_play_stereo",
                                "-Dgh_audio_output_play_q12=__wrap_gh_audio_output_play_q12"])
        if focused and not args.pipeline_native_tests:
            try:
                list(workers.map(compile_extra_test, focused))
            except SystemExit as error:
                # A failed test translation unit must not discard already
                # compiled game modules. Join its siblings before validation.
                fixture_failure = error
    if fixture_failure is not None:
        if module_candidates and manifest.get("failure_source_changed") is False:
            try:
                stable = source_hashes(PROJECT, initial_sources) == initial_sources
            except OSError:
                stable = False
            if stable:
                publish_failed_test_modules()
                save_report(terminal=True)
        raise fixture_failure
    if focused:
        deferred = []
        if args.pipeline_native_tests:
            # Keep the writer lock and the requested test order. Only the
            # remaining links overlap this single serial test consumer.
            started = time.monotonic()
            manifest["test_execution_policy"] = dict(pipeline_native_tests=True, scope="focused",
                                                     link_jobs=args.jobs, serial_consumers=1)
            commands = {case[0]: command for case, command in focused_commands}
            try:
                execute_native_pipeline(focused, compile_extra_test, extra_test_path,
                                        lambda case: commands[case[0]], run, None, evidence, args.jobs,
                                        focused=True, hardware_audio=args.hardware_audio)
            except BaseException as error:
                manifest["status"] = "failed"
                manifest["pipeline_error"] = repr(error)
                if "failure_source_sha256" not in manifest:
                    manifest.update(evidence.failure("focused-pipeline", repr(error)))
                if module_candidates and manifest.get("failure_source_changed") is False:
                    publish_failed_test_modules()
                save_report(terminal=True)
                raise
            manifest["timing"]["pipeline_seconds"] = round(time.monotonic() - started, 6)
        else:
            for case, command in focused_commands:
                if args.private_independent_tests and tuple(case) in PARALLEL_EXTRA_TESTS:
                    deferred.append(case)
                else:
                    run("test-" + case[0], command)
        # An earlier full run may have left hundreds of unrelated programs
        # and symbol files in this shared directory. Hash the declared build
        # products and linker inputs for this selection.
        artifacts = {output / "windows-public-headers.o", *objects.values()}
        if not standalone_focus:
            artifacts.add(native_archive)
        artifacts.update(command[0] for _, command in focused_commands)
        artifacts.update(Path(entry["path"]) for entry in manifest["response_files"])
        # All compile workers have joined. Include every current successful
        # object receipt, including transport shims and split fixture objects.
        artifacts.update(compiled_object_artifacts(manifest["steps"]))
        private_tail(deferred,extra_test_command,artifacts)
        finish_build("focused-passed", artifacts)
        return
    run("compile-rng-tests", common + ["-Isrc/core", objects["rng"], "tests/core/test_rng.c", "-o", output / "test_rng.exe"])
    run("compile-disc-tests", common + [objects["disc"], "tests/platform/test_disc.c", "-o", output / "test_disc.exe"])
    run("compile-boot-tests", common + ["-Isrc/core", objects["boot"], "tests/core/test_boot.c", "-o", output / "test_boot.exe"])
    run("compile-room-tests", common + [objects["r207"], "tests/rooms/test_r207.c", "-o", output / "test_r207.exe"])
    run("compile-memory-tests", common + [objects["memory"], objects["r207"], "tests/platform/test_memory.c", "-o", output / "test_memory.exe"])
    run("compile-task-tests", common + ["-Isrc/core", objects["tasks"], "tests/core/test_tasks.c", "-o", output / "test_tasks.exe"])
    run("compile-tim2-tests", common + [objects["tim2"], "tests/assets/test_tim2.c", "-o", output / "test_tim2.exe"])
    run("compile-tim2-decoder", common + [objects["tim2"], "tools/decode-tim2.c", "-o", output / "decode-tim2.exe"])
    run("compile-model-tests", common + [objects["model"], "tests/assets/test_model.c", "-o", output / "test_model.exe"])
    run("compile-startup-tests", common + ["-Isrc/core", objects["startup_task"], "tests/core/test_startup_task.c", "-o", output / "test_startup_task.exe"])
    run("compile-dvd-tests", common + ["-Isrc/core", objects["dvd_jobs"], objects["disc"], objects["memory"], objects["r207"], objects["tasks"], objects["task_threads"], "tests/core/test_dvd_jobs.c", "-o", output / "test_dvd_jobs.exe"])
    run("compile-bundle-tests", common + [objects["core_bundle"], objects["tim2"], objects["disc"], "tests/assets/test_core_bundle.c", "-o", output / "test_core_bundle.exe"])
    run("compile-sound-bank-tests", common + ["-Isrc/assets", "-Isrc/core", objects["sound_bank"], objects["disc"], "tests/assets/test_sound_bank.c", "-o", output / "test_sound_bank.exe"])
    run("compile-font-state-tests", common + [objects["font_state"], objects["core_bundle"], objects["disc"], "tests/core/test_font_state.c", "-o", output / "test_font_state.exe"])
    run("compile-menu-state-tests", common + ["-Isrc/core", objects["menu_state"], objects["core_bundle"], objects["dvd_jobs"], objects["disc"], objects["memory"], objects["tasks"], objects["task_threads"], "tests/core/test_menu_state.c", "-o", output / "test_menu_state.exe"])
    run("compile-audio-startup-tests", common + ["-Isrc/platform", objects["audio_startup"], objects["sound_bank"], objects["disc"], "tests/platform/test_audio_startup.c", "-o", output / "test_audio_startup.exe"])
    host_objects = list(objects.values())
    run("compile-startup-host-tests", common + host_objects + ["tests/platform/test_startup_host.c", "-o", output / "test_startup_host.exe"])
    run("compile-startup-host-cli", common + host_objects + ["-municode", "tools/run-startup.c", "-o", output / "run-startup.exe"])
    font_objects = [objects[name] for name in ("font_texture", "font_state", "core_bundle", "disc")]
    run("compile-font-texture-tests", common + font_objects + ["tests/assets/test_font_texture.c", "-o", output / "test_font_texture.exe"])
    run("compile-font-qa-cli", common + font_objects + ["tools/font-texture-qa.c", "-o", output / "font-texture-qa.exe"])
    run("compile-mc-id-tests", common + ["-Isrc/core"] + [objects[name] for name in ("mc_boot_id", "menu_state", "core_bundle", "dvd_jobs", "memory", "tasks", "task_threads", "disc")] + ["tests/core/test_mc_boot_id.c", "-o", output / "test_mc_boot_id.exe"])
    run("compile-font-draw-tests", common + [objects["font_draw"], objects["font_state"], objects["core_bundle"], objects["disc"], "tests/core/test_font_draw.c", "-o", output / "test_font_draw.exe"])
    run("compile-game-gate-tests", common + ["-Isrc/core"] + [objects[name] for name in ("game_gate", "game_start", "dvd_jobs", "memory", "tasks", "task_threads", "disc")] + ["tests/core/test_game_gate.c", "-o", output / "test_game_gate.exe"])
    run("compile-id-base-tests", common + ["-Isrc/core"] + [objects[name] for name in ("id_base", "id_path", "mc_boot_id", "menu_state", "core_bundle", "dvd_jobs", "memory", "tasks", "task_threads", "disc")] + ["tests/core/test_id_base.c", "-o", output / "test_id_base.exe"])
    run("compile-packed-message-tests", common + [objects[name] for name in ("packed_message", "id_base", "id_path", "font_state", "core_bundle", "menu_state", "disc")] + ["tests/core/test_packed_message.c", "-o", output / "test_packed_message.exe"])
    # Object-pool shutdown now owns real shape/list destruction too; use the
    # coherent core closure instead of maintaining a second partial link list.
    run("compile-game-init-tests", common + ["-Isrc/core"] + host_objects + ["tests/core/test_game_init.c", "-o", output / "test_game_init.exe"])
    id_objects = [objects[name] for name in ("id_jobs", "id_jobs_texture", "id_jobs_primitive", "id_base", "id_path", "id_animation", "id_layout_rotation", "menu_state", "font_state", "font_texture", "core_bundle", "disc", "tim2", "tm3")]
    run("compile-id-jobs-tests", common + id_objects + ["tests/core/test_id_jobs.c", "-o", output / "test_id_jobs.exe"])
    run("compile-id-texture-tests", common + id_objects + ["tests/core/test_id_texture.c", "-o", output / "test_id_texture.exe"])
    run("compile-mc-control-tests", common + ["-Isrc/core"] + host_objects + ["tests/core/test_mc_control.c", "-o", output / "test_mc_control.exe"])
    run("compile-game-stage-tests", common + ["-Isrc/core"] + host_objects + ["tests/core/test_game_stage.c", "-o", output / "test_game_stage.exe"])
    if not args.pipeline_native_tests:
        with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as workers:
            list(workers.map(compile_extra_test, extra_tests))
    run("compile-core-dll", common + ["-shared", "-Wl,--export-all-symbols"] + list(objects.values()) + ["-o", output / "godhand_core.dll"])
    cpp = [compiler, "c++", "-target", "x86_64-windows-gnu", "-std=c++17", "-O2", "-Wall", "-Wextra", "-Werror"]
    run("compile-cpp-abi", cpp + list(objects.values()) + ["tests/test_cpp_abi.cpp", "-o", output / "test_cpp_abi.exe"])
    if not args.skip_tests:
        run("test-rng", [output / "test_rng.exe"])
        run("test-boot", [output / "test_boot.exe"])
        run("test-room", [output / "test_r207.exe"])
        run("test-memory", [output / "test_memory.exe"])
        run("test-tasks", [output / "test_tasks.exe"])
        run("test-tim2", [output / "test_tim2.exe", PROJECT / "reference" / "render" / "face_hm00.tm2"])
        run("test-model", [output / "test_model.exe", PROJECT / "reference" / "model" / "om0e.scr"])
        run("test-startup-task", [output / "test_startup_task.exe"])
        run("test-cpp-abi", [output / "test_cpp_abi.exe"])
        run("test-original-disc", [output / "test_disc.exe", original_iso, PROJECT / "reference" / "overlays" / "r207.rel", PROJECT / "reference" / "SLUS_215.03"])
        run("test-dvd-jobs", [output / "test_dvd_jobs.exe", original_iso, PROJECT / "reference" / "overlays" / "r207.rel"])
        run("test-core-bundle", [output / "test_core_bundle.exe", original_iso])
        run("test-sound-bank", [output / "test_sound_bank.exe", original_iso])
        run("test-font-state", [output / "test_font_state.exe", original_iso])
        run("test-menu-state", [output / "test_menu_state.exe", original_iso])
        run("test-audio-startup", [output / "test_audio_startup.exe", original_iso])
        run("test-startup-host", [output / "test_startup_host.exe", original_iso] + (["--hardware-audio"] if args.hardware_audio else [])
            + ([args.movie_codec.resolve()] if args.hardware_audio and args.movie_codec else []))
        run("test-font-texture", [output / "test_font_texture.exe", original_iso])
        run("test-mc-id", [output / "test_mc_boot_id.exe", original_iso])
        run("test-font-draw", [output / "test_font_draw.exe", original_iso])
        run("test-game-gate", [output / "test_game_gate.exe", original_iso])
        run("test-id-base", [output / "test_id_base.exe", original_iso])
        run("test-packed-message", [output / "test_packed_message.exe", original_iso])
        run("test-game-init", [output / "test_game_init.exe"])
        run("test-id-jobs", [output / "test_id_jobs.exe", original_iso])
        run("test-id-texture", [output / "test_id_texture.exe", original_iso])
        run("test-mc-control", [output / "test_mc_control.exe", original_iso])
        run("test-game-stage", [output / "test_game_stage.exe", original_iso])
        manifest["test_execution_policy"] = {
            "test_jobs": args.test_jobs, "scope": "reviewed full-suite extra_tests only",
            "serial_barriers": True,
            "reviewed_parallel_tests": [case[0] for case in extra_tests if case in PARALLEL_EXTRA_TESTS],
            "other_tests": "serial; unknown or changed manifest contracts are not admitted",
        }
        def skipped_extra_test(label):
            with report_lock:
                manifest.setdefault("skipped_checks", []).append({"name": label, "reason": "Explicit hardware/codec opt-in not supplied"})
        if args.pipeline_native_tests:
            policy = manifest["test_execution_policy"]
            policy["pipeline_native_tests"] = True
            policy["link_jobs"] = args.jobs
            policy["serial_consumers"] = 1
            started = time.monotonic()
            try:
                deferred = execute_native_pipeline(extra_tests, compile_extra_test, extra_test_path,
                                                   extra_test_command, run, skipped_extra_test, evidence, args.jobs)
            except BaseException as error:
                # Worker reports can precede an already-running sibling or test.
                # Publish the complete failure only after the pool has joined.
                manifest["status"] = "failed"
                manifest["pipeline_error"] = repr(error)
                if "failure_source_sha256" not in manifest:
                    manifest.update(evidence.failure("native-pipeline", repr(error)))
                save_report(terminal=True)
                raise
            manifest["timing"]["pipeline_seconds"] = round(time.monotonic()-started,6)
        else:
            deferred = [case for case in extra_tests if args.private_independent_tests and
                        tuple(case) in PARALLEL_EXTRA_TESTS and extra_test_command(case) is not None]
            locked_tests = [case for case in extra_tests if case not in deferred]
            execute_extra_tests(locked_tests, extra_test_command, run, skipped_extra_test,
                                test_jobs=args.test_jobs)
        private_tail(deferred,extra_test_command)
    manifest["limitations"] = ["Developer native startup/MC/movie/Main execution reaches an explicit original-callee frontier; full boot/game frame/scene rendering incomplete",
                               "Real limited MC voices and Movie0 device output use explicit native references; full BGM/SPU2 audio behavior incomplete",
                               "Serial task sleep/start/exit use native fibers; state4, async EE syscalls, interrupt/priority preemption remain unsupported",
                               "Original cHeap capacity/fragmentation and final GS indexed texture blending remain unverified",
                               "PS2 numerical reference is an implementation model, not a hardware capture",
                               "No full-ELF retail matching claim for the patched disc"]
    finish_build("passed" if not args.skip_tests else "build-only")


if __name__ == "__main__":
    main()
