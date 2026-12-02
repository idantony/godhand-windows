# Native startup fixture and the first frame

The actual patched ELF enters30AD08 on the first frame after30ACF0. At30AD0C
it forms747A2C (Work7474A0+58C), then calls memset3A52F0 with length14 at30AD10.
The30B088 back edge returns to30AD08. Thus flags598 is cleared before the first
GlobalTask visit, as on subsequent frames. A constructor flag80000000 cannot
select the alternate Startup branch while normal frame continuation is enabled.

The host regression now asserts the real missing-MC-consumer2AB0B8/state0 boundary
and the cleared transient bit. Alternate Startup registration remains covered by
all sign/language cases in test_startup_task.c and the non-continuation host case.

With explicit hardware-audio and Movie codec opt-ins, the Fade regression starts
from an absent private card path. It acknowledges the actual no-card error,
selects continue without saving, and confirms through normal input fields.
Real Movie0 decoding and muted device completion precede actual R020 initialization.
A CPU-only decoded-frame collector is not a display/rendering claim. Existing
scene collectors still reject the second visible Fade:307388 remains latched,
ready is suppressed and the previous complete scene serial is unchanged.
No game state or asset bytes are patched; no window or GPU is opened.
