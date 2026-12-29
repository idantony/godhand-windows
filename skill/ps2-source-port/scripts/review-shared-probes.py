"""Find repeated cross-function call/guest-offset sequences for source review.

Read-only, dependency-free C/.inc heuristic, not a C parser or equivalence proof.
Events follow lexical source order, NOT C evaluation order. Local names and
non-offset arguments are ignored; callees and numeric offsets are retained.
Branches, values, aliasing and side effects must be reviewed before sharing.
"""
import argparse
from bisect import bisect_right
from collections import defaultdict
import os
from pathlib import Path
import re

TOKEN = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|'
                   r"'(?:\\.|[^'\\])*'|"
                   r'0[xX][0-9a-fA-F]+[uUlL]*|\d+[uUlL]*|'
                   r'[A-Za-z_]\w*|->|[^\s]', re.S)
IDENT = re.compile(r'[A-Za-z_]\w*\Z')
INTEGER = re.compile(r'(?:0[xX][0-9a-fA-F]+|\d+)[uUlL]*\Z')
CONTROL = {'if', 'for', 'while', 'switch', 'sizeof', '_Alignof', 'alignof'}
READERS = {'word', 'half', 'number', 'get_word', 'get_half', 'gh_pickup_word',
           'h', 'w', 'rd', 'rd16', 'rd32', 'gh_elf_le16', 'gh_elf_le32'}
WRITERS = {'put', 'put_half', 'put_word'}


def integer(token):
    value = token.rstrip('uUlL')
    return int(value, 8 if re.fullmatch(r'0[0-7]+', value) else 0)


def tokens(source):
    # Preprocessor text cannot introduce function braces or call events.
    source = re.sub(r'^\s*#(?:[^\n\\]|\\[^\n]|\\\n)*',
                    lambda m: ' ' * len(m[0]), source, flags=re.M)
    return [(m[0], m.start()) for m in TOKEN.finditer(source)
            if not m[0].startswith(('//', '/*', '"', "'"))]


def functions(path, source):
    """Yield named top-level function token spans; ignore global initializers."""
    ts = tokens(source)
    breaks = [i for i, c in enumerate(source) if c == '\n']
    pairs, stack = {}, []
    for i, (token, _) in enumerate(ts):
        if token == '(':
            stack.append(i)
        elif token == ')' and stack:
            opening = stack.pop()
            pairs[i] = opening
            pairs[opening] = i
    depth, start, name = 0, None, None
    for i, (token, _) in enumerate(ts):
        if token == '{':
            if depth == 0 and i and ts[i-1][0] == ')' and i-1 in pairs:
                opening = pairs[i-1]
                if opening and IDENT.fullmatch(ts[opening-1][0]):
                    candidate = ts[opening-1][0]
                    if candidate not in CONTROL:
                        start, name = i+1, candidate
            depth += 1
        elif token == '}':
            depth -= 1
            if depth == 0 and start is not None:
                events = []
                for j in range(start, i):
                    value, position = ts[j]
                    line = bisect_right(breaks, position)+1
                    if IDENT.fullmatch(value) and j+1 < i and ts[j+1][0] == '(' and value not in CONTROL:
                        end = pairs.get(j+1)
                        if end is None:
                            continue
                        # A scalar guest access has base+literal as its first
                        # argument. Numeric spelling is normalized, bases are not.
                        arg = [v for v, _ in ts[j+2:end]]
                        first = arg[:arg.index(',')] if ',' in arg else arg
                        offset = None
                        if '(' not in first and '[' not in first:
                            for k in range(len(first)-1):
                                if first[k] == '+' and INTEGER.fullmatch(first[k+1]):
                                    offset = integer(first[k+1])
                                    break
                        if offset is not None and (value in READERS or value in WRITERS):
                            key = '{}:{}(+{:#x})'.format('write' if value in WRITERS else 'read', value, offset)
                        else:
                            key = 'call:'+value
                        events.append((key, line))
                    elif value == '[' and j+2 < i and ts[j+2][0] == ']' and INTEGER.fullmatch(ts[j+1][0]):
                        # Arrays may be indexed reads or writes; do not claim
                        # which without parsing the containing expression.
                        events.append(('index(+{:#x})'.format(integer(ts[j+1][0])), line))
                if events:
                    yield {'path': str(path), 'function': name, 'events': events}
                start, name = None, None


