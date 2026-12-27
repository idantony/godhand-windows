"""Offline proof of a native --qa-load of one original clear-card slot.
Reads unsigned local plan/result/log evidence; never launches a process or reads
ISO/audio assets. This proves a synthetic-input cold reload, not ordinary play.
"""
import argparse
import gzip
import hashlib
import importlib.util
import json
from pathlib import Path
import re
import sys
sys.dont_write_bytecode = True


def require(condition, message):
    if not condition:
        raise ValueError(message)


def read(path):
    def unique(pairs):
        value = {}
        for key, item in pairs:
            require(key not in value, 'duplicate JSON key')
            value[key] = item
        return value
    return json.loads(path.read_bytes(), object_pairs_hook=unique,
                      parse_constant=lambda _: (_ for _ in ()).throw(ValueError('nonfinite JSON')))


def sha(path):
    digest = hashlib.sha256()
    with path.open('rb') as stream:
        for block in iter(lambda: stream.read(1048576), b''):
            digest.update(block)
    return digest.hexdigest()


def card_tools():
    directory = Path(__file__).resolve().parent
    if str(directory) not in sys.path:
        sys.path.insert(0, str(directory))
    spec = importlib.util.spec_from_file_location('clear_card_existing', directory/'check-ordinary-save-reload.py')
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def command_options(command):
    require(isinstance(command, list) and command and all(isinstance(x, str) and x for x in command), 'invalid command')
    valued = {'--iso', '--ffmpeg', '--profile', '--max-ticks'}
    switches = {'--hidden', '--muted', '--qa-load', '--trace-native-input'}
    options = {}
    index = 1
    while index < len(command):
        flag = command[index]
        require(flag in valued | switches and flag not in options, 'non-whitelisted or duplicate command option')
        if flag in valued:
            require(index+1 < len(command) and not command[index+1].startswith('--'), 'missing command value')
            options[flag] = command[index+1]
            index += 2
        else:
            options[flag] = True
            index += 1
    require(set(options) == valued | switches, 'missing required cold-load command option')
    require(re.fullmatch('[1-9][0-9]*', options['--max-ticks']) is not None, 'invalid tick cap')
    return options


