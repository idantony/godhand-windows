"""Explicit sparse published-scene capture plans; no inferred or sorted targets."""
MAX_CAPTURES = 120

def validate(scenes):
    if scenes is None:
        return None
    if (not isinstance(scenes,list) or not 1 <= len(scenes) <= MAX_CAPTURES or
            any(type(s) is not int or not 0 < s <= 2**64-1 for s in scenes) or
            any(b <= a for a,b in zip(scenes,scenes[1:]))):
        raise ValueError('capture scenes require1..120 strictly increasing positive uint64 scene serials')
    return list(scenes)

def presented(proof):
    observed = proof['captured_presentations']
    sparse = validate(proof.get('capture_scenes'))
    if sparse is not None:
        if observed != sparse:
            raise ValueError('actual presented captures differ from explicit sparse plan')
        return sparse
    if (not isinstance(observed,list) or not observed or
            any(type(s) is not int or s<=0 or s!=observed[0]+i for i,s in enumerate(observed))):
        raise ValueError('no consecutive presented device captures')
    return observed


def verify_evidence(lines, scenes):
    """Require the original read/world/dimension/real-Present protocol for each target."""
    import json
    import re
    expected = validate(scenes)
    world, sizes, actual = [], [], []
    for line in lines:
        if line.startswith('QA_WORLD_CAPTURE '):
            if len(world) != len(actual):
                raise ValueError('sparse capture overlaps an unpresented capture')
            world.append(json.loads(line.split(' ',1)[1]))
        elif line.startswith('QA scene capture:'):
            match=re.fullmatch(r'QA scene capture: frame(\d+), (\d+)x(\d+) rawRGBA',line.rstrip())
            if match is None:
                raise ValueError('malformed sparse capture dimensions')
            row=tuple(map(int,match.groups()))
            if len(world)!=len(sizes)+1 or world[-1]['scene_serial']!=row[0]:
                raise ValueError('sparse world capture must precede dimensions')
            sizes.append(row)
        elif line.startswith('QA_CAPTURE_PRESENTED '):
            match=re.fullmatch(r'QA_CAPTURE_PRESENTED (\d+)',line.rstrip())
            if match is None:
                raise ValueError('malformed sparse actual presentation')
            scene=int(match[1])
            if len(sizes)!=len(actual)+1 or sizes[-1][0]!=scene:
                raise ValueError('sparse capture was not read before actual Present')
            actual.append(scene)
    if (actual!=expected or sizes!=[(s,512,448) for s in expected] or
            [r['scene_serial'] for r in world]!=expected or
            any(r['world_bytes']!=512*448*4 or r['presentation_tracking'] is not True for r in world)):
        raise ValueError('sparse capture evidence differs from requested actual scenes')
    return actual


def _world_present_proofs(lines, rows):
    """Associate explicit successful Presents with their own pre-display sample."""
    import json
    import re
    by_line = {row['line']: row for row in rows}
    by_tick = {row['tick']: row for row in rows}
    proofs = {}
    current, pending = None, None

    def uint(row, key):
        value = row.get(key)
        if type(value) is not int or not 0 <= value <= 2**64-1:
            raise ValueError('world Present proof requires uint64 ' + key)
        return value

    def add(sample, serial, size, number, source, count=None):
        if sample is None or sample['scene_serial'] != serial or not serial:
            raise ValueError('world Present proof differs from its native sample')
        following = by_tick.get(sample['tick'] + 1)
        if count is not None and count != sample['scene_presents'] + 1:
            raise ValueError('world Present count does not follow its pre-display sample')
        if following is not None:
            if following['scene_presents'] != sample['scene_presents'] + 1:
                raise ValueError('explicit world Present contradicts the next scene counter')
            count = following['scene_presents']
        old = proofs.get(sample['tick'])
        if old and old['world_bytes'] != size:
            raise ValueError('conflicting world layer size for the same Present')
        proof = dict(world_bytes=size, world_status='present' if size == 512*448*4 else
                     'empty' if not size else 'unsupported-size',
                     evidence=source, evidence_line=number, presents_after=count)
        if not old or source == 'qa-scene-present-world':
            proofs[sample['tick']] = proof

    for number, line in enumerate(lines, 1):
        if number in by_line:
            current = by_line[number]
        elif line.startswith('QA_SCENE_PRESENT_WORLD '):
            row = json.loads(line.split(' ', 1)[1])
            tick, serial, count, size = [uint(row, key) for key in
                                        ('tick', 'scene_serial', 'scene_presents', 'world_bytes')]
            if current is None or tick != current['tick']:
                raise ValueError('world Present tick differs from the native sample')
            add(current, serial, size, number, 'qa-scene-present-world', count)
        elif line.startswith('QA_WORLD_CAPTURE '):
            row = json.loads(line.split(' ', 1)[1])
            serial, size = uint(row, 'scene_serial'), uint(row, 'world_bytes')
            pending = (current, serial, size, number) if row.get('presentation_tracking') is True else None
        elif line.startswith('QA_CAPTURE_PRESENTED '):
            match = re.fullmatch(r'QA_CAPTURE_PRESENTED (\d+)', line.rstrip())
            if match is None:
                raise ValueError('malformed actual captured Present')
            if pending and pending[1] == int(match[1]) and pending[0] is current:
                sample, serial, size, capture_line = pending
                add(sample, serial, size, number, 'legacy-world-capture-presented')
                proofs[sample['tick']]['capture_line'] = capture_line
            pending = None
    return proofs


