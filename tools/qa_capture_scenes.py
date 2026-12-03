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


def query_presented_scenes(lines, scenes):
    """Suggest captures from adjacent pre-display samples, never verify pixels.

    Native main logs the published scene before preparing its display bitmap.
    A unit counter increase at the next consecutive tick proves its Present.
    MC presents do not increase this counter. Gaps/jumps/tails prove no serial.
    """
    import json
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
                  else 'unproven')
        results.append(dict(requested_scene=scene, status=status, exact=exact,
                            nearest_before=nearest(scene, True), nearest_after=nearest(scene, False),
                            observations=seen))
    return dict(status='offline-present-evidence', samples=len(rows),
                proven_intervals=len(candidates), gaps=gaps,
                final_unpaired=observations[-1], queries=results,
                scope='Capture planning only. No pixel/capture acceptance or MC-only Present proof; no targets changed.')


def main():
    import argparse
    import hashlib
    import json
    from pathlib import Path
    parser = argparse.ArgumentParser(description='Query actual scene Present candidates in an existing native device log.')
    parser.add_argument('--log', required=True, type=Path)
    parser.add_argument('--scenes', required=True, help='Strictly increasing comma-separated positive scene serials')
    parser.add_argument('--output', type=Path, help='New private JSON result; existing files are never overwritten')
    args = parser.parse_args()
    try:
        if any(not item or not item.isascii() or not item.isdecimal() for item in args.scenes.split(',')):
            raise ValueError('scenes require unsigned ASCII decimal serials')
        payload = args.log.read_bytes()
        result = query_presented_scenes(payload.decode('utf-8').splitlines(),
                                        [int(item) for item in args.scenes.split(',')])
        result.update(log=str(args.log.resolve()), log_sha256=hashlib.sha256(payload).hexdigest())
        text = json.dumps(result, indent=2) + '\n'
        if args.output:
            with args.output.open('x', encoding='utf-8') as stream:
                stream.write(text)
        print(text, end='')
    except (ValueError, KeyError, OSError, UnicodeError) as error:
        parser.exit(2, str(error) + '\n')


if __name__ == '__main__':
    main()
