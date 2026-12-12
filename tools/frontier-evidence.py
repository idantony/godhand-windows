"""Locate pinned upstream coverage and host candidates without game text/bytes.

Companion to function-context.py: default lookup needs no Ghidra report or ELF.
Optional one-layer direct-target discovery requires an explicit local ELF.
Locations are leads, not proof of equivalent or callable original behavior.
"""
import argparse
import hashlib
import importlib.util
import json
from pathlib import Path
import re
import struct
import subprocess
MOTION_SPEC = importlib.util.spec_from_file_location('motion_t1_evidence', Path(__file__).with_name('motion_t1_evidence.py'))
MOTION_T1 = importlib.util.module_from_spec(MOTION_SPEC)
MOTION_SPEC.loader.exec_module(MOTION_T1)
motion_t1_inventory = MOTION_T1.inventory

SPEC = importlib.util.spec_from_file_location('function_context', Path(__file__).with_name('function-context.py'))
CONTEXT = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(CONTEXT)


def git(root, *arguments):
    return subprocess.check_output(['git', '-C', str(root), *arguments], stderr=subprocess.PIPE)


def load_upstream(root, pin):
    commit = git(root, 'rev-parse', '--verify', pin + '^{commit}').decode().strip()
    report_bytes = git(root, 'show', commit + ':progress/report.json')
    symbols_bytes = git(root, 'show', commit + ':config/symbol_addrs.txt')
    report = json.loads(report_bytes)
    symbols = {name: int(value, 16) for name, value in re.findall(
        r'^\s*(\S+)\s*=\s*0x([0-9a-fA-F]+)\s*;', symbols_bytes.decode(), re.M)}
    blobs = {}
    for record in git(root, 'ls-tree', '-r', '-z', commit, '--', 'src', 'compile_config.json').split(b'\0'):
        if record:
            info, path = record.split(b'\t', 1)
            mode, kind, blob = info.decode().split()
            # A symlink/submodule is not a readable translation-unit blob.
            if kind == 'blob' and mode in ('100644', '100755'):
                blobs[path.decode()] = blob
    config_bytes = git(root, 'show', commit + ':compile_config.json') if 'compile_config.json' in blobs else None
    config = json.loads(config_bytes) if config_bytes is not None else None
    if config_bytes is not None and not isinstance(config, dict):
        raise ValueError('pinned compile_config.json must be an object')
    extensions = ('.c', '.cc', '.cpp', '.cxx')

    def source_path(value):
        if not isinstance(value, str) or '\\' in value or '..' in value.split('/'):
            return None
        while value.startswith('./'):
            value = value[2:]
        return value if value.startswith('src/') and value.endswith(extensions) else None

    declared = set()
    by_name, by_address = {}, {}
    if config is not None:
        for entry in config.get('compile_units', []):
            path = source_path(entry.get('path') if isinstance(entry, dict) else entry)
            if path:
                declared.add(path)
        for entry in config.get('carved_funcs', []):
            if not isinstance(entry, dict) or 'tu' not in entry:
                continue
            address = entry.get('vaddr')
            if address is not None:
                try:
                    address = int(address, 0) if isinstance(address, str) else int(address)
                except (ValueError, TypeError):
                    raise ValueError('invalid carved function address in pinned compile config')
            mapping = (source_path(entry['tu']), address)
            if entry.get('name'):
                by_name.setdefault(entry['name'], []).append(mapping)
            if address is not None:
                by_address.setdefault(address, []).append(mapping)

    unit_paths = {}
    for path in blobs:
        if source_path(path):
            unit_paths.setdefault(path.rsplit('.', 1)[0], []).append(path)
    for paths in unit_paths.values():
        paths.sort()

    def resolve(unit, name, start):
        if config is None:
            path = unit + '.c'
            return ([path] if path in blobs and path.startswith('src/') else []), 'legacy-unit-dot-c'
        # An explicit carved TU is authoritative: never silently fall back to
        # a same-named file if its configured target/address is missing or stale.
        mapped = by_name.get(name)
        if mapped is not None and any(address is not None and address != start for _, address in mapped):
            return [], 'configured-address-conflict'
        reason = 'carved_funcs.name'
        if mapped is None:
            mapped = by_address.get(start)
            reason = 'carved_funcs.vaddr'
        if mapped is not None:
            paths = sorted({path for path, _ in mapped if path})
            if any(path is None or path not in blobs for path, _ in mapped):
                return paths, 'configured-tu-missing-or-invalid'
            return paths, reason if len(paths) == 1 else 'ambiguous-configured-tu'
        # compile_units supplies compiler overrides, not an exclusive source
        # list. It must not choose between ambiguous .c/.cc/.cpp siblings.
        # Report units normally omit the extension; require one exact tree
        # stem, unless the report already supplies the complete source path.
        if source_path(unit) and unit in blobs:
            return [unit], 'report-unit-path'
        paths = unit_paths.get(unit, [])
        return paths, ('compile_units.path' if paths and paths[0] in declared else 'pinned-unit-stem') if len(paths) == 1 else (
            'ambiguous-unit-tu' if paths else 'unit-tu-missing')

    functions = []
    for unit in report['units']:
        for function in unit.get('functions', []):
            name = function['name']
            start = symbols.get(name)
            provenance = 'config/symbol_addrs.txt'
            if start is None:
                match = re.fullmatch(r'func_([0-9a-fA-F]{8})', name)
                if not match:
                    continue
                start = int(match[1], 16)
                provenance = 'canonical address in function name'
            size = int(function.get('size', 0))
            if size <= 0:
                continue
            candidates, resolution = resolve(unit['name'], name, start)
            resolved = len(candidates) == 1 and resolution not in (
                'configured-tu-missing-or-invalid', 'configured-address-conflict')
            source = candidates[0] if resolved else None
            functions.append(dict(unit=unit['name'], name=name, start=start, end=start + size,
                                  size=size, address_provenance=provenance,
                                  readable_c=resolved, source_path=source,
                                  source_blob=blobs.get(source) if source else None,
                                  source_candidates=candidates, source_resolution=resolution,
                                  upstream_complete=unit.get('metadata', {}).get('complete'),
                                  upstream_fuzzy_match_percent=function.get('fuzzy_match_percent')))
    return functions, dict(commit=commit, report_sha256=hashlib.sha256(report_bytes).hexdigest(),
                           symbols_sha256=hashlib.sha256(symbols_bytes).hexdigest(),
                           compile_config_sha256=hashlib.sha256(config_bytes).hexdigest() if config_bytes is not None else None,
                           compile_config_blob=blobs.get('compile_config.json'),
                           source_lookup='pinned-compile-config-and-git-tree' if config is not None else 'legacy-unit-dot-c')


