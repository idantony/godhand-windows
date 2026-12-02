import importlib.util
from pathlib import Path
import tempfile
import unittest

SPEC = importlib.util.spec_from_file_location('bench',Path(__file__).resolve().parents[2]/'tools/benchmark-model-renderer.py')
bench = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(bench)


class BenchmarkProtocol(unittest.TestCase):
    def test_pair_statistics_and_all_duration_fields(self):
        rows = [dict(pair=i,baseline_ms=4+i,candidate_ms=2+i,
                     baseline_gpu_interval_ms=2,candidate_gpu_interval_ms=1) for i in range(3)]
        report = bench.summarize(rows)
        self.assertEqual(report['cpu_wall']['paired_mean_saved_ms'],2)
        self.assertEqual(report['device_interval']['paired_mean_saved_ms'],1)
        self.assertEqual(report['cpu_wall']['paired_standard_error_ms'],0)
        for changed in ([dict(rows[0],pair=1),rows[1],rows[2]],
                        [dict(rows[0],candidate_gpu_interval_ms=float('nan')),*rows[1:]],
                        [dict(rows[0],candidate_ms=-1),*rows[1:]]):
            with self.assertRaises(ValueError):bench.summarize(changed)

    def test_source_api_layout_and_transitive_header_guard(self):
        with tempfile.TemporaryDirectory() as directory:
            roots = [Path(directory)/name for name in ('a','b')]
            for root in roots:
                p=root/'src/platform';p.mkdir(parents=True)
                (p/'shared.h').write_text('/* common ABI */\n')
                (p/'model_renderer.h').write_text('#include "shared.h"\n')
                (p/'model_renderer.cpp').write_text('#include "model_renderer.h"\nstruct gh_model_renderer{\n int device;\n};\nvoid gh_model_renderer_create(){}\n')
            names,sources=bench.compatible_sources(*roots)
            self.assertIn('gh_model_renderer_create',names)
            self.assertIn('src/platform/shared.h',sources['api_headers'])
            p=roots[1]/'src/platform'
            (p/'shared.h').write_text('changed ABI\n')
            with self.assertRaisesRegex(ValueError,'API headers'):bench.compatible_sources(*roots)
            (p/'shared.h').write_text('/* common ABI */\n')
            source=(p/'model_renderer.cpp').read_text()
            (p/'model_renderer.cpp').write_text(source.replace('int device','long device'))
            with self.assertRaisesRegex(ValueError,'private renderer layout'):bench.compatible_sources(*roots)

    def test_harness_has_no_private_paths_or_original_assets(self):
        text=(bench.PROJECT/'tests/platform/model_renderer_benchmark.cpp').read_text()
        self.assertNotIn('E:/',text)
        self.assertNotIn('.iso',text)
        self.assertNotIn('disc.h',text)
        self.assertIn('GH_MODEL_BENCH_CANDIDATE_SOURCE',text)


if __name__=='__main__':unittest.main()
