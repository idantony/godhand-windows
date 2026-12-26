"""Authenticate and reuse test executables in one stable native output root.

No executable cache copies: only small receipts live beside the existing outputs.
Compiler-generated dependencies include system headers and arbitrary .inc suffixes.
"""
from functools import cache
import hashlib
import json
import os
import re
from pathlib import Path, PurePosixPath
import tempfile
import threading
import subprocess
import time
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


def _project_relative(project, spelling):
    try:
        return Path(spelling).relative_to(project).as_posix()
    except ValueError:
        return None


def _parent_includes(data, frozen_equivalence):
    """Validate directives and retain only the relative lookups needing extra coverage."""
    parents = []
    if (any(token in data for token in (b'__has_include',b'.incbin',b'.include',b'#embed')) or
            re.search(rb'#\s*pragma\s+comment\s*\(\s*lib',data)):
        raise ValueError('unsupported dependency mechanism')
    if frozen_equivalence:
        # These three complete literal Clang directives change diagnostics only:
        # no source naming, file lookup, macro expansion or code-generation state.
        # Keep the raw bytes in dependency hashes. Do not accept _Pragma, macros,
        # continuations, other warnings/diagnostics, or arbitrary pragma payloads.
        pragma_checked = re.sub(
            rb'(?m)^[ \t]*#[ \t]*pragma[ \t]+clang[ \t]+diagnostic[ \t]+'
            rb'(?:push|pop|error[ \t]+"-Wshadow")[ \t]*\r?$', b'', data)
        if (any(token in data for token in (b'##',b'_Pragma',b'__pragma')) or
                re.search(rb'(?m)^\s*#\s*(line|embed|import)\b',data) or
                re.search(rb'(?m)^\s*#\s*pragma\s+(?!(once|pack)\b)',pragma_checked)):
            raise ValueError('unsupported macro or source naming mechanism')
    for kind,expression in re.findall(rb'(?m)^\s*#\s*(include_next|include)\s+([^\r\n]+)',data):
        literal = re.fullmatch(rb'\s*(["<])([^">]+)[">]\s*(?:(?://|/\*).*)?',expression)
        if kind == b'include_next' or not literal:
            raise ValueError('unresolved project include mechanism')
        name = literal[2].decode('utf-8').replace('\\','/')
        if '..' in name.split('/'):
            parents.append((literal[1] == b'"',name))
    return tuple(parents)


