from contextlib import redirect_stdout
import hashlib
import importlib.util
import io
import json
from pathlib import Path
import unittest
from unittest.mock import patch


TOOL = Path(__file__).resolve().parents[2] / 'tools' / 'inspect-replay-rng.py'
SPEC = importlib.util.spec_from_file_location('inspect_replay_rng', TOOL)
rng = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(rng)


def terminal(index, first):
    return json.dumps({'terminal': {'rng': [index, first]}})


class ReplayRngTests(unittest.TestCase):
    def test_run41_batch_uses_one_search(self):
        docs = [terminal(537, 306218677), terminal(172, 1548374283), terminal(493, 1850257890)]
        output = io.StringIO()
        with patch.object(Path, 'read_text', side_effect=docs), redirect_stdout(output), \
                patch.object(rng, 'mt_blocks', wraps=rng.mt_blocks) as scan:
            self.assertEqual(rng.main(['press', 'wake', 'dodge', '--blocks', '53']), 0)
        scan.assert_called_once_with(53)
        result = json.loads(output.getvalue())
        self.assertEqual(result['seed'], '0xd8a9523d')
        self.assertEqual(result['search_blocks'], 53)
        self.assertEqual([(r['directory'], r['block'], r['next_draw'], r['mod6'], r['mod8'])
                          for r in result['results']],
                         [('press', 46, 3190310735, 5, 7),
                          ('wake', 47, 1947908468, 2, 4),
                          ('dodge', 52, 2345407995, 3, 3)])

    def test_shared_first_word_and_final_cursor(self):
        docs = [terminal(i, 112692852) for i in (623, 624, 1)]
        with patch.object(Path, 'read_text', side_effect=docs):
            rows = rng.inspect([Path('case')] * 3, 1)
        self.assertEqual([(r['block'], r['index'], r['first_word'], r['next_draw']) for r in rows],
                         [(0, 623, 112692852, 3763649809), (0, 624, 112692852, 3162417716),
                          (0, 1, 112692852, 3035408176)])

    def test_ambiguous_first_word_is_not_a_prediction(self):
        block = next(rng.mt_blocks(1))
        other = (block[0], 0, *block[2:])
        with patch.object(Path, 'read_text', return_value=terminal(1, block[0])), \
                patch.object(rng, 'mt_blocks', return_value=[block, other]):
            row, = rng.inspect([Path('duplicate')], 2)
        self.assertIn('ambiguous', row['error'])
        self.assertNotIn('block', row)
        self.assertNotIn('next_draw', row)

    def test_incomplete_batch_reports_errors_and_keeps_valid_result(self):
        docs = [terminal(537, 306218677), terminal(172, 1548374283), FileNotFoundError('missing')]
        output = io.StringIO()
        with patch.object(Path, 'read_text', side_effect=docs), redirect_stdout(output):
            self.assertEqual(rng.main(['press', 'wake', 'missing', '--blocks', '47']), 1)
        valid, beyond, missing = json.loads(output.getvalue())['results']
        self.assertEqual(valid['block'], 46)
        self.assertIn('not found', beyond['error'])
        self.assertIn('missing', missing['error'])
        for row in (beyond, missing):
            self.assertNotIn('next_draw', row)

    def test_malformed_and_unseeded_records(self):
        bad = [None, [], [1], [1, 2, 3], [0, 1], [625, 1], [False, 0], [True, 1],
               [1, True], [1, -1], [1, 2**32], [1.0, 2], [1, '2']]
        docs = ['{', '[]', '{}', '{"terminal":null}']
        docs.extend(json.dumps({'terminal': {'rng': value}}) for value in bad)
        with patch.object(Path, 'read_text', side_effect=docs), patch.object(rng, 'mt_blocks') as scan:
            rows = rng.inspect([Path('bad')] * len(docs), 1)
        scan.assert_not_called()
        self.assertTrue(all('error' in row and 'block' not in row for row in rows))

    def test_scheduler_trace_uses_terminal_tick_and_validates_receipt(self):
        end = dict(ticks=2, phase=1, room='0100', frontier='0020A7E0')
        sample = dict(tick=2, room=256, phase=1, frontier='0020A7E0', rng=[56, 2025554885])
        earlier = b'QA_NATIVE_STATE {"tick":1,"rng":[1,112692852]}\r\n'
        line = b'QA_NATIVE_STATE ' + json.dumps(sample).encode() + b'\r\n'
        log = earlier + line + b'unrelated diagnostic\r\n'

        def inspect(trace=log, **changes):
            data = dict(status='observed', timed_out=False, cleanup_complete=True,
                        input_identity_unchanged=True, terminal=end,
                        stderr_sha256=hashlib.sha256(trace).hexdigest())
            data.update(changes)
            with patch.object(Path, 'read_text', return_value=json.dumps(data)), \
                    patch.object(Path, 'open', return_value=io.BytesIO(trace)):
                row, = rng.inspect([Path('trace')], 140)
            return row

        row = inspect()
        self.assertEqual((row['consumed'], row['next_draw'], row['mod6']), (86168, 0x276C7FB0, 0))
        for trace in (earlier, log + line, log + earlier, b'QA_NATIVE_STATE []\n',
                      log.replace(b'2025554885', b'false')):
            self.assertIn('error', inspect(trace))
        for key, value in [('room', '0101'), ('phase', 0), ('frontier', '00000000'),
                           ('ticks', 3), ('rng', None)]:
            self.assertIn('error', inspect(terminal=dict(end, **{key: value})))
        for key in ('input_identity_unchanged', 'cleanup_complete'):
            self.assertIn('error', inspect(**{key: False}))
        self.assertIn('error', inspect(timed_out=True))
        self.assertIn('error', inspect(stderr_sha256='0'*64))

    def test_reject_invalid_bounds_before_scanning(self):
        for bound in (0, -1, rng.MAX_BLOCKS + 1):
            with self.assertRaises(ValueError):
                rng.inspect([Path('unused')], bound)


if __name__ == '__main__':
    unittest.main()
