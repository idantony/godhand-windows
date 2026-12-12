import importlib.util
import hashlib
import json
from pathlib import Path
import struct
import tempfile
import unittest
from unittest.mock import patch

SCRIPT = Path(__file__).resolve().parents[2] / 'tools/frontier-evidence.py'
SPEC = importlib.util.spec_from_file_location('frontier_evidence', SCRIPT)
TOOL = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(TOOL)


class FrontierEvidenceTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory(); self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        (self.root / 'tools').mkdir(); (self.root / 'tools/function-context.py').write_text('')
        (self.root / 'src').mkdir()
        (self.root / 'src/host.c').write_text(
            'static int helper_00100000(void) { return 0; }\n'
            'int other(void) { /* ORIGINAL_GAME_SENTINEL */ return fail(0x100010); }\n')
        self.config = None
        self.source_blobs = {'src/cod/00100000.c': b'int func_00100000(void) { return 42; }'}
        self.report = {'units': [
            {'name': 'src/cod/00100000', 'metadata': {'complete': True}, 'functions': [
                {'name': 'func_00100000', 'size': '32', 'address': '0', 'fuzzy_match_percent': 100}]},
            {'name': 'asm/cod/part2', 'metadata': {'auto_generated': True}, 'functions': [
                {'name': 'func_00110000', 'size': '64', 'address': '1696'}]}]}

    def git(self, root, *args):
        if args[0] == 'rev-parse':
            return b'0123456789abcdef\n'
        if args[0] == 'ls-tree':
            paths=list(self.source_blobs)+( ['compile_config.json'] if self.config is not None else [])
            return b''.join(('100644 blob deadbeef\t'+path+'\0').encode() for path in paths)
        if args[-1].endswith('progress/report.json'):
            return json.dumps(self.report).encode()
        if args[-1].endswith('config/symbol_addrs.txt'):
            return b'func_00100000 = 0x00100000; // type:func\nfunc_00110000 = 0x00110000;\n'
        if args[-1].endswith('compile_config.json'):
            return json.dumps(self.config).encode()
        path=args[-1].split(':',1)[-1]
        if path in self.source_blobs:
            return self.source_blobs[path]
        self.fail(args)

    def build(self, addresses, log=None):
        with patch.object(TOOL, 'git', self.git):
            return TOOL.build(self.root, self.root, self.root, 'fixture-pin', addresses, log)

    def test_entry_interior_and_unmapped_are_distinct(self):
        result = self.build([0x100000, 0x110020, 0x999999])['addresses']
        self.assertTrue(result[0]['containing_functions'][0]['is_function_entry'])
        inner = result[1]['containing_functions'][0]
        self.assertFalse(inner['is_function_entry']); self.assertEqual(inner['offset'], 32)
        self.assertEqual(inner['start'], '00110000')  # Ignore object-relative1696.
        self.assertEqual(result[2]['classification'], 'unmapped')

    def test_summary_keeps_overlapping_containment_and_guard_qualification(self):
        self.report['units'][0]['functions'].append(dict(name='overlap', size=16))
        original = self.git
        def overlapping(root, *args):
            if args[-1].endswith('config/symbol_addrs.txt'):
                return original(root, *args) + b'overlap = 0x100008;\n'
            if args[-1].endswith('src/cod/00100000.c'):
                return (b'#if 0\nint func_00100000(void) { return 0; }\n#endif\n'
                        b'#ifdef NON_MATCHING\nint overlap(void) { return 1; }\n#endif\n')
            return original(root, *args)
        with patch.object(TOOL, 'git', overlapping):
            result = TOOL.build(self.root, self.root, self.root, 'pin', [0x100010])
        summary = TOOL.navigation_summary(result, self.root / 'evidence.json')['addresses'][0]
        self.assertTrue(summary['ambiguous_containment'])
        self.assertEqual([f['offset'] for f in summary['functions']], [16, 8])
        self.assertEqual([f['c_definition_sites'][0]['guard'] for f in summary['functions']],
                         ['disabled', 'requires_NON_MATCHING'])
        self.assertEqual([f['readable_c'] for f in summary['functions']], [False, True])

    def test_readable_and_host_are_candidates_not_elf_proof(self):
        result = self.build([0x100000])['addresses'][0]
        self.assertEqual(result['classification'], 'readable_c_with_host_candidate')
        self.assertEqual(result['host_definitions'][0]['function'], 'helper_00100000')
        self.assertEqual(result['user_elf_match'], 'not_checked')
        self.assertFalse(result['reuse_proven'])
        self.assertEqual(result['containing_functions'][0]['upstream_fuzzy_match_percent'], 100)

    def test_internal_frontier_maps_to_containing_host_definition(self):
        result = self.build([0x100010])['addresses'][0]
        self.assertEqual(result['containing_functions'][0]['offset'], 16)
        self.assertEqual(result['host_definitions'][0]['function'], 'helper_00100000')
        self.assertEqual(result['host_references'][0]['kind'], 'frontier_or_failure_reference')
        self.assertNotIn('ORIGINAL_GAME_SENTINEL', json.dumps(result))
        self.assertNotIn('return fail', json.dumps(result))

    def test_assembly_unit_has_no_readable_source_claim(self):
        result = self.build([0x110000])['addresses'][0]
        self.assertEqual(result['classification'], 'asm_only')
        self.assertFalse(result['containing_functions'][0]['readable_c'])

    def test_overlapping_metadata_is_reported_as_ambiguous(self):
        self.report['units'].append({'name': 'asm/overlap', 'functions': [
            {'name': 'func_00100008', 'size': '32', 'address': '0'}]})
        result = self.build([0x100010])['addresses'][0]
        self.assertTrue(result['ambiguous_containment'])
        self.assertEqual(len(result['containing_functions']), 2)

    def test_first_runtime_frontier_and_source_markers_are_separate(self):
        log = self.root / 'run.log'
        log.write_text('QA_ENEMY_STOP {"pc":"00110000","file":"host.c","line":2}\n'
                       'QA_NATIVE_STATE {"tick":1,"frontier":"00000000"}\n'
                       'QA_NATIVE_STATE {"tick":2,"frontier":"00100010"}\n'
                       'QA_NATIVE_STATE {"tick":3,"frontier":"00110000"}\n')
        result = self.build([], log)
        self.assertEqual(result['addresses'][0]['address'], '00100010')
        self.assertEqual(result['observation']['first_runtime_frontier']['tick'], 2)
        self.assertEqual(result['observation']['source_markers'][0]['pc'], '00110000')
        mapped = result['observation']['source_markers'][0]['source_candidates']
        self.assertEqual(len(mapped), 1)
        self.assertTrue(mapped[0]['line_in_bounds'])
        self.assertEqual(mapped[0]['path'], str((self.root / 'src/host.c').resolve()))

    def test_log_without_actual_frontier_does_not_promote_marker(self):
        log = self.root / 'run.log'; log.write_text('QA_ENEMY_STOP {"pc":"00110000"}\n')
        with self.assertRaisesRegex(ValueError, 'actual nonzero runtime frontier'):
            self.build([], log)

    def test_c_blob_without_function_body_is_not_readable_definition(self):
        original = self.git
        def missing(root, *args):
            if args[-1].endswith('src/cod/00100000.c'):
                return b'extern int func_00100000(void); /* int func_00100000(void) { return 42; } */'
            return original(root, *args)
        with patch.object(TOOL, 'git', missing):
            result = TOOL.build(self.root, self.root, self.root, 'pin', [0x100000])
        self.assertFalse(result['addresses'][0]['containing_functions'][0]['c_definition_found'])

    def test_conditional_call_does_not_count_as_the_named_definition(self):
        source = ('int subject(void);\n'
                  'int caller(void) { if (subject() != 0) { return 1; } return 0; }\n'
                  '#define BODY subject(void) { return 1; }\n')
        self.assertEqual(TOOL.upstream_body_sites(source, 'subject'), ([], False))

    def test_pinned_body_reports_compilation_guard_and_assembly_alternative(self):
        source = ('#ifdef NON_MATCHING\n'
                  '__attribute__((section(".text.subject"))) int subject(int (*fn)(void))\n'
                  '{ return fn(); }\n'
                  '#else\nINCLUDE_ASM("nonmatching", subject);\n#endif\n')
        self.assertEqual(TOOL.upstream_body_sites(source, 'subject'),
                         ([{'line': 2, 'guard': 'requires_NON_MATCHING'}], True))

    def test_disabled_body_is_visible_but_does_not_establish_readable_coverage(self):
        original = self.git
        def disabled(root, *args):
            if args[-1].endswith('src/cod/00100000.c'):
                return b'#if 0\nint func_00100000(void) { return 0; }\n#endif\n'
            return original(root, *args)
        with patch.object(TOOL, 'git', disabled):
            item = TOOL.build(self.root, self.root, self.root, 'pin', [0x100000])['addresses'][0]['containing_functions'][0]
        self.assertEqual(item['c_definition_sites'], [{'line': 2, 'guard': 'disabled'}])
        self.assertTrue(item['c_definition_found'])
        self.assertFalse(item['readable_c'])

    def test_address_substring_does_not_become_host_evidence(self):
        (self.root / 'src/host.c').write_text('int x(void) { return fail(0x1100010); }\n')
        self.assertFalse(self.build([0x100010])['addresses'][0]['host_references'])

    def test_untagged_shared_helper_reference_is_not_lost_or_promoted(self):
        (self.root / 'src/host.c').write_text('int helper(void) { return fail(0x100000); }\n')
        result = self.build([0x100000])['addresses'][0]
        self.assertEqual(result['classification'], 'readable_c_with_host_references')
        self.assertFalse(result['host_definitions'])
        self.assertEqual(result['host_references'][0]['preceding_definition']['name'], 'helper')

    def test_local_elf_hash_and_direct_transfers_are_bound_to_the_selected_span(self):
        image = bytearray(0x120)
        image[:7] = b'\x7fELF\x01\x01\x01'
        struct.pack_into('<H', image, 18, 8)
        struct.pack_into('<I', image, 28, 52)
        struct.pack_into('<HH', image, 42, 32, 1)
        struct.pack_into('<8I', image, 52, 1, 0x100, 0x100000, 0, 32, 32, 5, 16)
        struct.pack_into('<4I', image, 0x100, (3 << 26) | (0x110000 >> 2),
                         (2 << 26) | (0x100018 >> 2), (2 << 26) | (0x120000 >> 2), 0x03e00008)
        path = self.root / 'test.elf'
        path.write_bytes(image)
        with patch.object(TOOL, 'git', self.git):
            result = TOOL.build(self.root, self.root, self.root, 'pin', [0x100010], user_elf=path)
        self.assertEqual(result['local_elf']['sha256'], hashlib.sha256(image).hexdigest())
        item = result['addresses'][0]['containing_functions'][0]['local_file_range']
        self.assertEqual(item['sha256'], hashlib.sha256(image[0x100:]).hexdigest())
        self.assertEqual(item['file_offset'], 0x100)
        self.assertEqual(item['direct_transfers'], [
            dict(site='00100000', target='00110000', kind='direct_call'),
            dict(site='00100008', target='00120000', kind='external_direct_jump')])
        with self.assertRaises(ValueError):
            TOOL.local_function_range(TOOL.CONTEXT.Elf(image), 0x100000, 0x100040)


    def test_pinned_tree_cc_and_cpp_units_are_resolved(self):
        for extension in ['.cc','.cpp']:
            self.config={'compile_units':[{'path':'src/cod/00100000'+extension}]}
            self.source_blobs={'src/cod/00100000'+extension:b'int func_00100000(void) { return 42; }'}
            item=self.build([0x100000])['addresses'][0]['containing_functions'][0]
            self.assertEqual(item['source_path'],'src/cod/00100000'+extension)
            self.assertTrue(item['readable_c']);self.assertTrue(item['c_definition_found'])
    def test_explicit_carved_aggregate_does_not_depend_on_unit_filename(self):
        self.report['units'][0]['name']='asm/cod/part123'
        self.config={'carved_funcs':[dict(name='func_00100000',vaddr='0x100000',tu='src/cod/aggregate.cpp')]}
        self.source_blobs={'src/cod/aggregate.cpp':b'int func_00100000(void) { return 42; }'}
        result=self.build([0x100010]);item=result['addresses'][0]['containing_functions'][0]
        self.assertEqual(item['source_path'],'src/cod/aggregate.cpp');self.assertEqual(item['source_resolution'],'carved_funcs.name')
        self.assertTrue(item['readable_c']);self.assertIsNotNone(result['upstream']['compile_config_sha256'])
    def test_carved_address_mapping_still_requires_the_named_body(self):
        self.config={'carved_funcs':[dict(name='alias',vaddr='0x100000',tu='src/cod/aggregate.cc')]}
        self.source_blobs={'src/cod/aggregate.cc':b'int alias(void) { return 42; }'}
        item=self.build([0x100000])['addresses'][0]['containing_functions'][0]
        self.assertEqual(item['source_path'],'src/cod/aggregate.cc');self.assertFalse(item['readable_c'])
        self.assertEqual(item['source_resolution'],'carved_funcs.vaddr')
    def test_compiler_override_cannot_resolve_same_stem_ambiguity(self):
        self.config={'compile_units':[{'path':'src/cod/00100000.cc'}]}
        self.source_blobs['src/cod/00100000.cc']=b'int func_00100000(void) { return 42; }'
        item=self.build([0x100000])['addresses'][0]['containing_functions'][0]
        self.assertIsNone(item['source_path']);self.assertFalse(item['readable_c'])
        self.assertEqual(item['source_resolution'],'ambiguous-unit-tu');self.assertEqual(len(item['source_candidates']),2)
    def test_ambiguous_carved_config_cannot_promote_either_body(self):
        self.config={'carved_funcs':[dict(name='func_00100000',vaddr='0x100000',tu=p) for p in ['src/cod/a.cc','src/cod/b.cpp']]}
        self.source_blobs={p:b'int func_00100000(void) { return 42; }' for p in ['src/cod/a.cc','src/cod/b.cpp']}
        item=self.build([0x100000])['addresses'][0]['containing_functions'][0]
        self.assertEqual(item['source_resolution'],'ambiguous-configured-tu');self.assertIsNone(item['source_path']);self.assertFalse(item['readable_c'])
    def test_explicit_missing_or_invalid_tu_does_not_fall_back(self):
        for path in ['src/missing.cc','../src/cod/00100000.c','src/cod/../00100000.c','C:/outside.c']:
            self.config={'carved_funcs':[dict(name='func_00100000',vaddr='0x100000',tu=path)]}
            item=self.build([0x100000])['addresses'][0]['containing_functions'][0]
            self.assertIsNone(item['source_path']);self.assertFalse(item['readable_c'])
            self.assertEqual(item['source_resolution'],'configured-tu-missing-or-invalid')
    def test_configured_symbol_address_conflict_rejected(self):
        self.config={'carved_funcs':[dict(name='func_00100000',vaddr='0x200000',tu='src/cod/00100000.c')]}
        item=self.build([0x100000])['addresses'][0]['containing_functions'][0]
        self.assertIsNone(item['source_path']);self.assertEqual(item['source_resolution'],'configured-address-conflict')
    def test_mapped_cc_include_asm_is_not_a_readable_definition(self):
        self.config={};self.source_blobs={'src/cod/00100000.cc':b'INCLUDE_ASM("asm", func_00100000);'}
        item=self.build([0x100000])['addresses'][0]['containing_functions'][0]
        self.assertEqual(item['source_path'],'src/cod/00100000.cc');self.assertTrue(item['include_asm_reference'])
        self.assertFalse(item['c_definition_found']);self.assertFalse(item['readable_c'])
    def test_no_config_retains_legacy_dot_c_resolution(self):
        self.source_blobs={'src/cod/00100000.cc':b'int func_00100000(void) { return 42; }'}
        item=self.build([0x100000])['addresses'][0]['containing_functions'][0]
        self.assertIsNone(item['source_path']);self.assertFalse(item['readable_c']);self.assertEqual(item['source_resolution'],'legacy-unit-dot-c')
    def test_full_report_path_disambiguates_source_extensions(self):
        self.config={};self.source_blobs['src/cod/00100000.cc']=self.source_blobs['src/cod/00100000.c'];self.report['units'][0]['name']='src/cod/00100000.cc'
        item=self.build([0x100000])['addresses'][0]['containing_functions'][0]
        self.assertEqual(item['source_path'],'src/cod/00100000.cc');self.assertTrue(item['readable_c'])
    def test_symlink_tree_record_is_not_readable_tu(self):
        original=self.git
        def linked(root,*args):
            if args[0]=='ls-tree':return b'120000 blob deadbeef\tsrc/cod/00100000.c\0'
            return original(root,*args)
        with patch.object(TOOL,'git',linked):
            functions,_=TOOL.load_upstream(self.root,'pin')
        self.assertFalse(functions[0]['readable_c']);self.assertIsNone(functions[0]['source_path'])

    def test_git_reads_use_resolved_commit_not_mutable_pin_or_checkout(self):
        self.config={'carved_funcs':[dict(name='func_00100000',vaddr='0x100000',tu='src/cod/aggregate.cc')]}
        self.source_blobs={'src/cod/aggregate.cc':b'int func_00100000(void) { return 42; }'}
        (self.root/'compile_config.json').write_text('{"carved_funcs":[]}')
        calls=[];original=self.git
        def pinned(root,*args):
            calls.append(args);return original(root,*args)
        with patch.object(TOOL,'git',pinned):result=TOOL.build(self.root,self.root,self.root,'moving-branch',[0x100000])
        self.assertTrue(result['addresses'][0]['containing_functions'][0]['readable_c'])
        self.assertTrue(all(args[1].startswith('0123456789abcdef:') for args in calls if args[0]=='show'))
        self.assertTrue(all(args[3]=='0123456789abcdef' for args in calls if args[0]=='ls-tree'))
    def test_invalid_present_compile_config_is_not_absent_config_fallback(self):
        self.config={};original=self.git
        def invalid(root,*args):
            if args[0]=='show' and args[-1].endswith('compile_config.json'):return b'null'
            return original(root,*args)
        with patch.object(TOOL,'git',invalid):
            with self.assertRaisesRegex(ValueError,'must be an object'):TOOL.load_upstream(self.root,'pin')

if __name__ == '__main__':
    unittest.main()
