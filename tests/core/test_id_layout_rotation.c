#include "../../src/assets/tim2.h"
#include "../../src/core/game_enemy_marker_quad.h"
#include "../../src/core/id_layout_rotation.h"
#include "../../src/platform/disc.h"
#include <fenv.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL%d %s\n",__LINE__,#x);exit(1);}}while(0)
static float f(uint32_t n){float v;memcpy(&v,&n,4);return v;}
static uint32_t u(float v){uint32_t n;memcpy(&n,&v,4);return n;}
#include "custom_id_fixture.inc"
#include "slot_reel_fixture.inc"
#include "slot2_machine_fixture.inc"
#include "slot2_wager_fixture.inc"
#include "slot2_gold_award_fixture.inc"
#include "slot2_result_fixture.inc"
#include "slot2_spin_fixture.inc"
#include "slot2_stop_fixture.inc"

#include "game_om371.h"
static void check_race_sequence_sources(gh_disc *d)
{
  size_t index;
  uint8_t row[0x2f0];
  C(gh_disc_find(d, "etc/core.dat", &index) == GH_DISC_OK);
  C(gh_disc_read(d, index, 0x15dfa0, row, sizeof row) == GH_DISC_OK);
  C(gh_om371_sequence_row(0, 0x54, 0, row, sizeof row));
  C(!gh_om371_sequence_row(0, 0x54, 1, row, sizeof row));
  C(!gh_om371_sequence_row(0x58, 0x54, 0, row, sizeof row));
  C(!gh_om371_sequence_row(0, 0x54, 0, row, sizeof row - 1));
  C(gh_disc_find(d, "st0/r000.dat", &index) == GH_DISC_OK);
  for (unsigned i = 0; i < 7; ++i) {
    C(gh_disc_read(d, index, 0x1289c0 + i * sizeof row, row, sizeof row) == GH_DISC_OK);
    C(gh_om371_sequence_row(1, 1, i, row, sizeof row));
    C(!gh_om371_sequence_row(1, 1, i + 1, row, sizeof row));
    row[0xbe] ^= 1;
    C(!gh_om371_sequence_row(1, 1, i, row, sizeof row));
  }
}
int main(int argc,char**argv){
 /* Independently walked actual VU lane/broadcast instructions and actual
  * ELF coefficient bytes, using a separate offline register-vector oracle. */
 static const uint32_t vectors[][3]={{0,0,0x3f800000},{0x80000000,0,0x3f800000},{0x3e800000,0x3e7d5767,0x3f780aa6},{0xbe800000,0xbe7d5767,0x3f780aa6},{0x3f800000,0x3f576aa4,0x3f0a5141},{0xbf800000,0xbf576aa4,0x3f0a5141},{0x3fc90fdb,0x3f800000,0},{0xbfc90fdb,0xbf800000,0},{0x40169a95,0x3f359035,0xbf347946},{0xc0169a95,0xbf359035,0xbf347946},{0x40490fdb,0,0xbf800000},{0xc0490fdb,0x80000000,0xbf800000}};
 /* An observed particle rotation gives p = -1 - 1 ulp and 1 - p*p = -2^-22.
  * VU VSQRT returns sqrt(abs(radical)) = 2^-11.
  * Include both signs and the corresponding +1 overshoot near zero. */
 static const uint32_t overshoot[][3]={
  {0x40490ed5u,0x3a000000u,0xbf800001u},
  {0xc0490ed5u,0xba000000u,0xbf800001u},
  {0x374dffe0u,0x3a000000u,0x3f800001u},
  {0xb74dffe0u,0xba000000u,0x3f800001u}};
 static const int modes[]={FE_TONEAREST,FE_TOWARDZERO,FE_UPWARD,FE_DOWNWARD};fenv_t original;float s,c,a;gh_id_frontier frontier;
 C(argc==2&&fegetenv(&original)==0);
 slot_reel_fixture(argv[1]);
 slot2_machine_fixture(argv[1]);
 slot2_wager_fixture();
 slot2_gold_award_fixture();
 slot2_result_fixture(argv[1]);
 slot2_spin_fixture();
 slot2_stop_fixture();
 for(unsigned mode=0;mode<4;mode++){C(fesetround(modes[mode])==0);C(feclearexcept(FE_ALL_EXCEPT)==0&&feraiseexcept(FE_INVALID|FE_DIVBYZERO)==0);int flags=fetestexcept(FE_ALL_EXCEPT);
  for(unsigned i=0;i<sizeof(vectors)/sizeof(*vectors);i++){C(gh_id_sincos_reference(f(vectors[i][0]),&s,&c)==GH_ID_OK);C(u(s)==vectors[i][1]&&u(c)==vectors[i][2]);C(fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==flags);}
  for(unsigned i=0;i<sizeof(overshoot)/sizeof(*overshoot);i++){
   C(gh_id_sincos_reference(f(overshoot[i][0]),&s,&c)==GH_ID_OK);
   C(u(s)==overshoot[i][1]&&u(c)==overshoot[i][2]);
   C(fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==flags);
  }
  /* Both scalar entries evaluate the unreduced original polynomial.
   * 1F7EF0 signs the SQRT lane by input sign, even beyond pi; wrapping
   * or libc sine would produce different signs on these authored starts. */
  C(gh_id_cos_reference_001f7fb8(4.0f, &c) == GH_ID_OK && isfinite(c));
  C(gh_id_cos_reference_001f7fb8(-4.0f, &a) == GH_ID_OK && u(c) == u(a));
  C(fegetround() == modes[mode] && fetestexcept(FE_ALL_EXCEPT) == flags);
  c = 19;
  C(gh_id_cos_reference_001f7fb8(f(0x7f800000), &c) == GH_ID_UNSUPPORTED && c == 19);
  s=17;c=19;
  {
    static const uint32_t unreduced[][3] = {{0x40490fdcu, 0x00000000u, 0xbf800000u},
                                            {0xc0490fdcu, 0x80000000u, 0xbf800000u},
                                            /* R601 SSD0 authored maximum:120*binary32(0x3D00ADFD). */
                                            {0x4071463au, 0x3f1676c4u, 0xbf4f1d6eu},
                                            {0xc071463au, 0xbf1676c4u, 0xbf4f1d6eu},
                                            {0x40800000u, 0x3f41b78au, 0xbf275c72u},
                                            {0xc0800000u, 0xbf41b78au, 0xbf275c72u}};
    for (unsigned i = 0; i < sizeof(unreduced) / sizeof(*unreduced); i++) {
      C(gh_id_sincos_reference(f(unreduced[i][0]), &s, &c) == GH_ID_OK);
      C(u(s) == unreduced[i][1] && u(c) == unreduced[i][2]);
      C(fegetround() == modes[mode] && fetestexcept(FE_ALL_EXCEPT) == flags);
    }
    s = 17;
    c = 19;
    C(gh_id_sincos_reference(f(0x7f7fffffu), &s, &c) == GH_ID_UNSUPPORTED && s == 17 && c == 19);
    C(gh_id_sincos_reference(f(0x7f800000u), &s, &c) == GH_ID_UNSUPPORTED && s == 17 && c == 19);
    C(gh_id_sincos_reference(f(0xff800000u), &s, &c) == GH_ID_UNSUPPORTED && s == 17 && c == 19);
    C(fegetround() == modes[mode] && fetestexcept(FE_ALL_EXCEPT) == flags);
  }
  C(gh_id_angle_reference_001f7d48(2.35318f,&a)==GH_ID_OK&&u(a)==u(2.35318f));
  C(gh_id_angle_reference_001f7d48(f(0x40c90fdb),&a)==GH_ID_OK&&a==0);
  C(gh_id_angle_reference_001f7d48(f(0x40490fdc),&a)==GH_ID_OK&&a<0);C(gh_id_angle_reference_001f7d48(f(0xc0490fdc),&a)==GH_ID_OK&&a>0);
  C(gh_id_angle_reference_001f7d48(f(0x4fc90fda),&a)==GH_ID_OK&&a==0);
  C(gh_id_angle_reference_001f7d48(f(0xcfc90fdb),&a)==GH_ID_OK&&a==0);
  a=17;
  C(gh_id_angle_reference_001f7d48(f(0x4fc90fdb),&a)==GH_ID_UNSUPPORTED&&a==17);
  C(gh_id_angle_reference_001f7d48(f(0xcfc90fdc),&a)==GH_ID_UNSUPPORTED&&a==17);
  C(gh_id_angle_reference_001f7d48(NAN,&a)==GH_ID_UNSUPPORTED&&a==17);
  C(gh_id_sincos_reference(NAN,&s,&c)==GH_ID_UNSUPPORTED&&gh_id_sincos_reference(f(1),&s,&c)==GH_ID_UNSUPPORTED);
  C(fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==flags);
 }C(fesetenv(&original)==0);
 {gh_id_entry e[2]={{0}};gh_id_base b={0};b.entries=e;b.entry_count=2;e[0].parent_ref=-1;e[0].scale_x=e[0].scale_y=1;e[0].rotation_speed=f(0x3fc90fdb);e[0].color_base=0x80808080;e[0].pos_x=10;
  e[1].parent_ref=0;e[1].parent=e;e[1].scale_x=e[1].scale_y=1;e[1].pos_x=5;e[1].pos_y=6;e[1].color_base=0x80808080;
  C(gh_id_jobs_move(&b,NULL,NULL,&frontier)==GH_ID_UNSUPPORTED&&frontier.address==0x2aa6e0);
  C(gh_id_jobs_move_reference_rotation(&b,NULL,NULL,&frontier)==GH_ID_OK);C(e[0].rotation_x==10&&e[0].rotation_y==0&&e[0].draw_rotation==f(0x3fc90fdb));C(e[1].rotation_x==-6&&e[1].rotation_y==5&&e[1].draw_x==4&&e[1].draw_y==5);
  e[1].flags=0x80;C(gh_id_jobs_move_reference_rotation(&b,NULL,NULL,&frontier)==GH_ID_OK&&e[1].rotation_x==5&&e[1].rotation_y==6&&e[1].draw_rotation==0);
  e[0].parent_ref=0;e[0].parent=e;C(gh_id_jobs_move_reference_rotation(&b,NULL,NULL,&frontier)==GH_ID_BOUNDS);
 }
 /* Real original resource1 IDs14/21, not a synthetic widget/base replacement. */
 {gh_disc*d;size_t index;gh_disc_entry entry;unsigned char*data;gh_bundle bundle;gh_bundle_entry idd;gh_id_state*m=calloc(1,sizeof(*m));gh_id_runtime*r;
  C(m&&gh_disc_open(argv[1],&d)==GH_DISC_OK&&gh_disc_find(d,"etc/core_usa.bin",&index)==GH_DISC_OK&&gh_disc_entry_at(d,index,&entry)==GH_DISC_OK);data=malloc((size_t)entry.size);C(data&&gh_disc_read(d,index,0,data,(size_t)entry.size)==GH_DISC_OK);
  check_race_sequence_sources(d);
  {unsigned char coeff[16];static const unsigned char expected[]={0x14,0x9c,0x2e,0x36,0x1f,0xb2,0x4f,0xb9,0x3e,0x87,0x08,0x3c,0xa4,0xaa,0x2a,0xbe};C(gh_disc_read_boot_elf(d,0x2c0140,coeff,16)==GH_DISC_OK&&!memcmp(coeff,expected,16));}
  {unsigned char id_vu[0x50],sdk_vu[0x50];
   /* The load segment maps file offset 0x1000 to VA 0x100000. */
   C(gh_disc_read_boot_elf(d,0xf8f3c,id_vu,sizeof(id_vu))==GH_DISC_OK);
   C(gh_disc_read_boot_elf(d,0x20b5dc,sdk_vu,sizeof(sdk_vu))==GH_DISC_OK);
   C(!memcmp(id_vu,sdk_vu,sizeof(id_vu)));
   C(id_vu[0x44]==0xbd&&id_vu[0x45]==0x03&&id_vu[0x46]==0x87&&id_vu[0x47]==0x4b);
  }gh_disc_close(d);
  C(gh_bundle_open(data,(size_t)entry.size,&bundle)==GH_BUNDLE_OK&&gh_id_find_language_data(&bundle,&idd)==GH_MENU_OK&&gh_id_system_init_002acc70(m,&idd)==GH_MENU_OK);C(gh_id_runtime_create(m,1,&r)==GH_ID_OK&&gh_id_runtime_set_path_policy(r,GH_ID_PATH_REFERENCE_NEAREST)==GH_ID_OK);
  {
   gh_id_base marker={0};int returned,reclaimed;
   C(!gh_id_base_initialize_002a9ea0(r,&marker,1,8,NULL,NULL,&returned)&&returned==1);
   C(marker.entry_count==5&&!gh_id_jobs_move_reference_rotation(&marker,NULL,NULL,&frontier));
   gh_id_entry *entry=&marker.entries[2];
   C(entry->kind==3&&entry->id==1&&entry->b89==3&&entry->b8a==1&&entry->b8b==37);
   gh_game_pl_camera camera={.constructed=1};
   gh_player_shared_vector pivot={.initialized=1};
   const float screen[16]={64,0,0,0,0,64,0,0,0,0,0,0,2048,2048,1000,1};
   const float identity[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
   memcpy(camera.fields,screen,64);
   memcpy(camera.fields+0x140,identity,64);
   memcpy(camera.fields+0x208,&(float){8},4);
   marker.vector_a[2]=4;
   marker.f40=1.0f/128;
   marker.h44=27;
   entry->color=0x80808080;
   gh_enemy_marker_quad packet;
   uint32_t pc=0;
   C(!gh_enemy_marker_quad_002ab360(&camera,&pivot,m,&marker,entry,&packet,&pc)&&!pc);
   C(packet.visible&&packet.quad.vertex_count==4&&packet.order.bank==6&&packet.order.depth==27);
   C(packet.prim==0x54&&packet.test==0x5000d&&packet.alpha==UINT64_C(0x8000000044)&&
     packet.tex1==0x60&&!packet.clamp&&packet.texture.width==64&&packet.texture.height==64&&
     packet.texture.tex0==UINT64_C(0x199308000)&&entry->color==0x20808080);
   for(unsigned i=0;i<4;i++){
    const gh_effect_trans_vertex *vertex=&packet.quad.vertices[i];
    const double x=(256.0-entry->draw_x-((i&1)?0:(double)entry->f68*entry->draw_scale_x))/128;
    const double y=(224.0-entry->draw_y+((i&2)?(double)entry->f6c*entry->draw_scale_y:0))/128;
    C(vertex->x12_4==(int32_t)((float)(2048.0+x*64)*16));
    C(vertex->y12_4==(int32_t)((float)(2048.0+y*64)*16));
    C(vertex->z==1000&&vertex->rgba==0x20808080&&vertex->q==1);
    C(vertex->s==entry->f70[(i&1)?0:2]&&vertex->t==entry->f70[(i&2)?1:3]);
   }
   /* Encoded X spills into Y. Negative raw Z keeps its XYZ2 bits. */
   float offscreen[16];
   memcpy(offscreen,screen,sizeof(offscreen));
   offscreen[10]=-1000;
   memcpy(camera.fields,offscreen,sizeof(offscreen));
   marker.vector_a[0]=64;
   C(!gh_enemy_marker_quad_002ab360(&camera,&pivot,m,&marker,entry,&packet,&pc)&&!pc);
   C(packet.visible&&packet.quad.vertex_count==4);
   for(unsigned i=0;i<4;i++){
    const gh_effect_trans_vertex *vertex=&packet.quad.vertices[i];
    const float x=(float)((256.0-entry->draw_x-((i&1)?0:(double)entry->f68*entry->draw_scale_x))/128+64);
    const float y=(float)((224.0-entry->draw_y+((i&2)?(double)entry->f6c*entry->draw_scale_y:0))/128);
    const unsigned packed=(unsigned)((2048+x*64)*16)|((unsigned)((2048+y*64)*16)<<16);
    C(vertex->x12_4==(int32_t)(packed&0xffffu)&&vertex->y12_4==(int32_t)(packed>>16)&&vertex->z==(uint32_t)-3000);
   }
   /* A negative packed X sign-extends through Y and Z on the left only. */
   memcpy(camera.fields,screen,sizeof(screen));
   marker.vector_a[0]=-32.0f-(256.0f-entry->draw_x-entry->f68*entry->draw_scale_x*.5f)/128.0f;
   C(!gh_enemy_marker_quad_002ab360(&camera,&pivot,m,&marker,entry,&packet,&pc)&&!pc);
   C(packet.visible&&packet.quad.vertex_count==4);
   for(unsigned i=0;i<4;i++){
    const gh_effect_trans_vertex *vertex=&packet.quad.vertices[i];
    C(vertex->z==((i&1)?1000u:UINT32_MAX));
    if(!(i&1))C(vertex->y12_4==65535);
   }
   gh_stage_textures *textures;
   const gh_stage_material *material,*again;
   C(!gh_stage_textures_create(&textures));
   C(!gh_stage_tim2_marker_resolve_0015e0a0(textures,packet.texture.source.bytes,
       packet.texture.source.size,&material));
   C(!gh_stage_tim2_marker_resolve_0015e0a0(textures,packet.texture.source.bytes,
       packet.texture.source.size,&again)&&again==material);
   C(material->source_tex0==UINT64_C(0x2000000599308000)&&material->psm==19&&
     material->draw_tcc==1&&material->rgba_bytes==64*64*4);
   gh_tim2_picture raw;
   C(!gh_tim2_first(packet.texture.source.bytes,packet.texture.source.size,&raw));
   unsigned clut_seen=0;
   for(unsigned i=0;i<64*64;i++){
    unsigned index=raw.image[i];
    unsigned palette=(index&0xe7)|((index&8)<<1)|((index&16)>>1);
    clut_seen+=(palette!=index);
    C(!memcmp(material->rgba_gs+i*4,raw.clut+palette*4,4));
   }
   C(clut_seen);
   gh_stage_textures_destroy(textures);
   C(!gh_id_base_release_002aa078(r,&marker,&returned,&reclaimed)&&reclaimed);
   puts("PASS ISO ID8 marker projection, actual atlas and entry, affine ST/Q, GS TEST/TEX1/ALPHA, bank6 depth27");
  }
  for (unsigned id = 14; id <= 21; id += 7) {
    gh_id_base b = {0};
    int ret, reclaimed;
    C(gh_id_base_initialize_002a9ea0(r, &b, 1, (int)id, NULL, NULL, &ret) == GH_ID_OK && ret == 1);
    C(b.entry_count > 2 && b.entries[2].rotation_speed > 2.35f && b.entries[2].rotation_speed < 2.36f);
    if (id == 14)
      custom_id_fixture(b.entries);
    b.playing = 0;
    C(gh_id_jobs_move_reference_rotation(&b, NULL, NULL, &frontier) == GH_ID_OK);
    C(b.entries[2].draw_rotation == b.entries[2].rotation_speed);
    C(b.entries[2].rotation_x == b.entries[2].pos_x && b.entries[2].rotation_y == b.entries[2].pos_y);
    printf("realID%u entry2 angle=%08x flags=%08x position unchanged, native layout PASS\n", id,
           u(b.entries[2].rotation_speed), b.entries[2].flags);
    C(gh_id_base_release_002aa078(r, &b, &ret, &reclaimed) == GH_ID_OK && reclaimed);
  }
  C(gh_id_runtime_destroy(r) == GH_ID_OK);
  free(m);
  free(data);
 }
 puts("PASS explicit original rotation reference: VU vector goldens, angle edges, FEnv, hierarchy and real ISO IDs14/21; exact default remains strict");return 0;
}
