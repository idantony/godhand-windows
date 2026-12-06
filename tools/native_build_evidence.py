"""Build identities and writer-owned process output; never archive binaries."""
import hashlib
import json
from pathlib import Path
import threading


def identity(path):
    path = Path(path).resolve()
    return dict(path=str(path), size=path.stat().st_size,
                sha256=hashlib.sha256(path.read_bytes()).hexdigest())


def output_binding(step, output):
    value = {name: step.get(name) for name in
             ('name', 'command', 'cwd', 'returncode', 'process_executed',
              'compiled_sources', 'compiled_executable', 'execution_executable')}
    value['test_output'] = {k: v for k, v in output.items() if k != 'binding_sha256'}
    return hashlib.sha256(json.dumps(value, sort_keys=True, separators=(',', ':')).encode()).hexdigest()


def source_binding(sources):
    return hashlib.sha256(json.dumps(sources, sort_keys=True, separators=(',', ':')).encode()).hexdigest()


def verified_test_output(step, initial_sources):
    """Read only a report-bound private capture, never the mutable shared log."""
    output = step.get('test_output')
    if not isinstance(output, dict) or not step.get('process_executed'):
        raise ValueError('No execution-bound private test output; shared logs/markers are not evidence')
    command = step.get('command', [])
    if command and Path(command[0]).suffix.lower() == '.exe':
        actual, built = step.get('execution_executable'), step.get('compiled_executable')
        if (not actual or not built or actual.get('path') != command[0] or
                any(actual.get(k) != built.get(k) for k in ('path', 'size', 'sha256')) or
                built.get('sources') != step.get('compiled_sources')):
            raise ValueError('Private test output lacks matching execution/build identity')
    path = Path(output['path'])
    if (output.get('format') != 'raw-combined-stdout-stderr-v1' or
            path.parent.resolve() != Path(output['archive_report'] + '.outputs').resolve() or
            output.get('source_manifest_sha256') != source_binding(initial_sources) or
            output.get('binding_sha256') != output_binding(step, output)):
        raise ValueError('Private test output execution/source binding differs')
    data = path.read_bytes()
    if len(data) != output.get('size') or hashlib.sha256(data).hexdigest() != output.get('sha256'):
        raise ValueError('Private test output size/SHA differs')
    return data


class NativeBuildEvidence:
    def __init__(self, project, archive, manifest, initial_sources, source_hashes):
        self.project = Path(project).resolve()
        self.archive = archive
        self.manifest = manifest
        self.initial = dict(initial_sources)
        self.source_hashes = source_hashes
        self.compiled = {}
        self.lock = threading.RLock()
        manifest.update(project=str(self.project), invocation_cwd=str(Path.cwd().resolve()),
                        subprocess_cwd=str(self.project), initial_source_sha256=self.initial,
                        source_sha256=self.initial, artifacts=[])

    def sources(self, command):
        result = []
        for value in command:
            path = Path(str(value))
            if path.suffix.lower() in ('.c', '.cpp', '.cc', '.cxx'):
                path = path if path.is_absolute() else self.project / path
                if path.is_file():
                    result.append(identity(path))
        return result

    def before(self, label, command):
        details = dict(cwd=str(self.project), compiled_sources=self.sources(command))
        if label.startswith('test-') and Path(str(command[0])).suffix.lower() == '.exe':
            actual = identity(command[0])
            with self.lock:
                built = self.compiled.get(actual['path'])
            details['execution_executable'] = actual
            details['compiled_executable'] = built
            if built:
                details['compiled_sources'] = built['sources']
                if built['sha256'] != actual['sha256']:
                    details['identity_error'] = 'Executable changed after this build compiled/verified it'
            elif Path(actual['path']).name.startswith('test_'):
                details['identity_error'] = 'No current-build compilation/verified reuse identity for test executable'
        return details

    def compiled_output(self, command, sources):
        values = [str(value) for value in command]
        if '-o' not in values:
            return None
        path = Path(values[values.index('-o') + 1])
        if path.suffix.lower() != '.exe':
            return None
        path = path if path.is_absolute() else self.project / path
        value = identity(path)
        value['sources'] = sources
        with self.lock:
            self.compiled[value['path']] = value
            self.manifest['artifacts'] = list(self.compiled.values())
        return value

    def test_output(self, step, data):
        """Called with the captured process bytes while the writer is held."""
        if not self.archive or not step['name'].startswith('test-') or not step['process_executed']:
            return {}
        with self.lock:
            path = self._private_output('.outputs', step['name'], data)
            output = dict(identity(path), format='raw-combined-stdout-stderr-v1',
                          archive_report=str(Path(self.archive).resolve()),
                          source_manifest_sha256=source_binding(self.initial))
            output['binding_sha256'] = output_binding(step, output)
            return dict(test_output=output)

    def _private_output(self, suffix, label, data):
        directory = Path(str(self.archive) + suffix)
        directory.mkdir(exist_ok=True)
        path = directory / (label + '.log')
        index = 1
        while path.exists():
            path = directory / (label + '-' + str(index) + '.log')
            index += 1
        with path.open('xb') as stream:
            stream.write(data)
        return path

    def failure(self, label, text):
        """Capture while the build lock is held, before any terminal exit."""
        with self.lock:
            details = {}
            if self.archive:
                path = self._private_output('.failures', label, text.encode('utf-8'))
                details['failure_output'] = identity(path)
            final = {}
            errors = {}
            for name in self.initial:
                try:
                    final.update(self.source_hashes(self.project, [name]))
                except OSError as error:
                    errors[name] = str(error)
            self.manifest.update(source_sha256=final, failure_source_sha256=final,
                                 failure_source_errors=errors,
                                 failure_source_changed=final != self.initial or bool(errors))
            return details
