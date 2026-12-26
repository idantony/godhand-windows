"""QA-only draw omission plan/evidence; no simulated presentation or media readiness."""
import json

def intervals(plan):
    return [tuple(plan)] if type(plan[0]) is int else [tuple(pair) for pair in plan]


def validate_many(values, cap, *, measured, first_tick, capture):
    if not 1 <= len(values) <= 8:
        raise ValueError('require one to eight draw skip intervals')
    pairs = []
    for value in values:
        parts = value.split(':')
        if len(parts) != 2 or any(not part.isascii() or not part.isdecimal() for part in parts):
            raise ValueError('draw intervals require decimal FIRST:END_EXCLUSIVE')
        pair = tuple(map(int, parts))
        validate(pair, cap, measured=measured, first_tick=first_tick, capture=capture)
        if pairs and pair[0] < pairs[-1][1] + 32:
            raise ValueError('sorted disjoint intervals require32 actual drawn ticks between')
        pairs.append(pair)
    return pairs[0] if len(pairs)==1 else tuple(pairs)

def validate(interval, cap, *, measured, first_tick, capture):
    if interval is None:
        return None
    first, end = interval
    if (not measured or first_tick != 1 or not capture or
            not 800 <= first < end <= cap <= 100000 or cap-end < 16):
        raise ValueError('draw skip requires measured full-prefix replay, capture and16 final drawn ticks')
    return first, end


def validate_gameplay_window(interval, states):
    """Check the device's game-state and title-room guards against the CPU trace."""
    if type(interval[0]) is not int:
        for pair in interval:
            validate_gameplay_window(pair, states)
        return
    first, end = interval
    previous = states[first - 1][0] if first - 1 in states else {}
    for tick in range(first, end):
        row = states[tick][0]
        state, room = row.get('state'), row.get('room')
        if (state is not None and state != 4) or room == 0x20:
            raise ValueError(f'draw skip crosses a non-gameplay CPU sample at tick {tick} '
                             f'(room={room}, state={state}, end exclusive={end})')
        # State 4 can hold the same scene during a handoff. The device
        # requires a fresh scene on every omitted tick, including the first.
        if tick > 1 and ('scene' in previous or 'scene' in row):
            before, current = previous.get('scene'), row.get('scene')
            if (type(before) is not int or type(current) is not int or
                    before < 0 or current != before + 1):
                raise ValueError(f'draw skip crosses a scene discontinuity at tick {tick} '
                                 f'({before} -> {current}). Retain this handoff with plan-draw-skip.py')
        previous = row


def _index_native_witnesses(lines, ticks):
    state, native = {}, {}
    for line in lines:
        for tag, target in [('QA_NATIVE_STATE ', state), ('NATIVE_INPUT ', native)]:
            if line.startswith(tag):
                row = json.loads(line[len(tag):])
                if row['tick'] in ticks:
                    if row['tick'] in target:
                        raise ValueError('duplicate nonpublication witness')
                    target[row['tick']] = row
    return state, native


def native_nonpublication(lines, tick):
    """Prove nonpublication from independent host and real Present counters.

    NATIVE_INPUT is after host update and before this tick's display preparation;
    its scene_presents includes the preceding tick's successful Present. Missing
    QA_DRAW_PRESENT is not used to establish this proof.
    """
    return _prove_nonpublication(*_index_native_witnesses(lines,set(range(tick-1,tick+3))),tick)


