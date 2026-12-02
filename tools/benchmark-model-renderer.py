"""Asset-free paired Windows D3D11 renderer benchmark; never starts the game."""
import argparse
import hashlib
import json
import math
import os
from pathlib import Path
import re
import statistics
import subprocess


PROJECT = Path(__file__).resolve().parents[1]


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def require(condition, message):
    if not condition:
        raise ValueError(message)


def header_closure(root, relative):
    found = {}
    def visit(path):
        path = path.resolve(strict=True)
        name = path.relative_to(root).as_posix()
        if name in found:
            return
        found[name] = digest(path)
        for include in re.findall(r'^\s*#include\s+"([^"\n]+)"', path.read_text(encoding='utf-8-sig'), re.M):
            visit(path.parent / include)
    visit(root / relative)
    return found


def compatible_sources(baseline, candidate):
    relative = 'src/platform/model_renderer.cpp'
    headers = [header_closure(root, 'src/platform/model_renderer.h') for root in (baseline, candidate)]
    require(headers[0] == headers[1], 'renderer API headers differ between variants')
    texts = [(root / relative).read_text(encoding='utf-8-sig') for root in (baseline, candidate)]
    layouts = [re.search(r'struct gh_model_renderer\s*\{.*?^\};', text, re.M | re.S) for text in texts]
    require(all(layouts) and layouts[0].group() == layouts[1].group(),
            'private renderer layout differs; timestamp harness cannot safely compare these variants')
    names = sorted(set(re.findall(r'\bgh_model_renderer_[a-z_]+\b', texts[0])))
    return names, dict(api_headers=headers[0], source_closure={
        label:header_closure(root, relative) for label,root in (('baseline',baseline),('candidate',candidate))}, renderer_sha256={
        'baseline': digest(baseline / relative), 'candidate': digest(candidate / relative)})


def summarize(rows):
    require(len(rows) >= 2 and all(type(r['pair']) is int for r in rows) and
            [r['pair'] for r in rows] == list(range(len(rows))), 'missing/reordered benchmark pairs')
    result = {}
    for label, suffix in [('cpu_wall', 'ms'), ('device_interval', 'gpu_interval_ms')]:
        a = [r['baseline_' + suffix] for r in rows]
        b = [r['candidate_' + suffix] for r in rows]
        require(all(type(v) in (int, float) and math.isfinite(v) and v >= 0 for v in a+b), 'invalid benchmark duration')
        differences = [x-y for x, y in zip(a, b)]
        result[label] = dict(baseline_mean_ms=statistics.mean(a), candidate_mean_ms=statistics.mean(b),
            paired_mean_saved_ms=statistics.mean(differences),
            paired_standard_error_ms=statistics.stdev(differences)/math.sqrt(len(rows)),
            paired_median_saved_ms=statistics.median(differences),
            improved_pairs=sum(d > 0 for d in differences))
    return result


