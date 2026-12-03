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