def locate(functions, address):
    result = []
    for function in functions:
        if function['start'] <= address < function['end']:
            item = dict(function)
            item.update(start=CONTEXT.hx(function['start']), end_exclusive=CONTEXT.hx(function['end']),
                        is_function_entry=address == function['start'], offset=address - function['start'])
            result.append(item)
    return result


DEFINITION = re.compile(r'(?m)^[ \t]*(?:[A-Za-z_]\w*[* \t]+)+([A-Za-z_]\w*)\s*\([^;{}]*\)\s*\{')
C_NONCODE = re.compile(r'/\*[\s\S]*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'')


def code_only(text):
    return C_NONCODE.sub(lambda match: re.sub(r'[^\n]', ' ', match[0]), text)


MOTION_CALL = 'gh_actor_motion_call_open_parameters_002a8578'


def balanced_end(code, start):
    pairs = {'(': ')', '[': ']', '{': '}'}
    stack = []
    for at in range(start, len(code)):
        char = code[at]
        if char in pairs:
            stack.append(pairs[char])
        elif char in ')]}':
            if not stack or stack.pop() != char:
                raise ValueError('unbalanced C delimiters')
            if not stack:
                return at
    raise ValueError('unterminated C delimiters')


def expression(text):
    # Strip comments while retaining literals in the displayed expression.
    text = C_NONCODE.sub(lambda m: ' ' if m[0].startswith(('/*', '//')) else m[0], text)
    pieces, start = [], 0
    for literal in C_NONCODE.finditer(text):
        pieces.extend((re.sub(r'\s+', ' ', text[start:literal.start()]), literal[0]))
        start = literal.end()
    pieces.append(re.sub(r'\s+', ' ', text[start:]))
    return ''.join(pieces).strip()


def motion_call_sites(text, path):
    """Lexical C inventory, not preprocessor evaluation or eligibility proof."""
    code = code_only(text)
    definitions = []
    for match in DEFINITION.finditer(code):
        opening = match.end() - 1
        definitions.append((match, opening, balanced_end(code, opening)))
    result, unscoped = [], []
    for match in re.finditer(r'\b' + MOTION_CALL + r'\s*\(', code):
        at = match.start()
        scopes = [d for d in definitions if d[1] < at < d[2]]
        if not scopes:
            unscoped.append(text.count('\n', 0, at) + 1)
            continue
        definition, opening, end = min(scopes, key=lambda d: d[2] - d[1])
        first = match.end() - 1
        last = balanced_end(code, first)
        args, cursor, index = [], first + 1, first + 1
        while index < last:
            if code[index] in '([{':
                index = balanced_end(code, index) + 1
                continue
            if code[index] == ',':
                args.append(expression(text[cursor:index]))
                cursor = index + 1
            index += 1
        args.append(expression(text[cursor:last]))
        if len(args) != 9:
            raise ValueError(f'{path}:{text.count(chr(10), 0, at)+1}: expected 9 arguments, got {len(args)}')
        line = text.count('\n', 0, at) + 1
        release = args[8]
        simple = release
        while simple.startswith('(') and balanced_end(simple, 0) == len(simple) - 1:
            simple = simple[1:-1].strip()
        kind = ('constant_one' if re.fullmatch(r'(?:1[uUlL]*|true)', simple) else
                'constant_zero' if re.fullmatch(r'(?:0[uUlL]*|false)', simple) else 'expression')
        checks, enclosing = [], []
        prefix = code[opening:at]
        for guard in re.finditer(r'\b(if|switch|for|while)\s*\(', prefix):
            begin = opening + guard.end() - 1
            close = balanced_end(code, begin)
            if close >= at:
                continue
            after = close + 1
            while after < len(code) and code[after].isspace():
                after += 1
            item = dict(line=text.count('\n', 0, begin) + 1, kind=guard[1],
                        condition=expression(text[begin+1:close]))
            if code[after:after+1] == '{' and balanced_end(code, after) > at:
                enclosing.append(item)
            elif guard[1] == 'if' and re.match(r'return\b', code[after:]):
                checks.append(item)
        predicates = []
        for declaration in re.finditer(r'\bconst\s+int\s+(\w+)\s*=', prefix):
            begin = opening + declaration.end()
            stop = begin
            while stop < at and code[stop] != ';':
                if code[stop] in '([{':
                    stop = balanced_end(code, stop)
                stop += 1
            if stop < at:
                predicates.append(dict(name=declaration[1], line=text.count('\n', 0, begin)+1,
                                       expression=expression(text[begin:stop])))
        comments = [m[0] for m in C_NONCODE.finditer(text[max(opening, at-600):at])
                    if m[0].startswith(('/*', '//'))]
        tagged = re.search(r'_([0-9a-fA-F]{6,8})$', definition[1])
        addresses = ([dict(address=tagged[1].lower().zfill(8), origin='function_suffix')] if tagged else [])
        addresses += [dict(address=value.lower().zfill(8), origin='nearby_comment')
                      for value in sorted(set(re.findall(r'(?<![0-9a-fA-F])(?:0x)?([0-9a-fA-F]{6,8})(?![0-9a-fA-F])', '\n'.join(comments))))]
        result.append(dict(path=str(path), line=line, function=definition[1],
            function_line=text.count('\n', 0, definition.start())+1,
            arguments=dict(zip(('call', 'motion', 'bindings', 'motion_offset', 'sequence_candidate',
                                'start', 'blend', 'flags', 'release_previous'), args)),
            release_class=kind, review_candidate=kind != 'constant_one', original_address_annotations=addresses,
            qualification_context=dict(enclosing_controls=enclosing[-16:],
                earlier_return_checks=checks if len(checks)<=32 else checks[:16]+checks[-16:],
                local_const_int_predicates=predicates[:32], predicates_truncated=len(predicates)>32,
                enclosing_truncated=len(enclosing)>16, earlier_checks_truncated=len(checks)>32,
                interpretation='Lexical context only; earlier checks need not dominate this call. Conditions are not evaluated.')))
    return result, unscoped


def native_motion_calls(source, maximum=256):
    source = source.resolve()
    search = subprocess.run(['rg', '-l', '-F', MOTION_CALL, str(source/'src'),
                             '-g', '*.c', '-g', '*.cpp'], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    if search.returncode not in (0, 1):
        raise ValueError(search.stderr.strip())
    paths = sorted(Path(name).resolve() for name in search.stdout.splitlines())
    if len(paths) > 256:
        raise ValueError('motion audit input exceeds 256 matching source files')
    calls, files = [], []
    for path in paths:
        if not path.is_relative_to(source/'src'):
            raise ValueError('motion audit source escaped src')
        raw = path.read_bytes()
        if len(raw) > 4*1024*1024:
            raise ValueError('motion audit source exceeds 4MiB: ' + str(path))
        found, unscoped = motion_call_sites(raw.decode('utf-8-sig'), path)
        files.append(dict(path=str(path), sha256=hashlib.sha256(raw).hexdigest(),
                          unscoped_symbol_lines=unscoped))
        calls.extend(found)
    return dict(schema=1, tool_sha256=hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),
        source_root=str(source), callee=MOTION_CALL, files=files, calls=calls[:maximum],
        calls_found=len(calls), calls_reported=min(len(calls), maximum), truncated=len(calls)>maximum,
        omitted_calls=max(0, len(calls)-maximum), max_calls=maximum,
        candidate_count=sum(row['review_candidate'] for row in calls),
        limitations=['Source-only lexical inventory; no C preprocessing, macro expansion, control-flow proof or execution.',
                     'Zero/conditional release is a review candidate, not a bug. Verify original C/local ELF and unsupported cleanup boundaries.',
                     'Address annotations are navigation hints, not verified original caller sites. No original ELF bytes are emitted.'])


def upstream_body_sites(text, name):
    """Describe lexical C bodies in this pinned unit without exporting its source."""
    source_lines = code_only(text).splitlines(keepends=True)
    guards = []
    context = []
    continued = False
    for i, line in enumerate(source_lines):
        directive = re.match(r'^\s*#\s*(\w+)\b(.*)', line)
        if directive or continued:
            if directive and not continued:
                kind, value = directive[1], directive[2].strip()
                if kind in ('if', 'ifdef', 'ifndef'):
                    if kind == 'if' and value == '0':
                        guards.append('disabled')
                    elif ((kind == 'ifdef' and value == 'NON_MATCHING') or
                          (kind == 'if' and re.fullmatch(r'defined\s*(?:\(\s*NON_MATCHING\s*\)|\s+NON_MATCHING)', value))):
                        guards.append('requires_NON_MATCHING')
                    else:
                        guards.append('conditional')
                elif kind in ('else', 'elif') and guards:
                    guards[-1] = 'conditional'
                elif kind == 'endif' and guards:
                    guards.pop()
            continued = line.rstrip().endswith('\\')
            source_lines[i] = re.sub(r'[^\n]', ' ', line)
        context.append('disabled' if 'disabled' in guards else
                       'requires_NON_MATCHING' if 'requires_NON_MATCHING' in guards else
                       'conditional' if guards else 'unguarded')

    code = ''.join(source_lines)
    symbol = r'\b' + re.escape(name) + r'\b'
    sites = []
    for match in re.finditer(symbol + r'\s*\(', code):
        depth = 1
        for token in re.finditer(r'[();{}]', code[match.end():]):
            char = token[0]
            if char in ';{}':
                break
            depth += 1 if char == '(' else -1
            if depth == 0:
                if re.match(r'\s*\{', code[match.end() + token.end():]):
                    line = code.count('\n', 0, match.start())
                    sites.append(dict(line=line + 1, guard=context[line]))
                break
    assembly = bool(re.search(r'\bINCLUDE_ASM\s*\([^;()]*,\s*' + symbol + r'\s*\)', code))
    return sites, assembly


def host_locations(source, addresses):
    """One rg search; emit only metadata, never matched source text."""
    needles = sorted({f'{value:x}' for value in addresses})
    command = ['rg', '--json', '-i', '-F', '--glob', '*.c', '--glob', '*.h', '--glob', '*.cpp']
    for needle in needles:
        command += ['-e', needle]
    proc = subprocess.run(command + [str(source / 'src')], capture_output=True, text=True, timeout=30)
    if proc.returncode not in (0, 1):
        raise ValueError('host source search failed: ' + proc.stderr[:200])
    result = {value: [] for value in addresses}
    patterns = {value: re.compile(r'(?<![0-9a-fA-F])(?:0x)?0*' + f'{value:x}' + r'(?![0-9a-fA-F])', re.I)
                for value in addresses}
    cache = {}
    for encoded in proc.stdout.splitlines():
        record = json.loads(encoded)
        if record['type'] != 'match':
            continue
        data = record['data']; path = Path(data['path']['text'])
        if path not in cache:
            raw = path.read_bytes(); text = raw.decode('utf-8')
            definitions = [(text.count('\n', 0, match.start()) + 1, match[1]) for match in DEFINITION.finditer(code_only(text))]
            cache[path] = (hashlib.sha256(raw).hexdigest(), definitions)
        digest, definitions = cache[path]; line = data['line_number']; text = data['lines']['text']
        preceding = next(((n, name) for n, name in reversed(definitions) if n <= line), None)
        definition = next(((n, name) for n, name in definitions if n == line), None)
        for address in addresses:
            if not patterns[address].search(text):
                continue
            item = dict(path=str(path.resolve()), line=line, file_sha256=digest, kind='source_reference')
            if re.search(r'\b(?:stop|fail)\s*\(', text):
                item['kind'] = 'frontier_or_failure_reference'
            if preceding:
                item['preceding_definition'] = dict(line=preceding[0], name=preceding[1])
            tagged = re.search(r'_([0-9a-fA-F]{6,8})$', definition[1]) if definition else None
            if tagged and int(tagged[1], 16) == address:
                item.update(kind='function_definition', function=definition[1])
            result[address].append(item)
    return result


def log_frontier(path):
    first = None; markers = []
    with path.open(encoding='utf-8-sig') as stream:
        for number, line in enumerate(stream, 1):
            tag, _, body = line.partition(' ')
            if tag in ('QA_NATIVE_STATE', 'NATIVE_INPUT'):
                row = json.loads(body)
                value = CONTEXT.address(row.get('frontier', '0'))
                if value and first is None:
                    first = dict(address=CONTEXT.hx(value), tick=row.get('tick'), line=number, tag=tag)
            elif tag.endswith('_STOP'):
                row = json.loads(body)
                markers.append({key: row[key] for key in ('pc', 'file', 'line', 'function', 'status') if key in row})
    return dict(path=str(path.resolve()), sha256=hashlib.sha256(path.read_bytes()).hexdigest(),
                first_runtime_frontier=first, source_markers=markers)


def map_markers(observation, source):
    cache = {}
    for marker in observation['source_markers']:
        name = Path(str(marker.get('file', '')).replace('\\', '/')).name
        if name not in cache:
            candidates = []
            for path in (source / 'src').rglob(name) if name else ():
                if path.is_file():
                    raw = path.read_bytes()
                    candidates.append((str(path.resolve()), hashlib.sha256(raw).hexdigest(), len(raw.splitlines())))
            cache[name] = candidates
        line = marker.get('line')
        marker['source_candidates'] = [dict(path=path, file_sha256=digest,
            line_in_bounds=type(line) is int and 1 <= line <= count) for path, digest, count in cache[name]]
        marker['source_mapping_ambiguous'] = len(marker['source_candidates']) > 1


def local_function_range(elf, start, end):
    """Hash a file-backed range and extract its direct MIPS J/JAL destinations."""
    size = end - start
    if start % 4 or size <= 0 or size % 4:
        raise ValueError('upstream function range is not aligned MIPS code')
    raw = elf.read(start, size)
    transfers = []
    for index, (word,) in enumerate(struct.iter_unpack('<I', raw)):
        opcode = word >> 26
        if opcode not in (2, 3):
            continue
        site = start + 4 * index
        target = ((site + 4) & 0xf0000000) | ((word & 0x03ffffff) << 2)
        if opcode == 3 or not start <= target < end:
            transfers.append(dict(site=CONTEXT.hx(site), target=CONTEXT.hx(target),
                                  kind='direct_call' if opcode == 3 else 'external_direct_jump'))
    return dict(file_offset=elf.offset(start, size), size=size, sha256=CONTEXT.digest(raw),
                direct_transfers=transfers)


def build(project, source, upstream, pin, addresses, log=None, max_hits=40, user_elf=None,
          direct_callees=False, max_direct_callees=32):
    if direct_callees and user_elf is None:
        raise ValueError('direct-callees requires an explicit --elf')
    if type(max_direct_callees) is not int or not 1 <= max_direct_callees <= 128:
        raise ValueError('max-direct-callees must be in 1..128')
    if not (project / 'tools/function-context.py').is_file() or not (source / 'src').is_dir():
        raise ValueError('explicit project/source roots must contain tools/function-context.py and src respectively')
    functions, provenance = load_upstream(upstream, pin)
    observation = log_frontier(log) if log else None
    if observation:
        map_markers(observation, source)
    values = list(dict.fromkeys(addresses))
    if observation and observation['first_runtime_frontier']:
        value = CONTEXT.address(observation['first_runtime_frontier']['address'])
        if value not in values:
            values.append(value)
    if any(type(value) is not int or not 0 <= value <= 0xffffffff for value in values):
        raise ValueError('addresses must be unsigned32-bit hexadecimal values')
    if not values:
        raise ValueError('provide addresses or a log with an actual nonzero runtime frontier')
    located = {value: locate(functions, value) for value in values}
    image = None
    if user_elf is not None:
        elf = CONTEXT.Elf(user_elf.read_bytes())
        image = dict(path=str(user_elf.resolve()), sha256=CONTEXT.digest(elf.data))
        local_ranges = {}
        for matches in located.values():
            for match in matches:
                span = (int(match['start'], 16), int(match['end_exclusive'], 16))
                if span not in local_ranges:
                    local_ranges[span] = local_function_range(elf, *span)
                match['local_file_range'] = local_ranges[span]
    callees = {}
    if direct_callees:
        # Discover from the original queried spans only. A discovered target
        # receives metadata/body lookup, without scanning its ELF range.
        for value in values:
            for parent in located[value]:
                span = parent['local_file_range']
                for transfer in span['direct_transfers']:
                    target = int(transfer['target'], 16)
                    origin = dict(parent_query=CONTEXT.hx(value), parent_function=parent['name'],
                                  parent_start=parent['start'], parent_end_exclusive=parent['end_exclusive'],
                                  parent_range_sha256=span['sha256'], site=transfer['site'],
                                  kind=transfer['kind'], target_within_parent_range=(
                                      int(parent['start'], 16) <= target < int(parent['end_exclusive'], 16)))
                    origins = callees.setdefault(target, [])
                    if origin not in origins:
                        origins.append(origin)
        selected = list(callees)[:max_direct_callees]
        for target in selected:
            if target not in located:
                located[target] = locate(functions, target)
    # Read only requested and bounded discovered C blobs, not every source.
    # Their text is used for a definition check and never included in output.
    paths = {item['source_path'] for items in located.values() for item in items if item['source_path']}
    texts = {path: git(upstream, 'show', provenance['commit'] + ':' + path).decode() for path in sorted(paths)}
    for items in located.values():
        for item in items:
            sites, assembly = upstream_body_sites(texts[item['source_path']], item['name']) if item['source_path'] else ([], False)
            item.update(c_definition_found=bool(sites), c_definition_sites=sites, include_asm_reference=assembly,
                        readable_c=any(site['guard'] != 'disabled' for site in sites))
    queries = set(located) | {int(item['start'], 16) for items in located.values() for item in items}
    host = host_locations(source, queries)

    def describe(value):
        units = located[value]; starts = {int(item['start'], 16) for item in units}
        definitions = sorted([hit for start in starts | {value} for hit in host[start] if hit['kind'] == 'function_definition'],
                             key=lambda hit: (hit['path'], hit['line']))
        readable = any(item['readable_c'] for item in units)
        references = host[value]
        classification = ('readable_c_with_host_candidate' if definitions else
                          'readable_c_with_host_references' if references else 'readable_c_only') if readable else (
            'host_candidate_with_upstream_asm_or_unknown' if definitions else
            'c_definition_unconfirmed' if any(item['source_path'] for item in units) else 'asm_only' if units else 'unmapped')
        return dict(address=CONTEXT.hx(value), classification=classification,
                    containing_functions=units, ambiguous_containment=len(units) > 1,
                    host_definitions=definitions, host_references=references[:max_hits],
                    host_references_truncated=len(references) > max_hits,
                    user_elf_match='not_checked', reuse_proven=False)

    result = dict(project_root=str(project.resolve()), source_root=str(source.resolve()),
                upstream_root=str(upstream.resolve()), upstream_pin=pin, upstream=provenance,
                local_elf=image,
                observation=observation, addresses=[describe(value) for value in values], limitations=[
                    'Metadata containment is not a function-entry claim or a binary-verified boundary.',
                    'Readable C/upstream complete/fuzzy scores do not prove agreement with the supplied patched ELF.',
                    'When --elf is supplied, range hashes and direct J/JAL destinations describe local file bytes at the upstream span. They do not establish execution, indirect destinations or retail byte equality.',
                    'C definition lines and guards describe the pinned source. Conditional compilation and INCLUDE_ASM references do not establish which body was linked.',
                    'Address-tagged host definitions/references are location candidates, not proof of full coverage, ABI safety or reusable behavior.',
                    'preceding_definition is a lexical navigation hint, not a parsed enclosing scope.',
                    'A mapped marker and selected source root do not by themselves authenticate the executable build.',
                    'No original game text, instructions or bytes are emitted.'])
    if direct_callees:
        targets = []
        for target in selected:
            item = describe(target)
            item.update(role='direct_callee_candidate', also_requested=target in values,
                        origins=callees[target])
            targets.append(item)
        result['direct_callees'] = dict(depth=1, max_targets=max_direct_callees,
            selection_order='first target occurrence in query/function/site order',
            unique_targets_found=len(callees), reported_targets=len(targets),
            truncated=len(callees) > len(targets), omitted_targets=len(callees) - len(targets),
            targets=targets)
        result['limitations'].append(
            'Direct callee candidates are deduplicated JAL/external-J targets from requested hashed spans only. Internal JAL targets and unknown targets remain candidates; discovery is not execution or reusable-source proof and is not recursive.')
    return result


def navigation_summary(result, output):
    """Project existing evidence into navigation hints; do not perform new reads."""
    def row(item):
        summary = dict(address=item['address'], classification=item['classification'],
            ambiguous_containment=item['ambiguous_containment'], functions=[dict(
                name=function['name'], entry=function['start'], offset=function['offset'],
                source_path=function['source_path'], source_resolution=function['source_resolution'],
                source_candidates=function['source_candidates'], readable_c=function['readable_c'],
                c_definition_sites=function['c_definition_sites']) for function in item['containing_functions']],
            host_definitions=[{key: hit[key] for key in ('path', 'line', 'function')}
                              for hit in item['host_definitions']], reuse_proven=item['reuse_proven'])
        if 'origins' in item:
            summary.update(also_requested=item['also_requested'], origins=[{key: origin[key] for key in (
                'parent_query', 'site', 'kind', 'target_within_parent_range')} for origin in item['origins']])
        return summary

    summary = dict(evidence_output=str(output.resolve()), upstream_commit=result['upstream']['commit'],
        local_elf=result['local_elf'], addresses=[row(item) for item in result['addresses']],
        scope='Navigation candidates only; metadata containment is not a verified entry/boundary. '
              'C paths/guards do not prove linked code or agreement with the local ELF. '
              'Direct targets are one nonrecursive JAL/external-J layer, not execution or reuse proof. '
              'See evidence_output for hashes, complete origins and limitations.')
    if 'direct_callees' in result:
        summary['direct_callees'] = {key: value for key, value in result['direct_callees'].items() if key != 'targets'}
        summary['direct_callees']['targets'] = [row(item) for item in result['direct_callees']['targets']]
    return summary


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('project-root', 'source-root'):
        parser.add_argument('--' + name, type=Path, required=True)
    parser.add_argument('--upstream-root', type=Path)
    parser.add_argument('--pin')
    parser.add_argument('--native-motion-calls', action='store_true',
                        help='source-only bounded native2A8578 parameter inventory; no upstream/ELF required')
    parser.add_argument('--motion-t1-range', action='append', default=[], metavar='START:END',
                        help='ELF guest2A8578 t1/release inventory; hexadecimal end-exclusive VA range, repeatable')
    parser.add_argument('--motion-entry', action='append', default=[], help='additional known ELF entry VA for t1 block boundaries')
    parser.add_argument('--max-motion-calls', type=int, help='inventory output cap (default256, range1..1024)')
    parser.add_argument('--address', action='append', default=[], help='Hex address; repeat or comma-separate')
    parser.add_argument('--log', type=Path)
    parser.add_argument('--elf', type=Path, help='hash local boot ELF ranges and identify direct calls/jumps')
    parser.add_argument('--direct-callees', action='store_true',
                        help='locate one bounded layer of direct targets from requested ELF spans')
    parser.add_argument('--max-direct-callees', type=int, help='maximum distinct targets (default 32, range 1..128)')
    parser.add_argument('--max-host-hits', type=int, default=40)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--summary', action='store_true',
                        help='also print compact address/function/C-path navigation JSON; full --output is unchanged')
    args = parser.parse_args()
    if args.summary and (args.native_motion_calls or args.motion_t1_range):
        parser.error('summary requires original address lookup mode')
    if args.max_motion_calls is not None and (not args.native_motion_calls or not 1 <= args.max_motion_calls <= 1024):
        parser.error('max-motion-calls requires --native-motion-calls and a value in 1..1024')
    if args.motion_t1_range:
        if not args.elf or args.native_motion_calls or args.address or args.direct_callees or args.log or args.upstream_root or args.pin:
            parser.error('motion-t1-range requires --elf and is a separate inventory mode')
    elif args.motion_entry:
        parser.error('motion-entry requires --motion-t1-range')
    elif args.native_motion_calls:
        if args.address or args.elf or args.direct_callees or args.log or args.upstream_root or args.pin or args.max_direct_callees:
            parser.error('native-motion-calls is a separate source-only inventory mode')
    elif not args.upstream_root or not args.pin:
        parser.error('--upstream-root and --pin are required for original address lookup')
    if args.max_host_hits < 1:
        parser.error('max-host-hits must be positive')
    if args.direct_callees and args.elf is None:
        parser.error('direct-callees requires an explicit --elf')
    if args.max_direct_callees is not None and (not args.direct_callees or not 1 <= args.max_direct_callees <= 128):
        parser.error('max-direct-callees requires --direct-callees and a value in 1..128')
    try:
        if args.motion_t1_range:
            ranges = []
            for value in args.motion_t1_range:
                fields = value.split(':')
                if len(fields) != 2:
                    raise ValueError('motion-t1-range requires hexadecimal START:END')
                ranges.append(tuple(CONTEXT.address(v) for v in fields))
            elf = CONTEXT.Elf(args.elf.read_bytes())
            result = motion_t1_inventory(elf, ranges, [CONTEXT.address(v) for v in args.motion_entry])
            result['elf'] = dict(path=str(args.elf.resolve()), sha256=CONTEXT.digest(elf.data))
        elif args.native_motion_calls:
            result = native_motion_calls(args.source_root, args.max_motion_calls or 256)
        else:
            addresses = [CONTEXT.address(value) for group in args.address for value in group.split(',')]
            result = build(args.project_root, args.source_root, args.upstream_root, args.pin,
                           addresses, args.log, args.max_host_hits, args.elf,
                           args.direct_callees, args.max_direct_callees if args.max_direct_callees is not None else 32)
        with args.output.open('x', encoding='utf-8') as stream:
            json.dump(result, stream, indent=2); stream.write('\n')
        if args.summary:
            print(json.dumps(navigation_summary(result, args.output)))
    except (OSError, ValueError, subprocess.SubprocessError) as error:
        parser.exit(1, str(error) + '\n')


if __name__ == '__main__':
    main()
