/* MIT upstream eaae18d: 002ca390.c, 003749d8.c, 00321208.c,
 * 002c23f8.c and 00377cb8.c. Native typed state; no guest execution/DSP. */
#include "audio_effect_config.h"
#include <stddef.h>
#include <string.h>
_Static_assert(sizeof(gh_audio_effect_record)==32,"complete SDE record");
_Static_assert(offsetof(gh_audio_effect_record,lookup_value)==16,"lookup offset");
_Static_assert(offsetof(gh_audio_effect_record,core)==20,"core offset");
static uint16_t h(const unsigned char*p){return (uint16_t)(p[0]|p[1]<<8);}
static uint32_t w(const unsigned char*p){return (uint32_t)h(p)|(uint32_t)h(p+2)<<16;}
typedef struct {const unsigned char *bytes;gh_disc *disc;uint64_t size;} effect_elf;
static int read_at(const effect_elf *elf,uint64_t offset,void *out,size_t size)
{
 if(offset>elf->size||size>elf->size-offset)return 0;
 if(elf->disc)return gh_disc_read_boot_elf(elf->disc,offset,out,size)==GH_DISC_OK;
 memcpy(out,elf->bytes+(size_t)offset,size);return 1;
}
static gh_voice_status read_config(gh_audio_effect_config *s,const effect_elf *elf)
{
 unsigned char header[52],ph[32],rows[4*24],masks[8],table[40];
 struct {uint32_t address;unsigned char *buffer;size_t size;int found;} spans[]={
  {0x44ccc0,rows,sizeof(rows),0},{0x44ce40,masks,sizeof(masks),0},{0x3f2160,table,sizeof(table),0}};
 if(!read_at(elf,0,header,sizeof(header))||memcmp(header,"\177ELF\1\1\1",7)||h(header+18)!=8||h(header+42)!=32)return GH_VOICE_BOUNDS;
 unsigned count=h(header+44);uint32_t offset=w(header+28);
 if(count>128||(uint64_t)offset+count*32>elf->size)return GH_VOICE_BOUNDS;
 for(unsigned i=0;i<count;i++){
  if(!read_at(elf,(uint64_t)offset+i*32,ph,sizeof(ph)))return GH_VOICE_BOUNDS;
  if(w(ph)!=1)continue;
  uint32_t base=w(ph+8),size=w(ph+16),file=w(ph+4);
  for(unsigned j=0;j<3;j++){
   uint32_t a=spans[j].address;
   if(spans[j].found||a<base||(uint64_t)a+spans[j].size>(uint64_t)base+size)continue;
   if(size>w(ph+20)||(uint64_t)file+size>elf->size||!read_at(elf,(uint64_t)file+(a-base),spans[j].buffer,spans[j].size))return GH_VOICE_BOUNDS;
   spans[j].found=1;
  }
 }
 for(unsigned i=0;i<3;i++)if(!spans[i].found)return GH_VOICE_BOUNDS;
 gh_audio_effect_config c={0};c.group=-1;c.initialized=1;
 for(unsigned i=0;i<10;i++)c.lookup[i]=w(table+i*4);
 for(unsigned i=0;i<2;i++){
  for(unsigned group=0;group<4;group++){
   const unsigned char*r=rows+group*24+i*12;
   gh_audio_effect_parameters *pair=group?c.room_groups[group-1]:c.group0;
   pair[i]=(gh_audio_effect_parameters){h(r),h(r+2),h(r+4),h(r+6),h(r+8),h(r+10),w(masks+i*4)};
  }
  c.pending[i]=(gh_audio_effect_record){.type=1,.left=128,.right=128,
   .mask=0x1fffffu-i*0x20000u,.lookup_value=c.lookup[1],.core=(uint16_t)i};
 }
 *s=c;return GH_VOICE_OK;
}
gh_voice_status gh_audio_effect_config_from_elf(gh_audio_effect_config *s,const void *image,size_t n)
{
 if(!s||!image)return GH_VOICE_ARGUMENT;
 const effect_elf elf={image,NULL,n};return read_config(s,&elf);
}
gh_voice_status gh_audio_effect_config_from_disc(gh_audio_effect_config *s,gh_disc *disc)
{
 if(!s||!disc)return GH_VOICE_ARGUMENT;
 const effect_elf elf={NULL,disc,gh_disc_boot_elf_size(disc)};return read_config(s,&elf);
}
gh_voice_status gh_audio_effect_store_003749d8(gh_audio_effect_config*s,int slot,const gh_audio_effect_parameters*p)
{
 if(!s||!s->initialized||!p||slot<0||slot>=2)return GH_VOICE_ARGUMENT;
 if((slot==0&&(p->flags&1))||p->type>=10||p->left>128||p->right>128||
    p->field08>=128||p->field0a>=128||(p->mask&0x1ffffu)!=0x1ffffu)return GH_VOICE_UNSUPPORTED;
 gh_audio_effect_record r=s->pending[slot];
 r.type=p->type;r.flags=p->flags;r.left=p->left;r.right=p->right;
 r.field08=p->field08;r.field0a=p->field0a;r.mask=p->mask;r.lookup_value=s->lookup[p->type];
 s->pending[slot]=r;return GH_VOICE_OK;
}
gh_voice_status gh_audio_effect_select_002ca390(gh_audio_effect_config*s,uint32_t group)
{
 if(!s||!s->initialized)return GH_VOICE_ARGUMENT;
 if(group>=4)return GH_VOICE_BOUNDS;
 if(s->group==(int32_t)group)return GH_VOICE_OK;
 const gh_audio_effect_parameters *pair=group?s->room_groups[group-1]:s->group0;
 for(int i=0;i<2;i++){gh_voice_status e=gh_audio_effect_store_003749d8(s,i,pair+i);if(e)return e;}
 s->group=(int32_t)group;return GH_VOICE_OK;
}
gh_voice_status gh_audio_effect_group0_002ca390(gh_audio_effect_config*s)
{
 return gh_audio_effect_select_002ca390(s,0);
}
gh_voice_status gh_audio_effect_publish_00374b00(gh_audio_effect_config*s)
{
 if(!s||!s->initialized)return GH_VOICE_ARGUMENT;
 memcpy(s->published,s->pending,sizeof(s->pending));return GH_VOICE_OK;
}
