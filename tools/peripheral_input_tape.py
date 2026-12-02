"""Pin and verify independent QA peripheral polls, never ordinary frame samples."""
import hashlib
import importlib.util
import json
from pathlib import Path
import re

ENV = 'GODHAND_QA_PERIPHERAL_INPUT_TAPE'


def module(name, filename):
    spec = importlib.util.spec_from_file_location(name, Path(__file__).with_name(filename))
    loaded = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(loaded)
    return loaded


ARCHIVE = module('peripheral_archive_pins', 'replay-r100-newgame-cpu-case.py')
EXPORT = module('peripheral_ordinary_export', 'export-ordinary-input-tape.py')


class PeripheralTape:
    def __init__(self, raw_record):
        self.raw_record = raw_record
        self.pins = ARCHIVE.InputPins()
        self.hashes = {}
        self.expected = []
        self.first_changed_tick = None
        self.observed = []
        self.attempts = []
        self.metadata = {'enabled': False, 'origin': 'none'}

    def close(self):
        self.pins.close()

    def capture(self, path):
        path = Path(path).resolve()
        if path not in self.hashes:
            self.hashes[path] = self.pins.pin(path)
        data = path.read_bytes()
        if hashlib.sha256(data).hexdigest() != self.hashes[path]:
            raise ValueError('peripheral input/source changed while reading')
        self.unchanged()
        return data, self.hashes[path]

    def unchanged(self):
        if not self.pins.unchanged():
            raise ValueError('peripheral input/source identity changed')

    def rows(self, data, ordinal_start=0, previous_tick=0):
        tokens = data.decode('ascii').split()
        if len(tokens) % 12 or any(re.fullmatch(r'[+-]?[0-9]+', x) is None for x in tokens):
            raise ValueError('peripheral tape needs complete twelve-column decimal rows')
        rows = []
        for offset in range(0, len(tokens), 12):
            row = list(map(int, tokens[offset:offset + 12]))
            tick, ordinal, focused, connected = row[:4]
            if (not 1 <= tick <= 100000 or ordinal != ordinal_start + len(rows) or focused not in (0, 1)
                    or connected not in (0, 1) or tick < (rows[-1][0] if rows else previous_tick)):
                raise ValueError('invalid peripheral tick/ordinal/port binding')
            self.raw_record('QA_R200_APPLIED ' + ' '.join(map(str, [ordinal, *row[4:]])))
            rows.append(row)
        return rows

    def ordinary_source(self, process_path, trial):
        process_path = Path(process_path).resolve()
        content, process_hash = self.capture(process_path)
        process = json.loads(content)
        if (not isinstance(process.get('argv'), list) or len(process['argv']) != 1
                or type(process.get('returncode')) is not int or process['returncode'] not in (0, 4)
                or process.get('forced_cleanup') or process.get('watchdog_close')):
            raise ValueError('peripheral source must be an ordinary completed/frontier process')
        sources = {'process.json': (content, process_hash)}
        for name in ('stdout.log', 'stderr.log'):
            data, value = self.capture(process_path.with_name(name))
            if value != process[name + '_sha256']:
                raise ValueError('ordinary peripheral source log hash mismatch')
            sources[name] = data, value
        _, exe_hash = self.capture(Path(process['argv'][0]))
        if exe_hash != process['exe_sha256']:
            raise ValueError('ordinary peripheral source executable hash mismatch')
        terminal = json.loads(sources['stdout.log'][0])
        if (any(terminal.get(key) is not False for key in ('synthetic_input', 'hidden', 'prefix_mode'))
                or terminal.get('exit_code') != process['returncode']):
            raise ValueError('peripheral source is not an ordinary real window recording')
        rows = []
        for line in sources['stderr.log'][0].decode('utf-8').splitlines():
            if line.startswith('NATIVE_PERIPHERAL_INPUT '):
                record = json.loads(line.split(' ', 1)[1])
                tick, ordinal, controls = record['tick'], record['ordinal'], record['input']
                if type(tick) is not int or type(ordinal) is not int:
                    raise ValueError('ordinary peripheral source tick/ordinal must be integers')
                rows.append([tick, ordinal, controls['focused'], controls['connected'], *EXPORT.sample(controls)])
        if rows != self.expected:
            raise ValueError('peripheral tape differs from the recorded ordinary extra polls')
        destination = trial / 'peripheral-input-source'
        destination.mkdir()
        for name, (data, expected_hash) in sources.items():
            path = destination / name
            with path.open('xb') as stream:
                stream.write(data)
            _, value = self.capture(path)
            if value != expected_hash:
                raise ValueError('archived ordinary peripheral source differs')
        return {'process': str(process_path), 'process_sha256': process_hash,
                'stderr_sha256': sources['stderr.log'][1], 'stdout_sha256': sources['stdout.log'][1],
                'exe_sha256': exe_hash, 'archived_directory': str(destination),
                'scope': 'XInput-equivalent merged digital/wire observations, not physical device identity'}

    def reference_prefix(self, reference, through):
        """Authenticate consumed extra polls; frame-prefix comparison alone cannot prove them."""
        launch_data, _ = self.capture(Path(reference) / 'launch.json')
        launch = json.loads(launch_data).get('peripheral_input', {})
        if launch.get('enabled') is not True:
            return [], None
        proof_data, proof_hash = self.capture(Path(reference) / 'verification.json')
        proof = json.loads(proof_data)
        recorded = proof.get('peripheral_input', {})
        trace, trace_hash = self.capture(Path(reference) / 'stderr.log')
        comparison, comparison_hash = self.capture(Path(reference) / 'comparison.json')
        if (proof.get('status') != 'verified-prefix' or proof.get('trace_sha256') != trace_hash
                or proof.get('comparison_sha256') != comparison_hash
                or json.loads(comparison).get('status') != 'matched'
                or proof.get('terminal', {}).get('tick', 0) < through
                or recorded.get('result') != 'verified-extra-polls'
                or recorded.get('input_identity_unchanged') is not True):
            raise ValueError('reference peripheral verification/trace is not authenticated')
        for key in ('enabled', 'origin', 'input_sha256', 'expected_polls', 'source'):
            if key not in launch or recorded.get(key) != launch[key]:
                raise ValueError('reference peripheral launch and verification differ')
        data, tape_hash = self.capture(Path(reference) / 'peripheral-input.txt')
        rows = self.rows(data)
        if tape_hash != launch['input_sha256'] or len(rows) != launch['expected_polls']:
            raise ValueError('reference peripheral archived tape differs')
        verifier = PeripheralTape(self.raw_record)
        try:
            verifier.expected = rows
            pending = None
            for line in trace.decode('utf-8').splitlines():
                if line.startswith('QA_R200_APPLIED '):
                    if pending is not None:
                        raise ValueError('reference peripheral trace has overlapping input ticks')
                    pending = self.raw_record(line)[0]
                elif line.startswith('QA_NATIVE_STATE '):
                    if json.loads(line.split(' ', 1)[1])['tick'] != pending:
                        raise ValueError('reference peripheral trace lacks raw/state binding')
                    pending = None
                verifier.observe(line, pending)
            if pending is not None:
                raise ValueError('reference peripheral trace ends inside a tick')
            actual = verifier.verify()
            for key in ('actual_rows', 'observed_polls', 'poll_attempts', 'poll_results'):
                if recorded.get(key) != actual[key]:
                    raise ValueError('reference peripheral consumption differs from trace')
        finally:
            verifier.close()
        return [row for row in rows if row[0] <= through], dict(
            verification_sha256=proof_hash, trace_sha256=trace_hash,
            comparison_sha256=comparison_hash, origin=launch['origin'], source=launch['source'])

    def prepare(self, args, trial, environment, limit):
        environment.pop(ENV, None)  # Never inherit or borrow the reference's extra tape.
        path = getattr(args, 'peripheral_input_tape', None)
        origin = getattr(args, 'peripheral_input_origin', None)
        source = getattr(args, 'peripheral_input_source', None)
        historical, evidence = self.reference_prefix(args.reference, args.through_tick)
        if path is None:
            if historical:
                raise ValueError('explicit peripheral tape must retain the authenticated prefix')
            if origin is not None or source is not None:
                raise ValueError('peripheral origin/source requires --peripheral-input-tape')
            return self.metadata
        if origin not in ('ordinary-window', 'authored-test'):
            raise ValueError('explicit peripheral input origin is required')
        if (origin == 'ordinary-window') != (source is not None):
            raise ValueError('ordinary-window requires --peripheral-input-source process.json; authored-test does not')
        data, value = self.capture(path)
        self.expected = self.rows(data)
        if any(row[0] > limit for row in self.expected):
            raise ValueError('extra peripheral inputs must fit the tick cap')
        retained = [row for row in self.expected if row[0] <= args.through_tick]
        if retained != historical:
            raise ValueError('extra peripheral inputs must follow the old comparison prefix or exactly retain authenticated polls')
        self.first_changed_tick = next((row[0] for row in self.expected if row[0] > args.through_tick), None)
        archived = trial / 'peripheral-input.txt'
        with archived.open('xb') as stream:
            stream.write(data)
        _, copied_hash = self.capture(archived)
        if copied_hash != value:
            raise ValueError('archived peripheral tape differs')
        self.metadata = {'enabled': True, 'origin': origin, 'input': str(Path(path).resolve()),
                         'input_sha256': value, 'archived_input': str(archived),
                         'expected_polls': len(self.expected), 'historical_input_samples_added': 0,
                         'scope': 'Independent extra polls; excluded from the old frame-tape verification'}
        if source is not None:
            self.metadata['source'] = self.ordinary_source(source, trial)
        else:
            self.metadata['source'] = {'declaration': 'Authored test input; not historical Windows observations'}
        if historical:
            if origin != evidence['origin'] or self.metadata['source'] != evidence['source']:
                # Archive location is incidental; original recording hashes bind provenance.
                keys = ('process_sha256', 'stderr_sha256', 'stdout_sha256', 'exe_sha256', 'scope')
                if (origin != evidence['origin'] or origin != 'ordinary-window'
                        or any(self.metadata['source'].get(k) != evidence['source'].get(k) for k in keys)):
                    raise ValueError('retained peripheral input provenance differs from reference')
            self.metadata['retained_prefix_polls'] = len(historical)
            self.metadata['reference_evidence'] = evidence
        self.apply_environment(environment)
        self.unchanged()
        return self.metadata

    def apply_environment(self, environment):
        environment.pop(ENV, None)
        if self.metadata['enabled']:
            environment[ENV] = self.metadata['archived_input']

    def observe(self, line, pending_tick):
        if line.startswith('QA_PERIPHERAL_INPUT '):
            rows = self.rows(line.split(' ', 1)[1].encode('ascii'), len(self.observed),
                             self.observed[-1][0] if self.observed else 0)
            if len(rows) != 1:
                raise ValueError('expected exactly one actual peripheral poll per log record')
            row = rows[0]
            if pending_tick != row[0]:
                raise ValueError('peripheral poll lies outside its raw/state tick')
            self.observed.append(row)
        elif line.startswith('NATIVE_SOFT_RESET_STEP '):
            row = json.loads(line.split(' ', 1)[1])
            if row.get('pc') == '002BE200':
                if pending_tick != row.get('tick') or type(row.get('status')) is not int or row['status'] not in range(4):
                    raise ValueError('peripheral result lacks its actual tick binding')
                self.attempts.append(row)

    def verify(self):
        self.unchanged()
        if self.observed != self.expected:
            raise ValueError('actual peripheral polls differ from the explicit extra tape')
        successes = [row['tick'] for row in self.attempts if row['status'] == 0]
        if successes != [row[0] for row in self.observed]:
            raise ValueError('peripheral success results differ from actual sampled polls')
        result = ('not-reached' if not self.attempts else 'provider-boundary'
                  if any(row['status'] for row in self.attempts) else 'verified-extra-polls')
        return dict(self.metadata, result=result, observed_polls=len(self.observed), actual_rows=self.observed,
                    poll_attempts=len(self.attempts), poll_results=self.attempts,
                    input_identity_unchanged=True, historical_input_samples_added=0)