def _prove_nonpublication(all_state, all_native, tick):
    required = set(range(tick-1,tick+3))
    state = {t:all_state[t] for t in required if t in all_state}
    native = {t:all_native[t] for t in required if t in all_native}
    if set(state) != required or set(native) != required:
        raise ValueError('nonpublication lacks complete independent neighboring traces')
    for t, q in state.items():
        n = native[t]
        if (q['room'] != n['room'] or q['state'] != n['game_state'] or
                q['scene'] != n['scene_serial'] or q['rng'] != n['rng'] or
                q['frontier'] != '00000000' or n['frontier'] != '00000000' or
                q['phase'] != n['host_phase'] or q['xyz'] != n['player']['position_bits'] or
                q['player'] != [n['player']['hp'],n['player']['updates'],
                                n['player']['state_entry'],*n['player']['state']]):
            raise ValueError('independent nonpublication state witnesses disagree')
    a,b,c,d = [native[t] for t in range(tick-1,tick+3)]
    if (len({n['room'] for n in (a,b,c,d)}) != 1 or
            any(n['next_room'] != n['room'] for n in (a,b,c,d)) or
            not a['scene_serial'] == b['scene_serial'] or
            c['scene_serial'] != b['scene_serial']+1 or
            d['scene_serial'] != c['scene_serial']+1 or
            b['player']['updates'] != a['player']['updates'] or
            [b['scene_presents']-a['scene_presents'],c['scene_presents']-b['scene_presents'],
             d['scene_presents']-c['scene_presents']] != [1,0,1]):
        raise ValueError('gap is not an isolated native scene nonpublication')
    return dict(tick=tick,scene=b['scene_serial'],room=b['room'],
                state_before=a['game_state'],state=b['game_state'],
                following_scene=c['scene_serial'],
                actual_present_counters=[n['scene_presents'] for n in (a,b,c,d)],
                evidence='independent host publication serial and successful Present counter')


def verify(lines, interval, cap, presented_count):
    if type(interval[0]) is not int:
        return verify_many(lines, interval, cap, presented_count)
    lines = list(lines)
    first, end = interval
    skipped, presented, totals = [], [], []
    for line in lines:
        for tag, destination in [('QA_DRAW_SKIP ', skipped), ('QA_DRAW_PRESENT ', presented),
                                 ('QA_DRAW_SKIP_END ', totals)]:
            if line.startswith(tag):
                destination.append(json.loads(line[len(tag):]))
    if (len(totals) != 1 or [r['tick'] for r in skipped] != list(range(first,end))
            or not presented or len(presented) != presented_count
            or totals[0] != dict(first=first,end_exclusive=end,skipped=len(skipped),presented=len(presented))):
        raise ValueError('incomplete actual draw-skip/presentation evidence')
    for rows in (skipped,presented):
        if ([r['ordinal'] for r in rows] != list(range(1,len(rows)+1)) or
                any(type(r['tick']) is not int or type(r['scene']) is not int or r['scene'] < 1 for r in rows) or
                any(a['tick'] >= b['tick'] or a['scene'] >= b['scene'] for a,b in zip(rows,rows[1:]))):
            raise ValueError('nonmonotonic draw-skip/presentation evidence')
    if (any(first <= r['tick'] < end or r['tick'] > cap for r in presented)
            or presented[-1]['tick'] != cap or not any(r['tick'] < first for r in presented)
            or not any(r['tick'] >= end for r in presented)):
        raise ValueError('draw skip lacks real prefix/resumed/terminal presentation')
    tail = {r['tick']:r for r in presented if r['tick'] >= end}
    gaps = sorted(set(range(end,cap+1))-set(tail))
    idle = []
    if any(tick-1 not in tail or tick+1 not in tail for tick in gaps):
        raise ValueError('resumed drawn tail has an unbounded or consecutive gap')
    # Parse the independent traces once, regardless of how many isolated gaps.
    indexed = _index_native_witnesses(lines,{t for tick in gaps for t in range(tick-1,tick+3)}) if gaps else None
    for tick in gaps:
        witness = _prove_nonpublication(*indexed,tick)
        if tail[tick-1]['scene'] != witness['scene'] or tail[tick+1]['scene'] != witness['following_scene']:
            raise ValueError('nonpublication does not bridge actual neighboring Present records')
        idle.append(witness)
    before = [r for r in presented if r['tick'] < first][-1]
    after = next(r for r in presented if r['tick'] >= end)
    if any(r['last_presented_scene'] != before['scene'] for r in skipped):
        raise ValueError('skipped frame falsely advanced the presented serial')
    result = dict(first=first,end_exclusive=end,skipped=len(skipped),actually_presented=len(presented),
                last_before=before,first_after=after,terminal=presented[-1],
                acceptance='Experimental omission only; full input/media and tail pixels need independent comparison')
    if idle:
        result['native_nonpublication'] = idle
    return result


