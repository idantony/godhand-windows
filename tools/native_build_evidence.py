"""Small build identities and private failure text; never archive binaries."""
import hashlib
from pathlib import Path
import threading


def identity(path):
    path = Path(path).resolve()
    return dict(path=str(path), size=path.stat().st_size,
                sha256=hashlib.sha256(path.read_bytes()).hexdigest())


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

    def failure(self, label, text):
        """Capture while the build lock is held, before any terminal exit."""
        with self.lock:
            details = {}
            if self.archive:
                directory = Path(str(self.archive) + '.failures')
                directory.mkdir(exist_ok=True)
                path = directory / (label + '.log')
                # A private archive is fresh; accidental duplicate labels still
                # preserve prior evidence rather than overwriting it.
                index = 1
                while path.exists():
                    path = directory / (label + '-' + str(index) + '.log')
                    index += 1
                with path.open('x', encoding='utf-8', newline='') as stream:
                    stream.write(text)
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
