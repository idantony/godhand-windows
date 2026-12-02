# Test-process Windows session volume

Test launchers explicitly pass GODHAND_TEST_VOLUME_PERCENT=10 to child
processes. The host applies one absolute ISimpleAudioVolume scalar and reads
it back before PCM is queued. It changes only sessions whose single-process
PID equals the current process. Existing mastering gains, PCM mute, endpoint
volume and other processes remain under their existing controls.

The opt-in is parsed as unsigned ASCII decimal0..100. Missing means an early
no-op, including no COM activation and no reset of Windows mixer settings.
Windows may retain its existing per-application mixer preferences across runs;
the ordinary host does not force that preference to1. Malformed values,
failed Set/Get, a mismatching readback, or no current process session stop the
new output before playback. System/shared multi-process sessions are excluded.

The hooks cover the common XAudio2 factory, ADX/BGM waveOut open, and Movie0
waveOut open. Tests opening waveOut directly use the same hook. No separate
0.1 mastering/waveOut gain is added, so an external test monitor setting the
same session scalar does not compound attenuation. Mastering gain0 and the
existing zeroed WinMM PCM mute stay silent.

Each real successful hook emits one stderr NATIVE_TEST_SESSION_VOLUME JSON
with status=applied,requested_percent,actual session_gain,pid,backend
(xaudio2/adx/movie),matched_sessions,readback_count,min_session_gain,
max_session_gain and muted_sessions. Error records contain native_hresult
and reason; stdout retains its prior meaning.

CPU QA deliberately supplies a silent WinMM transport. Its own header injects
a classifier for a dedicated static fake handle. Only that explicit identity
can emit status=not-device/reason=cpu-winmm-sink,matched_sessions=0, with no
hardware or10% claim. The ordinary classifier is always false. Every unknown
or erroneous real waveOutGetID fails closed. Real XAudio2 still receives the
session guard in the CPU QA process.

Directed validation: parser/no-env no-device test; real XAudio2 confirms
session0.1 while mastering starts at1 and remains0 after mute; nonzero PCM
with muted mastering reaches real queue completion. ADX and Movie0 tests
confirm session readback0.1 and actual muted WinMM completion/pause/EOF.
These prove API transport and silence. They do not establish audible output,
WASAPI loopback recording or acoustic recording.
