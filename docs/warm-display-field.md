# Native warm display field mapping

Original30ACE4 calls395398(0);30ACF0 stores its result only at Work+214.
30AD10 separately clears20 bytes at747A2C. This adapter never does that clear.
The supplied ELF3F8560 starts with GParam inter=1,out=2,ff=1; ResetGraph calls
2BE180,2BE198 and30B3B4 also pass inter=1. Matching MIT upstream00395398.c
and003951F8.c at0e4ab641 agree with the actual instructions. SyncV always waits:
without a callback it invokes3B0130; with one it invokes3B01C0. Only inter=1
returns CSR FIELD bit13; other modes return1 after the wait. The original
30B148 interrupt also latches CSR FIELD into Work+214 at each vblank.

Actual downstream30B8BC reads Work+214;30B954 masks bit0 and30B984 chooses
the draw-environment buffers Work+3F0/+470 or Work+280/+300, calling396048
and3960D0 with the same coordinate arguments. This is display packet selection.
30C5D8 also loads it into s4, but a complete use through the remaining packet
builder is not yet established. Neither observation proves PS2 scanout phase.
The existing native CopyBase0 surface operation works on progressive pixels,
without a CSR field dependency; no pixel-equivalence claim is made here.

`gh_display_field_wait(window, &sample)` queries the actual DWM cRefresh counter,
waits for both cRefresh and the reported qpcVBlank to advance, and preserves
their before/after values and
reported refresh ratio. QPC only bounds a1-second timeout: no parity is derived
from elapsed time, game tick, frame ordinal or assumed monitor rate. It creates
no window, submits no pixels, changes no mode and does not acquire focus.
An optional HWND must be live and belong to the caller's thread. Dynamic loading
uses only the Windows system directory; the provider remains loaded for process
lifetime because unloading it was observed to reset this process's counter epoch. Errors leave the output unchanged.

This is explicitly a **whole-desktop composition-counter mapping** for native
progressive double buffering, including multi-monitor desktops. It is not the
window output's hardware vblank, nor PS2 CSR parity. Microsoft requires the DWM
query's HWND to beNULL on Windows8.1 and later. Existing bitblt windowed swapchains
cannot supply DXGI frame statistics; IDXGIOutput frame statistics require
fullscreen. No fullscreen switch or artificial multi-monitor rejection is used.

After all prior warm30B728 operations finish, the host callback can obtain this
sample and invoke `gh_display_field_latch_0030acf0(&work, inter_mode, &sample)`.
That consumer validates source/counters/rate, then writes exactly four bytes at
+214: actual DWM count mod2 for original inter=1, otherwise original constant1.
Do not call the existing elapsed-field counter and label its parity as observed.
Do not proceed on timeout, unavailable DWM, invalid HWND, refresh-rate change or
counter discontinuity. The host exposes `gh_startup_host_set_display_field_sampler(h, fn, context)`;
`fn(context, tick, inter_mode, out)` supplies an explicit actual or recorded
sample. Bind it before tick0 on the owner thread; a different replacement is
rejected. `gh_startup_host_display_sync_0030ace4(h, inter_mode, frontier)` calls
that provider and the real+214 consumer. OK succeeds; UNAVAILABLE preserves the
395398 boundary; ARGUMENT, TIMEOUT and DISCONTINUITY are failures. The default
has no provider. The ordinary Windows main binds its actual HWND to this native
desktop sampler. The warm-root call order is still owned by its caller.
QA/TRACE emits NATIVE_DISPLAY_FIELD_LATCH after consumption, including an actual
Work+214 readback, counter provenance, tick/inter_mode and successful-consumption
ordinal. A failed callback never changes Work and does not advance the ordinal.

CPU QA must provide an explicit recorded sample (sourceRECORDED_DWM), retaining
the ordinary record's actual counter/rate evidence; there is no automatic device
query or guessed sample in CPU QA. The caller must bind that sample to the
correct recorded call/context and report missing/extra rows. This file does not
implement a tape parser or silently upgrade older recordings lacking the sample.

