#ifndef GH_AUDIO_EFFECT_CONFIG_H
#define GH_AUDIO_EFFECT_CONFIG_H
#include "audio_events.h"
#include "disc.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Typed native counterpart of the complete 0x20-byte SDE core record.
 * Addresses are retained values, never host pointers. No DSP/device action. */
typedef struct {
 uint16_t type,flags,left,right,field08,field0a;
 uint32_t mask,lookup_value;
 uint16_t core,retained16[5];
} gh_audio_effect_record;
typedef struct {
 uint16_t type,flags,left,right,field08,field0a;
 uint32_t mask;
} gh_audio_effect_parameters;
typedef struct {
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
#ifdef __cplusplus
}
#endif
#endif
