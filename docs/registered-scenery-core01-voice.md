# Registered amplified scenery CORE01 voice

Frozen integration 6c2e9c2 passes the old R101 271CF8 stop and reaches 002CE588 at tick2231. The recorded failure is bank0/program1/part-1/flags0, cEm202 runtime227, stamp9, state1101/phase0/variant0. This is the original 271D5C cue submitted by game_enemy_move's damage phase17 after the amplified effect. It is separate from the ledger Take sound.

The existing core_critical_sequence service already maps the exact CORE01 program descriptor to stereo AFD row26 in se/core.afs, through the original ADX decoder and existing playback/update/owner-release path. Its R101 admission only recognized state0001 and room/stamp identities. Registered scenery reaction1101 was excluded before sample loading.

This change admits registered cEm202 models in reaction1101 phase0/variant0. Published EMS/resource/model ownership, typed/raw vtable and canonical root validation come from gh_enemy_entry_model_is_registered. The existing amplified sequence100 marker, bank0/program1/part-1, complete 48-byte CORE descriptor match, AFD/archive validation and all playback/update checks remain required. No room/stamp exception, sample, synthesized sound or game behavior is introduced. Other previously supported actor cases remain unchanged.

Focused validation uses actual R100 and R101 EMS owners. Each owner submits the existing stereo CORE01 sample: 130514 frames at48000Hz, interleaved PCM FNV-1a 238DEF179410170F, 260557 nonzero samples. Owner/publication, identity, sequence flag, phase and descriptor mutations reject; update does not resubmit, release clears the model borrower, and gameplay MT is unchanged. The preexisting ADX suite independently checks the same AFD26 decoded PCM against the original archive. CORE85 and A0 suites also pass. Test transport records submissions without opening a Windows device; ordinary Windows continuation beyond2231 remains untested here.

Local evidence, excluded from the published diff:
- .work/verification/registered-scenery-three-rooms-6c2e9c2-dec02/r101-carrier
- .work/verification/r101-core01-6c2e9c2-dec02-final.json