def verify_many(lines, plan, cap, presented_count):
    """Audit omissions against independent successful-Present counters, including transitions."""
    if not 2 <= len(plan) <= 8:
        raise ValueError('multiple-interval receipt requires two to eight intervals')
    validate_many([f'{first}:{end}' for first,end in plan],cap,
                  measured=True,first_tick=1,capture=True)
    lines = list(lines)
    skipped, actual, totals, native = [], [], [], {}
    for line in lines:
        for tag, target in [('QA_DRAW_SKIP ', skipped), ('QA_DRAW_PRESENT ', actual),
                            ('QA_DRAW_SKIP_END ', totals)]:
            if line.startswith(tag):
                target.append(json.loads(line[len(tag):]))
        if line.startswith('NATIVE_INPUT '):
            row = json.loads(line[len('NATIVE_INPUT '):])
            if row['tick'] in native:
                raise ValueError('duplicate native Present counter witness')
            native[row['tick']] = row
    expected = [tick for first,end in plan for tick in range(first,end)]
    if (len(totals) != 1 or totals[0] != dict(intervals=[list(p) for p in plan],
            skipped=len(expected),presented=presented_count) or
            [r['tick'] for r in skipped] != expected or len(actual) != presented_count or
            not actual or actual[-1]['tick'] != cap):
        raise ValueError('incomplete multiple-interval omission/presentation evidence')
    for rows in (skipped,actual):
        if ([r['ordinal'] for r in rows] != list(range(1,len(rows)+1)) or
                any(a['tick'] >= b['tick'] or a['scene'] >= b['scene'] for a,b in zip(rows,rows[1:]))):
            raise ValueError('nonmonotonic multiple-interval evidence')
    by_tick = {r['tick']:r for r in actual}
    if any(tick in by_tick for tick in expected):
        raise ValueError('actual Present inside omitted interval')
    details = []
    for first,end in plan:
        before = next((r for r in reversed(actual) if r['tick'] < first),None)
        after = next((r for r in actual if r['tick'] >= end),None)
        if not before or not after or any(r['last_presented_scene'] != before['scene']
                for r in skipped if first <= r['tick'] < end):
            raise ValueError('interval lacks actual boundaries or changed retained pixels')
        details.append(dict(first=first,end_exclusive=end,last_before=before,first_after=after))
    # Host records precede this tick's display. The following record contains
    # the independently incremented successful Present count, even in state3.
    for tick in range(plan[0][0],cap):
        a,b = native.get(tick),native.get(tick+1)
        if not a or not b or b['scene_presents']-a['scene_presents'] != int(tick in by_tick):
            raise ValueError('actual Present counter disagrees with QA records')
        if tick in by_tick and a['scene_serial'] != by_tick[tick]['scene']:
            raise ValueError('actual Present has wrong published scene')
    if native.get(cap,{}).get('scene_presents') != presented_count-1:
        raise ValueError('terminal Present counter is incomplete')
    return dict(intervals=details,skipped=len(expected),actually_presented=presented_count,
                last_before=details[0]['last_before'],first_after=details[-1]['first_after'],
                terminal=actual[-1],acceptance='Experimental omissions; full CPU input/state and actual tail captures independently checked')


def verify_captures(lines, draw, serials, *, requested_scenes=None):
    """Match captured scene serials to actual resumed Present records, never infer ticks."""
    if requested_scenes is not None:
        import importlib.util
        from pathlib import Path
        spec=importlib.util.spec_from_file_location('draw_capture_scenes',Path(__file__).with_name('qa_capture_scenes.py'))
        module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)
        if serials != module.validate(requested_scenes):
            raise ValueError('captured tail differs from requested sparse scenes')
    if (not serials or any(type(s) is not int or s <= 0 for s in serials)
            or any((b <= a if requested_scenes is not None else b != a+1) for a,b in zip(serials,serials[1:]))):
        raise ValueError('tail replay needs consecutive captured scene serials')
    actual = [json.loads(line.split(' ',1)[1]) for line in lines if line.startswith('QA_DRAW_PRESENT ')]
    first = draw['first_after']
    if first not in actual:
        raise ValueError('resumed Present boundary is absent')
    resumed = {row['scene']: row for row in actual[actual.index(first):]}
    if any(serial not in resumed for serial in serials):
        raise ValueError('capture is not an actual resumed tail presentation')
    if 'intervals' in draw:
        warm = [row for row in actual if first['tick'] <= row['tick'] < resumed[serials[0]]['tick']]
        if len(warm) < 12:
            raise ValueError('multiple-interval capture requires12 prior actual resumed Presents')
    return [resumed[serial] for serial in serials]
