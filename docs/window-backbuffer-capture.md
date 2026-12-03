# Opt-in actual Windows backbuffer capture

PrintWindow does not reliably retrieve this application's private-desktop D3D
content. The existing gh_window_readback API reads the presenter target, and
startup QA captures its queued source pixels. Neither was an external ordinary
window screenshot interface.

For a test process only, set GODHAND_WINDOW_CAPTURE_DIR to an existing absolute
output directory. With the variable absent, no request polling or diagnostic GPU
readback occurs. Do not set it on unrelated applications. The diagnostic never
creates/shows a window, changes rendering, injects input or changes audio.

Atomically publish ASCII request.txt containing a positive uint64 decimal token
and LF or CRLF. Prefer an exact byte write (`write_bytes(b'1\n')`) to avoid
platform-dependent text translation. Both `31 0A` and `31 0D 0A` are accepted;
extra lines, signs, spaces, NULs, truncation, zero and uint64 overflow fail.
On the next real window presentation, the presenter
copies GetBuffer(0) into its existing staging texture BEFORE Present can discard
it. This is the actual RGBA8 swapchain buffer, including aspect-fit/letterbox
pixels at current client dimensions. It does not redraw the scene or read other
windows. Each increasing token is consumed once; malformed requests are reported
and skipped, repeated/older tokens are ignored. Existing capture files are never
overwritten. Failed read/write is logged without aborting the normal presentation.

Wait for backbuffer-1.json and backbuffer-1.rgba, and validate JSON status captured,
source swapchain-backbuffer-before-present, token1, positive width/height and
present_serial, formatRGBA8, bytes=width*height*4, plus actual RGBA file length.
Capture happens before Present: this is not proof of compositor display success
or a desktop screenshot. Retain process logs/input evidence separately.

Export using the existing PNG code:

    python tools/export-startup-capture.py --window-backbuffer --proof CAPTURE_DIR/backbuffer-1.json --output frame.png

The exporter checks dimensions/provenance and reports raw/PNG SHA256. Output must
not already exist. The driver should preserve both originals and its hashes.
The hidden window-qa test optionally accepts CAPTURE_DIR after ISO: prepare token1
before launching, set the environment, then it proves actual backbuffer bytes
match the known synthetic shader output including black bars and do not change
when the same request survives later presentations. No original game is run.
