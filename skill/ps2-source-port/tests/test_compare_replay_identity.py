import copy
import gzip
import hashlib
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest

SCRIPT = Path(__file__).resolve().parents[1] / 'scripts' / 'compare-replay-identity.py'
SPEC = importlib.util.spec_from_file_location('compare_replay_identity', SCRIPT)
TOOL = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(TOOL)


def entity(tick, stamp=1, handle=10, epoch=6, **extra):
    row = dict(tick=tick, stamp=stamp, kind=2, dep=3, handle=handle, epoch=epoch,
               state=[0, 1], position={'x': 1.0, 'z': -2.0})
    row.update(extra)
    return row


class ReplayIdentityTests(unittest.TestCase):
    def pair(self):
        return ([entity(100), entity(101)],
                [entity(5, handle=70, epoch=2), entity(6, handle=70, epoch=2)])

    def compare(self, source, replay, **kwargs):
        return TOOL.compare_replays(source, replay, start=100, end=101,
                                    tick_offset=95, **kwargs)

    def kinds(self, report):
        return {e['kind'] for e in report['errors']}

    def test_translation_bijections_and_no_mutation(self):
        a, b = self.pair(); before = copy.deepcopy((a, b))
        r = self.compare(a, b)
        self.assertTrue(r['passed'])
        self.assertEqual(r['entities_compared'], 2)
        self.assertEqual(r['handle_mapping'], [{'source': 10, 'replay': 70}])
        self.assertEqual(r['epoch_mapping'], [{'source': 6, 'replay': 2}])
        self.assertEqual((a, b), before)

    def test_missing_whole_frame(self):
        a, b = self.pair(); r = self.compare(a, b[:1])
        self.assertFalse(r['passed']); self.assertIn('missing_frame', self.kinds(r))

    def test_missing_and_extra_actor(self):
        a, b = self.pair(); a.append(entity(100, stamp=2, handle=11))
        b.append(entity(5, stamp=3, handle=71))
        self.assertEqual({'missing_identity', 'extra_identity'}, self.kinds(self.compare(a, b)))

    def test_duplicate_identity(self):
        a, b = self.pair(); b.append(copy.deepcopy(b[0]))
        self.assertIn('duplicate_identity', self.kinds(self.compare(a, b)))

    def test_key_changes_handle_between_frames(self):
        a, b = self.pair(); b[1]['handle'] = 71
        self.assertIn('identity_rebinding', self.kinds(self.compare(a, b)))

    def test_handle_rebound_to_new_key(self):
        a, b = self.pair(); a[1]['stamp'] = 2; b[1]['stamp'] = 2
        self.assertIn('handle_rebinding', self.kinds(self.compare(a, b)))

    def test_two_handles_cannot_merge(self):
        a, b = self.pair(); a.append(entity(100, stamp=2, handle=11))
        b.append(entity(5, stamp=2, handle=70))
        self.assertIn('handle_mapping_conflict', self.kinds(self.compare(a, b)))

    def test_epoch_mapping_cannot_change_or_merge(self):
        a, b = self.pair(); b[1]['epoch'] = 3
        self.assertIn('epoch_mapping_conflict', self.kinds(self.compare(a, b)))
        a, b = self.pair(); a[1]['epoch'] = 7
        self.assertIn('epoch_mapping_conflict', self.kinds(self.compare(a, b)))

    def test_unknown_nested_field_and_type_changes(self):
        a, b = self.pair(); b[0]['position']['extra'] = 9; b[1]['position']['x'] = 1
        r = self.compare(a, b)
        self.assertFalse(r['passed'])
        diffs = [d for e in r['errors'] for d in e.get('differences', [])]
        self.assertTrue(any(d['path'] == '/position/extra' and d['kind'] == 'extra_field' for d in diffs))
        self.assertTrue(any(d['path'] == '/position/x' and d['kind'] == 'type' for d in diffs))

    def test_missing_field_and_boolean_not_integer(self):
        a, b = self.pair(); del b[0]['state']; b[1]['state'] = [False, 1]
        diffs = [d for e in self.compare(a, b)['errors'] for d in e.get('differences', [])]
        self.assertTrue(any(d['kind'] == 'missing_field' for d in diffs))
        self.assertTrue(any(d['kind'] == 'type' for d in diffs))

    def test_explicit_empty_frame_is_not_a_gap(self):
        a = [{'tick': 100, 'entities': []}, {'tick': 101, 'entities': []}]
        b = [{'tick': 5, 'entities': []}, {'tick': 6, 'entities': []}]
        self.assertTrue(self.compare(a, b)['passed'])
        self.assertIn('missing_frame', self.kinds(self.compare(a, b[:1])))

    def test_duplicate_or_mixed_frame_declarations(self):
        a, b = self.pair(); b += [{'tick': 5, 'entities': []}, {'tick': 5, 'entities': []}]
        r = self.compare(a, b)
        self.assertIn('duplicate_frame_declaration', self.kinds(r))
        self.assertIn('mixed_frame_encoding', self.kinds(r))

    def test_frame_envelope_extra_field_rejected(self):
        with self.assertRaises(ValueError):
            self.compare([{'tick': 100, 'entities': [], 'lost': 1}], [])

    def test_non_json_and_nonfinite_rejected(self):
        a, b = self.pair(); b[0]['extra'] = float('nan')
        with self.assertRaises(ValueError): self.compare(a, b)
        b[0]['extra'] = {1: 'nonstring'}
        with self.assertRaises(ValueError): self.compare(a, b)

    def test_tag_reader_and_duplicate_json_fields(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / 'input.jsonl'
            p.write_text('irrelevant text\nEVENT ' + json.dumps(entity(100)) + '\n', encoding='utf-8')
            self.assertEqual(TOOL.read_jsonl(p, 'EVENT'), [entity(100)])
            p.write_text('{"tick":1,"tick":2}\n', encoding='utf-8')
            with self.assertRaises(ValueError): TOOL.read_jsonl(p)

    def test_cli_fresh_report_and_input_preservation(self):
        with tempfile.TemporaryDirectory() as d:
            a, b = self.pair(); root = Path(d)
            src, rep, out = (root/n for n in ('source.jsonl', 'replay.jsonl', 'report.json'))
            src.write_text(''.join(json.dumps(x)+'\n' for x in a), encoding='utf-8')
            rep.write_text(''.join(json.dumps(x)+'\n' for x in b), encoding='utf-8')
            before = (src.read_bytes(), rep.read_bytes())
            args = [str(src), str(rep), '--start','100','--end','101','--tick-offset','95','--report',str(out)]
            self.assertEqual(TOOL.main(args), 0)
            self.assertTrue(json.loads(out.read_text())['passed'])
            with self.assertRaises(SystemExit): TOOL.main(args)
            self.assertEqual((src.read_bytes(), rep.read_bytes()), before)

    def test_gzip_mixed_inputs_and_archive_digest(self):
        with tempfile.TemporaryDirectory() as d:
            a, b = self.pair()
            src, rep, out = (Path(d) / n for n in ('full.log.gz', 'short.log', 'report.json'))
            def records(rows):
                return ('other\n' + ''.join('STATE ' + json.dumps(row) + '\n' for row in rows)).encode()
            archive = gzip.compress(records(a))
            src.write_bytes(archive)
            rep.write_bytes(records(b))
            args = [str(src), str(rep), '--start', '100', '--end', '101', '--tick-offset', '95',
                    '--tag', 'STATE', '--report', str(out)]
            self.assertEqual(TOOL.main(args), 0)
            self.assertEqual(json.loads(out.read_text())['source_sha256'], hashlib.sha256(archive).hexdigest())
            self.assertEqual(src.read_bytes(), archive)
            self.assertEqual(len(list(Path(d).iterdir())), 3)

    def test_truncated_footer_rejected_after_last_record(self):
        with tempfile.TemporaryDirectory() as d:
            src = Path(d) / 'trace.gz'
            src.write_bytes(gzip.compress(json.dumps(entity(100)).encode())[:-4])
            out = Path(d) / 'report.json'
            self.assertEqual(TOOL.main([str(src), str(src), '--start', '100', '--end', '100',
                                        '--report', str(out)]), 2)
            self.assertEqual(json.loads(out.read_text())['errors'][0]['kind'], 'invalid_input')

    def test_outside_window_is_explicitly_counted(self):
        a, b = self.pair(); a.insert(0, entity(99)); b.append(entity(7))
        r = self.compare(a, b)
        self.assertTrue(r['passed'])
        self.assertEqual(r['statistics']['source']['outside_window_records'], 1)
        self.assertEqual(r['statistics']['replay']['outside_window_records'], 1)

    def test_special_fields_cannot_overlap_keys(self):
        a, b = self.pair()
        with self.assertRaises(ValueError): self.compare(a, b, keys=('handle',))


if __name__ == '__main__': unittest.main()
