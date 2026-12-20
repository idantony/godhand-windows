#include "audio_effect_config.h"
#include "../core/se_voice.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL %d: %s\n",__LINE__,#x);return 1;}}while(0)
static unsigned word(const unsigned char*p){return (unsigned)p[0]|(unsigned)p[1]<<8|(unsigned)p[2]<<16|(unsigned)p[3]<<24;}
static unsigned char*at(unsigned char*p,unsigned address)
{
 unsigned off=word(p+28),count=p[44]|p[45]<<8;
 for(unsigned i=0;i<count;i++){unsigned char*q=p+off+i*32;unsigned base=word(q+8);
  if(word(q)==1&&address>=base&&(uint64_t)address+4<=(uint64_t)base+word(q+16))return p+word(q+4)+address-base;}
 return NULL;
}
int main(int argc,char**argv)
{
 C(argc==2);FILE*f=fopen(argv[1],"rb");C(f);C(!fseek(f,0,SEEK_END));long size=ftell(f);C(size>0);rewind(f);
 unsigned char*elf=malloc((size_t)size);C(elf&&fread(elf,1,(size_t)size,f)==(size_t)size);fclose(f);
 gh_audio_effect_config s={0},before;
 C(!gh_audio_effect_config_from_elf(&s,elf,(size_t)size));
 C(s.group==-1&&s.pending[0].type==1&&s.pending[1].core==1);
 C(s.group0[0].type==3&&s.group0[0].left==20&&s.group0[0].right==20&&s.group0[1].type==0);
 C(s.group0[0].mask==0x1fffff&&s.group0[1].mask==0x1dffff);
 C(s.lookup[3]==18496&&s.pending[0].lookup_value==s.lookup[1]);
 /* Independent table perturbation proves the service uses the supplied image. */
 unsigned char*row=at(elf,0x44ccc4),*lookup=at(elf,0x3f216c);C(row&&lookup);
 unsigned char row_save[4],lookup_save[4];memcpy(row_save,row,4);memcpy(lookup_save,lookup,4);
 row[0]=23;lookup[0]=0x78;lookup[1]=0x56;lookup[2]=0x34;lookup[3]=0x12;
 gh_audio_effect_config changed={0};C(!gh_audio_effect_config_from_elf(&changed,elf,(size_t)size));
 C(!gh_audio_effect_group0_002ca390(&changed)&&changed.pending[0].left==23&&changed.pending[0].lookup_value==0x12345678);
 memcpy(row,row_save,4);memcpy(lookup,lookup_save,4);
 before=s;C(gh_audio_effect_config_from_elf(&s,elf,51)==GH_VOICE_BOUNDS&&!memcmp(&s,&before,sizeof(s)));
 unsigned char saved=elf[0];elf[0]=0;C(gh_audio_effect_config_from_elf(&s,elf,(size_t)size)==GH_VOICE_BOUNDS&&!memcmp(&s,&before,sizeof(s)));elf[0]=saved;
 gh_audio_effect_config room=s;
 C(!gh_audio_effect_select_002ca390(&room,2)&&room.group==2);
 for(unsigned i=0;i<2;i++)C(room.pending[i].type==1&&room.pending[i].left==45&&room.pending[i].right==45);
 before=room;C(gh_audio_effect_select_002ca390(&room,4)==GH_VOICE_BOUNDS&&!memcmp(&before,&room,sizeof(room)));
 C(!gh_audio_effect_group0_002ca390(&room)&&room.group==0&&room.pending[0].type==3&&!room.pending[1].type);
 before=s;
 /* Tail identity survives stores; publication copies EVERY byte, both rows. */
 s.pending[0].core=7;s.pending[0].retained16[4]=0xbee1;s.pending[1].retained16[0]=0xabc2;
 C(!gh_audio_effect_group0_002ca390(&s)&&s.group==0&&s.pending[0].type==3&&s.pending[0].lookup_value==18496);
 C(!memcmp(s.published,before.published,sizeof(s.published))&&s.pending[0].core==7&&s.pending[0].retained16[4]==0xbee1);
 C(!gh_audio_effect_publish_00374b00(&s)&&!memcmp(s.pending,s.published,sizeof(s.pending)));
 before=s;s.group0[0].type=10;C(!gh_audio_effect_group0_002ca390(&s)&&!memcmp(s.pending,before.pending,sizeof(s.pending)));
 s.group0[0]=before.group0[0];
 gh_audio_effect_parameters p=s.group0[0];
 for(unsigned i=0;i<7;i++){
  gh_audio_effect_parameters bad=p;
  if(i==0)bad.flags|=1;if(i==1)bad.type=10;if(i==2)bad.left=129;if(i==3)bad.right=129;
  if(i==4)bad.field08=128;if(i==5)bad.field0a=128;if(i==6)bad.mask&=~1u;
  before=s;C(gh_audio_effect_store_003749d8(&s,0,&bad)==GH_VOICE_UNSUPPORTED&&!memcmp(&s,&before,sizeof(s)));
 }
 C(gh_audio_effect_store_003749d8(&s,2,&p)==GH_VOICE_ARGUMENT);
 p.flags=1;C(!gh_audio_effect_store_003749d8(&s,1,&p)); /* parity restriction applies ONLY core0 */
 C(memcmp(s.pending,s.published,sizeof(s.pending)));
 C(!gh_audio_effect_publish_00374b00(&s)&&!memcmp(s.pending,s.published,sizeof(s.pending)));
 /* Original group loader is per-row, not an invented all-group transaction. */
 s.group=-1;s.group0[0].left=21;s.group0[1].right=129;before=s;
 C(gh_audio_effect_group0_002ca390(&s)==GH_VOICE_UNSUPPORTED&&s.group==-1&&s.pending[0].left==21);
 C(!memcmp(&s.pending[1],&before.pending[1],sizeof(s.pending[1]))&&!memcmp(s.published,before.published,sizeof(s.published)));
 s.group0[1].right=0;C(!gh_audio_effect_group0_002ca390(&s)&&s.group==0);
 C(!gh_audio_effect_publish_00374b00(&s)&&!memcmp(s.pending,s.published,sizeof(s.pending)));
 /* Empty real voice driver tick: the borrowed output marker is never used;
  * no voices are requested, no device is created and no PCM is submitted. */
 gh_audio_registry*registry=NULL;gh_se_voice_engine*engine=NULL;
 unsigned output_marker=0;
 gh_se_mix mix={.output_mode=1,.se_level_q8=0x5a00,.dsp_policy=GH_SE_DSP_NATIVE_LINEAR_REFERENCE};
 C(!gh_audio_registry_create(&registry));
 C(!gh_se_voice_create(registry,(gh_audio_output*)(void*)&output_marker,&mix,&engine));
 gh_audio_effect_config cold={0},other=s;
 C(gh_se_voice_bind_effect_config(engine,&cold)==GH_VOICE_ARGUMENT);
 C(!gh_se_voice_bind_effect_config(engine,&s)&&!gh_se_voice_bind_effect_config(engine,&s));
 C(gh_se_voice_bind_effect_config(engine,&other)==GH_VOICE_UNSUPPORTED);
 C(gh_se_voice_bind_effect_config(engine,NULL)==GH_VOICE_ARGUMENT);
 before=s;s.group=-1;s.group0[0].left=24;
 C(!gh_audio_effect_group0_002ca390(&s)&&s.pending[0].left==24);
 C(!memcmp(s.published,before.published,sizeof(s.published))); /* NOT published by loader */
 C(!gh_se_voice_update(engine)&&!memcmp(s.pending,s.published,sizeof(s.pending)));
 other.pending[0].left=88;C(other.published[0].left!=88); /* rejected owner remains untouched */
 gh_se_voice_destroy(engine);gh_audio_registry_destroy(registry);
 free(elf);puts("PASS ELF-sourced effect group0: validation-before-store, full32B two-core publication, preserved tail, same-group idempotence and per-row retry; no DSP/device");return 0;
}