def query_presented_scenes(lines, scenes, *, require_world=False):
    """Suggest captures from adjacent pre-display samples, never verify pixels.

    Native main logs the published scene before preparing its display bitmap.
    A unit counter increase at the next consecutive tick proves its Present.
    MC presents do not increase this counter. Gaps/jumps/tails prove no serial.
    """
    import json
    lines = list(lines)
    targets = validate(scenes)
    if targets is None:
        raise ValueError('query requires explicit scene serials')
    rows = []
    for number, line in enumerate(lines, 1):
        if not line.startswith('NATIVE_INPUT '):
            continue
        row = json.loads(line.split(' ', 1)[1])
        for key in ('tick', 'scene_serial', 'scene_presents'):
            if type(row.get(key)) is not int or not 0 <= row[key] <= 2**64-1:
                raise ValueError('native input requires uint64 ' + key)
        if not row['tick']:
            raise ValueError('native input tick must be positive')
        if rows and row['tick'] <= rows[-1]['tick']:
            raise ValueError('native input ticks must increase without duplicates')
        if rows and row['scene_presents'] < rows[-1]['scene_presents']:
            raise ValueError('scene counter decreased; query separate counter epochs')
        rows.append(dict(row, line=number))
    if not rows:
        raise ValueError('no NATIVE_INPUT presentation samples')
    observations, candidates, gaps = [], [], []
    for index, row in enumerate(rows):
        item = dict(tick=row['tick'], serial=row['scene_serial'],
                    presents_before=row['scene_presents'], line=row['line'])
        if index + 1 == len(rows):
            item.update(status='unproven', reason='end-of-log-no-next-sample')
        else:
            following = rows[index + 1]
            item.update(next_tick=following['tick'], presents_after=following['scene_presents'])
            delta = following['scene_presents'] - row['scene_presents']
            if following['tick'] != row['tick'] + 1:
                item.update(status='unproven', reason='tick-gap')
                gaps.append(dict(after_tick=row['tick'], before_tick=following['tick']))
            elif delta == 1 and row['scene_serial']:
                item.update(status='proven-scene-present', reason='adjacent-unit-counter-increase')
                candidates.append(item)
            elif delta == 0:
                item.update(status='no-scene-present-observed', reason='adjacent-counter-unchanged')
            else:
                item.update(status='unproven', reason='counter-jump' if delta > 1 else 'no-scene-serial')
        card = row.get('card')
        if isinstance(card, dict) and card.get('phase', 0):
            item['card_phase'] = card['phase']
            item['mc_only_present'] = 'not-proven-by-scene-counter'
        observations.append(item)

    if require_world:
        proofs = _world_present_proofs(lines, rows)
        candidates = []
        for item in observations:
            proof = proofs.get(item['tick'])
            item['scene_present_status'] = item['status']
            if proof is None:
                item['world_status'] = 'unknown'
                if item['status'] == 'proven-scene-present':
                    item.update(status='world-layer-unproven', reason='missing-world-present-evidence')
                continue
            item.update(proof)
            if proof['world_status'] == 'present':
                item.update(status='proven-scene-present', reason='explicit-present-with-world-layer')
                candidates.append(item)
            else:
                item.update(status='world-layer-unproven', reason='world-layer-' + proof['world_status'])

    def nearest(target, before):
        possible = [c for c in candidates if (c['serial'] < target if before else c['serial'] > target)]
        if not possible:
            return []
        serial = (max if before else min)(c['serial'] for c in possible)
        return [c for c in possible if c['serial'] == serial]

    results = []
    for scene in targets:
        exact = [c for c in candidates if c['serial'] == scene]
        seen = [o for o in observations if o['serial'] == scene]
        status = ('proven-scene-present' if exact else 'scene-not-observed' if not seen else
                  'no-scene-present-observed' if all(o['status'] == 'no-scene-present-observed' for o in seen)
                  else 'world-layer-unproven' if require_world and any(o['status'] == 'world-layer-unproven' for o in seen)
                  else 'unproven')
        results.append(dict(requested_scene=scene, status=status, exact=exact,
                            nearest_before=nearest(scene, True), nearest_after=nearest(scene, False),
                            observations=seen))
    return dict(status='offline-present-evidence', **({'require_world': True} if require_world else {}), samples=len(rows),
                proven_intervals=len(candidates), gaps=gaps,
                final_unpaired=observations[-1], queries=results,
                scope='Capture planning only. No pixel/capture acceptance or MC-only Present proof; no targets changed.')


