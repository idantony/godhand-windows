/* Layout/constants: MIT include/godhand/scrTex.h and tim2.h, upstream eaae18d.
 * Write set/base selection confirmed against user's30CF10. Native data adapter,
 * not an interpreter, GS renderer or a replacement asset. */
#include "screen_texture.h"
#include <stddef.h>
_Static_assert(sizeof(gh_screen_texture)==0xb0,"ScrTex stride");
_Static_assert(offsetof(gh_screen_texture,tex0)==0x18,"TEX0 offset");
_Static_assert(offsetof(gh_screen_texture,field20)==0x20,"retained layout");
gh_display_status gh_screen_textures_initialize_0030cf10(gh_screen_textures*s,const gh_display_state*d)
{
 if(!s||!d||!d->initialized)return GH_DISPLAY_ARGUMENT;
 if(d->screen_width<1||d->screen_width>4032||d->screen_lines<1||d->screen_lines>32767)return GH_DISPLAY_BOUNDS;
 uint32_t base=d->screen_texture_base;if(base>0x3fff)return GH_DISPLAY_FORMAT;
 unsigned log=0;uint32_t power=1;while(power<(uint32_t)d->screen_width){power<<=1;++log;}
 const uint64_t width=((uint64_t)((d->screen_width+63)/64)<<14)|((uint64_t)log<<26);
 const uint32_t bases[5]={0,0xe00,0xa01f00,base,0x1b00};
 for(unsigned i=0;i<5;i++){
  gh_screen_texture*r=s->slot+i;
  r->used=1;r->kind=0xff;r->flag=0;r->width=(uint16_t)d->screen_width;r->height=(uint16_t)d->screen_lines;
  r->field08=0;r->tex0=width|bases[i]|(i==2?UINT64_C(0x500000000):UINT64_C(0x600000000));r->field20=0;
 }
 s->initialized=1;return GH_DISPLAY_OK;
}
gh_display_status gh_screen_textures_validate_native(const gh_screen_textures*s)
{
 if(!s||!s->initialized)return GH_DISPLAY_ARGUMENT;
 for(unsigned i=0;i<5;i++){
  const gh_screen_texture*r=s->slot+i;
  if(r->used!=1||r->kind!=0xff||r->flag||r->width!=512||r->height!=448||r->field08||r->field20)return GH_DISPLAY_FORMAT;
  uint64_t mask=i==3?~UINT64_C(0x3fff):UINT64_MAX;
  const uint64_t expected[5]={UINT64_C(0x624020000),UINT64_C(0x624020e00),UINT64_C(0x524a21f00),UINT64_C(0x624020000),UINT64_C(0x624021b00)};
  if((r->tex0&mask)!=(expected[i]&mask))return GH_DISPLAY_FORMAT;
 }
 return GH_DISPLAY_OK;
}
