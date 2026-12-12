"""Exercise the real CLI against a tiny pinned Git tree and synthetic MIPS ELF."""
import json
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import unittest


PROJECT = Path(__file__).resolve().parents[2]
TOOL = PROJECT / 'tools/frontier-evidence.py'


class DirectCalleeCliTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.temporary = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temporary.cleanup)
        cls.root = Path(cls.temporary.name)
        cls.project = cls.root / 'project'
        (cls.project / 'tools').mkdir(parents=True)
        (cls.project / 'tools/function-context.py').write_text('')
        (cls.project / 'src').mkdir()
        (cls.project / 'src/host.c').write_text('int helper_00100000(void) { return 0; }\n')
        cls.upstream = cls.root / 'upstream'
        cls.upstream.mkdir()
        subprocess.run(['git', 'init', '-q', str(cls.upstream)], check=True)
        for directory in ['progress', 'config', 'src/cod']:
            (cls.upstream / directory).mkdir(parents=True)
        units = [dict(name='asm/root', metadata=dict(complete=False), functions=[
            dict(name='func_00100000', size=32)]),
            dict(name='asm/callee', metadata=dict(complete=True), functions=[
                dict(name='func_00100040', size=32, fuzzy_match_percent=100)]),
            dict(name='asm/jump', functions=[dict(name='func_00100080', size=32)]),
            dict(name='asm/grandchild', functions=[dict(name='func_001000E0', size=16)])]
        (cls.upstream / 'progress/report.json').write_text(json.dumps(dict(units=units)))
        (cls.upstream / 'config/symbol_addrs.txt').write_text(''.join(
            f'func_{value:08X} = 0x{value:08X};\n' for value in [0x100000, 0x100040, 0x100080, 0x1000e0]))
        (cls.upstream / 'compile_config.json').write_text(json.dumps(dict(carved_funcs=[
            dict(name='func_00100000', vaddr='0x100000', tu='src/cod/root.c'),
            dict(name='func_00100040', vaddr='0x100040', tu='src/cod/aggregate.c')])))
        (cls.upstream / 'src/cod/root.c').write_text('int func_00100000(void) { return 0; }\n')
        (cls.upstream / 'src/cod/aggregate.c').write_text(
            '/* private fixture source */\nint func_00100040(void) { return 17; }\n')
        subprocess.run(['git', '-C', str(cls.upstream), 'add', '.'], check=True)
        subprocess.run(['git', '-C', str(cls.upstream), '-c', 'user.name=Fixture',
                        '-c', 'user.email=fixture@example.invalid', 'commit', '-qm', 'fixture'], check=True)
        cls.pin = subprocess.check_output(['git', '-C', str(cls.upstream), 'rev-parse', 'HEAD'], text=True).strip()
        image = bytearray(0x200)
        image[:7] = b'\x7fELF\x01\x01\x01'
        struct.pack_into('<H', image, 18, 8)
        struct.pack_into('<I', image, 28, 52)
        struct.pack_into('<HH', image, 42, 32, 1)
        struct.pack_into('<8I', image, 52, 1, 0x100, 0x100000, 0, 0x100, 0x100, 5, 16)
        transfers = [(3, 0x100040), (3, 0x100040), (2, 0x100080), (2, 0x10001c),
                     (3, 0x100014), (3, 0x1000c0), (3, 0x100040), (0, 0)]
        for i, (opcode, target) in enumerate(transfers):
            struct.pack_into('<I', image, 0x100 + i * 4, (opcode << 26) | (target >> 2))
        struct.pack_into('<I', image, 0x140, (3 << 26) | (0x1000e0 >> 2))
        cls.elf = cls.root / 'fixture.elf'
        cls.elf.write_bytes(image)

    def run_cli(self, *extra, tool=TOOL, suffix=''):
        output = self.root / (self._testMethodName + suffix + '.json')
        command = [sys.executable, '-B', str(tool), '--project-root', str(self.project),
                   '--source-root', str(self.project), '--upstream-root', str(self.upstream),
                   '--pin', self.pin, '--address', '100000', '--output', str(output), *extra]
        process = subprocess.run(command, capture_output=True, text=True)
        return process, output

    def discover(self, *extra):
        process, path = self.run_cli('--elf', str(self.elf), '--direct-callees', *extra)
        self.assertEqual(process.returncode, 0, process.stderr)
        return json.loads(path.read_text())

    def test_real_cli_requires_explicit_elf_and_rejects_bad_limits(self):
        process, path = self.run_cli('--direct-callees')
        self.assertNotEqual(process.returncode, 0)
        self.assertIn('requires an explicit --elf', process.stderr)
        self.assertFalse(path.exists())
        for limit in ['0', '-1', '129']:
            process, path = self.run_cli('--direct-callees', '--elf', str(self.elf),
                                         '--max-direct-callees', limit)
            self.assertNotEqual(process.returncode, 0)
            self.assertFalse(path.exists())
        process, path = self.run_cli('--max-direct-callees', '2')
        self.assertNotEqual(process.returncode, 0)
        self.assertFalse(path.exists())

    def test_real_cli_deduplicates_targets_and_keeps_parent_sites(self):
        result = self.discover('--address', '100010')
        self.assertEqual([x['address'] for x in result['addresses']], ['00100000', '00100010'])
        discovered = result['direct_callees']
        self.assertEqual(discovered['unique_targets_found'], 4)
        targets = {x['address']: x for x in discovered['targets']}
        origins = targets['00100040']['origins']
        self.assertEqual(len(origins), 6)
        self.assertEqual(targets['00100080']['origins'][0]['kind'], 'external_direct_jump')
        self.assertEqual({x['parent_query'] for x in origins}, {'00100000', '00100010'})
        self.assertEqual({x['site'] for x in origins}, {'00100000', '00100004', '00100018'})
        self.assertTrue(all(len(x['parent_range_sha256']) == 64 for x in origins))
        callee = targets['00100040']['containing_functions'][0]
        self.assertEqual(callee['source_path'], 'src/cod/aggregate.c')
        self.assertEqual(callee['c_definition_sites'], [dict(line=2, guard='unguarded')])
        self.assertTrue(callee['upstream_complete'])
        self.assertFalse(targets['00100040']['reuse_proven'])
        self.assertNotIn('return 17', json.dumps(result))

    def test_real_cli_reports_unknown_and_internal_candidates_without_recursing(self):
        targets = {x['address']: x for x in self.discover()['direct_callees']['targets']}
        self.assertEqual(targets['001000c0']['classification'], 'unmapped')
        internal = targets['00100014']
        self.assertTrue(internal['origins'][0]['target_within_parent_range'])
        self.assertFalse(internal['containing_functions'][0]['is_function_entry'])
        self.assertEqual(internal['containing_functions'][0]['offset'], 20)
        self.assertNotIn('0010001c', targets)  # Internal J is not a direct transfer lead.
        self.assertNotIn('001000e0', targets)  # Discovered callee's JAL is not scanned.
        self.assertNotIn('local_file_range', targets['00100040']['containing_functions'][0])

    def test_real_cli_limit_is_deterministic_and_reports_truncation(self):
        found = self.discover('--max-direct-callees', '2')['direct_callees']
        self.assertEqual([x['address'] for x in found['targets']], ['00100040', '00100080'])
        self.assertEqual(found['unique_targets_found'], 4)
        self.assertEqual(found['reported_targets'], 2)
        self.assertEqual(found['omitted_targets'], 2)
        self.assertTrue(found['truncated'])

    def test_explicit_target_keeps_its_requested_role(self):
        result = self.discover('--address', '100040')
        self.assertEqual([x['address'] for x in result['addresses']], ['00100000', '00100040'])
        target = next(x for x in result['direct_callees']['targets'] if x['address'] == '00100040')
        self.assertTrue(target['also_requested'])
        self.assertEqual(target['role'], 'direct_callee_candidate')

    def test_summary_maps_batch_addresses_without_changing_full_evidence(self):
        process, path = self.run_cli('--summary', '--address', '100010,999999',
                                     '--elf', str(self.elf), '--direct-callees', '--max-direct-callees', '2')
        self.assertEqual(process.returncode, 0, process.stderr)
        summary = json.loads(process.stdout)
        full = json.loads(path.read_text())
        self.assertEqual(summary['evidence_output'], str(path.resolve()))
        self.assertEqual(summary['upstream_commit'], self.pin)
        self.assertEqual(summary['local_elf'], full['local_elf'])
        self.assertEqual([x['address'] for x in summary['addresses']], ['00100000', '00100010', '00999999'])
        interior = summary['addresses'][1]['functions'][0]
        self.assertEqual((interior['entry'], interior['offset']), ('00100000', 16))
        self.assertEqual(interior['source_path'], 'src/cod/root.c')
        self.assertFalse(summary['addresses'][1]['reuse_proven'])
        self.assertFalse(summary['addresses'][2]['functions'])
        self.assertEqual(summary['addresses'][0]['host_definitions'][0]['function'], 'helper_00100000')
        discovered = summary['direct_callees']
        self.assertTrue(discovered['truncated'])
        self.assertEqual(discovered['omitted_targets'], 2)
        self.assertEqual(discovered['targets'][0]['functions'][0]['source_path'], 'src/cod/aggregate.c')
        self.assertEqual(discovered['targets'][1]['origins'][0]['kind'], 'external_direct_jump')
        self.assertNotIn('return 17', process.stdout)
        self.assertNotIn('local_file_range', json.dumps(summary))
        self.assertIn('parent_range_sha256', full['direct_callees']['targets'][0]['origins'][0])
        self.assertIn('local_file_range', full['addresses'][0]['containing_functions'][0])

    def test_summary_rejects_other_inventory_modes_and_preserves_existing_output(self):
        for mode in ['--native-motion-calls', '--motion-t1-range']:
            extra = [mode] if mode == '--native-motion-calls' else [mode, '100000:100020']
            process, path = self.run_cli('--summary', *extra)
            self.assertNotEqual(process.returncode, 0)
            self.assertIn('summary requires original address lookup mode', process.stderr)
            self.assertFalse(path.exists())
        process, path = self.run_cli('--summary')
        self.assertEqual(process.returncode, 0, process.stderr)
        original = path.read_bytes()
        process, _ = self.run_cli('--summary')
        self.assertNotEqual(process.returncode, 0)
        self.assertFalse(process.stdout)
        self.assertEqual(path.read_bytes(), original)

    def test_default_cli_keeps_legacy_schema_with_and_without_elf(self):
        for index, extra in enumerate([[], ['--elf', str(self.elf)]]):
            process, path = self.run_cli(*extra, suffix=f'-new-{index}')
            self.assertEqual(process.returncode, 0, process.stderr)
            self.assertEqual(process.stdout, '')
            result = json.loads(path.read_text())
            self.assertEqual(set(result), {'project_root', 'source_root', 'upstream_root',
                'upstream_pin', 'upstream', 'local_elf', 'observation', 'addresses', 'limitations'})
            item = result['addresses'][0]
            self.assertEqual(set(item), {'address', 'classification', 'containing_functions',
                'ambiguous_containment', 'host_definitions', 'host_references',
                'host_references_truncated', 'user_elf_match', 'reuse_proven'})
            self.assertEqual(item['classification'], 'readable_c_with_host_candidate')
            self.assertEqual(item['containing_functions'][0]['c_definition_sites'],
                             [dict(line=1, guard='unguarded')])
            self.assertEqual('local_file_range' in item['containing_functions'][0], bool(extra))


if __name__ == '__main__':
    unittest.main()
