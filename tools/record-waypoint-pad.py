"""Generate ordinary waypoint pad samples, then strictly replay them with a stock receipt."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import math
import importlib.util

case = Path(__file__).resolve().parent
quota_spec = importlib.util.spec_from_file_location('waypoint_cpu_quota', case/'cpu_quota.py')
cpu_quota = importlib.util.module_from_spec(quota_spec)
quota_spec.loader.exec_module(cpu_quota)
spec=importlib.util.spec_from_file_location('waypoint_build_identity',case/'verify-build-source.py')
identity=importlib.util.module_from_spec(spec);spec.loader.exec_module(identity)
sound_spec=importlib.util.spec_from_file_location('waypoint_sound_exit',case/'sound_exit_schedule.py')
sound_exit_schedule=importlib.util.module_from_spec(sound_spec);sound_spec.loader.exec_module(sound_exit_schedule)
def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def cards(folder):
    return {p.relative_to(folder).as_posix(): digest(p) for p in folder.rglob('*') if p.is_file()}

def save(path, value):
    path.write_text(json.dumps(value, indent=2) + '\n', encoding='utf-8')

def tagged(path, tag):
    with path.open(encoding='utf-8') as log:
        for line in log:
            if line.startswith(tag + ' '):
                yield line[len(tag)+1:].strip()

def validate_variant(receipt, report, target):
    if receipt.get('target') != target or report.get('target') != target:
        raise ValueError('waypoint/stock receipt target differs')
    probe = [step for step in report.get('steps', []) if step.get('name') == 'compile-cxx-probe-startup-cpu']
    if len(probe) != 1:
        raise ValueError('missing unique CPU driver compile recipe')
    define = '-DGH_QA_WAYPOINT_PAD=1'
    flags = [arg for arg in probe[0]['command'] if arg.startswith('-DGH_QA_WAYPOINT_PAD')]
    if flags != ([define] if target == 'startup-waypoint-qa' else []):
        raise ValueError('CPU driver waypoint macro differs')
    if any(any(arg.startswith('-DGH_QA_WAYPOINT_PAD') for arg in step.get('command', []))
           for step in report.get('steps', []) if step is not probe[0]):
        raise ValueError('waypoint macro escaped its CPU driver translation unit')


def stock_environment(environment):
    return {k:v for k,v in environment.items() if 'WAYPOINT' not in k.upper()
            and 'CONTROLLER' not in k.upper() and
            not k.upper().startswith(('GODHAND_QA_R101_', 'GODHAND_QA_ROUTE_'))}


def independent_destination(output, reference):
    target, ref = Path(output).resolve(), Path(reference).resolve()
    if target == ref or ref in target.parents or target in ref.parents:
        raise ValueError('waypoint output overlaps its immutable reference')
    return target, ref


def link(path, target):
    receipt = json.loads(path.read_bytes())
    report_file = path.parent/'build-report.json'
    assert receipt['report_fresh'] and receipt['returncode']==0 and digest(report_file)==receipt['report_sha256']
    report = json.loads(report_file.read_bytes())
    validate_variant(receipt, report, target)
    exe = Path(receipt['archived_executable'])
    assert digest(exe)==receipt['executable_sha256']==report['executable_sha256']
    source=next(Path(x).parent.parent for x in receipt['command'] if str(x).endswith('build-windows.py'))
    identity.verify(source,windows_receipts=[path])
    manifest=json.loads((source/'analysis/source-snapshot.json').read_bytes())['source_sha256']
    return exe,report['source_sha256'],{k:v for k,v in manifest.items() if k.startswith('src/')}


def verify_wait_contract(directory, metadata):
    """Match pinned game-visible polls; retain physical readiness differences."""
    settings = dict(metadata, sound_exit_extend=True)
    proof = sound_exit_schedule.verify(directory, settings, complete=False)
    if proof['sound_exit_waits']['matched'] != metadata['sound_exit_polls']:
        raise ValueError('audio wait metadata count differs from pinned tape')
    for row in map(json.loads, tagged(Path(directory)/'stderr.log', 'QA_SOUND_EXIT_WAIT')):
        if type(row.get('accepted')) is not int or row['accepted'] != 1:
            raise ValueError('waypoint audio wait was not explicitly accepted')
    return proof


def captured_recorder(source, capture, source_root):
    name = capture.get('recorder_source')
    if name is not None and name != 'recorder-source.py':
        raise ValueError('unsafe retained recorder source path')
    path = Path(source)/name if name else Path(source_root)/'tools/record-waypoint-pad.py'
    if digest(path) != capture['recorder_sha256']:
        raise ValueError('retained generation recorder identity differs')
    return path


def reuse_capture(source, target, args, meta, generator, stock, seedfile):
    """Pin/copy a completed private capture; never claim a new generator run."""
    source = Path(source).resolve()
    independent_destination(target, source)
    capture = json.loads((source/'generation.json').read_bytes())
    if (Path(capture['reference']).resolve() != args.reference.resolve() or
            Path(capture['receipt']).resolve() != args.receipt.resolve() or
            Path(capture['stock_receipt']).resolve() != args.stock_receipt.resolve() or
            capture['config'] != json.loads(args.config.read_bytes()) or
            capture['config_sha256'] != digest(args.config) or
            capture['stock_exe_sha256'] != digest(stock) or
            Path(capture['argv'][0]).resolve() != generator.resolve() or
            capture['argv'][1:3] != meta['argv'][1:3] or
            capture['seed_sha256'] != digest(source/'seed.pad') or
            capture['seed_sha256'] != digest(seedfile) or
            cards(source/'profile') != meta['card_before']):
        raise ValueError('retained generation input/receipt/config identity differs')
    config = capture['config']
    expected_env = {
        'GODHAND_QA_WAYPOINT_FROM':str(config['from']),
        'GODHAND_QA_WAYPOINT_ROOM':str(config['room']),
        'GODHAND_QA_WAYPOINTS':';'.join(','.join(map(str,p)) for p in config['points']),
        'GODHAND_QA_WAYPOINT_RADIUS':str(config.get('radius',0.6)),
        'GODHAND_QA_SOUND_EXIT_EXTEND':'1',
        'GODHAND_QA_MOVIE0_POLL_SCHEDULE':meta['movie_poll_schedule'],
        'GODHAND_QA_SOUND_EXIT_TAPE':meta['sound_exit_schedule']}
    if (capture['argv'][4:6] != [str(config['cap']),'--raw-r200-tape'] or
            Path(capture['argv'][3]).resolve() != source/'profile' or
            Path(capture['argv'][6]).resolve() != source/'seed.pad' or
            any(capture['environment'].get(k)!=v for k,v in expected_env.items()) or
            digest(Path(meta['movie_poll_schedule'])) != meta['movie_poll_schedule_sha256'] or
            digest(Path(meta['sound_exit_schedule'])) != meta['sound_exit_schedule_sha256']):
        raise ValueError('retained generation command/input schedule differs')
    receipt = json.loads(args.receipt.read_bytes())
    source_root = next(Path(x).parent.parent for x in receipt['command'] if str(x).endswith('build-windows.py'))
    recorder = captured_recorder(source, capture, source_root)
    log = (source/'stderr.log').read_bytes()
    summary = [json.loads(line) for line in (source/'stdout.log').read_text().splitlines()
               if line.startswith('{"scope":')]
    states = list(map(json.loads, tagged(source/'stderr.log', 'QA_NATIVE_STATE')))
    if (not log.rstrip().endswith(b'CPU replay host cleanup complete') or len(summary)!=1 or not states or
            summary[0]['ticks'] != states[-1]['tick'] or summary[0]['phase'] != states[-1]['phase'] or
            summary[0]['frontier'] != states[-1]['frontier'] or
            bool(summary[0]['probe_complete']) != bool(list(tagged(source/'stderr.log','QA_WAYPOINT_COMPLETE'))) or
            (states[-1]['tick'] != capture['config']['cap'] and not summary[0]['probe_complete'] and
             states[-1]['frontier']=='00000000')):
        raise ValueError('retained generation has no complete bounded terminal/cleanup')
    hashes = {}
    names = ['generation.json','stderr.log','stdout.log']
    if capture.get('recorder_source'):
        names.append(recorder.name)
    for name in names:
        original = source/name
        data = original.read_bytes()
        (target/name).write_bytes(data)
        hashes[name] = digest(original)
        if digest(target/name) != hashes[name]:
            raise ValueError('retained generation changed while copying')
    proof = dict(original_generation=str(source), original_files_sha256=hashes,
                 generator_run_this_invocation=False, original_exit_code_recorded=False)
    save(target/'reuse.json', proof)
    return proof


def run_generator(cmd, env, out, err, route=None):
    # Release this slot before invoking the stock replay. Its runner takes its
    # own permit, including when a previous generation is reused.
    with cpu_quota.CpuPermit() as permit:
        if route is not None:
            return session_module().run(permit, cmd, env, case, out, err, route)
        child = permit.popen(cmd, cwd=case, env=env, stdout=out, stderr=err,
                             creationflags=subprocess.CREATE_NO_WINDOW)
        try:
            code = child.wait(timeout=420)
        except subprocess.TimeoutExpired:
            child.kill()
            child.wait()
            raise
        return subprocess.CompletedProcess(cmd, code)


def session_module():
    spec = importlib.util.spec_from_file_location('waypoint_session', case/'route_session.py')
    session = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(session)
    return session


def validate_route_reference(config, meta):
    if 'route' in config and meta.get('window_cadence_from_tick_requested'):
        raise ValueError('segmented route input cannot inherit a window cadence schedule')


def skip_missed_route(result):
    # Never discard a non-running phase or a frontier. Misses are unverified.
    last = result['terminal']
    session = result.get('route_session')
    if session is not None:
        # A room change or event interrupt can itself be the desired outcome.
        if not session['controller_finished'] and result['first_player_zero'] is None:
            return False
        missed = any(walk['at_target'] is False for walk in session['walks'])
    else:
        missed = not result['controller_complete']
    return (last['phase'] == 0 and last['frontier'] == '00000000' and
            (missed or result['first_player_zero'] is not None))


def first_player_zero(states, start, room):
    return next((s['tick'] for s in states[start:]
                 if s['room'] == room and s['player'][0] == 0), None)


def stock_observations(room, start, end):
    if room != 0x102:
        return []
    return ['--observe-enemies', str(start), str(end),
            '--observe-r102-room', str(start), str(end)]


def main():
    if not __debug__:
        raise RuntimeError("waypoint verification requires Python assertions")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output', type=Path)
    parser.add_argument('--reference', type=Path, required=True)
    parser.add_argument('--receipt', type=Path, required=True)
    parser.add_argument('--config', type=Path, required=True)
    parser.add_argument('--stock-receipt', type=Path, required=True)
    parser.add_argument('--reuse-generation', type=Path, help='completed private generation; revalidate/export without rerunning it')
    parser.add_argument('--skip-missed', action='store_true',
                        help='do not spend a stock replay on a missed destination or player death without a frontier')
    args = parser.parse_args()
    config = json.loads(args.config.read_bytes())
    route = 'route' in config
    if route:
        if set(config) != {'from', 'cap', 'room', 'route'} or args.reuse_generation:
            raise ValueError('segmented routes require a fresh run with from/cap/room/route')
    else:
        assert set(config) <= {'from', 'cap', 'room', 'points', 'radius'}
    args.start, args.cap = config['from'], config['cap']
    assert type(args.start) is int and type(args.cap) is int and 0 < args.start < args.cap <= 100000
    assert type(config['room']) is int and 0 <= config['room'] <= 65535
    if route:
        session_module().validate(config['route'], args.cap-args.start)
    else:
        points = config['points']
        assert isinstance(points,list) and 1 <= len(points) <= 32
        assert all(isinstance(p,list) and len(p)==2 and all(type(v) in (int,float) and math.isfinite(v) and abs(v)<=1000000 for v in p) for p in points)
        radius = config.get('radius',0.6)
        assert type(radius) in (int,float) and math.isfinite(radius) and 0.05 <= radius <= 4


    generator, generated_sources, generated_src = link(args.receipt.resolve(), 'startup-waypoint-qa')
    stock, stock_sources, stock_src = link(args.stock_receipt.resolve(), 'startup-cpu-qa')
    assert generated_sources == stock_sources
    assert generated_src == stock_src

    target, ref = independent_destination(args.output, args.reference)
    if args.reuse_generation:
        independent_destination(target, args.reuse_generation)
    meta = json.loads((ref/'launch.json').read_bytes())
    validate_route_reference(config, meta)
    receipt_file = args.receipt.resolve()
    receipt = json.loads(receipt_file.read_bytes())
    exe = Path(receipt['archived_executable'])
    assert receipt['report_fresh'] and receipt['returncode']==0 and digest(exe)==receipt['executable_sha256']
    assert cards(ref/'profile') == meta['card_before']
    tape = Path(meta['argv'][6])
    assert digest(tape) == meta['tape_sha256']
    rows = tape.read_text(encoding='ascii').splitlines()
    assert len(rows) >= args.start
    target.mkdir(exist_ok=False)
    shutil.copytree(ref/'profile', target/'profile')
    seed = rows[:args.cap]
    seed.extend(f'{i} 0 0 0 0 0 0 0 1' for i in range(len(seed), args.cap))
    seedfile = target/'seed.pad'
    seedfile.write_text('\n'.join(seed)+'\n', encoding='ascii')
    env = {k:v for k,v in os.environ.items() if not k.startswith('GODHAND_')}
    env.update(GODHAND_TEST_VOLUME_PERCENT='10', GODHAND_TRACE_NATIVE_INPUT='1',
        GODHAND_QA_GAME_OVER_TRACE='1',
        GODHAND_QA_MOVIE0_POLL_SCHEDULE=meta['movie_poll_schedule'],
        GODHAND_QA_SOUND_EXIT_TAPE=meta['sound_exit_schedule'], GODHAND_QA_SOUND_EXIT_EXTEND='1')
    if route:
        env.update(GODHAND_QA_ROUTE_FROM=str(args.start), GODHAND_QA_ROUTE_ROOM=str(config['room']))
    else:
        env.update(GODHAND_QA_WAYPOINT_FROM=str(args.start), GODHAND_QA_WAYPOINT_ROOM=str(config['room']),
                   GODHAND_QA_WAYPOINTS=';'.join(','.join(map(str,p)) for p in points),
                   GODHAND_QA_WAYPOINT_RADIUS=str(radius))
    if meta.get('window_cadence_from_tick_requested'):
        env['GODHAND_QA_CPU_WINDOW_CADENCE_FROM_TICK']=str(meta['window_cadence_from_tick_requested'])
        env['GODHAND_QA_CPU_WINDOW_CADENCE_THROUGH_TICK']=str(meta['window_cadence_through_tick_requested'])
    cmd = [str(exe), *meta['argv'][1:3], str(target/'profile'), str(args.cap), '--raw-r200-tape',
           str(seedfile), '--observe-enemies',str(args.start),str(args.cap)]
    if config['room'] == 0x102:
        if os.environ.get('GODHAND_QA_R102_GATE_TRACE') == '1':
            env['GODHAND_QA_R102_GATE_TRACE'] = '1'
        cmd += ['--observe-r102-room', str(args.start), str(args.cap)]
    reused = None
    if args.reuse_generation:
        reused = reuse_capture(args.reuse_generation, target, args, meta, generator, stock, seedfile)
        run = subprocess.CompletedProcess([], None)  # The historical exit code was not recorded.
    else:
        (target/'recorder-source.py').write_bytes(Path(__file__).read_bytes())
        session_proof = {}
        if route:
            script = target/'route_session.py'
            script.write_bytes((case/'route_session.py').read_bytes())
            session_proof['session_sha256'] = digest(script)
        save(target/'generation.json', dict(**session_proof, argv=cmd, receipt=str(receipt_file), card_before=meta['card_before'],
            seed_sha256=digest(seedfile), reference=str(ref), reference_tape=str(tape),
            environment={k:v for k,v in env.items() if k.startswith('GODHAND_')},
            config=config, config_sha256=digest(args.config), stock_receipt=str(args.stock_receipt.resolve()),
            stock_exe_sha256=digest(stock), same_source_inputs=True, generator_target="startup-waypoint-qa", stock_target="startup-cpu-qa",
            recorder_sha256=digest(target/'recorder-source.py'),recorder_source='recorder-source.py'))
        stderr = target/'stderr.log'
        with stderr.open('xb') as err, (target/'stdout.log').open('xb') as out:
            run = run_generator(cmd, env, out, err, config if route else None)
        assert run.returncode in (0,3,4)
    stderr = target/'stderr.log'
    assert cards(target/'profile')==cards(ref/'profile')==meta['card_before']
    applied = [tuple(map(int,row.split())) for row in tagged(stderr,'QA_R200_APPLIED')]
    reference = [tuple(map(int,row.split())) for row in tagged(ref/'stderr.log','QA_R200_APPLIED')]
    states = list(map(json.loads,tagged(stderr,'QA_NATIVE_STATE')))
    old_states = list(map(json.loads,tagged(ref/'stderr.log','QA_NATIVE_STATE')))
    assert len(applied)==len(states)>=args.start and applied[:args.start]==reference[:args.start]
    assert all(len(row)==9 and row[0]==i and states[i]['tick']==i+1 for i,row in enumerate(applied))
    assert states[:args.start]==old_states[:args.start]
    waits = list(map(json.loads,tagged(stderr,'QA_SOUND_EXIT_WAIT')))
    wait_proof = verify_wait_contract(target, meta)
    save(target/'sound-exit-verification.json', wait_proof)
    export = target/'actual.pad'
    export.write_text(''.join(' '.join(map(str,row))+'\n' for row in applied),encoding='ascii')
    # Replay commands supply their own observation ranges (actual length may be shorter).
    export_cmd = cmd[:7]
    export_cmd[6] = str(export)
    export_cmd[4] = str(len(states))
    save(target/'launch.json', {**{k:meta[k] for k in ('card_before','movie_poll_schedule',
        'movie_poll_schedule_sha256','sound_exit_schedule','sound_exit_schedule_sha256')},
        'argv':export_cmd,'tape_sha256':digest(export),'exe_sha256':digest(exe),
        'sound_exit_extend':True,'sound_exit_polls':meta['sound_exit_polls'],
        **{k:meta[k] for k in ('window_cadence_from_tick_requested','window_cadence_through_tick_requested') if k in meta},
        'semantics':'Exported physical input for stock CPU replay. Actual generation command is in generation.json.'})
    milestones = list(map(json.loads,tagged(stderr,'QA_WAYPOINT_REACHED')))
    if route:
        completed = list(map(json.loads,tagged(stderr,'QA_ROUTE_COMPLETE')))
        route_summary = session_module().check_trace(target, config, states, applied, completed, run.returncode)
    else:
        completed = list(map(json.loads,tagged(stderr,'QA_WAYPOINT_COMPLETE')))
        if run.returncode==0 or completed:
            assert len(milestones)==len(points) and len(completed)==1 and completed[0]==dict(tick=states[-1]['tick'],points=len(points))
    result = dict(samples=len(states), prespecified_prefix=args.start, terminal=states[-1],
        first_input_change=next((i+1 for i,(a,b) in enumerate(zip(applied,reference)) if a!=b),None),
        first_player_zero=first_player_zero(states, args.start, config['room']),
        waypoint_events=milestones, controller_complete=bool(completed), wait_count=len(waits), sound_exit=wait_proof, generation_reused=reused,
        exit=run.returncode, card_after=cards(target/'profile'))
    if route:
        result['route_session'] = route_summary
    save(target/'result.json', result)
    print(len(states),states[-1]['frontier'],states[-1]['player'][0],[(r['tick'],r['index']) for r in milestones])

    if args.skip_missed and skip_missed_route(result):
        result.update(stock_skipped=True, status='unverified-route-miss')
        save(target/'result.json', result)
        print('Missed route. No stock verification performed.')
        return

    # The existing strict replay validates every raw sample and recorded state, with
    # the controller absent from the stock EXE. It also verifies card and wait tapes.
    stock_dest=target.with_name(target.name+'-stock-replay')
    stock_cmd=[sys.executable,'-B',str(case/'replay-startup-cpu-case.py'),
        '--reference',str(target),'--receipt',str(args.stock_receipt.resolve()),
        '--destination',str(stock_dest),'--from-tick','1','--through-tick',str(len(states)),
        '--match-movie-polls']
    stock_cmd += stock_observations(config['room'], args.start, len(states))
    if meta.get('window_cadence_from_tick_requested'):
        stock_cmd += ['--window-cadence-from-tick',str(meta['window_cadence_from_tick_requested']),
                      '--window-cadence-through-tick',str(meta['window_cadence_through_tick_requested'])]
    with (target/'stock-replay-console.log').open('xb') as console:
        checked=subprocess.run(stock_cmd,stdout=console,stderr=subprocess.STDOUT,env=stock_environment(os.environ))
    stock_log=(stock_dest/'stderr.log').read_text(encoding='utf-8',errors='replace')
    assert not any(line.startswith(('QA_ROUTE_', 'QA_WAYPOINT_', 'QA_R101_CONTROL', 'QA_R102_STEER')) for line in stock_log.splitlines())
    result.update(stock_pilot_events=0,stock_command=stock_cmd,stock_returncode=checked.returncode,
        production_inputs_equal=True,controller_disabled_stock=True)
    save(target/'result.json',result)
    assert checked.returncode==0
    print('Stock input/state comparison passed; waypoint outcomes remain gameplay observations.')


if __name__ == "__main__":
    main()
