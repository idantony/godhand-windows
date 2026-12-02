# Registered SEQ logical-bank sound adapter

The f22c99d R101 recording stops at tick2211 in the attached duplicate guard,
with actual bank9/program5 on registered runtime227, state1600/phase1. The
existing sound implementation already supports this finite attack descriptor
family (programs4..7), its PCM/envelope, dynamic bank, channel and duplicate
semantics. This change reuses that implementation; it adds no new sound data,
DSP format or game action.

The motion request contains logical bank1. The actor-attached bridge resolves
it through the original enemy bank provider before submitting the voice.
Previously the SEQ proof consumer compared logical1 to actual9 and discarded
that proof. The new resolved entry validates the registered pending SEQ, the
same audio registry and original bank provider result. The existing entry
remains compatible and cannot grant the new resolved-source permission.

For the already supported EM27 attack descriptor family, the copied admitted
origin replaces room/stamp/action-state admission. It requires the registered
owner/resource, root part, authored logical bank1, known source programs4..7,
known variation count and zero source flags. The existing descriptor and sample
checks still determine whether the actual format is supported. Requested and
selected programs, variation draws, duplicate handling, sample offsets,
11025Hz rate and existing ADSR/channel processing are unchanged.

Unknown bank mappings, copied or stale SEQ requests, lost registration,
unknown formats and unsupported parts/flags/delay retain rejection or their
existing original no-resource behavior. The SEQ proof also explicitly rejects
NULL resource storage before reading its header, including inconsistent owner
metadata that otherwise passes the published-pointer comparisons.

## Verification

`game-registered-seq-sound` loads the real R101 stamp9 and authored row138 SEQ,
then uses the production actor-attached bridge and bank provider. Three actual
preceding bank loads place the original EM27 sound resource in bank9. Authored
source5 selects5/slot4; source6 exercises both6/slot5 and7/slot6. All submit
nonzero original PCM through the recording transport after later action
selection. The test rejects a mismatched bank result, missing resolved origin,
copied SEQ, lost publication, unknown descriptor gain and unknown sample ADSR.
Existing CORE AE/8D, CORE AA/A0 and `game-enemy-6b-sound` checks pass, including
the existing4..7 descriptor-family cases.

This is native component/transport evidence. The unchanged full CPU input tape
and ordinary Windows executable must independently verify crossing tick2211.
Private receipts and logs: `.work/verification/registered-local-bank-f22c99d-dec02/`.
