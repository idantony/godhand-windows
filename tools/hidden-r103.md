# Hidden native R103 keyboard check

This Windows-only driver uses a trusted, archived **native** executable and a
two-slot R103 reference under the active work root's `verification` directory.
Use the clean source snapshot that built the executable. Supply the SHA-256 of
its native receipt from a trusted build record. Use local ISO and FFmpeg paths.
On a detached worktree set `GODHAND_WORK_ROOT` to the existing work root.

```powershell
python -B tools/run-hidden-r103.py "$cases/trial01" --receipt "$archive/native/receipt.json" --receipt-sha256 $receiptHash --snapshot "$snapshot/analysis/source-snapshot.json" --reference "$cases/reference" --iso $iso --ffmpeg $ffmpeg
python -B tools/check_hidden_r103.py "$cases/trial01"
```

The case must be new. The reference needs a private `profile` and matching
`launch.json` with `card_before`. The driver copies that profile, starts only a
new hidden, software-muted process with the 10% session guard, and posts keys
to its own hidden window. An existing save directory is never a launch target.
No foreground switch or global input is used. Leave physical controllers idle.

The route selects Load and Continue, moves forward for 12 observed ticks,
presses Square from idle and captures the native backbuffer before Present.
Optional `--forward-ticks 45` extends the approach (range 1–90). A longer
approach can change the encounter and may fail the idle or capture checks.
An attack action does not prove damage. The cap and watchdog are failures.

Add `--first-hit` to the run command to wait in idle until a first-wave
runner comes within 3.4 world units. This distance schedules a key press.
It is not a hit test. The checker follows the same room epoch, handle,
kind, dependency and stamp from control through the captured presentation.
It requires a close enemy HP drop and reaction during uninterrupted Square,
then a matching backbuffer bracket. This is observational evidence for the
opening attack. It does not identify the game's internal damage caller.
Use `python -B tools/check_hidden_r103.py CASE --require-first-hit` to
reject attack-only evidence explicitly.

The second command only reads private evidence. It checks the original
inputs, roster, gain, card hashes, frame bracket and normal close. Local
receipts are unsigned. Keep the original driver and helper unchanged for
rechecks. For an earlier driver version, pass `--legacy-driver PATH` to hash
the original archived driver without importing it. This explicit hidden run does
not certify the zero-argument launcher, physical controller or audible output.

Run the offline tests with `python -B tests/tools/test_hidden_r103.py`.