def verify(case, source_profile, minimum_frames=30):
    case, source_profile = Path(case).resolve(), Path(source_profile).resolve()
    require(type(minimum_frames) is int and minimum_frames >= 2, 'minimum_frames must be at least two')
    plan, result = read(case/'plan.json'), read(case/'result.json')
    options = command_options(plan.get('command'))
    require(result.get('code') == 3 and result.get('same') is True, 'run did not finish unchanged at cap')
    require(result.get('reason') in (None, ''), 'run ended with a failure reason')
    environment = plan.get('environment', {})
    require(isinstance(environment, dict), 'invalid environment')
    require(all(not v or k == 'GODHAND_TEST_VOLUME_PERCENT' for k,v in environment.items()), 'unproven environment override')
    profile = Path(options['--profile']).resolve()
    require(profile == (case/'profile').resolve(), 'profile is not the isolated case profile')
    require(source_profile != profile, 'source and reload profiles must be independent')
    slot = plan.get('slot')
    require(type(slot) is int and 0 <= slot < 20, 'invalid original slot index')
    executable = Path(plan['command'][0])
    require(sha(executable) == plan.get('exe'), 'executable hash mismatch')
    tools = card_tools()
    manifest = tools.disk_manifest(profile, tools.proof.Inputs())
    source = tools.disk_manifest(source_profile, tools.proof.Inputs())
    folder = 'BASLUS-21503GODHD%03d' % slot
    record = folder+'/'+folder
    group = {k:v for k,v in source.items() if k.startswith(folder+'/')}
    tools.check_created_slot({'before': {}, 'after': group}, record, list(group))
    require(manifest == group, 'reload must contain only the unchanged source slot and its two icons')
    expected_inputs = {Path(k).name:v for k,v in group.items()}
    require(plan.get('inputs') == expected_inputs, 'plan input hashes differ from original slot')
    info = tools.record_info((profile/record).read_bytes())
    source_info = tools.record_info((source_profile/record).read_bytes())
    require(info == source_info and info['mode'] == 1 and info['source_room'] == 0x22 and
            info['header_room'] == info['target_room'] == 0x100, 'not an original R022-to-R100 clear card')
    require(all((profile/folder/n).stat().st_size > 0 for n in ('icon.sys','godh0.ico')), 'empty card icons')
    log = case/'stderr.full.log.gz'
    require(log.is_file(), 'missing full gzip log')
    phases, visits = [], []
    first = previous = last = first_game = last_game = None
    title_load_seen = False
    load_start = selected = complete = None
    game_frames = 0
    digest = hashlib.sha256()
    forbidden = ('PRIVATE_SIDE_', 'PRIVATE_R200_', 'LAB_JOIN', 'LAB_TARGET', 'LAB_AUTO',
                 'LAB_LOCAL', 'LAB_FACTORY_BOSS_CLEAR', 'LAB_ALL_CLEAR', 'QA_R200_APPLIED')
    with gzip.open(log, 'rb') as stream:
        for raw in stream:
            require(len(raw) <= 1048576 and raw.endswith(b'\n'), 'oversized or incomplete log line')
            digest.update(raw)
            text = raw.decode('utf-8')
            require(not text.startswith(forbidden), 'side-load or gameplay-assistance log evidence')
            if not text.startswith('NATIVE_INPUT '):
                continue
            row = json.loads(text.partition(' ')[2])
            require(type(row.get('tick')) is int and row['tick'] > 0, 'invalid native tick')
            require(all(type(row.get(k)) is int for k in ('tick','room','next_room','game_state','host_phase','scene_serial','scene_presents')), 'invalid native integer fields')
            require(row.get('host_phase') == 0 and row.get('frontier') == '00000000', 'host/frontier failure')
            require(row.get('input', {}).get('synthetic') is True, 'missing declared synthetic-input evidence')
            require(row['room'] in (0x20,0x100), 'unexpected intermediate room')
            if previous:
                require(row['tick'] == previous['tick']+1, 'native tick gap or duplicate')
                require(row['scene_serial'] >= previous['scene_serial'] and
                        row['scene_presents'] >= previous['scene_presents'], 'scene sequence regressed')
            else:
                first = row
                require(row['tick'] == 1 and row['room'] == 0x20 and row['game_state'] == 0 and
                        row['title']['live'] == 0 and row['card']['load_mode'] == row['card']['load_phase'] == 0, 'not a cold startup')
            if not visits or visits[-1]['room'] != row['room']:
                visits.append({'tick': row['tick'], 'room': row['room']})
            card = row['card']
            require(all(type(card.get(k)) is int for k in ('load_mode','load_phase','present_mask')), 'invalid card integer fields')
            if load_start is None and row['room'] == 0x20 and row['game_state'] == 4 and row['title']['live'] == 1 and row['title']['mode'] == 3 and row['title']['phase'] == 2:
                title_load_seen = True
            if card['load_mode']:
                require(title_load_seen and card['load_mode'] == 1 and card['load_phase'] in range(1,6), 'invalid title load origin/phase')
                if load_start is None:
                    load_start = row['tick']
                if not phases or phases[-1] != card['load_phase']:
                    phases.append(card['load_phase'])
                require(card['present_mask'] in (0,1<<slot), 'another slot is present')
                if card['load_phase'] >= 3:
                    require(row['next_room'] == 0x100 and card['present_mask'] == 1<<slot, 'selected a different destination/slot')
                    if selected is None:
                        selected = row['tick']
                if card['load_phase'] == 5 and complete is None:
                    complete = row['tick']
            elif load_start is not None:
                raise ValueError('load state was reset')
            if row['room'] == 0x100:
                require(complete is not None and complete < row['tick'] and row['title']['live'] == 0, 'target entered before completed load')
                if row['game_state'] == 4 and row['player']['ready'] and row['player']['hp'] > 0:
                    require(card['load_mode'] == 1 and card['load_phase'] == 5, 'gameplay lost completed load evidence')
                    first_game = first_game or row
                    last_game = row
                    game_frames += 1
            if first_game is not None:
                require(row['room'] == 0x100 and row['game_state'] == 4 and row['player']['ready'] and row['player']['hp'] > 0, 'gameplay did not remain live')
            previous = last = row
    require(digest.hexdigest() == result.get('log'), 'full stderr digest mismatch')
    require(phases == [1,2,3,4,5], 'missing ordered load phases1 through5')
    require([x['room'] for x in visits] == [0x20,0x100], 'not a direct title-to-R100 load')
    require(last is not None and last['tick'] == int(options['--max-ticks']), 'native trace does not reach cap')
    require(first_game is not None and game_frames >= minimum_frames and last_game == last and
            last_game['scene_serial'] > first_game['scene_serial'] and
            last_game['scene_presents'] > first_game['scene_presents'], 'insufficient real gameplay/sequence advancement')
    summaries = []
    for line in (case/'stdout.log').read_bytes().splitlines():
        if line.startswith(b'{'):
            row = json.loads(line)
            if 'ticks' in row:
                summaries.append(row)
    require(len(summaries) == 1, 'missing or ambiguous final native summary')
    final = summaries[0]
    require(final.get('ticks') == last['tick'] and final.get('host_phase') == final.get('host_error') == final.get('subsystem_error') == 0 and
            final.get('frontier') == '00000000' and final.get('game_state') == 4 and final.get('room') == final.get('next_room') == '0100' and
            final.get('mc_load_mode') == 1 and final.get('mc_load_phase') == 5 and final.get('exit_code') == 3 and
            final.get('hidden') is True and final.get('muted') is True and final.get('prefix_mode') is False,
            'final process summary contradicts successful native cold reload')
    require(all(final.get(k) == 0 for k in ('renderer_error','world_gpu_error','effect_post_error','window_error')) and
            final.get('world_frontier') == '00000000' and final.get('renderer_frontier') == '00000000', 'render/packet consumer failure')
    require(tools.disk_manifest(profile, tools.proof.Inputs()) == manifest and
            tools.disk_manifest(source_profile, tools.proof.Inputs()) == source, 'card changed while auditing')
    return {'status':'verified-clear-card-cold-reload','scope':'unsigned local synthetic-input native reload; no ordinary-play or screenshot claim',
            'slot':slot,'card':info,'record_sha256':manifest[record], 'exe_sha256':plan['exe'], 'stderr_sha256':digest.hexdigest(),
            'ticks':last['tick'],'load_start':load_start,'selected':selected,'completed':complete,'load_phases':phases,
            'visits':visits,'gameplay_frames':game_frames,'gameplay_first_tick':first_game['tick'],
            'scene_serial_delta':last_game['scene_serial']-first_game['scene_serial'],
            'scene_presents_delta':last_game['scene_presents']-first_game['scene_presents'],'profile_unchanged':True}


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('case',type=Path)
    parser.add_argument('--source-profile',required=True,type=Path)
    parser.add_argument('--minimum-frames',type=int,default=30)
    args = parser.parse_args(argv)
    try:
        result = verify(args.case,args.source_profile,args.minimum_frames)
    except Exception as exc:
        message = str(exc).replace(str(args.case.resolve()),'<case>').replace(str(args.source_profile.resolve()),'<source-profile>')
        result = {'status':'rejected','errors':[message]}
    print(json.dumps(result,separators=(',',':')))
    return 0 if result['status']=='verified-clear-card-cold-reload' else 1


if __name__ == '__main__':
    sys.exit(main())
