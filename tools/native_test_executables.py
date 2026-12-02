"""Authenticate and reuse test executables in one stable native output root.

No executable cache copies: only small receipts live beside the existing outputs.
Compiler-generated dependencies include system headers and arbitrary .inc suffixes.
"""
import hashlib
import json
import os
import re
from pathlib import Path
import tempfile
import threading
from compiled_objects import toolchain_key

SCHEMA = 1
VOLATILE = (b'__DATE__', b'__TIME__', b'__TIMESTAMP__')


def dependencies(data):
    if not data.endswith(b'\n') or data.rstrip(b'\r\n').endswith(b'\\'):
        raise ValueError('truncated dependency file')
    text = data.decode('utf-8').replace('\\\r\n', '').replace('\\\n', '')
    if not text.startswith('gh-test-output:'):
        raise ValueError('unknown dependency target')
    text = text[len('gh-test-output:'):]
    result, word, i = [], '', 0
    while i < len(text):
        c = text[i]
        if c == '\\':
            i += 1
            if i == len(text) or text[i] not in ' \t#:\\':
                raise ValueError('unknown dependency escape')
            word += text[i]
        elif c == '$':
            i += 1
            if i == len(text) or text[i] != '$':
                raise ValueError('dependency variable')
            word += '$'
        elif c == '#':
            raise ValueError('dependency comment')
        elif c.isspace():
            if word:
                result.append(word)
                word = ''
        else:
            word += c
        i += 1
    if word:
        result.append(word)
    if not result:
        raise ValueError('empty dependency graph')
    return result


def encoded_hash(value):
    return hashlib.sha256(json.dumps(value, sort_keys=True, separators=(',', ':')).encode()).hexdigest()


