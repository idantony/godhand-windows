#ifndef GH_AUDIO_EFFECT_CONFIG_H
#define GH_AUDIO_EFFECT_CONFIG_H
#include "audio_events.h"
#include "disc.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Typed native counterpart of the complete 0x20-byte SDE core record.
 * +0C mask is the SPU2 effect work-area inclusive END address, not a voice
 * wet-send mask. Addresses are retained values, never host pointers.
 * No DSP/device action. */
typedef struct {
 uint16_t type,flags,left,right,field08,field0a;
 uint32_t mask,lookup_value;
 uint16_t core,retained16[5];
} gh_audio_effect_record;
typedef struct {
 uint16_t type,flags,left,right,field08,field0a;
 uint32_t mask;
} gh_audio_effect_parameters;
typedef struct gh_audio_effect_config {
 gh_audio_effect_record pending[2],published[2];
 gh_audio_effect_parameters group0[2],room_groups[3][2];
 uint32_t lookup[10];
 int32_t group;
 uint8_t initialized;
} gh_audio_effect_config;
/* Cold BSS/377CB8 state, group=-1 as assigned by 2C9F58. Parameter tables
 * come from the caller's immutable ELF32 MIPS image. Failure leaves out intact. */
gh_voice_status gh_audio_effect_config_from_elf(gh_audio_effect_config *,const void *,size_t);
gh_voice_status gh_audio_effect_config_from_disc(gh_audio_effect_config *,gh_disc *);
/* 3749D8: validates BEFORE writing; retains the remainder of the 32-byte row. */
gh_voice_status gh_audio_effect_store_003749d8(gh_audio_effect_config *,int,
 const gh_audio_effect_parameters *);
/* ELF 44CCC0 has four pairs of rows. 2CA390 commits each successful
 * row immediately and publishes the group number after both stores. */
gh_voice_status gh_audio_effect_select_002ca390(gh_audio_effect_config *,uint32_t);
gh_voice_status gh_audio_effect_group0_002ca390(gh_audio_effect_config *);
/* 374B00: complete two-record snapshot, deliberately separate from store.
 * This is publication to a native consumer, NOT rendering or RPC success. */
gh_voice_status gh_audio_effect_publish_00374b00(gh_audio_effect_config *);

/* Recovered routing/data preconditions only. These APIs do not render a wet
 * signal, consume a voice or acknowledge a driver command. A native renderer
 * must keep ordinary PCM wet sends strict until it consumes this plan. */
typedef struct {
 uint16_t descriptor_flags0c,external_index28;
 uint8_t seh_selected,pcm_wet,external;
} gh_audio_reverb_selection;
/* Original2CE618..674: flags18 bit0, Work5E4 bit08000000 and SEH==1.
 * +28 is the external ADX sequence index, NOT the reverb core. */
gh_voice_status gh_audio_reverb_select_002ce618(const uint8_t descriptor[48],
 uint32_t flags18,uint32_t system_flags5e4,uint8_t seh,gh_audio_reverb_selection *);
typedef struct gh_audio_reverb_route {
 gh_audio_effect_record effect;
 uint32_t work_start,work_end,work_bytes;
 uint16_t return_left_q15,return_right_q15;
 uint8_t core,voice,wet_send;
} gh_audio_reverb_route;
/* IOP33A4/3440 ->2DDC..2E24. Hardware links0..47 are two groups of24;
 * external ADX links48..50 use their paired source instead. type0 genuinely
 * disables both VMIXEL/R. +0C is the effect work-area END, not a voice mask.
 * Requires the published pair; pending group selection is not publication. */
gh_voice_status gh_audio_reverb_route_000033a4(const gh_audio_effect_config *,
 const gh_audio_reverb_selection *,unsigned hardware_link,gh_audio_reverb_route *);
typedef struct gh_audio_spu2_reverb_preset {
 uint16_t registers[32];
 uint32_t work_bytes;
 uint8_t type,loaded;
} gh_audio_spu2_reverb_preset;
/* Bounded same-disc libsd ordinal17hex/C2C and4DE0 table recovery. No IRX
 * loading/execution. Raw32-register preset for fixed modes0..6/9 only;
 * dynamic Echo/Delay7/8 parameter transforms remain strict. This is data for
 * a future shared stereo feedback DSP; it is not an acoustic substitute. */
gh_voice_status gh_audio_reverb_preset_from_disc(gh_disc *,unsigned type,
 gh_audio_spu2_reverb_preset *);
#ifdef __cplusplus
}
#endif
#endif