def query_gameplay_candidates(lines, scenes):
    """Screen proposed captures against CPU state. Only a device log proves a world frame."""
    import json
    targets = validate(scenes)
    if targets is None:
        raise ValueError('CPU query requires scene serials')
    hits = {n: [] for n in targets}
    last = 0
    for line in lines:
        if not line.startswith('QA_NATIVE_STATE '):
            continue
        row = json.loads(line.partition(' ')[2])
        tick, serial = row['tick'], row['scene']
        if (type(tick) is not int or tick <= last or type(serial) is not int
                or not 0 <= serial <= 2**64 - 1):
            raise ValueError('invalid CPU tick or scene serial')
        last = tick
        if serial not in hits:
            continue
        player = row['player']
        if (not isinstance(player, list) or len(player) < 2
                or any(type(n) is not int for n in (*player[:2], row['state'], row['phase'], row['room']))):
            raise ValueError('invalid gameplay sample')
        hits[serial].append(dict(tick=tick, room=row['room'], phase=row['phase'],
                                 state=row['state'], hp=player[0], move=player[1]))
    if not last:
        raise ValueError('no QA_NATIVE_STATE samples')
    candidates, rejected = [], []
    for serial, rows in hits.items():
        if len(rows) != 1:
            reason = 'repeated' if rows else 'missing'
        elif rows[0]['phase'] or rows[0]['state'] != 4 or rows[0]['hp'] <= 0:
            reason = 'outside live gameplay'
        else:
            candidates.append(serial)
            continue
        rejected.append(dict(scene=serial, reason=reason, samples=rows))
    return dict(scope='CPU candidates only, world layer unverified', requested=targets,
                candidates=candidates, rejected=rejected)


def main():
    import argparse
    import hashlib
    import json
    from pathlib import Path
    parser = argparse.ArgumentParser(description='Query actual scene Present candidates in an existing native device log.')
    parser.add_argument('--log', required=True, type=Path)
    parser.add_argument('--scenes', required=True, help='Strictly increasing comma-separated positive scene serials')
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument('--cpu-gameplay', action='store_true',
                      help='Screen gameplay targets using a QA_NATIVE_STATE log before launching the device')
    mode.add_argument('--require-world', action='store_true', help='Only suggest scenes with explicit matching pre-UI world-layer Present evidence')
    parser.add_argument('--output', type=Path, help='New private JSON result; existing files are never overwritten')
    args = parser.parse_args()
    try:
        if any(not item or not item.isascii() or not item.isdecimal() for item in args.scenes.split(',')):
            raise ValueError('scenes require unsigned ASCII decimal serials')
        scenes = [int(item) for item in args.scenes.split(',')]
        digest = hashlib.sha256()

        def source(lines):
            for line in lines:
                digest.update(line)
                if not args.cpu_gameplay or line.startswith(b'QA_NATIVE_STATE '):
                    yield line.decode('utf-8').rstrip('\r\n')

        with args.log.open('rb') as stream:
            if args.cpu_gameplay:
                result = query_gameplay_candidates(source(stream), scenes)
            else:
                result = query_presented_scenes(source(stream), scenes, require_world=args.require_world)
        result.update(log=str(args.log.resolve()), log_sha256=digest.hexdigest())
        text = json.dumps(result, indent=2) + '\n'
        if args.output:
            with args.output.open('x', encoding='utf-8') as stream:
                stream.write(text)
        print(text, end='')
    except (ValueError, KeyError, OSError, UnicodeError) as error:
        parser.exit(2, str(error) + '\n')


if __name__ == '__main__':
    main()
