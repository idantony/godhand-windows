#!/usr/bin/env python3
"""Extract complete C functions without changing their bytes.

Markers are unique, nonempty literal prefixes at column zero. The start line
is included; the end line is excluded. By default all selected bytes move.
With --keep-separator, trailing blank lines stay after the include in main.
Neither mode strips bytes; expanding the include restores the source.
This deliberately conservative lexer rejects incomplete lexical constructs,
unbalanced delimiters/conditionals, and boundaries inside a function/directive.
It is a structural check, not a C compiler or preprocessor.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re


def _marker(value):
    if isinstance(value, str):
        value = value.encode('utf-8')
    if not isinstance(value, bytes) or not value or any(c in value for c in (b'\r', b'\n', b'\0')):
        raise ValueError('marker must be a nonempty single-line literal')
    if value[:1].isspace():
        raise ValueError('marker must begin at column zero')
    return value


def _name(value):
    if not isinstance(value, str) or not re.fullmatch(r'[A-Za-z_][A-Za-z0-9_-]*\.inc', value):
        raise ValueError('include must be a safe ASCII basename ending in .inc')
    if value[:-4].upper() in {'CON', 'PRN', 'AUX', 'NUL', *(f'COM{i}' for i in range(1, 10)), *(f'LPT{i}' for i in range(1, 10))}:
        raise ValueError('reserved Windows filename')
    return value.encode('ascii')


def _clean(data, boundaries=()):
    """Blank literals/comments, retaining offsets and line endings."""
    out = bytearray(data)
    i = 0
    while i < len(data):
        if data[i:i+2] == b'//':
            end = data.find(b'\n', i)
            end = len(data) if end < 0 else end
        elif data[i:i+2] == b'/*':
            end = data.find(b'*/', i+2)
            if end < 0:
                raise ValueError('unterminated comment')
            end += 2
        elif data[i] in (34, 39):
            quote = data[i]
            end = i + 1
            while end < len(data):
                if data[end] == 92:
                    end += 2
                elif data[end] == quote:
                    end += 1
                    break
                elif data[end] in (10, 13):
                    raise ValueError('newline in literal')
                else:
                    end += 1
            else:
                raise ValueError('unterminated literal')
            if end > len(data):
                raise ValueError('truncated escape')
        else:
            i += 1
            continue
        if any(i < boundary < end for boundary in boundaries):
            raise ValueError("boundary inside a comment or literal")
        for j in range(i, end):
            if out[j] not in (10, 13):
                out[j] = 32
        i = end
    return bytes(out)


def split(source_bytes, start_line_marker, end_line_marker, inc_basename, *, keep_separator=False):
    """Return (main_bytes, fragment_bytes); raise ValueError on unsafe input.

    Replacing the single emitted include line with fragment_bytes reconstructs
    source_bytes exactly. LF and CRLF are preserved, including adjacent blanks.
    With keep_separator=True, trailing whitespace-only lines remain in main,
    after the include. Comments and the last content line ending still move.
    Mixed line endings, C line splices and conditional boundary crossings are
    rejected rather than guessed. Input is never changed or written.
    """
    if not isinstance(source_bytes, bytes):
        raise ValueError('source_bytes must be bytes')
    source = source_bytes
    if b'\0' in source or b'\r' in source.replace(b'\r\n', b''):
        raise ValueError('NUL or unsupported line ending')
    newline = b'\r\n' if b'\r\n' in source else b'\n'
    if newline == b'\r\n' and b'\n' in source.replace(b'\r\n', b''):
        raise ValueError('mixed line endings')
    if re.search(rb'\\\r?\n', source):
        raise ValueError('line splices require manual extraction')
    start_marker, end_marker = _marker(start_line_marker), _marker(end_line_marker)
    name = _name(inc_basename)
    if re.search(rb'(?im)^\s*#\s*include\s*[<"][^>"\r\n]*' + re.escape(name) + rb'[>"]', source):
        raise ValueError('include with this basename already referenced')
    offsets = []
    pos = 0
    for line in source.splitlines(keepends=True):
        offsets.append((pos, line))
        pos += len(line)
    def locate(marker):
        found = [offset for offset, line in offsets if line.startswith(marker)]
        if len(found) != 1:
            raise ValueError('marker must match exactly one line prefix')
        return found[0]
    start, end = locate(start_marker), locate(end_marker)
    if start >= end:
        raise ValueError('start must precede end')
    clean = bytearray(_clean(source, (start, end)))
    conditionals = []
    for offset, line in offsets:
        # Inspect cleaned text so commented-out directives do not count.
        directive = re.match(rb'\s*#\s*(\w+)', bytes(clean[offset:offset+len(line)]))
        if directive:
            word = directive[1]
            if word in (b'if', b'ifdef', b'ifndef'):
                conditionals.append(offset)
            elif word in (b'else', b'elif'):
                if not conditionals:
                    raise ValueError('unmatched conditional')
                if (start <= conditionals[-1] < end) != (start <= offset < end):
                    raise ValueError('conditional branch crosses extraction boundary')
            elif word == b'endif':
                if not conditionals:
                    raise ValueError('unmatched endif')
                opening = conditionals.pop()
                if (start <= opening < end) != (start <= offset < end):
                    raise ValueError('conditional crosses extraction boundary')
            for j in range(offset, offset+len(line)):
                if clean[j] not in (10, 13):
                    clean[j] = 32
    if conditionals:
        raise ValueError('unterminated conditional')
    stack = []
    functions = 0
    last_close = start
    top_boundary = 0
    pairs = {125: 123, 41: 40, 93: 91}
    for i, c in enumerate(clean):
        if i in (start, end):
            if stack or bytes(clean[top_boundary:i]).strip():
                raise ValueError('boundary inside a declaration or function')
        if c == 59 and not stack:
            top_boundary = i + 1
        if c in (123, 40, 91):
            if c == 123 and not stack and start <= i < end:
                if not bytes(clean[start:i]).rstrip().endswith(b')'):
                    raise ValueError('selected top-level body is not a function')
                functions += 1
            stack.append(c)
        elif c in pairs:
            if not stack or stack.pop() != pairs[c]:
                raise ValueError('unbalanced C delimiters')
            if c == 125 and not stack:
                top_boundary = i+1
                if start <= i < end:
                    last_close = i+1
    if stack:
        raise ValueError('truncated C construct')
    if not functions or bytes(clean[last_close:end]).strip():
        raise ValueError('fragment must end after a complete function group')
    fragment_end = end
    if keep_separator:
        # Leave only complete trailing blank lines in main. Comments and the
        # last content line terminator belong to the fragment. Slice original
        # bytes to preserve spaces, tabs and LF/CRLF exactly.
        for line in reversed(source[start:end].splitlines(keepends=True)):
            if not line.endswith(newline) or line[:-len(newline)].strip(b' \t'):
                break
            fragment_end -= len(line)
    fragment = source[start:fragment_end]
    include = b'#include "' + name + b'"' + newline
    main = source[:start] + include + source[fragment_end:]
    if main[:start] + fragment + main[start+len(include):] != source:
        raise ValueError('internal re-expansion mismatch')
    return main, fragment


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('--start', required=True, help='unique column-zero line prefix, inclusive')
    parser.add_argument('--end', required=True, help='unique column-zero line prefix, exclusive')
    parser.add_argument('--inc', required=True, help='same-directory .inc basename')
    parser.add_argument('--output-dir', type=Path, help='new or empty directory; source is never overwritten')
    parser.add_argument('--check', action='store_true', help='report only, even when output-dir is supplied')
    parser.add_argument('--keep-separator', action='store_true',
                        help='leave trailing blank separator lines after the include in main')
    args = parser.parse_args(argv)
    try:
        source = args.source.resolve(strict=True)
        original = source.read_bytes()
        main_bytes, fragment = split(original, args.start, args.end, args.inc,
                                     keep_separator=args.keep_separator)
        if source.name.casefold() == args.inc.casefold():
            raise ValueError('source and fragment filenames collide')
        written = []
        if args.output_dir is not None and not args.check:
            output = args.output_dir.resolve()
            if output == source.parent or output == source:
                raise ValueError('output must be separate from source directory')
            if output.exists() and (not output.is_dir() or any(output.iterdir())):
                raise ValueError('output directory must be empty')
            output.mkdir(parents=True, exist_ok=True)
            try:
                for name, data in ((source.name, main_bytes), (args.inc, fragment)):
                    path = output / name
                    with path.open('xb') as stream:
                        written.append(path)
                        stream.write(data)
            except BaseException:
                for path in written:
                    path.unlink()
                raise
        print(json.dumps({'source': str(source), 'include': args.inc,
                          'source_sha256': hashlib.sha256(original).hexdigest(),
                          'main_bytes': len(main_bytes), 'fragment_bytes': len(fragment),
                          'reexpand_exact': True, 'written': [str(p) for p in written]}, indent=2))
        return 0
    except (OSError, ValueError) as error:
        parser.exit(2, f'{parser.prog}: {error}\n')


if __name__ == '__main__':
    raise SystemExit(main())