def run(args):
    require(os.name == 'nt', 'this benchmark requires Windows hardware D3D11')
    require(2 <= args.pairs <= 10000 and 0 <= args.warmup <= 1000 and 1 <= args.triangles <= 100,
            'invalid pairs, warmup or triangle count')
    require(math.isfinite(args.timeout) and args.timeout > 0, 'positive timeout required')
    baseline, candidate = (p.resolve(strict=True) for p in (args.baseline_source, args.candidate_source))
    names, sources = compatible_sources(baseline, candidate)
    destination = args.destination.resolve()
    destination.mkdir(parents=True, exist_ok=False)
    compiler = args.compiler.resolve(strict=True)
    harness = PROJECT/'tests/platform/model_renderer_benchmark.cpp'
    common = [str(compiler), 'c++', '-target', 'x86_64-windows-gnu', '-std=c++17', '-O2',
              '-ffp-contract=off', '-fno-fast-math']
    old = destination/'baseline.o'
    executable = destination/'benchmark-model-renderer.exe'
    commands = [common + ['-D'+name+'=baseline_'+name for name in names] +
                ['-c', str(baseline/'src/platform/model_renderer.cpp'), '-o', str(old)],
                common + [str(harness), str(old),
                '-DGH_MODEL_BENCH_CANDIDATE_SOURCE="'+(candidate/'src/platform/model_renderer.cpp').as_posix()+'"',
                '-L'+str(args.sdk_lib.resolve(strict=True)), '-ld3d11', '-ldxgi', '-ld3dcompiler', '-luuid',
                '-o', str(executable)]]
    metadata = dict(scope='asset-free synthetic sparse triangles; no game/window/audio; not ordinary game FPS',
        baseline_source=str(baseline), candidate_source=str(candidate), sources=sources,
        harness_sha256=digest(harness), compiler=str(compiler), commands=commands,
        pairs=args.pairs, warmup_pairs=args.warmup, triangles=args.triangles,adapter_index=args.adapter_index,
        gpu_interval_scope='D3D11 disjoint-checked timestamp around clear+draw; excludes readback; may include submission idle gaps')
    (destination/'launch.json').write_text(json.dumps(metadata, indent=2)+'\n')
    for index, command in enumerate(commands):
        compiled = subprocess.run(command, capture_output=True, timeout=args.timeout)
        (destination/f'compile-{index}.log').write_bytes(compiled.stdout+compiled.stderr)
        require(compiled.returncode == 0, f'benchmark compilation{index} failed')
    environment = {k:v for k,v in os.environ.items() if not k.startswith('GODHAND_')}
    environment['GODHAND_TEST_VOLUME_PERCENT'] = '10'
    environment['GODHAND_D3D11_ADAPTER_INDEX'] = str(args.adapter_index)
    command = [str(executable), str(args.pairs), str(args.warmup), str(args.triangles)]
    with (destination/'stdout.log').open('xb') as out, (destination/'stderr.log').open('xb') as err:
        child = subprocess.Popen(command, stdout=out, stderr=err, stdin=subprocess.DEVNULL,
                                 env=environment, creationflags=getattr(subprocess, 'CREATE_NO_WINDOW', 0))
        try:
            child.wait(timeout=args.timeout)
        finally:
            if child.poll() is None:
                child.kill(); child.wait()
    result = dict(returncode=child.returncode, executable_sha256=digest(executable),
                  stdout_sha256=digest(destination/'stdout.log'), stderr_sha256=digest(destination/'stderr.log'))
    (destination/'verification.json').write_text(json.dumps(result, indent=2)+'\n')
    require(child.returncode == 0, 'renderer benchmark failed; see archived stderr')
    require(compatible_sources(baseline,candidate)[1] == sources and digest(harness) == metadata['harness_sha256'],
            'renderer sources changed during the benchmark')
    rows = [json.loads(line) for line in (destination/'stdout.log').read_text(encoding='utf-8').splitlines()]
    require(len(rows) == args.pairs, 'incomplete benchmark sample count')
    adapters=[line for line in (destination/'stderr.log').read_text(encoding='utf-8').splitlines()
              if line.startswith('D3D11 adapter ')]
    require(adapters and len(set(adapters)) == 1,'benchmark adapter identity missing or differs')
    result.update(status='verified-synthetic-renderer-pairs', exact_rgba_z_pairs=args.pairs+args.warmup,
                  adapter=adapters[0],timings=summarize(rows), limitations=['Synthetic geometry only; no assets or ordinary frames',
                  'CPU wall is not device execution time; device interval is not GPU busy time',
                  'No system-load isolation is claimed; raw pair timings are retained'])
    (destination/'verification.json').write_text(json.dumps(result, indent=2)+'\n')
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for option in ('baseline-source', 'candidate-source', 'compiler', 'sdk-lib', 'destination'):
        parser.add_argument('--'+option, required=True, type=Path)
    parser.add_argument('--pairs', type=int, default=100)
    parser.add_argument('--warmup', type=int, default=10)
    parser.add_argument('--triangles', type=int, default=100)
    parser.add_argument('--adapter-index', type=int, default=0)
    parser.add_argument('--timeout', type=float, default=300)
    args = parser.parse_args()
    try:
        require(args.adapter_index >= 0, 'adapter index must be nonnegative')
        print(json.dumps(run(args)))
    except (OSError, ValueError, KeyError, subprocess.TimeoutExpired) as error:
        parser.exit(1, str(error)+'\n')


if __name__ == '__main__':
    main()
