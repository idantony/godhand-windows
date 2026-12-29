"""Suggest direct test clients for changed C APIs and old stop addresses.

Run from the port repository. Only print suggestions, never execute the build.
Include paths are resolved inside the tests tree. An unchanged caller may
still rely on changed semantics, so keep the complete run at milestones.
"""
import argparse
import ast
from collections import defaultdict
from pathlib import Path
import re
import subprocess


def git(*args):
    return subprocess.check_output(["git", *args], encoding="utf-8")


def registry(build_file):
    result = defaultdict(set)
    tree = ast.parse(build_file.read_text(encoding="utf-8"))
    for node in ast.walk(tree):
        if isinstance(node, ast.Tuple) and len(node.elts) >= 2:
            key, name = node.elts[:2]
            if (isinstance(key, ast.Constant) and isinstance(name, ast.Constant)
                    and isinstance(key.value, str) and isinstance(name.value, str)
                    and re.fullmatch(r"[a-z0-9-]+", key.value)
                    and name.value.startswith("tests/") and name.value.endswith((".c", ".cpp"))):
                result[Path(name.value).resolve()].add(key.value)
    return result


def changed_symbols(diff):
    """Collect declarations and Git's enclosing function for edits inside a body.

    An implementation-only change can invalidate a distant test even if no
    header changes. Treat hunk headings as hints, not a complete call graph.
    """
    names = set()
    for line in diff.splitlines():
        if line.startswith("@@ "):
            context = line.partition(" @@")[2].strip()
            # Git can label an insertion with the previous prototype, a
            # complete one-line function or a callback typedef's return type.
            if context.startswith("typedef ") or context.endswith((";", "}")):
                continue
            match = re.search(r"\b(gh_\w+)\s*\(", context)
            if match:
                names.add(match[1])
        elif line.startswith(("+", "-")) and not line.startswith(("+++", "---")):
            code = line[1:]
            # Avoid every client of a common helper newly *called* by an
            # inline body. Match the changed signature, including prototypes.
            decl = re.match(r"(?!(?:return|typedef)\b)(?:\w+\s+)+\**(gh_\w+)\s*\(", code)
            if decl:
                names.add(decl[1])
    return names


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--base", help="Git revision to compare with working tree, including staged changes")
    parser.add_argument("--tip", help="Compare two committed revisions, using current test clients")
    parser.add_argument("--symbol", action="append", default=[], help="Changed C function")
    parser.add_argument("--pc", action="append", default=[], help="Old hexadecimal stop address")
    parser.add_argument("--registry", type=Path, default=Path("tools/build-native.py"))
    args = parser.parse_args()
    symbols = set(args.symbol)
    if args.tip and not args.base:
        parser.error("--tip requires --base")
    if args.base:
        commits = [git("rev-parse", "--verify", "--end-of-options", rev + "^{commit}").strip()
                   for rev in (args.base, args.tip) if rev]
        diff = git("diff", "--no-ext-diff", "--no-textconv", "-U0", *commits, "--",
                   "src/*.h", "src/*.hpp", "src/*.c", "src/*.cpp", "src/*.inc")
        symbols.update(changed_symbols(diff))
    if any(not re.fullmatch(r"[A-Za-z_]\w*", k) for k in symbols):
        parser.error("invalid function name")
    terms = [r"\b" + re.escape(k) + r"\b" for k in sorted(symbols)]
    for item in args.pc:
        if not re.fullmatch(r"(?:0[xX])?[a-fA-F0-9]{1,8}", item):
            parser.error("invalid stop address")
        terms.append(r"(?i:\b0x0*" + format(int(item, 16), "x") + r"[ul]*\b)")
    if not terms:
        parser.error("supply --symbol or --pc, or a --base with identifiable API changes")
    match = re.compile("|".join(terms))
    targets = registry(args.registry)
    root = Path("tests").resolve()
    reasons, parents = defaultdict(set), defaultdict(set)
    for file in root.rglob("*"):
        if file.suffix not in (".h", ".c", ".inc", ".cpp", ".hpp") or not file.is_file():
            continue
        file = file.resolve()
        if root not in file.parents:
            continue
        source = file.read_text(encoding="utf-8")
        hits = set(match.findall(source))
        if hits:
            reasons[file].update(hits)
        for inc in re.findall(r'^\s*#\s*include\s*"([^"]+)"', source, re.M):
            child = (file.parent / inc).resolve()
            if root in child.parents:
                parents[child].add(file)
    queue = list(reasons)
    while queue:
        child = queue.pop()
        for parent in parents[child]:
            extra = reasons[child] - reasons[parent]
            if extra:
                reasons[parent].update(extra)
                queue.append(parent)
    names = set()
    for file in sorted(reasons):
        if file in targets:
            names.update(targets[file])
        if file in targets or not parents[file]:
            print(file.relative_to(root).as_posix(), ", ".join(sorted(reasons[file])))
    print(" ".join("--focus " + key for key in sorted(names)) if names else "No registered direct client found")


if __name__ == "__main__":
    main()
