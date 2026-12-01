#ifndef GH_R200_ESP24_DRAW_ASSERTIONS_H
#define GH_R200_ESP24_DRAW_ASSERTIONS_H
#include "game_esp_trail_draw.h"
#include <math.h>
#include <fenv.h>
#define GH_ESP24_CHECK C
#include <string.h>
/* Caller supplies GH_ESP24_CHECK, genuine initialized ESP24 and a projected
 * camera/material binding. No synthetic owner or packet storage is accepted. */
static uint32_t esp24_draw_word(const void *p){uint32_t n;memcpy(&n,p,4);return n;}
static float esp24_draw_float(const void *p){float n;memcpy(&n,p,4);return n;}
static unsigned esp24_check_draw(const gh_effects_trans_bindings *b,unsigned slot,
 const gh_effect_esp_view *v)
{
 const uint8_t *a=NULL,*z=NULL;size_t na=0,nz=0;unsigned sa=0,sz=0;
 const unsigned count=v->payload[0x249];uint32_t pc=0;
 GH_ESP24_CHECK(v->type==0x24&&v->initialized&&(count==15||count==20));
 GH_ESP24_CHECK(!gh_effect_create_esp_trail_packet_view(b->storage.effects,slot,v->serial,0,&a,&na,&sa));
 GH_ESP24_CHECK(!gh_effect_create_esp_trail_packet_view(b->storage.effects,slot,v->serial,1,&z,&nz,&sz));
 GH_ESP24_CHECK(a!=z&&na==nz&&na==0xf0+(size_t)count*0x60&&sa==0x60&&sz==0x60);
 for(unsigned i=0;i<count;i++)for(unsigned side=0;side<2;side++){
  const size_t off=0xb0+(size_t)i*0x60+side*0x30;
  GH_ESP24_CHECK(!memcmp(a+off,z+off,16));
  GH_ESP24_CHECK(esp24_draw_word(a+off+4)==0x3f800000u&&esp24_draw_word(a+off+8)==1);
 }
 const uint8_t *bad=NULL;size_t badn=0;unsigned bads=0;
 GH_ESP24_CHECK(gh_effect_create_esp_trail_packet_view(b->storage.effects,slot,v->serial+1,0,&bad,&badn,&bads)==GH_EFFECT_ARGUMENT);
 GH_ESP24_CHECK(gh_effect_create_esp_trail_packet_view(b->storage.effects,slot,v->serial,2,&bad,&badn,&bads)==GH_EFFECT_ARGUMENT);
 gh_effect_trans_packet packet={0};
 GH_ESP24_CHECK(!gh_esp09_draw_002ec398(b,slot,v,0,&packet,&pc)&&!pc);
 GH_ESP24_CHECK(packet.prim==0x5c&&packet.original_callee==0x2edf70&&packet.material&&packet.quad_count);
 gh_effect_esp_view wrong=*v;wrong.serial++;
 gh_effect_trans_packet untouched={0};
 GH_ESP24_CHECK(gh_esp09_draw_002ec398(b,slot,&wrong,0,&untouched,&pc)==GH_EFFECT_ARGUMENT&&pc==0x2ec398);
 const unsigned cols=v->payload[0x245],rows=v->payload[0x246];
 fprintf(stderr,"ESP24 Draw count%u grid%ux%u record12C=%u/12D=%u frame%u mode%08X\n",count,cols,rows,v->record.bytes[0x12c],v->record.bytes[0x12d],v->payload[0x244],esp24_draw_word(v->payload+0x2e0));
 GH_ESP24_CHECK(cols==1&&(rows==1||rows==2));
 const unsigned frame=v->payload[0x244];
 const volatile float du=(float)(packet.material->width/cols)/(float)packet.material->width;
 const volatile float dv=(float)(packet.material->height/rows)/(float)packet.material->height;
 const uint32_t flags=esp24_draw_word(v->payload+0x11c);
 const float origin_u=(flags&0x10000000u)?du:0;
 const float span_u=(flags&0x10000000u)?-du:du;
 const volatile float base_v=(float)(frame/cols)*dv;
 const volatile float offset_v=esp24_draw_float(v->payload+0x2d8)*dv;
 const float origin_v=(flags&0x08000000u)?base_v+dv:base_v;
 const float span_v=(flags&0x08000000u)?-dv:dv;
 unsigned vertices=0;
 for(unsigned q=0;q<packet.quad_count;q++){
  GH_ESP24_CHECK(packet.quads[q].vertex_count==3||packet.quads[q].vertex_count==6);
  for(unsigned j=0;j<packet.quads[q].vertex_count;j++){
   const gh_effect_trans_vertex *out=packet.quads[q].vertices+j;unsigned matched=0;
   for(unsigned i=0;i<count;i++)for(unsigned side=0;side<2;side++){
    const volatile float scaled=span_v*(float)i;
    const volatile float fraction=scaled/(float)(count-1);
    const volatile float stretched=fraction*esp24_draw_float(v->payload+0x2d4);
    const volatile float start=offset_v+origin_v;
    const volatile float t=start+stretched;
    float s=side?origin_u+span_u:origin_u,expected_t=t;
    if(!(esp24_draw_word(v->payload+0x2e0)&1)){
     const uint8_t *st=a+0xa0+(size_t)i*0x60+side*0x30;
     GH_ESP24_CHECK(esp24_draw_word(st+8)==2&&!esp24_draw_word(st+12));
     s=esp24_draw_float(st);expected_t=esp24_draw_float(st+4);
    }
    if(out->s==s&&out->t==expected_t&&out->rgba==esp24_draw_word(a+0xb0+(size_t)i*0x60+side*0x30))matched++;
   }
   GH_ESP24_CHECK(matched&&out->q==1);vertices++;
  }
 }
 GH_ESP24_CHECK(vertices>=3);
 return vertices;
}
static void verify_esp24_draw(gh_disc*d,gh_test_r200_entry*f,gh_game_effects*effects,
 const gh_effect_release_bindings*storage,gh_effects_frame_globals*globals,unsigned slot,
 const gh_effect_esp_view*v)
{
 fenv_t saved;C(!feholdexcept(&saved)&&!fesetround(FE_TONEAREST));
 size_t en=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(en);
 C(elf&&!gh_disc_read_boot_elf(d,0,elf,en));
 gh_display_state display={0};
 C(!gh_display_state_from_elf(&display,elf,en)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));
 const gh_camera_projection_display projection={&display.screen_width,&display.screen_height_bits,
  &display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
 gh_game_pl_camera camera={0};
 C(!gh_game_camera_construct_pl_00139bc8(&camera,&f->init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 gh_game_camera*previous=f->init->active_camera;f->init->active_camera=camera.identity;
 const float *head,*edge;unsigned count;uint32_t pc=0;
 C(!gh_effect_create_esp_trail_view_edges(effects,slot,v->serial,&head,&edge,&count)&&edge);
 float target[3]={head[0],head[1],head[2]};
 const float eye[3]={target[0]+2,target[1]+1,target[2]+7};
 memcpy(camera.fields+0x200,target,12);memcpy(camera.fields+0x210,eye,12);
 C(!gh_game_camera_project_00138740(&camera,&projection,&pc));
 gh_stage_textures*textures=NULL;C(!gh_stage_textures_create(&textures));
 const gh_effects_trans_bindings draw={.storage=*storage,.work=&f->work,.globals=globals,
  .display=&display,.policy=GH_STATIC_BINARY32_REFERENCE,.cvt_policy=GH_FRAME_CHOP_REFERENCE,
  .camera=&camera,.init=f->init,.textures=textures};
 unsigned vertices=esp24_check_draw(&draw,slot,v);
 const uint32_t original_flags=esp24_draw_word(v->payload+0x11c);
 /* Exercise each original UV flip branch, restoring the live fixture. */
 for(unsigned flip=0;flip<4;flip++){
  const uint32_t flags=(original_flags&~0x18000000u)|((flip&1)?0x10000000u:0)|((flip&2)?0x08000000u:0);
  memcpy(v->payload+0x11c,&flags,4);C(esp24_check_draw(&draw,slot,v)==vertices);
 }
 memcpy(v->payload+0x11c,&original_flags,4);
 printf("PASS genuine ESP24 count%u atlas%ux%u RGBAQ parity/serial/UV Draw5C %u vertices\n",
  count,v->payload[0x245],v->payload[0x246],vertices);
 gh_stage_textures_destroy(textures);f->init->active_camera=previous;free(elf);
 C(!fesetenv(&saved));
}
#endif