class NativeTestExecutables:
    def __init__(self, project, output, compiler, environment, object_cache, initial_sources, frozen_equivalence=False):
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
        # A shared header appears across hundreds of depfiles and in both
        # receipt fingerprints. Cache only pure syntax by exact bytes and
        # policy for this build. Paths, -I lookups and catalogs stay per plan.
        self._parent_includes = cache(_parent_includes)
        self._project_relative = cache(_project_relative)
        self.volatile, self.lock = set(), threading.RLock()
        self.hits = self.misses = self.bytes_hashed = 0
        self.miss_reasons, self.miss_components = {}, {}
        self.frozen_equivalence = frozen_equivalence
        self.snapshots, self.snapshot_names = {}, {}
        self.snapshot_auth_seconds = self.snapshot_auth_bytes_hashed = self.snapshot_auth_calls = 0
        self.snapshot_auth_skipped_fingerprint_mismatches = 0
        self.equivalence_error = None
        if frozen_equivalence:
            try:self.authenticate_snapshot(self.project)
            except (OSError,ValueError,KeyError,TypeError,subprocess.SubprocessError) as error:
                self.equivalence_error = 'unverified frozen snapshot: '+str(error)

    def authenticate_snapshot(self, root):
        # Focused/full test link jobs run concurrently. Share one complete
        # authentication per freeze, including the first cache-miss check.
        with self.lock:
            root=root.resolve()
            if root in self.snapshots:return self.snapshots[root]
            started=time.perf_counter();before=self.bytes_hashed
            self.snapshot_auth_calls+=1
            try:return self._authenticate_snapshot(root)
            finally:
                self.snapshot_auth_seconds+=time.perf_counter()-started
                self.snapshot_auth_bytes_hashed+=self.bytes_hashed-before

    def _authenticate_snapshot(self, root):
        """Bind exact raw bytes to the recorded immutable Git tree, not a claim alone.

        Only the project's existing text/EOL attributes are understood. No Git
        filters, hooks, arbitrary worktrees, overlay receipts or guessed paths.
        Both old and current freezes must remain present and unchanged.
        """
        root = root.resolve()
        if root in self.snapshots:return self.snapshots[root]
        receipt = root/'analysis/source-snapshot.json'
        receipt_hash = self.digest(receipt)
        value = json.loads(receipt.read_bytes())
        head = value['clean_git_head']
        hashes, blobs = value['source_sha256'], head['authored_git_blobs']
        if (Path(value['snapshot']).absolute() != root or head.get('verified') is not True or
                set(hashes) != set(blobs) or head['source_file_count'] != len(hashes) or
                any(k in value for k in ('base_snapshot','explicit_overlays','frozen_overlay_bundles','rebased_dependencies')) or
                not all(re.fullmatch('[0-9a-f]{40}',head[k]) for k in ('head','tree'))):
            raise ValueError('not an exact clean-Git freeze')
        origin = Path(value['source_project'])
        if (value['freezer']['sha256']!=hashes['tools/freeze-source.py'] or
                value['freezer']['sha256']!=hashlib.sha256(Path(__file__).with_name('freeze-source.py').read_bytes()).hexdigest()):
            raise ValueError('freezer identity differs')
        def git(*args):
            return subprocess.check_output(['git','-C',str(origin),*args],stderr=subprocess.DEVNULL,timeout=15)
        if git('rev-parse',head['head']+'^{tree}').decode().strip()!=head['tree']:
            raise ValueError('freeze Git tree differs')
        actual = {}
        for row in git('ls-tree','-r','-z',head['head']).split(b'\0'):
            if not row:continue
            meta,name = row.split(b'\t',1)
            mode,kind,oid = meta.split();name=name.decode('utf-8')
            if name=='reference/.gitkeep':continue
            if mode not in (b'100644',b'100755') or kind!=b'blob':
                raise ValueError('non-authored Git input')
            actual[name]=oid.decode()
        if actual != blobs:raise ValueError('freeze Git blob catalog differs')
        attributes = (b'* text=auto\n*.c text eol=lf\n*.h text eol=lf\n*.cpp text eol=lf\n'
                      b'*.py text eol=lf\n*.java text eol=lf\n*.json text eol=lf\n'
                      b'*.md text eol=lf\n*.ps1 text eol=crlf\n')
        inc_attributes = attributes.replace(b'*.h text eol=lf\n',
            b'*.h text eol=lf\nsrc/core/*.inc text eol=lf\n')
        platform_attributes = inc_attributes.replace(b'src/core/*.inc text eol=lf\n',
            b'src/core/*.inc text eol=lf\nsrc/platform/*.inc text eol=lf\n')
        if (root/'.gitattributes').read_bytes().replace(b'\r\n',b'\n') not in (
                attributes, inc_attributes, platform_attributes):
            raise ValueError('unsupported Git text attributes')
        namespace=self.snapshot_namespace(root)
        if namespace!={n for n in hashes if '/' in n}:
            raise ValueError('frozen authored namespace differs')
        for name,expected in hashes.items():
            relative=PurePosixPath(name)
            if (relative.is_absolute() or '..' in relative.parts or '\\' in name or
                    relative.parts[0] not in ('src','tests','tools','docs','skill') and len(relative.parts)!=1 or
                    name.endswith('.gitattributes') and name!='.gitattributes' or
                    not re.fullmatch('[0-9a-f]{64}',expected)):
                raise ValueError('unsupported snapshot input name')
            path=root/name
            # The namespace walk already checks every component beneath the
            # authored prefix roots. Only individual root files need a stat.
            if len(relative.parts)==1:
                info=path.lstat()
                if path.is_symlink() or getattr(info,'st_file_attributes',0)&0x400:
                    raise ValueError('reparse point in authored snapshot')
            if self.digest(path)!=expected:raise ValueError('frozen authored bytes differ: '+name)
            data=self.text.get(self.resolve(path))
            if data is None:data=path.read_bytes()
            if len(data)>1024*1024 or b'\0' in data:raise ValueError('non-text snapshot input')
            clean=data.replace(b'\r\n',b'\n')
            blob=hashlib.sha1(b'blob '+str(len(clean)).encode()+b'\0'+clean).hexdigest()
            if blob!=blobs[name]:raise ValueError('frozen bytes differ from Git blob: '+name)
        self.snapshot_names[root]=namespace
        self.snapshots[root]=receipt_hash
        return receipt_hash

    def snapshot_namespace(self, root):
        info=root.lstat()
        if root.is_symlink() or getattr(info,'st_file_attributes',0)&0x400:
            raise ValueError('reparse point at snapshot root')
        present=set()
        pending=[root/p for p in ('src','tests','tools','docs','skill') if (root/p).exists()]
        while pending:
            directory=pending.pop()
            info=directory.lstat()
            if directory.is_symlink() or getattr(info,'st_file_attributes',0)&0x400:
                raise ValueError('reparse point in authored namespace root')
            with os.scandir(directory) as children:
                for item in children:
                    info=item.stat(follow_symlinks=False)
                    if item.is_symlink() or getattr(info,'st_file_attributes',0)&0x400:
                        raise ValueError('reparse point in authored namespace')
                    path=Path(item.path)
                    if item.is_dir(follow_symlinks=False):pending.append(path)
                    elif item.is_file(follow_symlinks=False):present.add(path.relative_to(root).as_posix())
                    else:raise ValueError('unknown authored namespace entry')
        return present

    def equivalent_recipe(self, plan):
        words=plan['recipe']
        mapping='-ffile-prefix-map='+str(self.project)+'=.'
        maps=[x for x in words if x.startswith(('-ffile-prefix-map','-fmacro-prefix-map','-fdebug-prefix-map'))]
        if maps != [mapping]:raise ValueError('unique exact file prefix mapping required')
        source=self.project_path(plan['source'])
        if source not in words or any('..' in PurePosixPath(x.replace('\\','/')).parts for x in words):
            raise ValueError('relative source recipe required')
        allowed={str(self.compiler),str(plan['target']),*(str(p) for p in plan['binary_inputs'])}
        normalized=[]
        for i,word in enumerate(words):
            if word==mapping:
                normalized.append('-ffile-prefix-map=FROZEN_PROJECT=.');continue
            if str(self.project) in word or self.project.as_posix() in word:
                raise ValueError('unmapped project path in recipe')
            if (word.startswith(('-D','-U')) and any(c in word for c in '/\\:') or
                    word not in allowed and (Path(word).is_absolute() or re.match('^[A-Za-z]:',word))):
                raise ValueError('unsupported macro or absolute recipe path')
            known=(word in allowed or word in (words[1],source,'-o','-I','-target','x86_64-windows-gnu',
                '-UNDEBUG','-Wall','-Wextra','-Werror','-ffp-contract=off','-fno-fast-math','-lwinmm') or
                re.fullmatch(r'-O[0123sz]|-std=(c11|c17|c99|c\+\+11|c\+\+14|c\+\+17|c\+\+20)',word) or
                re.fullmatch(r'-D[A-Za-z_][A-Za-z0-9_]*(=[A-Za-z0-9_+().-]+)?',word) or
                word.startswith('-I') and len(word)>2 or i and words[i-1]=='-I')
            if not known:raise ValueError('unsupported frozen-equivalence recipe option: '+word)
            normalized.append(word)
        return normalized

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
        # Pure spelling conversion only. Path equality on Windows would
        # conflate case variants in the raw names used by the fingerprint.
        return self._project_relative(self.project, str(path))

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
        extra_roots = set()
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
            for quoted, name in self._parent_includes(self.text[path], self.frozen_equivalence):
                first = self.resolve(path.parent/name)
                if quoted and first.is_file():
                    # The quoted first lookup already wins; namespace
                    # removal is covered even for an inactive include.
                    cover(first)
                else:
                    # Clang may resolve ../ through -I (e.g. test->src
                    # platform headers). Cover every earlier candidate's
                    # namespace too, without scanning private input trees.
                    roots = [path.parent,*include_roots] if quoted else include_roots
                    for root in roots:cover(self.resolve(root/name))
        return extra_roots

    @staticmethod
    def fingerprint_summary(recipe, hashes, catalogs, binary):
        # Diagnostic metadata only. The existing full fingerprint still decides reuse.
        return dict(version=1,recipe=encoded_hash(recipe),dependencies=encoded_hash(hashes),
                    include_catalogs=catalogs,binary_inputs=binary)

    @staticmethod
    def mismatch_summary(current, previous):
        if (not isinstance(previous,dict) or previous.get('version')!=1 or
                not all(k in previous for k in ('recipe','dependencies','include_catalogs','binary_inputs'))):
            return dict(status='previous-summary-unavailable',components=[])
        changed=[];paths={};component_hashes={}
        for key in ('recipe','dependencies','include_catalogs','binary_inputs'):
            if current[key]==previous[key]:continue
            changed.append(key)
            component_hashes[key]=dict(before=encoded_hash(previous[key]),after=encoded_hash(current[key]))
            if key in ('include_catalogs','binary_inputs'):
                before,after=previous[key],current[key]
                if not isinstance(before,dict):return dict(status='previous-summary-unavailable',components=[])
                names=sorted(k for k in set(before)|set(after) if before.get(k)!=after.get(k))
                paths[key]=dict(count=len(names),paths=names[:8],truncated=len(names)>8)
        return dict(status='compared',components=changed,changed_inputs=paths,component_hashes=component_hashes)

    def fingerprint(self, plan, dependency_paths, equivalent=False):
        if any(token in ' '.join(plan['recipe']).encode('utf-8') for token in VOLATILE):
            raise ValueError('time-dependent compiler recipe')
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
        if equivalent:
            if self.equivalence_error:raise ValueError(self.equivalence_error)
            self.authenticate_snapshot(self.project)
            def name(path):
                relative=self.project_path(path)
                return 'project:'+relative if relative else 'external:'+path
            recipe=self.equivalent_recipe(plan)
            mapped_hashes={name(p):h for p,h in hashes.items()}
            mapped_catalogs={name(p):h for p,h in catalogs.items()}
            plan['fingerprint_summary']=self.fingerprint_summary(recipe,mapped_hashes,mapped_catalogs,binary)
            return encoded_hash(['frozen-equivalence-v1',self.protocol,self.toolchain,recipe,
                mapped_hashes,mapped_catalogs,binary]),hashes
        plan['fingerprint_summary']=self.fingerprint_summary(plan['recipe'],hashes,catalogs,binary)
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
            receipt_bytes=receipt.read_bytes()
            plan['previous_receipt_sha256']=hashlib.sha256(receipt_bytes).hexdigest()
            previous = json.loads(receipt_bytes)
            plan['previous_project']=previous.get('project')
            if previous['schema'] != SCHEMA:raise ValueError('reuse receipt schema differs')
            if previous.get('protocol') != self.protocol:raise ValueError('reuse protocol differs')
            if previous['toolchain'] != self.toolchain:raise ValueError('toolchain differs')
            if self.frozen_equivalence:
                if self.equivalence_error:raise ValueError(self.equivalence_error)
                equivalent=previous['frozen_equivalence']
                if equivalent['version']!=1:raise ValueError('unknown frozen equivalence protocol')
                old=Path(previous['project']).resolve()
                paths=[]
                for spelling in previous['dependencies']:
                    path=Path(spelling)
                    try:path=self.project/path.relative_to(old)
                    except ValueError:pass
                    paths.append(path)
                key,_=self.fingerprint(plan,paths,equivalent=True)
                expected=equivalent['fingerprint']
                previous_summary=equivalent.get('fingerprint_summary')
            else:
                if previous['project']!=str(self.project):raise ValueError('source root differs')
                key,_=self.fingerprint(plan,[Path(p) for p in previous['dependencies']])
                expected=previous['fingerprint']
                previous_summary=previous.get('fingerprint_summary')
            if key != expected:
                if self.frozen_equivalence:
                    # A definite miss cannot reuse the executable. Authenticate
                    # the original snapshot only for candidates that can hit.
                    with self.lock:
                        self.snapshot_auth_skipped_fingerprint_mismatches += 1
                plan['mismatch']=self.mismatch_summary(plan['fingerprint_summary'],previous_summary)
                raise ValueError('command or dependency content differs')
            if self.frozen_equivalence:
                if self.authenticate_snapshot(old)!=equivalent['snapshot_manifest_sha256']:
                    raise ValueError('original freeze manifest changed')
            if self.digest(target,fresh=True,observe=False) != previous['executable_sha256']:
                raise ValueError('existing executable content differs')
            self.observed[target] = previous['executable_sha256']
            plan.update(hit=True,reason='verified existing executable',fingerprint=key)
        except (OSError,ValueError,KeyError,TypeError,subprocess.SubprocessError) as error:
            plan['reason'] = str(error)
        with self.lock:
            if plan['hit']:self.hits += 1
            else:
                self.misses += 1
                reason=plan['reason'];self.miss_reasons[reason]=self.miss_reasons.get(reason,0)+1
                for component in plan.get('mismatch',{}).get('components',[]):
                    self.miss_components[component]=self.miss_components.get(component,0)+1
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
            summary=plan['fingerprint_summary']
            payload = dict(schema=SCHEMA,protocol=self.protocol,project=str(self.project),toolchain=self.toolchain,
                           fingerprint=key,dependencies=hashes,recipe=plan['recipe'],fingerprint_summary=summary,
                           executable_sha256=self.digest(plan['target'],fresh=True))
            if self.frozen_equivalence:
                equivalent_key,_=self.fingerprint(plan,paths,equivalent=True)
                payload['frozen_equivalence']=dict(version=1,fingerprint=equivalent_key,
                    snapshot_manifest_sha256=self.authenticate_snapshot(self.project),
                    fingerprint_summary=plan['fingerprint_summary'])
            with self.lock:self.pending.append((plan['receipt'],payload))
            plan['fingerprint'] = equivalent_key if self.frozen_equivalence else key
        except (OSError,ValueError,KeyError,TypeError,subprocess.SubprocessError) as error:
            plan['reason'] = 'rebuild required next run: '+str(error)

    def finish(self, final_sources=None):
        started=time.perf_counter()
        if toolchain_key(self.compiler,self.environment) != self.toolchain:
            raise ValueError('toolchain changed during build')
        toolchain_seconds=time.perf_counter()-started
        checking=time.perf_counter()
        for root,names in self.snapshot_names.items():
            if self.snapshot_namespace(root)!=names:
                raise ValueError('frozen authored namespace changed during build')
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
        final_input_seconds=time.perf_counter()-checking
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
                    miss_reasons=dict(sorted(self.miss_reasons.items())),
                    mismatch_components=dict(sorted(self.miss_components.items())),
                    mismatch_counts_nonexclusive=True,
                    frozen_equivalence=self.frozen_equivalence,equivalence_error=self.equivalence_error,
                    snapshot_auth_seconds=round(self.snapshot_auth_seconds,6),
                    snapshot_auth_calls=self.snapshot_auth_calls,authenticated_snapshots=len(self.snapshots),
                    snapshot_auth_bytes_hashed=self.snapshot_auth_bytes_hashed,
                    snapshot_auth_skipped_fingerprint_mismatches=self.snapshot_auth_skipped_fingerprint_mismatches,
                    toolchain_verification_seconds=round(toolchain_seconds,6),
                    final_input_verification_seconds=round(final_input_seconds,6),
                    publication_failures=publication_failures,
                    storage='receipts only; executable remains in stable native output')
