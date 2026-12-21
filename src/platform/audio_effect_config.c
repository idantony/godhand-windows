/* MIT upstream eaae18d: 002ca390.c, 003749d8.c, 00321208.c,
 * 002c23f8.c and 00377cb8.c. Native typed state; no guest execution/DSP. */
#include "audio_effect_config.h"
#include <stddef.h>
#include <stdlib.h>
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

/* Original EE route selection. Keep source descriptors immutable: the original
 * modifies the invocation's local48-byte copy before building its command. */
gh_voice_status gh_audio_reverb_select_002ce618(const uint8_t p[48],uint32_t flags,
 uint32_t system,uint8_t seh,gh_audio_reverb_selection*out)
{
 if(!p||!out||seh>1)return GH_VOICE_ARGUMENT;
 gh_audio_reverb_selection r={.descriptor_flags0c=h(p+0xc),.external_index28=h(p+0x28)};
 if((flags&1u)&&!(system&0x08000000u)&&seh==1){
  r.seh_selected=1;r.descriptor_flags0c|=1;
  if(r.external_index28!=0xffffu)r.external_index28=(uint16_t)(r.external_index28+1u);
 }
 r.external=(uint8_t)(r.external_index28!=0xffffu);
 r.pcm_wet=(uint8_t)(!r.external&&(r.descriptor_flags0c&1u));
 *out=r;return GH_VOICE_OK;
}
static int reverb_record_valid(const gh_audio_effect_config*s,unsigned core)
{
 const gh_audio_effect_record*r=s->published+core;
 return r->core==core&&r->type<10&&r->flags==0&&r->left<=128&&r->right<=128&&
  r->field08<128&&r->field0a<128&&(r->mask&0x1ffffu)==0x1ffffu&&
  r->lookup_value==s->lookup[r->type];
}
gh_voice_status gh_audio_reverb_route_000033a4(const gh_audio_effect_config*s,
 const gh_audio_reverb_selection*selection,unsigned link,gh_audio_reverb_route*out)
{
 if(!s||!selection||!out||!s->initialized)return GH_VOICE_ARGUMENT;
 if(link>=48||selection->external)return GH_VOICE_UNSUPPORTED;
 if(selection->pcm_wet>1||selection->seh_selected>1||
    selection->external_index28!=0xffffu||
    selection->pcm_wet!=!!(selection->descriptor_flags0c&1u))return GH_VOICE_ARGUMENT;
 /* Both core identities prove a real374B00 pair has been published. The
  * untouched cold publication buffer has zero in BOTH core fields. */
 if(!reverb_record_valid(s,0)||!reverb_record_valid(s,1))return GH_VOICE_UNSUPPORTED;
 const unsigned core=link/24;const gh_audio_effect_record*r=s->published+core;
 if(r->type==7||r->type==8)return GH_VOICE_UNSUPPORTED;
 const uint32_t bytes=s->lookup[r->type];
 if(bytes>r->mask||(!bytes&&r->type))return GH_VOICE_BOUNDS;
 gh_audio_reverb_route plan={.effect=*r,.work_end=r->mask,.work_bytes=bytes,
  .work_start=bytes?r->mask+1u-bytes:0,.core=(uint8_t)core,.voice=(uint8_t)(link%24),
  .wet_send=(uint8_t)(selection->pcm_wet&&r->type!=0),
  .return_left_q15=(uint16_t)(r->left==128?0x7fff:r->left<<8),
  .return_right_q15=(uint16_t)(r->right==128?0x7fff:r->right<<8)};
 *out=plan;return GH_VOICE_OK;
}
static const uint8_t *reverb_mapped(const uint8_t*b,size_t n,uint32_t address,size_t bytes)
{
 if(n<52||memcmp(b,"\177ELF\1\1\1",7)||h(b+18)!=8||h(b+42)!=32)return NULL;
 const uint32_t table=w(b+28);const unsigned count=h(b+44);
 if(count>128||table>n||count>(n-table)/32)return NULL;
 for(unsigned i=0;i<count;i++){
  const uint8_t*p=b+table+i*32;const uint32_t offset=w(p+4),base=w(p+8),size=w(p+16);
  if(w(p)!=1||address<base||offset>n||size>n-offset)continue;
  const size_t delta=address-base;if(delta<=size&&bytes<=size-delta)return b+offset+delta;
 }return NULL;
}
gh_voice_status gh_audio_reverb_preset_from_disc(gh_disc*d,unsigned type,gh_audio_spu2_reverb_preset*out)
{
 if(!d||!out)return GH_VOICE_ARGUMENT;
 if(type>=10)return GH_VOICE_BOUNDS;
 if(type==7||type==8)return GH_VOICE_UNSUPPORTED;
 uint64_t size=0;uint8_t head[16];
 if(gh_disc_iso_file_size(d,"MODULES/IRX.IMS",&size)||size<16||
    gh_disc_read_iso_file(d,"MODULES/IRX.IMS",0,head,16))return GH_VOICE_BOUNDS;
 if(memcmp(head,"IMS\0",4))return GH_VOICE_UNSUPPORTED;
 const unsigned count=w(head+8);if(count>256||(uint64_t)16+count*32>size)return GH_VOICE_BOUNDS;
 uint32_t offset=0,bytes=0;
 for(unsigned i=0;i<count;i++){
  uint8_t row[32];if(gh_disc_read_iso_file(d,"MODULES/IRX.IMS",16+(uint64_t)i*32,row,32))return GH_VOICE_BOUNDS;
  if(!memcmp(row,"libsd.irx\0",10)){if(bytes)return GH_VOICE_UNSUPPORTED;offset=w(row+16);bytes=w(row+20);}
 }
 if(!bytes||bytes>2*1024*1024||offset>size||bytes>size-offset)return GH_VOICE_BOUNDS;
 uint8_t*module=malloc(bytes);if(!module)return GH_VOICE_MEMORY;
 if(gh_disc_read_iso_file(d,"MODULES/IRX.IMS",offset,module,bytes)){free(module);return GH_VOICE_BOUNDS;}
 const uint8_t*code=reverb_mapped(module,bytes,0xc2c,0x124);
 const uint8_t*table=reverb_mapped(module,bytes,0x4de0+type*68,68);
 const uint8_t*length=reverb_mapped(module,bytes,0x4db8+type*4,4);
 unsigned exports=0;
 for(size_t i=12;i+8+24*4<=bytes;i+=4)
  if(!memcmp(module+i,"libsd\0\0\0",8)&&w(module+i-12)==0x41c00000&&w(module+i+8+23*4)==0xc2c)exports++;
 /* Import ordinal17hex and the real bounded table-address/stride/copy-size
  * instructions authenticate THIS preset layout, not an arbitrary module. */
 if(exports!=1||!code||!table||!length||w(code)!=0x27bdff68||
    w(code+0xdc)!=0x8c234db8||w(code+0x108)!=0x24060044||
    w(code+0x11c)!=0x24424de0){free(module);return GH_VOICE_UNSUPPORTED;}
 const uint32_t units=w(length);if(units>UINT32_MAX/8){free(module);return GH_VOICE_BOUNDS;}
 gh_audio_spu2_reverb_preset preset={.type=(uint8_t)type,.loaded=1,.work_bytes=type?units*8:0};
 for(unsigned i=0;i<32;i++)preset.registers[i]=h(table+4+i*2);
 free(module);*out=preset;return GH_VOICE_OK;
}

gh_voice_status gh_audio_effect_publish_00374b00(gh_audio_effect_config*s)
{
 if(!s||!s->initialized)return GH_VOICE_ARGUMENT;
 memcpy(s->published,s->pending,sizeof(s->pending));return GH_VOICE_OK;
}
