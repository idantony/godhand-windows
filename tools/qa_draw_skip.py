"""QA-only draw omission plan/evidence; no simulated presentation or media readiness."""
import json

def validate(interval, cap, *, measured, first_tick, capture):
    if interval is None:
        return None
    first, end = interval
    if (not measured or first_tick != 1 or not capture or
            not 800 <= first < end <= cap <= 100000 or cap-end < 16):
        raise ValueError('draw skip requires measured full-prefix replay, capture and16 final drawn ticks')
    return first, end


def verify(lines, interval, cap, presented_count):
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
    if [r['tick'] for r in presented if r['tick'] >= end] != list(range(end,cap+1)):
        raise ValueError('resumed drawn tail is incomplete')
    before = [r for r in presented if r['tick'] < first][-1]
    after = next(r for r in presented if r['tick'] >= end)
    if any(r['last_presented_scene'] != before['scene'] for r in skipped):
        raise ValueError('skipped frame falsely advanced the presented serial')
    return dict(first=first,end_exclusive=end,skipped=len(skipped),actually_presented=len(presented),
                last_before=before,first_after=after,terminal=presented[-1],
                acceptance='Experimental omission only; full input/media and tail pixels need independent comparison')
