"""Build one temporary C translation unit from compatible white-box tests.

For previews only. Pass the generated text to a VFS overlay at the first
driver's path or compile with that driver's include directory. Run a new
process with the case name before the normal arguments for every test.
Review shared declarations, include order and first-run output against the
standalone drivers before using a batch. This is intentionally not a C parser.
"""
import re
from pathlib import PurePosixPath

NAME = re.compile(r"[A-Za-z_]\w*", re.ASCII)
HEADER = re.compile(r'^\s*#\s*include\s+(?:"[^"\n]+"|<[^>\n]+>)\s*$')
FIRST = re.compile(r'^#include "([A-Za-z0-9_./-]+\.c)"$')
MAIN = re.compile(r"\bint\s+main\s*\(\s*int\s+\w+\s*,\s*char\s*\*\s*\*\s*\w+\s*\)")
LABEL = re.compile(r"[A-Za-z0-9_][A-Za-z0-9_.-]*", re.ASCII)


def link_signature(arguments, fixture_object, output):
    """Normalize only the exact driver object and its named output.

    The compiler, language, target, libraries, transport adapters, order and
    all other arguments must match. Expand response files before calling.
    """
    args = [str(arg) for arg in arguments]
    obj, exe = str(fixture_object), str(output)
    if (obj == exe or args.count("-o") != 1 or args.count(obj) != 1 or
            args.count(exe) != 1 or args.index(exe) != args.index("-o") + 1 or
            any(arg.startswith("@") for arg in args)):
        raise ValueError("ambiguous link inputs")
    args[args.index(exe)] = None
    args[args.index(obj)] = None
    return tuple(args)


def render(cases, *, names=(), functions=(), macros=("C",)):
    """Each case is (label, relative source, text, compile and link signature).

    names are reviewed, fixture-local identifiers. Use functions for a local
    helper whose spelling is also used for data members. A function-like
    macro renames the call and definition without renaming those members.
    """
    cases = list(cases)
    names, functions, macros = ("main", *names), tuple(functions), tuple(macros)
    identifiers = names + functions + macros
    if (len(cases) < 2 or any(not NAME.fullmatch(x) for x in identifiers) or
            len(set(identifiers)) != len(identifiers)):
        raise ValueError("invalid group or identifiers")
    signature = cases[0][3]
    if not signature or any(case[3] != signature for case in cases):
        raise ValueError("incompatible compiler or link inputs")
    root = PurePosixPath(cases[0][1]).parent
    seen, entries, lines = set(), [], []
    for index, (label, path, text, _) in enumerate(cases):
        file = PurePosixPath(path)
        if (label in seen or not LABEL.fullmatch(label) or file.parent != root or
                file.is_absolute() or ".." in file.parts or file.suffix != ".c" or
                not re.fullmatch("[A-Za-z0-9_./-]+", path)):
            raise ValueError("duplicate case or invalid source path")
        seen.add(label)
        source = text.splitlines()
        if not source or not FIRST.fullmatch(source[0]) or (lines and lines[0] != source[0]):
            raise ValueError("different implementation in " + path)
        if not lines:
            lines.extend([source[0], "#include <string.h>"])
        pos = 1
        while pos < len(source) and (not source[pos].strip() or HEADER.fullmatch(source[pos])):
            if source[pos].strip().endswith('.c"'):
                raise ValueError("extra implementation in " + path)
            lines.append(source[pos])
            pos += 1
        body = "\n".join(source[pos:])
        if len(MAIN.findall(body)) != 1:
            raise ValueError("expected one int main(int, char **) in " + path)
        defined = []
        for directive in re.findall(r"(?m)^\s*#\s*([^\n]*)", body):
            definition = re.match(r"define\s+(\w+)\b", directive)
            if not definition or definition[1] not in macros or definition[1] in defined:
                raise ValueError("unsupported directive in " + path)
            defined.append(definition[1])
        prefix = "fixture_" + str(index) + "_"
        for name in names + functions:
            call = name in functions
            suffix = r"\s*\(" if call else ""
            if re.search(r"(?:->|\.)\s*" + name + r"\b" + suffix, body):
                raise ValueError("member collision in " + path + " for " + name)
            if call:
                lines.append(f"#define {name}(...) {prefix}{name}(__VA_ARGS__)")
            else:
                lines.append(f"#define {name} {prefix}{name}")
        lines.extend([f'#line {pos + 1} "{path}"', body])
        lines.extend("#undef " + name for name in (*defined, *names, *functions))
        entries.append(f'  if (!strcmp(key, "{label}")) return {prefix}main(argc - 1, argv + 1);')
    lines.extend(['#line 1 "fixture_dispatch.c"', "int main(int argc, char **argv)", "{",
                  "  if (argc < 2) return 99;", "  const char *key = argv[1];",
                  "  argv[1] = argv[0];", *entries, "  return 98;", "}", ""])
    return "\n".join(lines)