def repeated(streams, minimum=5):
    """Seed exact event windows, extend together, suppress contained reports."""
    index = defaultdict(list)
    for sid, stream in enumerate(streams):
        keys = [key for key, _ in stream['events']]
        for pos in range(len(keys)-minimum+1):
            index[tuple(keys[pos:pos+minimum])].append((sid, pos))
    candidates = []
    for seed, sites in index.items():
        if len({sid for sid, _ in sites}) < 2:
            continue
        # Left-extendible windows are reported by their preceding seed.
        previous = {streams[sid]['events'][pos-1][0] if pos else None for sid, pos in sites}
        if len(previous) == 1 and None not in previous:
            continue
        length = minimum
        while True:
            following = {streams[sid]['events'][pos+length][0]
                         if pos+length < len(streams[sid]['events']) else None for sid, pos in sites}
            if len(following) != 1 or None in following:
                break
            length += 1
        signature = tuple(key for key, _ in streams[sites[0][0]]['events'][sites[0][1]:sites[0][1]+length])
        # Do not rank a stream of generic accesses as a decision prefix.
        if not any(key.startswith('call:') for key in signature):
            continue
        candidates.append((signature, sites))
    candidates.sort(key=lambda item: (-len(item[0]), -len({sid for sid, _ in item[1]}), item[1]))
    kept = []
    for signature, sites in candidates:
        if any(all(any(sid == old_sid and old_pos <= pos and pos+len(signature) <= old_pos+len(old_sig)
                       for old_sid, old_pos in old_sites) for sid, pos in sites)
               for old_sig, old_sites in kept):
            continue
        kept.append((signature, sites))
    return kept


def reparse(path):
    info = os.lstat(path)
    return bool(getattr(info, 'st_file_attributes', 0) & 0x400) or path.is_symlink()


def source_paths(paths):
    seen = set()
    for path in paths:
        if path.is_symlink():
            continue
        if path.is_dir():
            for folder, dirs, files in os.walk(path, followlinks=False):
                # Windows junctions/reparse directories are not another source.
                dirs[:] = sorted(d for d in dirs if not d.startswith('.') and not reparse(Path(folder)/d))
                for name in sorted(files):
                    file = Path(folder)/name
                    if file.suffix.lower() in ('.c', '.inc') and not file.is_symlink():
                        resolved = file.resolve()
                        if resolved not in seen:
                            seen.add(resolved)
                            yield file
        elif path.is_file() and path.suffix.lower() in ('.c', '.inc'):
            resolved = path.resolve()
            if resolved not in seen:
                seen.add(resolved)
                yield path


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', nargs='+', type=Path, help='C/.inc files or bounded source directories')
    parser.add_argument('--minimum', type=int, default=5, help='minimum ordered events (default 5)')
    parser.add_argument('--limit', type=int, default=10, help='maximum result groups')
    parser.add_argument('--sites', type=int, default=4, help='maximum locations per group')
    parser.add_argument('--function', help='only include function names matching this regex')
    args = parser.parse_args()
    if args.minimum < 2 or args.limit < 1 or args.sites < 2:
        parser.error('use minimum >= 2, limit >= 1, sites >= 2')
    if any(not path.exists() for path in args.source):
        parser.error('a source path does not exist')
    try:
        wanted = re.compile(args.function) if args.function else None
    except re.error as error:
        parser.error(str(error))
    streams, files = [], 0
    for path in source_paths(args.source):
        files += 1
        streams.extend(item for item in functions(path, path.read_text(encoding='utf-8-sig'))
                       if wanted is None or wanted.search(item['function']))
    if not files:
        parser.error('no C/.inc source files selected')
    groups = repeated(streams, args.minimum)
    print('{} files, {} function streams, {} repeated event groups; structural review only'.format(files, len(streams), len(groups)))
    for signature, sites in groups[:args.limit]:
        print('{} events, {} functions, {} locations: {}'.format(
            len(signature), len({sid for sid, _ in sites}), len(sites),
            ' -> '.join(signature[:8])+(' -> ...' if len(signature)>8 else '')))
        # Show distinct functions before repeated locations within one function.
        distinct, rest, visited = [], [], set()
        for site in sites:
            (distinct if site[0] not in visited else rest).append(site)
            visited.add(site[0])
        for sid, pos in (distinct+rest)[:args.sites]:
            item = streams[sid]
            first = item['events'][pos][1]
            last = item['events'][pos+len(signature)-1][1]
            print('  {}:{}-{} {}'.format(item['path'], first, last, item['function']))
        if len(sites) > args.sites:
            print('  ... {} additional locations'.format(len(sites)-args.sites))
    if len(groups) > args.limit:
        print('... {} additional groups (increase --limit to review)'.format(len(groups)-args.limit))


if __name__ == '__main__':
    main()