The new native `display-field` test checks both parities, non-interlace return1,
unknown/missing source/rate, stalled counters and exact Work write extent.
Its optional `--device` performs only a real DWM timing query/short wait; status
unavailable is reported as unsupported, not successful sampling. Neither test
starts the game, creates a window, plays audio or proves a warm title transition.

## Explicit CPU replay inputs

The formal `tools/replay-startup-cpu-case.py` runner accepts two mutually
exclusive options. Without either, CPU QA does not install a sampler and retains
the existing missing-sample boundary. The choice is never inherited from the
reference launch.

- `--qa-refresh-native`: query the real local desktop DWM provider at each actual
  host field-latch call. This creates no window and requests no focus or graphic
  presentation. It is a **new local measurement**, not the display timing of an
  older controller recording. Unavailable DWM, timeout or invalid progression
  does not create a replacement sample.
- `--qa-refresh-recorded FILE`: consume an explicit recorded-DWM tape in ordinal,
  host-tick and inter-mode order. No real DWM query runs in this mode. Missing,
  extra, wrong-context or invalid rows fail verification. Original refresh and
  qpcVBlank values are retained; no frame number, elapsed QPC or counter editing
  supplies a different phase.

To compare the two possible native field mappings, select actual even/odd
observations from a native provider log (or a previous successful
`QA_DISPLAY_REFRESH_SAMPLE` with source1). For each alternative, create a fresh
tape, binding it explicitly to the call tick and inter-mode under test:

```powershell
python -B tools/prepare-display-field-tape.py --source REAL_DWM_LOG --destination phase0.txt --tick ACTUAL_CALL_TICK --inter-mode 1 --phase 0
python -B tools/prepare-display-field-tape.py --source REAL_DWM_LOG --destination phase1.txt --tick ACTUAL_CALL_TICK --inter-mode 1 --phase 1
```

The helper selects an existing matching observation; it cannot flip its counter
or manufacture a missing phase. Its receipt preserves the donor path/hash and
sample. The target context is an explicit **new QA binding**, not a claim that
the historical pad tape recorded that sample. The tape header contains
`GODHAND_DWM_FIELD_TAPE_V1 SOURCE_LOG_SHA256`; each decimal row contains ordinal,
tick, inter-mode, refresh-before, refresh-after, qpcVBlank-before, qpcVBlank-after,
rate numerator and denominator. Direct probe flags must be at the command tail.

`launch.json` records the chosen mode/source/tape hash and planned contexts.
`QA_DISPLAY_REFRESH_SAMPLE` records actual consumption and full source counters;
`NATIVE_DISPLAY_FIELD_LATCH` records the independent host `Work+214` readback.
The runner checks both records field-for-field, the resulting bit and the final
planned/consumed count, writing them to `verification.json`. A live request that
never reaches a latch reports `not-reached`, not successful measurement. These
checks do not establish PS2 CSR phase, window-output vblank, presentation or any
new gameplay coverage.

Official API contracts:
- https://learn.microsoft.com/en-us/windows/win32/api/dwmapi/nf-dwmapi-dwmgetcompositiontiminginfo
- https://learn.microsoft.com/en-us/windows/win32/api/dwmapi/ns-dwmapi-dwm_timing_info
- https://learn.microsoft.com/en-us/windows/win32/api/dxgi/nf-dxgi-idxgioutput-getframestatistics
- https://learn.microsoft.com/en-us/windows/win32/api/dxgi/nf-dxgi-idxgiswapchain-getframestatistics

The real-device probe exposed two traps before acceptance. Repeated DLL unload
reset the observed counter epoch; retaining the same provider fixed that. Also,
cRefresh could advance while qpcVBlank remained unchanged on back-to-back calls.
The accepted adapter therefore requires both counters to advance, and the test
checks two consecutive real waits rather than treating one query pair as proof.
The qpcVBlank check detects a new reported boundary; it never supplies parity.
