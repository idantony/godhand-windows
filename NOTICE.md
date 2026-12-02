# Sources and attribution

The RNG and boot reconstruction in `src/core` derives from
[LucasPicoli/god-hand-decomp](https://github.com/LucasPicoli/god-hand-decomp),
commit `eaae18d0dfab1f9a0df276ae5ca1581ad326faf3`, under the MIT license.
The upstream copyright notice and license are retained in
`src/core/LICENSE.upstream`. Native adaptations are identified in the source
and provenance notes.

The native OM310 rocking-object adapter in `src/core/game_om_frame.c` also
ports MIT-licensed code by Lucas Picoli and the god-hand-decomp contributors.
Its source is [func_0018F618 at 0e4ab641](https://github.com/LucasPicoli/god-hand-decomp/blob/0e4ab641d3f642e9f168b8f60452910f512a5f25/src/cod/0018f618.c).

`src/platform/disc.c` is an independent implementation informed by the verified
ISO9660/AFS/FST layout and that project's MIT-licensed format research.
`src/rooms/r207.c` reconstructs the small room module from the user's own input;
its evidence is generated and retained locally, separately from this repository.

The project follows the source-recovery and platform-porting approach documented
by [OpenGOAL](https://opengoal.dev/). No OpenGOAL source is included here.
Portable development dependencies are downloaded or installed separately;
their licenses remain with those distributions, which are not committed.

The project license covers project code, not the original game's assets or
trademarks. This repository contains no ISO, executable game binary, extracted
assets, BIOS, Sony SDK or keys. Running disc-dependent analysis requires the
user's own game data. The private local analysis directory is not published.
