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
static const unsigned char *span(const unsigned char*p,size_t n,uint32_t a,size_t z)
{
 if(n<52||memcmp(p,"\177ELF\1\1\1",7)||h(p+18)!=8||h(p+42)!=32)return NULL;
 uint32_t off=w(p+28);unsigned count=h(p+44);
 if(count>128||off>n||(size_t)count*32>n-off)return NULL;
 for(unsigned i=0;i<count;i++){
  const unsigned char*q=p+off+i*32;uint32_t base=w(q+8),bytes=w(q+16),file=w(q+4);
  if(w(q)!=1||a<base||(uint64_t)a+z>(uint64_t)base+bytes)continue;
  if(bytes>w(q+20)||file>n||bytes>n-file)return NULL;
  return p+file+(a-base);
 }
 return NULL;
}
gh_voice_status gh_audio_effect_config_from_elf(gh_audio_effect_config*s,const void*image,size_t n)
{
 if(!s||!image)return GH_VOICE_ARGUMENT;
 const unsigned char*p=image,*rows=span(p,n,0x44ccc0,24),*masks=span(p,n,0x44ce40,8),*table=span(p,n,0x3f2160,40);
 if(!rows||!masks||!table)return GH_VOICE_BOUNDS;
 gh_audio_effect_config c={0};c.group=-1;c.initialized=1;
 for(unsigned i=0;i<10;i++)c.lookup[i]=w(table+i*4);
 for(unsigned i=0;i<2;i++){
  const unsigned char*r=rows+i*12;
  c.group0[i]=(gh_audio_effect_parameters){h(r),h(r+2),h(r+4),h(r+6),h(r+8),h(r+10),w(masks+i*4)};
  c.pending[i]=(gh_audio_effect_record){.type=1,.left=128,.right=128,
   .mask=0x1fffffu-i*0x20000u,.lookup_value=c.lookup[1],.core=(uint16_t)i};
 }
 *s=c;return GH_VOICE_OK;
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
gh_voice_status gh_audio_effect_group0_002ca390(gh_audio_effect_config*s)
{
 if(!s||!s->initialized)return GH_VOICE_ARGUMENT;
 if(s->group==0)return GH_VOICE_OK;
 for(int i=0;i<2;i++){gh_voice_status e=gh_audio_effect_store_003749d8(s,i,&s->group0[i]);if(e)return e;}
 s->group=0;return GH_VOICE_OK;
}
gh_voice_status gh_audio_effect_publish_00374b00(gh_audio_effect_config*s)
{
 if(!s||!s->initialized)return GH_VOICE_ARGUMENT;
 memcpy(s->published,s->pending,sizeof(s->pending));return GH_VOICE_OK;
}
