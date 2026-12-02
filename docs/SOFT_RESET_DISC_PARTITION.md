# Soft reset archive partition service

The actual patched ELF `001FFBF0` calls `322AF8(0, path, 0, 580D80)`.
`322AF8 -> 322B60 -> 322C18 -> 322C68` selects the filename-based,
32-bit directory registration path. This loads partition 0; it does not close
`_DATA.AFS`. Zero means the load was accepted; original middleware returns
negative errors on invalid arguments, parallel loading, open/read failure.
The caller sets its loading byte and polls `323000(0)` until state 3, yielding
through its existing SyncV service between unfinished polls.

`323000 -> 323038 -> 323050` checks the actual temporary reader status,
reads and validates the AFS header, consumes directory records, and calls
`322F18 -> 323AA0` to close the temporary reader on completion/error. The
registered directory in `580D80` survives; the shared ISO/FST and other audio
partitions are distinct owners. The actual disc has 1445 entries, directory
11568 bytes; every next offset equals the previous offset plus its size rounded
to 2048. No whole AFS payload needs loading or extraction.

## Native interface

`gh_disc_file_open_root` resolves a root file against the already open ISO,
then obtains an independently owned read-only handle to that same actual file.
Windows uses `ReOpenFile` on the existing file object, checks volume/file ID
and size, then uses explicit OVERLAPPED offsets. POSIX uses `dup` and `pread`.
It never reopens a user pathname. Parent/child reads do not share position;
either owner can close first. Its bounded region remains valid independently
of the parent index. `gh_disc_file_close(&reader)` is idempotent.

`gh_disc_partition_create` owns a native directory and generation, separate
from guest ABI buffers. `request(partition, disc, 0, "_DATA.AFS", &token)`
opens a real bounded reader and returns `GH_DISC_OK` only when accepted.
`poll(partition, 0, &state)` performs at most one actual 2048-byte read per
call. State 2 remains pending, state 3 means the full bounded directory was
read/validated and the temporary reader closed. Errors remain state 4;
no unconditional completion is supplied. This is local synchronous I/O adapted
to explicit polling, not a claim about PS2 DMA/field duration. Host integration
must use its existing cross-frame wait; this library neither advances game
ticks nor calls SyncV.

Successful publication allows `member(token, index, &offset, &size)` using
original AFS-relative byte values. Accepted replacement retires the old directory
and increments generation, including failed replacement; busy/invalid arguments
leave it unchanged. Release cancels pending I/O ownership or retires the loaded
directory, invalidates old tokens, and is idempotent. It never closes the shared
`gh_disc`, resets FST, releases unrelated sound archives, or touches memory cards.
Caller must not reuse pointers/tokens after destroying their owner.

The public errors are native `gh_disc_error`, not fabricated CRI negative
return values. The integration must preserve any error as an explicit boundary;
it must not equate a pre-existing FST index with a successful partition request.
Only the proven filename/32-bit AFS path is implemented, not generic CRI RPC,
compressed directory variants, or hardware timing. Unknown format/range fails.

## Verification

`build-native.py --focus disc-partition` uses the user's ISO read-only and a
small authored ISO fixture. It checks real six-poll/11568-byte loading,
all 1445 raw directory pairs, original R207 payload read through the published
member, stale/wrong owner tokens, reload/release/cancel, stable format/I/O
failure, bounds, interleaved parent/children and either close order. A pathname
replacement fixture proves an old child still reads its original file while
a new owner sees the replacement. No gameplay/title return is claimed.
