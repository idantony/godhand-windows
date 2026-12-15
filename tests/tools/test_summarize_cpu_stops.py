"""Offline stop triage over small, hash-bound raw/state traces."""
import contextlib
import hashlib
import importlib.util
import io
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

SCRIPT = Path(__file__).resolve().parents[2] / 'tools/summarize-cpu-stops.py'
SPEC = importlib.util.spec_from_file_location('cpu_stops', SCRIPT)
stops = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(stops)
PC = '0020A7E0'


def strict(guard='hit.reaction', state=6400, **extra):
    return 'NATIVE_FRONTIER', dict(pc=PC, status=4, function='hit', guard=guard,
                                   stage=3, rank=1, receiver=dict(state=state), **extra)


class StopSummaryTests(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name)

    def case(self, name, *markers, earlier=(), card='a', comparison=None, post=()):
        path = self.root / name
        path.mkdir()
        rows = []
        for tick, observations in enumerate((earlier, (), markers), 1):
            rows.append(f'QA_R200_APPLIED {tick - 1} 0 0 0 0 0 0 0 1')
            rows.extend(tag + ' ' + json.dumps(row) for tag, row in observations)
            state = dict(tick=tick, phase=int(tick == 3), room=259,
                         frontier=PC if tick == 3 else '00000000')
            rows.append('QA_NATIVE_STATE ' + json.dumps(state))
        rows.extend(post)
        rows.append('CPU replay host cleanup complete')
        data = ('\n'.join(rows) + '\n').encode()
        (path / 'stderr.log').write_bytes(data)
        digest = hashlib.sha256(data).hexdigest()
        launch = dict(through_tick=1, baseline_sha256='b'*64, exe_sha256='e'*64,
                      tape_sha256='d'*64, card_before={'slot': card*64})
        (path / 'launch.json').write_bytes(json.dumps(launch).encode())
        counts = dict(raw=1, state=1)
        report = dict(from_tick=1, through_tick=1, status='matched', matched=counts,
                      raw_from_index=0, raw_through_index=0, explicitly_ignored_fields=[],
                      selected_fields='all JSON fields', buffered_unconsumed_bytes=0,
                      consumed_complete_bytes=len(data), consumed_prefix_sha256=digest,
                      baseline_sha256=launch['baseline_sha256'], elapsed_seconds=2.25, child_exit=4)
        report.update(comparison or {})
        raw = json.dumps(report).encode()
        (path / 'comparison.json').write_bytes(raw)
        proof = dict(status='verified-prefix', through_tick=1, compared=counts, seconds=2.25,
                     host_cleanup={'status': 'complete'}, terminal=state, applied_samples=3,
                     exit=4, trace_sha256=digest, comparison_sha256=hashlib.sha256(raw).hexdigest())
        (path / 'verification.json').write_bytes(json.dumps(proof).encode())
        return path

    def test_first_guard_groups_variants_and_preserves_run_identities(self):
        caller = strict('enemy_take.caller')
        cases = [self.case('long', strict(line=4123), caller),
                 self.case('short', strict(line=4170), caller, card='c'),
                 self.case('changed', strict(state=1793), strict('enemy_take.caller', state=1793)),
                 self.case('other', strict('hit.source'), caller)]
        result = stops.summarize(cases)
        self.assertEqual(result['excluded'], [])
        self.assertEqual(result['totals'], dict(runs=4, matched_pairs=4, applied_samples=12,
                                               completed_after_prefix=4, sum_run_seconds=9.0))
        self.assertEqual(result['frontier_evidence_args'], ['--address', PC])
        first, other = result['groups']
        self.assertEqual(first['reason']['guard'], 'hit.reaction')
        self.assertEqual(other['reason']['guard'], 'hit.source')
        self.assertEqual([v['context']['receiver.state'] for v in first['variants']], [6400, 1793])
        long, short = first['variants'][0]['runs']
        self.assertEqual(long['marker']['line'], 4123)
        self.assertEqual(short['marker']['line'], 4170)
        self.assertNotEqual(long['recorded_inputs']['card_manifest_sha256'],
                            short['recorded_inputs']['card_manifest_sha256'])

    def test_fallback_is_confined_to_terminal_frame(self):
        player = ('QA_PLAYER_FRAME_STOP', dict(pc=PC, stage=10, damage_stage=4, take_program=246,
                                                sound={'program': 291}))
        enemy = ('QA_ENEMY_STOP', dict(pc=PC, stage=10, dependency=515, runtime_dependency=515))
        result = stops.summarize([self.case('player', player, earlier=[strict()]),
                                  self.case('enemy', enemy)])
        self.assertEqual(result['excluded'], [])
        groups = {g['reason']['tag']: g['variants'][0]['context'] for g in result['groups']}
        self.assertEqual(groups[player[0]], {'take_program': 246, 'sound.program': 291})
        self.assertEqual(groups[enemy[0]]['runtime_dependency'], 515)

    def test_ambiguous_and_missing_records_have_no_navigation_or_credit(self):
        cases = [self.case('historical', earlier=[strict()]),
                 self.case('caller', strict('enemy_take.caller')),
                 self.case('wrong_pc', strict(), ('QA_ENEMY_STOP', dict(pc='12345678', stage=2))),
                 self.case('two', strict(), strict('hit.other')),
                 self.case('mismatched', strict(), strict('enemy_take.caller', state=1793)),
                 self.case('conflicting', strict(), ('QA_ENEMY_STOP', dict(pc=PC, stage=2, status=1))),
                 self.case('late', strict(), post=['NATIVE_FRONTIER {']),
                 self.case('unknown', ('QA_ENEMY_STOP', dict(pc=PC))),
                 self.root / 'missing']
        result = stops.summarize(cases)
        self.assertEqual(len(result['excluded']), len(cases))
        self.assertEqual(result['groups'], [])
        self.assertEqual(result['frontier_evidence_args'], [])
        self.assertEqual(result['totals']['matched_pairs'], 0)

    def test_no_stop_without_current_sample_in_tail_window(self):
        case = self.case('old', strict(), post=['timing'] * 200)
        result = stops.summarize([case])
        self.assertEqual(len(result['excluded']), 1)
        self.assertNotIn('0/0', stops.summary_text(result))

    def test_rejects_conflicts_even_when_comparison_hash_matches(self):
        for index, conflict in enumerate([dict(through_tick=3), dict(raw_from_index=1),
                                          dict(baseline_sha256='c'*64), dict(elapsed_seconds=9),
                                          dict(selected_fields=['tick']), dict(matched=dict(raw=True, state=1)),
                                          dict(explicitly_ignored_fields=['scene'])]):
            with self.subTest(conflict=conflict):
                case = self.case(str(index), strict(), comparison=conflict)
                self.assertEqual(stops.summarize([case])['totals']['runs'], 0)

    def test_tamper_and_duplicate_paths_do_not_hide_valid_cases(self):
        valid = self.case('valid', strict())
        damaged = self.case('damaged', strict())
        with (damaged / 'stderr.log').open('ab') as stream:
            stream.write(b'changed\n')
        changed = self.case('changed', strict())
        with (changed / 'comparison.json').open('ab') as stream:
            stream.write(b'\n')
        result = stops.summarize([valid, valid, damaged, changed])
        self.assertEqual(result['totals']['runs'], 1)
        self.assertEqual(len(result['excluded']), 3)

    def test_output_is_exclusive_and_partial_results_exit_nonzero(self):
        case = self.case('valid', strict())
        output = self.root / 'out.json'
        with patch.object(sys, 'argv', [str(SCRIPT), str(case), '--output', str(output)]), \
                contextlib.redirect_stdout(io.StringIO()) as text, contextlib.redirect_stderr(io.StringIO()):
            self.assertEqual(stops.main(), 0)
            self.assertIn('--address ' + PC, text.getvalue())
            saved = output.read_bytes()
            self.assertEqual(stops.main(), 65)
            self.assertEqual(saved, output.read_bytes())
            sys.argv = [str(SCRIPT), str(case), str(self.root / 'missing')]
            self.assertEqual(stops.main(), 65)


if __name__ == '__main__':
    unittest.main()
