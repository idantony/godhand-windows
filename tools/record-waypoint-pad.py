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
spec=importlib.util.spec_from_file_location('waypoint_build_identity',case/'verify-build-source.py')
identity=importlib.util.module_from_spec(spec);spec.loader.exec_module(identity)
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
            and 'CONTROLLER' not in k.upper() and not k.startswith('GODHAND_QA_R101_')}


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


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output', type=Path)
    parser.add_argument('--reference', type=Path, required=True)
    parser.add_argument('--receipt', type=Path, required=True)
    parser.add_argument('--config', type=Path, required=True)
    parser.add_argument('--stock-receipt', type=Path, required=True)
    args = parser.parse_args()
    config = json.loads(args.config.read_bytes())
    assert set(config) <= {'from', 'cap', 'room', 'points', 'radius'}
    args.start, args.cap = config['from'], config['cap']
    assert type(args.start) is int and type(args.cap) is int and 0 < args.start < args.cap <= 100000
    assert type(config['room']) is int and 0 <= config['room'] <= 65535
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
    meta = json.loads((ref/'launch.json').read_bytes())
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
        GODHAND_QA_GAME_OVER_TRACE='1', GODHAND_QA_WAYPOINT_FROM=str(args.start), GODHAND_QA_WAYPOINT_ROOM=str(config['room']),
        GODHAND_QA_WAYPOINTS=';'.join(','.join(map(str,p)) for p in points), GODHAND_QA_WAYPOINT_RADIUS=str(radius),
        GODHAND_QA_MOVIE0_POLL_SCHEDULE=meta['movie_poll_schedule'],
        GODHAND_QA_SOUND_EXIT_TAPE=meta['sound_exit_schedule'], GODHAND_QA_SOUND_EXIT_EXTEND='1')
    if meta.get('window_cadence_from_tick_requested'):
        env['GODHAND_QA_CPU_WINDOW_CADENCE_FROM_TICK']=str(meta['window_cadence_from_tick_requested'])
        env['GODHAND_QA_CPU_WINDOW_CADENCE_THROUGH_TICK']=str(meta['window_cadence_through_tick_requested'])
    cmd = [str(exe), *meta['argv'][1:3], str(target/'profile'), str(args.cap), '--raw-r200-tape',
           str(seedfile), '--observe-enemies',str(args.start),str(args.cap)]
    save(target/'generation.json', dict(argv=cmd, receipt=str(receipt_file), card_before=meta['card_before'],
        seed_sha256=digest(seedfile), reference=str(ref), reference_tape=str(tape),
        environment={k:v for k,v in env.items() if k.startswith('GODHAND_')},
        config=config, config_sha256=digest(args.config), stock_receipt=str(args.stock_receipt.resolve()),
        stock_exe_sha256=digest(stock), same_source_inputs=True, generator_target="startup-waypoint-qa", stock_target="startup-cpu-qa",
        recorder_sha256=digest(Path(__file__))))
    stderr = target/'stderr.log'
    with stderr.open('xb') as err, (target/'stdout.log').open('xb') as out:
        run = subprocess.run(cmd, cwd=case, env=env, stdout=out, stderr=err,
                             creationflags=subprocess.CREATE_NO_WINDOW, timeout=420)
    assert run.returncode in (0,3,4) and cards(target/'profile')==cards(ref/'profile')==meta['card_before']
    applied = [tuple(map(int,row.split())) for row in tagged(stderr,'QA_R200_APPLIED')]
    reference = [tuple(map(int,row.split())) for row in tagged(ref/'stderr.log','QA_R200_APPLIED')]
    states = list(map(json.loads,tagged(stderr,'QA_NATIVE_STATE')))
    old_states = list(map(json.loads,tagged(ref/'stderr.log','QA_NATIVE_STATE')))
    assert len(applied)==len(states)>=args.start and applied[:args.start]==reference[:args.start]
    assert all(len(row)==9 and row[0]==i and states[i]['tick']==i+1 for i,row in enumerate(applied))
    assert states[:args.start]==old_states[:args.start]
    waits = list(map(json.loads,tagged(stderr,'QA_SOUND_EXIT_WAIT')))
    assert len(waits)==meta['sound_exit_polls'] and waits==list(map(json.loads,tagged(ref/'stderr.log','QA_SOUND_EXIT_WAIT')))
    export = target/'actual.pad'
    export.write_text(''.join(' '.join(map(str,row))+'\n' for row in applied),encoding='ascii')
    export_cmd = cmd.copy()
    export_cmd[6] = str(export)
    export_cmd[4] = str(len(states))
    end_wait = list(map(json.loads, tagged(stderr, 'QA_SOUND_EXIT_TAPE_END')))
    assert len(end_wait)==1 and end_wait[0]['extend']==1 and end_wait[0]['matched']==len(waits)
    save(target/'launch.json', {**{k:meta[k] for k in ('card_before','movie_poll_schedule',
        'movie_poll_schedule_sha256','sound_exit_schedule','sound_exit_schedule_sha256')},
        'argv':export_cmd,'tape_sha256':digest(export),'exe_sha256':digest(exe),
        'sound_exit_extend':True,'sound_exit_polls':len(waits),
        **{k:meta[k] for k in ('window_cadence_from_tick_requested','window_cadence_through_tick_requested') if k in meta},
        'semantics':'Exported physical input for stock CPU replay. Actual generation command is in generation.json.'})
    milestones = list(map(json.loads,tagged(stderr,'QA_WAYPOINT_REACHED')))
    completed = list(map(json.loads,tagged(stderr,'QA_WAYPOINT_COMPLETE')))
    if run.returncode==0:
        assert len(milestones)==len(points) and len(completed)==1 and completed[0]==dict(tick=states[-1]['tick'],points=len(points))
    result = dict(samples=len(states), prespecified_prefix=args.start, terminal=states[-1],
        first_input_change=next((i+1 for i,(a,b) in enumerate(zip(applied,reference)) if a!=b),None),
        first_player_zero=next((s['tick'] for s in states[args.start:] if s['room']==257 and s['player'][0]==0),None),
        waypoint_events=milestones, controller_complete=bool(completed), wait_count=len(waits), exit=run.returncode, card_after=cards(target/'profile'))
    save(target/'result.json', result)
    print(len(states),states[-1]['frontier'],states[-1]['player'][0],[(r['tick'],r['index']) for r in milestones])

    # The existing strict replay validates every raw sample and recorded state, with
    # the controller absent from the stock EXE. It also verifies card and wait tapes.
    stock_dest=target.with_name(target.name+'-stock-replay')
    stock_cmd=[sys.executable,'-B',str(case/'replay-startup-cpu-case.py'),
        '--reference',str(target),'--receipt',str(args.stock_receipt.resolve()),
        '--destination',str(stock_dest),'--from-tick','1','--through-tick',str(len(states)),
        '--match-movie-polls']
    if meta.get('window_cadence_from_tick_requested'):
        stock_cmd += ['--window-cadence-from-tick',str(meta['window_cadence_from_tick_requested']),
                      '--window-cadence-through-tick',str(meta['window_cadence_through_tick_requested'])]
    with (target/'stock-replay-console.log').open('xb') as console:
        checked=subprocess.run(stock_cmd,stdout=console,stderr=subprocess.STDOUT,env=stock_environment(os.environ))
    stock_log=(stock_dest/'stderr.log').read_text(encoding='utf-8',errors='replace')
    assert not any(line.startswith(('QA_WAYPOINT_', 'QA_R101_CONTROL', 'QA_R102_STEER')) for line in stock_log.splitlines())
    result.update(stock_pilot_events=0,stock_command=stock_cmd,stock_returncode=checked.returncode,
        production_inputs_equal=True,controller_disabled_stock=True)
    save(target/'result.json',result)
    assert checked.returncode==0
    print('Stock input/state comparison passed; waypoint outcomes remain gameplay observations.')


if __name__ == "__main__":
    main()