class NativeTestExecutables:
    def __init__(self, project, output, compiler, environment, object_cache, initial_sources):
        self.project, self.output = project.resolve(), output.resolve()
        self.compiler, self.environment = compiler.resolve(), environment
        self.toolchain = object_cache.toolchain
        self.protocol = encoded_hash([hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),
            hashlib.sha256(Path(__file__).with_name('compiled_objects.py').read_bytes()).hexdigest()])
        self.library = (self.compiler.parent / 'lib').resolve()
        self.initial_sources = initial_sources
        self.hashes, self.catalogs, self.observed, self.pending = {}, {}, {}, []
        self.resolved = {}
        self.text = {}
        self.volatile, self.lock = set(), threading.RLock()
        self.hits = self.misses = self.bytes_hashed = 0

    def resolve(self,path):
        # Canonicalize each spelling once in a stable build; final byte and
        # namespace checks still detect writes/replacements before publication.
        with self.lock:
            key = str(path)
            if key not in self.resolved:
                result = path.resolve()
                self.resolved[key] = result
                self.resolved[str(result)] = result
            return self.resolved[key]

    def digest(self, path, fresh=False, observe=True):
        path = self.resolve(path)
        with self.lock:
            if not fresh and path in self.hashes:
                return self.hashes[path]
            value = hashlib.sha256()
            with path.open('rb') as f:
                before = os.fstat(f.fileno())
                tail = b''
                text = [] if self.project_path(path) else None
                for chunk in iter(lambda: f.read(1024 * 1024), b''):
                    self.bytes_hashed += len(chunk)
                    value.update(chunk)
                    if text is not None:text.append(chunk)
                    if any(token in tail + chunk for token in VOLATILE):
                        self.volatile.add(path)
                    tail = chunk[-32:]
                after = os.fstat(f.fileno())
            identity = lambda s: (s.st_dev,s.st_ino,s.st_size,s.st_mtime_ns,s.st_ctime_ns)
            if identity(before) != identity(after) or identity(after) != identity(path.stat()):
                raise ValueError('input changed while hashing')
            result = value.hexdigest()
            if not fresh and text is not None:self.text[path] = b''.join(text)
            if not fresh:
                self.hashes[path] = result
            if observe:
                previous = self.observed.setdefault(path, result)
                if previous != result:
                    raise ValueError('input changed during build')
            return result

    def project_path(self, path):
        try:
            return path.relative_to(self.project).as_posix()
        except ValueError:
            return None

    def allowed_dependency(self, path):
        name = self.project_path(path)
        if name:
            return name in self.initial_sources
        return self.library in path.parents

    def catalog(self, root, fresh=False):
        root = self.resolve(root)
        name = self.project_path(root)
        if not name or name.split('/')[0] not in ('src','tests'):
            raise ValueError('unbounded include search root')
        with self.lock:
            if not fresh and root in self.catalogs:
                return self.catalogs[root]
            entries, pending = [], [(root,'')]
            while pending:
                directory,prefix = pending.pop()
                with os.scandir(directory) as children:
                    for item in children:
                        info = item.stat(follow_symlinks=False)
                        if item.is_symlink() or getattr(info,'st_file_attributes',0) & 0x400:
                            raise ValueError('reparse point in include search')
                        name = prefix + item.name
                        if item.is_dir(follow_symlinks=False):
                            pending.append((item.path,name+'/'))
                        elif item.is_file(follow_symlinks=False):
                            entries.append(name)
                        else:
                            raise ValueError('unknown include search entry')
            result = encoded_hash(sorted(entries))
            if not fresh:
                self.catalogs[root] = result
            return result

    def validate_include_search(self, paths, include_roots):
        known, extra_roots = set(paths), set()
        def cover(candidate):
            name = self.project_path(candidate)
            if not name or name.split('/')[0] not in ('src','tests'):
                raise ValueError('unbounded parent include fallback')
            directory = candidate.parent
            while not directory.is_dir():
                directory = directory.parent
            name = self.project_path(directory)
            if not name or name.split('/')[0] not in ('src','tests'):
                raise ValueError('unbounded include ancestor')
            extra_roots.add(directory)
        for path in paths:
            if not self.project_path(path):
                continue
            data = self.text[path]
            if (any(token in data for token in (b'__has_include',b'.incbin',b'.include',b'#embed')) or
                    re.search(rb'#\s*pragma\s+comment\s*\(\s*lib',data)):
                raise ValueError('unsupported dependency mechanism')
            for kind,expression in re.findall(rb'(?m)^\s*#\s*(include_next|include)\s+([^\r\n]+)',data):
                literal = re.fullmatch(rb'\s*(["<])([^">]+)[">]\s*(?:(?://|/\*).*)?',expression)
                if kind == b'include_next' or not literal:
                    raise ValueError('unresolved project include mechanism')
                name = literal[2].decode('utf-8').replace('\\','/')
                if '..' in name.split('/'):
                    first = self.resolve(path.parent/name)
                    if literal[1] == b'"' and first.is_file():
                        # The quoted first lookup already wins; namespace
                        # removal is covered even for an inactive include.
                        cover(first)
                    else:
                        # Clang may resolve ../ through -I (e.g. test->src
                        # platform headers). Cover every earlier candidate's
                        # namespace too, without scanning private input trees.
                        roots = [path.parent,*include_roots] if literal[1] == b'"' else include_roots
                        for root in roots:cover(self.resolve(root/name))
        return extra_roots

    def fingerprint(self, plan, dependency_paths):
        paths = sorted(set(self.resolve(p) for p in dependency_paths))
        if plan['source'] not in paths or any(not self.allowed_dependency(p) for p in paths):
            raise ValueError('dependency outside authenticated source/toolchain')
        hashes = {str(p):self.digest(p) for p in paths}
        for p in paths:
            name = self.project_path(p)
            if name and hashes[str(p)] != self.initial_sources[name]:
                raise ValueError('dependency differs from build snapshot')
            if p in self.volatile:
                raise ValueError('time-dependent source')
        extra_roots = self.validate_include_search(paths,plan['include_roots'])
        roots = set(plan['include_roots']) | extra_roots | {p.parent for p in paths if self.project_path(p)}
        catalogs = {str(p):self.catalog(p) for p in sorted(roots)}
        binary = {str(p):self.digest(p) for p in plan['binary_inputs']}
        return encoded_hash([SCHEMA,self.protocol,str(self.project),self.toolchain,plan['recipe'],hashes,catalogs,binary]), hashes

    def plan(self, command):
        words = [str(x) for x in command]
        if (words[:2] not in ([str(self.compiler),'cc'],[str(self.compiler),'c++']) or
                '-c' in words or '-shared' in words or words.count('-o') != 1):
            return None
        if words.index('-o')+1 >= len(words):return None
        target = Path(words[words.index('-o')+1]).resolve()
        if target.parent != self.output or not target.name.startswith('test_') or target.suffix != '.exe':
            return None
        sources = [x for x in words[2:] if x.endswith(('.c','.cpp')) and not x.startswith('-')]
        if len(sources) != 1:
            return None
        source = (self.project / sources[0]).resolve()
        if not (self.project_path(source) or '').startswith('tests/'):
            return None
        unsupported = ('@','-L','-Wl,','--sysroot','-isystem','-iquote','-idirafter','-include','-imacros','-fmodule','-fplugin','-fprofile','-Xclang','-Xlinker','-Xpreprocessor')
        if any(x.startswith(unsupported) or (x.startswith('-l') and x != '-lwinmm') for x in words[2:]):
            return None
        roots = {source.parent}
        for i, word in enumerate(words[2:], 2):
            if word == '-I':
                if i+1 >= len(words):return None
                roots.add((self.project / words[i+1]).resolve())
            elif word.startswith('-I'):
                roots.add((self.project / word[2:]).resolve())
        binaries = [(self.project / x).resolve() for x in words[2:]
                    if x.endswith(('.o','.obj','.a','.lib')) and not x.startswith('-')]
        receipt = self.output / '.test-executables' / (target.name+'.json')
        plan = dict(source=source,target=target,recipe=words,include_roots=roots,
                    binary_inputs=binaries,receipt=receipt,depfile=self.output/(target.name+'.d'),
                    hit=False,reason='no verified receipt')
        try:
            previous = json.loads(receipt.read_bytes())
            if previous['schema'] != SCHEMA or previous.get('protocol') != self.protocol or previous['project'] != str(self.project) or previous['toolchain'] != self.toolchain:
                raise ValueError('source root or toolchain differs')
            key, _ = self.fingerprint(plan,[Path(p) for p in previous['dependencies']])
            if key != previous['fingerprint']:
                raise ValueError('command or dependency content differs')
            if self.digest(target,fresh=True,observe=False) != previous['executable_sha256']:
                raise ValueError('existing executable content differs')
            self.observed[target] = previous['executable_sha256']
            plan.update(hit=True,reason='verified existing executable',fingerprint=key)
        except (OSError,ValueError,KeyError,TypeError) as error:
            plan['reason'] = str(error)
        with self.lock:
            if plan['hit']:self.hits += 1
            else:self.misses += 1
        return plan

    def compiler_command(self, plan, command):
        try:
            # Never accept a stale dependency file if the compiler does not
            # generate a new one. This is only our own stable output metadata.
            plan['depfile'].unlink(missing_ok=True)
        except OSError:
            plan['dependency_collection'] = False
            plan['reason'] = 'fresh dependency output unavailable; rebuild next run'
            return command
        return [*command,'-MD','-MF',plan['depfile'],'-MT','gh-test-output']

    def record(self, plan):
        if plan.get('dependency_collection') is False:return
        try:
            paths = [self.resolve(self.project / p) for p in dependencies(plan['depfile'].read_bytes())]
            key, hashes = self.fingerprint(plan,paths)
            payload = dict(schema=SCHEMA,protocol=self.protocol,project=str(self.project),toolchain=self.toolchain,
                           fingerprint=key,dependencies=hashes,recipe=plan['recipe'],
                           executable_sha256=self.digest(plan['target'],fresh=True))
            with self.lock:self.pending.append((plan['receipt'],payload))
            plan['fingerprint'] = key
        except (OSError,ValueError,KeyError,TypeError) as error:
            plan['reason'] = 'rebuild required next run: '+str(error)

    def finish(self, final_sources=None):
        if toolchain_key(self.compiler,self.environment) != self.toolchain:
            raise ValueError('toolchain changed during build')
        for p, expected in list(self.observed.items()):
            name = self.project_path(p)
            # build-native already reread every authored snapshot input.
            # Share that byte authentication rather than hash it twice.
            actual = (final_sources[name] if final_sources is not None and name in final_sources
                      else self.digest(p,fresh=True,observe=False))
            if actual != expected:
                raise ValueError('test executable dependency/output changed during build: '+str(p))
        for p, expected in self.catalogs.items():
            if self.catalog(p,fresh=True) != expected:
                raise ValueError('include search changed during build: '+str(p))
        publication_failures = 0
        for receipt,payload in self.pending:
            temporary = None
            try:
                receipt.parent.mkdir(exist_ok=True)
                with tempfile.NamedTemporaryFile(dir=receipt.parent,delete=False) as stream:
                    temporary=Path(stream.name);stream.write(json.dumps(payload,sort_keys=True).encode())
                temporary.replace(receipt)
            except OSError:
                # Optional cache availability cannot turn a passed build into
                # a failure. An absent/old receipt forces rebuilding next run.
                publication_failures += 1
            finally:
                if temporary is not None:
                    try:temporary.unlink(missing_ok=True)
                    except OSError:pass
        return dict(reused=self.hits,rebuilt=self.misses,bytes_hashed=self.bytes_hashed,
                    publication_failures=publication_failures,
                    storage='receipts only; executable remains in stable native output')
