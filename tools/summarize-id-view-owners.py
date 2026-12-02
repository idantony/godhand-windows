"""Read ID view diagnostics; use existing heap-origins for allocation stacks."""
import argparse
import json
from pathlib import Path

def summarize(lines, heap=None):
    rows = []
    for line in lines:
        if not line.startswith('QA_ID_VIEW_OWNER '):
            continue
        row = json.loads(line.split(' ', 1)[1])
        if (type(row.get('slot')) is not int or not 0 <= row['slot'] < 32
                or row.get('part') not in ('data', 'texture')
                or type(row.get('bytes')) is not int or row['bytes'] < 0
                or row.get('classification') not in
                ('empty', 'null-with-bytes', 'contained', 'out-of-bounds', 'unmatched')):
            raise ValueError('invalid ID view observation')
        rows.append(row)
    if not rows:
        raise ValueError('no ID view observations; enable GODHAND_QA_ID_VIEW_OWNERS=1')
    if heap is not None:
        for row in rows:
            pointer = int(row['pointer'], 16)
            row['live_heap_matches'] = []
            for group in heap['call_stacks']:
                for allocation in group['allocations']:
                    base, size = int(allocation['pointer'], 16), allocation['bytes']
                    if base <= pointer and pointer-base <= size and row['bytes'] <= size-(pointer-base):
                        row['live_heap_matches'].append(dict(pointer=allocation['pointer'], bytes=size,
                                                            offset=pointer-base, frames=group['frames']))
    return {'status': 'observed', 'records': rows,
            'classification_counts': {key: sum(r['classification'] == key for r in rows)
                                      for key in sorted({r['classification'] for r in rows})},
            'scope': 'Known-owner containment; unknown is not proof of free/leak; release_pc is expected, not an observed free'}

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('log', type=Path)
    parser.add_argument('--heap-origins', type=Path, help='join the existing validated heap-origins.json output')
    args = parser.parse_args()
    heap = json.loads(args.heap_origins.read_text(encoding='utf-8')) if args.heap_origins else None
    with args.log.open(encoding='utf-8') as stream:
        print(json.dumps(summarize(stream, heap), indent=2))

if __name__ == '__main__':
    main()
