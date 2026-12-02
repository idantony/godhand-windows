# Native sound warm start

The Windows host calls `gh_sound_warm_start_002c9f58` after closing the three registry-backed sound heaps and finishing the music and sound-effect decoder providers. It keeps the continuation, registry, controller, event channel, BGM manager and voice engine alive across calls.

1. The controller restores its event masks, listener origin and matrix, and recent-sound ring. The BGM manager resets its mapped +44 and +128 fields. The original +12C field currently has no native consumer.
2. The persistent heap at 602F80 reopens. The room heaps reopen at later stages. CORE, PL00 and BGM0 are loaded separately.
3. The existing BGM manager and external ADX sound-effect provider recover their keys and volume table from the user's executable. A decoder opens its output device when a real request starts. The XAudio2 mastering voice, mute, output mode and six game gains survive shutdown and reinitialization.
4. The controller sets its selected group to -1, then passes the two group-0 rows from the disc to the 3749D8 record writer. Each validated row becomes pending. The group selection changes to 0 after both stores succeed. A retry resumes at the failed stage.
5. The host enables event audio output. During the next sound driver update, 374B00 copies the two full pending records to the published table. Hardware-equivalent wet routing and reverb rendering require separate DSP verification.

The muted real-disc fixture exercises incomplete shutdown, retained allocations, decoder rebind, a rejected second effect row and retry on the same owners. It checks all 48 sound banks and both music tables before the fixture explicitly reloads its playback data. The BGM and event providers then submit real muted ADX audio. The Windows per-process session remains at 10% for device tests.
