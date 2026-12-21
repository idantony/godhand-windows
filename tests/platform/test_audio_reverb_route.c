#include "audio_effect_config.h"
#include "audio_startup.h"
#include "game_actor_attached_sound.h"
#include "core_bundle.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL%d %s\n",__LINE__,#x);return 1;}}while(0)
static uint32_t w(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
static void put16(uint8_t*p,uint16_t n){memcpy(p,&n,2);}
static int load(gh_disc*d,const char*name,uint8_t**b,size_t*n){size_t i;gh_disc_entry e;if(gh_disc_find(d,name,&i)||gh_disc_entry_at(d,i,&e)||e.size>SIZE_MAX)return 1;*n=(size_t)e.size;*b=malloc(*n);return !*b||gh_disc_read(d,i,0,*b,*n);}
int main(int argc,char**argv){C(argc==2);gh_disc*d=NULL;C(!gh_disc_open(argv[1],&d));gh_audio_effect_config cfg={0};C(!gh_audio_effect_config_from_disc(&cfg,d));
 gh_audio_registry*registry=NULL;C(!gh_audio_registry_create(&registry));uint8_t*core=NULL;size_t n;C(!load(d,"se/core.ses",&core,&n));gh_audio_token token;C(!gh_audio_commit_se(registry,0,core,n,&token));free(core);
 uint8_t descriptor[48];C(!gh_audio_get_program(registry,0,0x53,0,descriptor));C(w(descriptor+0x20)==5&&w(descriptor+0x28)==0xffffu);
 gh_audio_reverb_selection selection={0};C(!gh_audio_reverb_select_002ce618(descriptor,5,0,1,&selection)&&selection.seh_selected&&selection.pcm_wet&&!selection.external&&selection.external_index28==0xffff&&selection.descriptor_flags0c==1);
 const uint8_t saved_descriptor0c=descriptor[0xc];C(!saved_descriptor0c); /* source remains immutable */
 gh_audio_reverb_route route={0},before;memset(&route,0x5a,sizeof(route));before=route;C(gh_audio_reverb_route_000033a4(&cfg,&selection,28,&route)==GH_VOICE_UNSUPPORTED&&!memcmp(&route,&before,sizeof(route)));
 const char*rooms[]={"st5/r504.dat","st7/r702.dat","st7/r704.dat"};
 for(unsigned k=0;k<3;k++){uint8_t*raw;C(!load(d,rooms[k],&raw,&n));gh_bundle b;gh_bundle_entry seh;C(!gh_bundle_open(raw,n,&b)&&!gh_bundle_find(&b,"SEH",0,&seh));C(seh.size==128&&w(seh.bytes+0x10)==3&&seh.bytes[9]==1);float far_position[3]={100000,100000,100000};uint8_t wet=0;C(!gh_actor_sound_reverb_002cae10(&seh,far_position,&wet)&&wet==1);
  C(!gh_audio_effect_select_002ca390(&cfg,w(seh.bytes+0x10))&&!gh_audio_effect_publish_00374b00(&cfg));
  for(unsigned link=0;link<48;link++){C(!gh_audio_reverb_route_000033a4(&cfg,&selection,link,&route));C(route.core==link/24&&route.voice==link%24&&route.wet_send&&route.effect.type==4&&route.effect.left==25&&route.effect.right==25&&route.return_left_q15==0x1900&&route.return_right_q15==0x1900&&route.work_bytes==28640&&route.work_end==(link<24?0x1fffffu:0x1dffffu)&&route.work_start==route.work_end+1-28640);}
  free(raw);
 }
 /* EE selection faithfully distinguishes skip-SEH, fade skip, and ADX+1. */
 for(unsigned k=0;k<3;k++){C(!gh_audio_reverb_select_002ce618(descriptor,k==0?4:5,k==1?0x08000000:0,k==2?0:1,&selection)&&!selection.seh_selected&&!selection.pcm_wet);}
 uint8_t copy[48];memcpy(copy,descriptor,48);put16(copy+0xc,0x20);put16(copy+0x28,20);C(!gh_audio_reverb_select_002ce618(copy,5,0,1,&selection)&&selection.descriptor_flags0c==0x21&&selection.external_index28==21&&selection.external&&!selection.pcm_wet);
 before=route;C(gh_audio_reverb_route_000033a4(&cfg,&selection,48,&route)==GH_VOICE_UNSUPPORTED&&!memcmp(&route,&before,sizeof(route)));
 put16(copy+0x28,0xfffe);C(!gh_audio_reverb_select_002ce618(copy,5,0,1,&selection)&&selection.external_index28==0xffff&&!selection.external&&selection.pcm_wet); /* exact16-bit original store */
 gh_audio_reverb_selection bad=selection;C(gh_audio_reverb_select_002ce618(copy,5,0,2,&selection)==GH_VOICE_ARGUMENT&&!memcmp(&selection,&bad,sizeof(bad)));
 /* Real group1 has both effects OFF: genuinely no wet DSP, unlike group3. */
 C(!gh_audio_effect_select_002ca390(&cfg,1)&&!gh_audio_effect_publish_00374b00(&cfg));for(unsigned link=0;link<48;link++){C(!gh_audio_reverb_route_000033a4(&cfg,&selection,link,&route)&&!route.wet_send&&route.effect.type==0&&!route.work_bytes);}
 /* Each call binds the actual imported libsd implementation and its preset. */
 static const uint16_t type4_registers[32]={227,169,28512,20392,48352,17680,48880,42624,22144,21184,3579,2904,3337,2620,3033,2419,2905,2266,2265,1513,2028,1200,1775,978,1514,797,796,568,340,170,32768,32768};
 gh_audio_spu2_reverb_preset preset={0};for(unsigned type=0;type<10;type++){if(type==7||type==8)continue;C(!gh_audio_reverb_preset_from_disc(d,type,&preset)&&preset.loaded&&preset.type==type&&preset.work_bytes==cfg.lookup[type]);if(type==4)C(!memcmp(preset.registers,type4_registers,sizeof(type4_registers)));}
 const gh_audio_spu2_reverb_preset saved=preset;C(gh_audio_reverb_preset_from_disc(d,7,&preset)==GH_VOICE_UNSUPPORTED&&!memcmp(&preset,&saved,sizeof(saved)));C(gh_audio_reverb_preset_from_disc(d,8,&preset)==GH_VOICE_UNSUPPORTED&&!memcmp(&preset,&saved,sizeof(saved)));C(gh_audio_reverb_preset_from_disc(d,10,&preset)==GH_VOICE_BOUNDS&&!memcmp(&preset,&saved,sizeof(saved)));
 C(!gh_audio_effect_select_002ca390(&cfg,3)&&!gh_audio_effect_publish_00374b00(&cfg));before=route;cfg.published[1].core=0;C(gh_audio_reverb_route_000033a4(&cfg,&selection,0,&route)==GH_VOICE_UNSUPPORTED&&!memcmp(&route,&before,sizeof(route)));cfg.published[1].core=1;cfg.published[0].lookup_value++;C(gh_audio_reverb_route_000033a4(&cfg,&selection,0,&route)==GH_VOICE_UNSUPPORTED);cfg.published[0].lookup_value--;cfg.published[0].flags=1;C(gh_audio_reverb_route_000033a4(&cfg,&selection,0,&route)==GH_VOICE_UNSUPPORTED);
 gh_audio_registry_destroy(registry);gh_disc_close(d);puts("PASS actual R504/702/704 SEH group3 ->48link type4 wet plans + original CORE53, EE skip/ADX pair/FFFF, real group1 OFF, actual libsd fixed presets, validation-before-publication; DATA/ROUTING ONLY, no DSP or playback");return 0;}
