# Registered EM0A charge sequence sound

The physical R100 turn route reached update2998 after the restored charge
Move224090. Its published EM02/EM0A actor (dependency20A) emitted logical bank1,
decimal program18 from row95C/960, frame5. The original SEQ also emits the same
fixed program at frame13; both have flags0 and variations0.

The original `se/em0a.ses` program18 selects sample13, offset5BE0, 16000Hz,
ADSR80FF/5FCB. Its descriptor uses gain80/80, pan64, pitch range-128..128,
curve preset4, duplicate age5. The official PS-ADPCM decoder consumes8832bytes
and produces15456frames. Program17/sample12 references the same original
encoded sample with a different curve preset7. This establishes sample identity;
no auditory classification is claimed. Decimal18 is distinct from program0x18,
the existing slide service.

The service reuses the existing attached sequence proof, enemy bank resolver,
sample decoder, pitch/envelope/position processing and native output transport.
Admission requires the canonical live pending SEQ request, the registered model,
resolved registry bank, original row960 sequence, and charge1A phase3 variant0
without a held weapon. An admitted voice retains its resource origin across
later action selection and still validates its exact descriptor and sample.
No room or actor stamp is used as permission. Unproven alternate rows remain
unsupported.

`game-registered-seq-sound` adds a real R100 room request and factory instance,
loads the actual EM0A bank through the existing DVD/registry services, binds
the authored row and invokes the actual SEQ consumer. It verifies nonzero PCM
after a deferred callback and a subsequent actor-state change, rejects copied
requests/wrong banks/lost publication, descriptor/sample mutations, and wrong
phase/variant/weapon mode without consuming MT. The legacy registered cases
remain in the same test. `se-adx-sequence` covers the existing PCM families.
Linking the new fixture against the previous voice module fails at2CBF78,
demonstrating the new case detects the missing production binding.

Private descriptors, source/build receipts and physical replay comparisons are
archived under `.work/verification/registered-em0a-charge-voice-dec02`.
