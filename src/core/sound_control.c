/* Actual cSnd controller fields and initialization provenance, not a cold-zero
 * surrogate. Evidence analysis/sound-control-semantics.json. */
#include "sound_control.h"
#include <string.h>
static uint32_t word(const uint8_t *p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static unsigned half(const uint8_t *p){return (unsigned)p[0]|(unsigned)p[1]<<8;}
static gh_voice_status initial_word(gh_disc *d,uint32_t address,uint32_t *value)
{
 uint8_t header[52],ph[32],bytes[4]={0};uint64_t file_size=gh_disc_boot_elf_size(d);unsigned count;uint32_t phoff;
 if(file_size<52 || gh_disc_read_boot_elf(d,0,header,52)!=GH_DISC_OK)return GH_VOICE_BOUNDS;
 if(memcmp(header,"\177ELF\1\1\1",7) || half(header+18)!=8 || half(header+42)!=32)return GH_VOICE_UNSUPPORTED;
 count=half(header+44);phoff=word(header+28);if(count>128 || (uint64_t)phoff+(uint64_t)count*32>file_size)return GH_VOICE_BOUNDS;
 for(unsigned i=0;i<count;++i){
  if(gh_disc_read_boot_elf(d,(uint64_t)phoff+i*32,ph,32)!=GH_DISC_OK)return GH_VOICE_BOUNDS;
  uint32_t base=word(ph+8),files=word(ph+16),memory=word(ph+20),off=word(ph+4);
  if(word(ph)!=1 || address<base || (uint64_t)address+4>(uint64_t)base+memory)continue;
  uint32_t delta=address-base;if(files>memory || (uint64_t)off+files>file_size)return GH_VOICE_BOUNDS;
  for(unsigned j=0;j<4;++j)if((uint64_t)delta+j<files && gh_disc_read_boot_elf(d,(uint64_t)off+delta+j,bytes+j,1)!=GH_DISC_OK)return GH_VOICE_BOUNDS;
  *value=word(bytes);return GH_VOICE_OK;
 }
 return GH_VOICE_BOUNDS;
}
gh_voice_status gh_sound_control_from_startup(gh_sound_control *s,gh_disc *d,const gh_audio_registry *registry)
{
 gh_sound_control candidate={0};uint32_t bgm,ts_token;gh_voice_status error;
 if(!s || !d || !registry)return GH_VOICE_ARGUMENT;if(s->initialized)return GH_VOICE_UNSUPPORTED;
 if(!gh_audio_startup_ready(registry,0,0,0))return GH_VOICE_UNSUPPORTED;
 error=initial_word(d,0x5feea4,&candidate.unload_a4);if(error)return error;
 error=initial_word(d,0x5fee30,&candidate.field30);if(error)return error;
 error=initial_word(d,0x5feea8,&candidate.field_a8);if(error)return error;
 error=initial_word(d,0x5feeac,&candidate.flags_ac);if(error)return error;
 error=initial_word(d,0x5feeb0,&candidate.flags_b0);if(error)return error;
 error=initial_word(d,0x5fef3c,&bgm);if(error)return error;
 error=initial_word(d,0x5fee54,&candidate.previous_mask54);if(error)return error;
 error=initial_word(d,0x5fee2c,&ts_token);if(error)return error;
 if(ts_token)return GH_VOICE_UNSUPPORTED; /* no nativeTSnode maybeforgedfromguesttoken */
 /* Global heap ctor2CD9E8 invokes CloseAll(1,FFFF); all3 self380
  * originate in actual PT_LOAD BSS. Registry-backed sample allocation is the
  * explicit native replacement; no guest pointers or heap freelist copied. */
 {const uint32_t globals[3]={0x602f80,0x603310,0x6036a0};
  for(unsigned i=0;i<3;i++){uint32_t self;error=initial_word(d,globals[i]+0x380,&self);if(error)return error;if(self)return GH_VOICE_UNSUPPORTED;}
  candidate.room_heaps[0]=(gh_sound_heap_registry_owner){registry,0x6036a0,1,0};
  candidate.room_heaps[1]=(gh_sound_heap_registry_owner){registry,0x603310,1,0};
  candidate.startup_heap=(gh_sound_heap_registry_owner){registry,0x602f80,1,0};
 }
 /* Validate decisive actualboot instructions before applying postconstructor
  * values that differ from ELF BSS. Constants are primarycode signatures,
  * not a guestinstruction runtime or an invented successfulRPC reply. */
 {static const uint32_t checks[][2]={
  {0x2cd9ec,0x24040001},{0x2cd9f4,0x0c0b3668},{0x2cd9f8,0x3405ffff},
  {0x2c9e88,0x0c0dd5c0},{0x2c9e8c,0x24040001},
  {0x2c9e90,0x2402007f},{0x2c9e94,0x2403005a},
  {0x2c9e98,0xa7a30008},{0x2c9ea4,0xa7a20000},
  {0x2c9ea8,0xa7a20002},{0x2c9eb0,0xa7a2000a},
  {0x2c9ec8,0x97a40002},{0x2c9ecc,0x97a20008},
  {0x2c9ed0,0x97a3000a},{0x2c9ed8,0x87a50000},
  {0x2c9f20,0xe6020008},{0x2c9f24,0xe6030014},
  {0x2c9f28,0xe6000004},{0x2c9f2c,0xe6010010},
  {0x2c9f30,0xe6020000},{0x2c9f38,0xe603000c},
  {0x2c9f84,0x3c078000},{0x2c9fb8,0xae070050},
  {0x2c9f5c,0x44800000},{0x2c9f70,0x3c013f80},{0x2c9f74,0x44810800},
  {0x2c9fc0,0xe60000c0},{0x2c9fc4,0xe60100cc},
  {0x2c9fc8,0xae07005c},{0x2c9fcc,0xae070058},
  {0x2c9fd0,0xe60000c8},{0x2c9fd4,0x0c0c2968},
  {0x2c9fd8,0xe60000c4},{0x2c9fdc,0xae000110},
  {0x2c9f7c,0x3c050060},{0x2c9f90,0x24a5eff0},{0x2c9fb0,0xae05003c},
  {0x2c9fe0,0x2404ffff},{0x2c9fe4,0x26020160},{0x2c9fe8,0x2403000f},
  {0x2c9ff0,0xa4440002},{0x2c9ff4,0x2463ffff},{0x2c9ff8,0xa4440000},
  {0x2c9ffc,0xac400004},{0x2ca000,0x0461fffb},{0x2ca004,0x24420008},
  {0x2ca00c,0xae0001e0}};
  for(unsigned i=0;i<sizeof(checks)/sizeof(checks[0]);i++){
   uint32_t code;error=initial_word(d,checks[i][0],&code);if(error)return error;
   if(code!=checks[i][1])return GH_VOICE_UNSUPPORTED;
  }
 }
 for(unsigned i=0;i<16;i++){candidate.recent[i].bank=candidate.recent[i].program=-1;candidate.recent[i].key=0;}candidate.recent_pos=0;candidate.recent_initialized=1;
 candidate.event_mask50=candidate.event_mask58=candidate.base_mask5c=0x80000000u;candidate.output_mode=1;
 candidate.listener_position_c0[3]=0x3f800000;
 for(unsigned i=0;i<4;i++)candidate.listener_matrix_d0[i*5]=0x3f800000;
 candidate.gain_bits[0]=candidate.gain_bits[1]=candidate.gain_bits[2]=0x42fe0000;
 candidate.gain_bits[3]=candidate.gain_bits[5]=0x42b40000;
 candidate.gain_bits[4]=0x42fe0000;
 error=gh_audio_effect_config_from_disc(&candidate.effects,d);if(error)return error;
 error=gh_audio_effect_group0_002ca390(&candidate.effects);if(error)return error;
 memcpy(&candidate.bgm_state_13c,&bgm,4);candidate.initialized=1;*s=candidate;return GH_VOICE_OK;
}
gh_voice_status gh_sound_control_prepare_scene_002ca8c8(gh_sound_control *s)
{
 if(!s || !s->initialized)return GH_VOICE_ARGUMENT;
 s->bgm_state_13c=0;s->flags_b0&=UINT32_C(0xffbfffff);s->flags_ac&=UINT32_C(0xffbfffff);return GH_VOICE_OK;
}
gh_voice_status gh_sound_control_flush_se_002ca5d8(gh_sound_control *s,gh_se_voice_engine *engine)
{
 if(!s || !s->initialized || !engine)return GH_VOICE_ARGUMENT;
 s->flags_b0&=~UINT32_C(0x04000000);s->flags_ac&=~UINT32_C(0x04000000);
 return gh_se_voice_update_with_sound_flags(engine,&s->flags_ac,&s->flags_b0);
}

gh_voice_status gh_sound_control_warm_prefix_002c9f58(gh_sound_control *s,gh_disc *disc)
{
 if(!s||!s->initialized||!disc)return GH_VOICE_ARGUMENT;
 static const uint32_t checks[][2]={
  {0x2c9f9c,0xae000044},{0x2c9fa4,0xa600012c},{0x2c9fb8,0xae070050},
  {0x2c9fbc,0xae080128},{0x2c9fc0,0xe60000c0},{0x2c9fc4,0xe60100cc},
  {0x2ca008,0x0c0b358e},{0x2ca010,0x0c0b2888},{0x2ca020,0xae020130},
  {0x2ca024,0x0c0b28e4},{0x2cd648,0x24842f80},{0x2cd64c,0x24055080},
  {0x2cd650,0x0c0b359a},{0x2cd654,0x34c6af80}};
 for(unsigned i=0;i<sizeof(checks)/sizeof(checks[0]);i++){
  uint32_t actual;gh_voice_status e=initial_word(disc,checks[i][0],&actual);
  if(e)return e;if(actual!=checks[i][1])return GH_VOICE_UNSUPPORTED;
 }
 s->event_mask50=s->event_mask58=s->base_mask5c=0x80000000u;
 memset(s->listener_position_c0,0,sizeof(s->listener_position_c0));s->listener_position_c0[3]=0x3f800000;
 memset(s->listener_matrix_d0,0,sizeof(s->listener_matrix_d0));for(unsigned i=0;i<4;i++)s->listener_matrix_d0[i*5]=0x3f800000;
 s->listener_mode110=0;
 for(unsigned i=0;i<16;i++)s->recent[i]=(gh_sound_recent){-1,-1,0};
 s->recent_pos=0;s->recent_initialized=1;
 return GH_VOICE_OK;
}
