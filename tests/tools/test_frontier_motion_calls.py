"""Bounded native C call inventory: lexical parsing and actual CLI contracts."""
import importlib.util
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

TOOL = Path(__file__).resolve().parents[2] / 'tools/frontier-evidence.py'
spec = importlib.util.spec_from_file_location('motion_frontier', TOOL)
audit = importlib.util.module_from_spec(spec)
spec.loader.exec_module(audit)
CALL = audit.MOTION_CALL


class MotionCalls(unittest.TestCase):
    def test_multiline_nested_arguments_and_real_enclosing_function(self):
        text = '''static int helper_0024f638(int x) {
 const int registered = valid(owner, (x ? 2 : 3));
 if (!registered || (x && unsupported())) return stop(0x24f638);
 if (ready()) {
 /* Original24FFAC raw t1=0; eligibility is still a candidate. */
 int status = CALLEE(call, current, &(view){.x=1,.y=2},
   row[a,b], pick(x, nested(1,2)),
   start(foo(1,2)), 2, flags | (mirror ? 2 : 0),
   (registered ? 1 : !fallback(x, 3)));
 }
 return 0;
}
'''.replace('CALLEE', CALL)
        rows, ignored = audit.motion_call_sites(text, Path('/source/test.c'))
        self.assertEqual(ignored, [])
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual(row['function'], 'helper_0024f638')
        self.assertEqual(row['line'], 6)
        self.assertEqual(row['arguments']['bindings'], '&(view){.x=1,.y=2}')
        self.assertEqual(row['arguments']['motion_offset'], 'row[a,b]')
        self.assertEqual(row['arguments']['release_previous'], '(registered ? 1 : !fallback(x, 3))')
        self.assertTrue(row['review_candidate'])
        context = row['qualification_context']
        self.assertEqual(context['enclosing_controls'][0]['condition'], 'ready()')
        self.assertIn('unsupported()', context['earlier_return_checks'][0]['condition'])
        self.assertEqual(context['local_const_int_predicates'][0]['name'], 'registered')
        self.assertIn(dict(address='0024ffac', origin='nearby_comment'), row['original_address_annotations'])

    def test_comments_strings_prototypes_and_multiple_functions(self):
        text = ('int '+CALL+'(void);\n// '+CALL+'(fake);\n'
                'int first(void){const char *s="'+CALL+'(fake)";\n'
                'return '+CALL+'(s,m,b,foo("/*x,  y*/ )"), seq, 0,2,0,((0u)));}\n'
                'int second(void){return '+CALL+'(s,m,b,a,c,0,0,f,1);}\n')
        rows, ignored = audit.motion_call_sites(text, Path('sample.c'))
        self.assertEqual(ignored, [1])
        self.assertEqual([r['function'] for r in rows], ['first', 'second'])
        self.assertEqual(rows[0]['arguments']['motion_offset'], 'foo("/*x,  y*/ )")')
        self.assertEqual([r['release_class'] for r in rows], ['constant_zero', 'constant_one'])
        self.assertFalse(rows[1]['review_candidate'])

    def test_bad_argument_count_is_not_silently_catalogued(self):
        with self.assertRaisesRegex(ValueError, 'expected 9'):
            audit.motion_call_sites('int f(){'+CALL+'(a,b);}', Path('bad.c'))

    def test_actual_cli_cap_fresh_output_and_mode_validation(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            (root/'src').mkdir()
            (root/'src/a.c').write_text('int f(){return '+CALL+'(a,b,c,d,e,0,2,0,0);}\n'
                                      'int g(){return '+CALL+'(a,b,c,d,e,0,2,0,1);}\n')
            output = root/'audit.json'
            args = [sys.executable, '-B', str(TOOL), '--project-root', str(root), '--source-root', str(root),
                    '--native-motion-calls', '--max-motion-calls', '1', '--output', str(output)]
            done = subprocess.run(args, capture_output=True, text=True)
            self.assertEqual(done.returncode, 0, done.stderr)
            report = json.loads(output.read_text())
            self.assertEqual((report['calls_found'], report['calls_reported'], report['omitted_calls']), (2, 1, 1))
            self.assertTrue(report['truncated'])
            self.assertEqual(report['candidate_count'], 1)
            self.assertNotEqual(subprocess.run(args, capture_output=True).returncode, 0)
            args[args.index('1')] = '0'
            self.assertNotEqual(subprocess.run(args, capture_output=True).returncode, 0)


if __name__ == '__main__':
    unittest.main()
