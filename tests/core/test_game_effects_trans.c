#include "game_effect_node.h"
#include "game_esp_create.h"
#include "game_effects_frame.h"
#include "game_camera_envelope.h"
#include "game_actor_two_bone.h"
#include "game_effects_trans.h"
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static void put(void*p,uint32_t n){memcpy(p,&n,4);}
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
static gh_effect_emitter_view emitter(gh_game_effects*e,unsigned i){gh_effect_emitter_view v;C(!gh_effect_create_emitter_at(e,i,&v));return v;}
typedef struct {unsigned slot;uint32_t serial;} created;
static created make(gh_esp_create_bindings*b,unsigned source){gh_effect_emitter_view v=emitter(b->storage.effects,source);gh_esp_create_call c={0};C(!gh_esp_create_begin_00300e30(&c,source,v.serial));C(!gh_game_esp_create_00300e30(&c,b)&&c.complete);return (created){c.slot,c.serial};}
typedef struct {gh_effect_trans_packet packets[8];unsigned count,fail_index,fail_left,attempts;} capture;
static gh_effect_status capture_emit(void*context,const gh_effect_trans_packet*p){capture*c=context;c->attempts++;if(c->count==c->fail_index&&c->fail_left){c->fail_left--;return GH_EFFECT_UNSUPPORTED;}C(c->count<8);c->packets[c->count++]=*p;return GH_EFFECT_OK;}
static void core09_grid(const gh_effect_create_bindings *producer,
                        gh_esp_create_bindings *create,
                        gh_effects_trans_bindings *draw,
                        const void *core,size_t core_bytes)
{
 gh_game_effects *effects=producer->storage.effects;
 gh_effect_create_call call={0};
 const gh_effect_create_request request={.bank=0,.index=9,.mode=1,.selector=-1};
 C(!gh_effect_create_begin(&call,&request));
 C(!gh_game_effect_create_00306528(&call,producer)&&call.complete);
 unsigned found=0;
 created particle={0};
 for(unsigned slot=0;slot<256;++slot){
  gh_effect_emitter_view source;
  if(gh_effect_create_emitter_at(effects,slot,&source)||
     !gh_effect_esp08_grid_row(source.record))continue;
  ++found;
  particle=make(create,slot);
 }
 C(found==1);
 gh_effect_esp_view view;
 C(!gh_effect_create_esp_at(effects,particle.slot,&view)&&view.initialized&&
   view.type==8&&view.serial==particle.serial&&!view.actor&&!view.selector);
 uint32_t grid_side;
 memcpy(&grid_side,view.payload+0x2c8,sizeof(grid_side));
 C(grid_side==4);
 gh_stage_textures *materials;
 C(!gh_stage_textures_create(&materials)&&!gh_stage_core_textures(materials,core,core_bytes));
 capture grid={0};
 draw->textures=materials;
 draw->emit=capture_emit;
 draw->context=&grid;
 gh_game_effects_trans trans={0};
 C(!gh_effects_trans_begin_002fb310(&trans));
 C(!gh_game_effects_trans_002fb310(&trans,draw)&&trans.complete&&grid.count==1);
 const gh_effect_trans_packet *packet=grid.packets;
 C(packet->original_callee==0x2eaf70&&packet->kind==GH_EFFECT_PASS_SPRITE&&
   packet->prim==0x54&&packet->quad_count==9&&packet->order.bank==4&&packet->order.depth==10&&
   packet->alpha==UINT64_C(0x8000000044)&&packet->test==0x5000d&&
   packet->zbuf==UINT64_C(0x13a0000f8)&&packet->restore_zbuf==0x3a0000f8&&
   packet->writes_clamp&&!packet->clamp&&!packet->writes_tex1);
 for(unsigned i=0;i<9;++i){
  const gh_effect_trans_quad *q=packet->quads+i;
  C(q->vertex_count==4);
  for(unsigned k=0;k<4;++k){
   unsigned x=i%3+(k>>1),y=i/3+(k&1);
   const gh_effect_trans_vertex *point=q->vertices+k;
   C(point->q==1.0f&&point->s==(float)x/3.0f&&point->t==((float)y/3.0f)*11.0f);
   C(point->rgba==packet->quads[0].vertices[0].rgba&&point->z==65535);
  }
  if(i%3<2)C(!memcmp(q->vertices+2,q[1].vertices,2*sizeof(q->vertices[0])));
  if(i<6){
   C(!memcmp(q->vertices+1,q[3].vertices,sizeof(q->vertices[0])));
   C(!memcmp(q->vertices+3,q[3].vertices+2,sizeof(q->vertices[0])));
  }
 }
 /* The original 306200 scan stops only the active incoming screen effect.
  * Verify the full EST row, including its registry owner, before pausing. */
 gh_effect_release_bindings release=producer->storage;
 release.actor_match=gh_effect_create_actor_match;release.context=effects;
 uint32_t pc=0;
 unsigned stopped=0;
 C(gh_effect_special_grid_bound(effects,view.record,0x90000,1));
 uint8_t copy[0x2f0];memcpy(copy,view.record.bytes,sizeof(copy));
 C(!gh_effect_special_grid_bound(effects,(gh_effect_view){copy,sizeof(copy)},0x90000,1));
 put(view.payload+0x23a,0xa0000u);
 C(gh_game_effect_release_00306200(&release,NULL,1,1,&pc,&stopped)==GH_EFFECT_UNSUPPORTED&&pc==0x2fbe50);
 put(view.payload+0x23a,0x90000u);
 C(!gh_game_effect_release_00306200(&release,NULL,1,1,&pc,&stopped)&&stopped==particle.slot);
 C(release.esp[0x100080+4*(particle.slot/32)+3-(particle.slot%32)/8]&(0x80u>>(particle.slot%8)));
 C(!gh_game_effect_release_00306200(&release,NULL,1,1,&pc,&stopped));
 const gh_effect_create_request off={.bank=0,.index=10,.mode=-1,.selector=-1};
 C(!gh_effect_create_begin(&call,&off));
 C(!gh_game_effect_create_00306528(&call,producer)&&call.complete);
 unsigned replacement=0;
 for(unsigned i=0;i<256;i++){
  gh_effect_emitter_view source;
  if(gh_effect_create_emitter_at(effects,i,&source)||
     !gh_effect_special_grid_bound(effects,source.record,0xa0000u,UINT32_MAX))continue;
  C(!gh_effect_special_grid_bound(effects,source.record,0x90000u,1));
  created exit_particle=make(create,i);
  C(!gh_effect_create_esp_at(effects,exit_particle.slot,&view)&&view.type==8&&view.initialized);
  ++replacement;
 }
 C(replacement==1);
 grid=(capture){0};
 C(!gh_effects_trans_begin_002fb310(&trans));
 C(!gh_game_effects_trans_002fb310(&trans,draw)&&trans.complete&&grid.count==1&&grid.packets[0].quad_count==9);
 puts("PASS 291D48 registered screen grids, original release scan and CORE0A exit packets");
 gh_stage_textures_destroy(materials);
}


int main(int argc,char**argv){C(argc==3||argc==4);FILE*file=fopen(argv[2],"rb");C(file&&!fseek(file,0,SEEK_END));long bytes=ftell(file);C(bytes>0&&!fseek(file,0,SEEK_SET));uint8_t*elf=malloc((size_t)bytes);C(elf&&fread(elf,1,(size_t)bytes,file)==(size_t)bytes);fclose(file);gh_effects_frame_globals globals={0};gh_camera_envelope envelope={0};uint32_t f;C(!gh_effects_frame_globals_from_elf(&globals,elf,(size_t)bytes)&&!gh_game_camera_envelope_from_elf(&envelope,elf,(size_t)bytes,&f));
 gh_disc*disc;C(!gh_disc_open(argv[1],&disc));size_t cn,rn;uint8_t*core=load(disc,"etc/core.dat",&cn),*roombytes=load(disc,"st1/r100.dat",&rn);gh_bundle room;C(!gh_bundle_open(roombytes,rn,&room));gh_game_effects*e=calloc(1,sizeof(*e));uint8_t*esp=calloc(1,0x100180),*emit=calloc(1,0x26060);C(e&&esp&&emit&&!gh_game_effects_initialize_00305a68(e,esp,0x100180,emit,0x26060,core,cn,&room));gh_boot_work work={0};gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,123);gh_effect_release_bindings storage={.effects=e,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060};gh_effect_create_bindings producer={.storage=storage,.work=&work,.random=&random};for(unsigned i=0;i<2;i++){gh_effect_create_call c={0};C(!gh_effect_create_ambient_begin_00305e88(&c,0)&&!gh_game_effect_create_00306528(&c,&producer)&&c.complete);}C(emitter(e,0).first_esp_child==-1&&emitter(e,1).first_esp_child==-1);
 gh_esp_create_bindings b={.storage=storage,.random=&random,.work=&work,.policy=GH_STATIC_BINARY32_REFERENCE,.globals=&globals,.atan_coeff=envelope.atan_coeff};created a=make(&b,0);gh_display_state display={0};C(!gh_display_state_from_elf(&display,elf,(size_t)bytes)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));gh_effects_trans_bindings tb={.storage=storage,.work=&work,.globals=&globals,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE,.cvt_policy=GH_FRAME_CHOP_REFERENCE};gh_game_effects_trans call={0};C(!gh_effects_trans_begin_002fb310(&call));C(gh_game_effects_trans_002fb310(&call,&tb)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x2e9808&&call.pending&&!call.enqueued);capture output={.fail_index=4,.fail_left=3};tb.emit=capture_emit;tb.context=&output;C(gh_game_effects_trans_002fb310(&call,&tb)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x2e83d8&&call.enqueued==4&&output.count==4&&call.call_stage==4&&call.pending);gh_effect_trans_packet pending=call.packet;for(unsigned retry=0;retry<2;retry++)C(gh_game_effects_trans_002fb310(&call,&tb)==GH_EFFECT_UNSUPPORTED&&call.enqueued==4&&output.count==4&&!memcmp(&pending,&call.packet,sizeof(pending)));gh_game_effects_trans copied=call;C(gh_game_effects_trans_002fb310(&copied,&tb)==GH_EFFECT_ARGUMENT);C(!gh_game_effects_trans_002fb310(&call,&tb)&&call.complete&&call.enqueued==7&&output.count==7);unsigned attempts=output.attempts;C(!gh_game_effects_trans_002fb310(&call,&tb)&&output.attempts==attempts);const unsigned expected_order[]={2,1,0,3,5,4,6};gh_ui_order_group groups[7];size_t sorted[7],written,omitted;for(unsigned i=0;i<7;i++)groups[i]=output.packets[i].order;C(!gh_ui_order_indices(groups,7,0,0,sorted,7,&written,&omitted)&&written==7&&!omitted);for(unsigned i=0;i<7;i++)C(sorted[i]==expected_order[i]);for(unsigned i=0;i<7;i++){const gh_effect_trans_packet*p=output.packets+i;C(p->order.bank==4&&p->slot==a.slot&&p->serial==a.serial&&p->inherited_sampler&&p->restores_scene_target&&p->texture_flush_after&&p->restore_zbuf==0x3a0000f8&&!p->restore_frame_mask);}C(output.packets[0].kind==GH_EFFECT_PASS_CLEAR&&!output.packets[0].writes_tex0&&output.packets[0].prim==6&&output.packets[0].quads[0].vertex_count==2);C(output.packets[0].quads[0].vertices[0].x12_4==28672&&output.packets[0].quads[0].vertices[0].y12_4==29184&&output.packets[0].quads[0].vertices[1].x12_4==30720);C(output.packets[3].destination==GH_EFFECT_SURFACE_3900&&output.packets[3].quads[0].vertices[1].x12_4==30704&&output.packets[3].quads[0].vertices[3].y12_4==30976&&output.packets[3].tex0==UINT64_C(0x2000000664020e00));C(output.packets[4].quad_count==25&&output.packets[4].quads[0].vertices[0].rgba==0x800a0a0au&&output.packets[4].quads[2].vertices[0].v12_4==24&&output.packets[4].quads[2].vertices[2].y12_4==29184+111*16);C(output.packets[5].source==GH_EFFECT_SURFACE_3900&&output.packets[5].destination==GH_EFFECT_SURFACE_3A00);C(output.packets[6].frame_mask==0xff000000u&&output.packets[6].alpha==UINT64_C(0x8000000068)&&output.packets[6].quads[0].vertices[0].rgba==0x80808080u);
const int rounding_modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};for(unsigned mode=0;mode<4;mode++){C(!gh_effects_trans_begin_002fb310(&call));capture checked={0};tb.context=&checked;C(!fesetround(rounding_modes[mode])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));C(!gh_game_effects_trans_002fb310(&call,&tb)&&call.complete&&checked.count==7&&fegetround()==rounding_modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);C(!memcmp(checked.packets,output.packets,sizeof(output.packets[0])*7));}C(!fesetround(FE_TONEAREST));tb.context=&output;
if(argc==4){FILE*dump=fopen(argv[3],"wb");C(dump);fprintf(dump,"display %d %d\n",display.screen_width,display.screen_lines);for(unsigned i=0;i<25;i++)fprintf(dump,"tap %u %08X %08X\n",i,globals.gaussian_offsets_61b540[i],globals.gaussian_weights_61b5c0[i]);for(unsigned i=0;i<7;i++){const gh_effect_trans_packet*p=output.packets+i;fprintf(dump,"packet %u %X %u %u %u\n",i,p->original_callee,p->kind,p->quad_count,p->prim);fprintf(dump,"state %u %llX %llX %llX %X %llX %u %X %llX\n",i,(unsigned long long)p->alpha,(unsigned long long)p->test,(unsigned long long)p->zbuf,p->frame_mask,(unsigned long long)p->tex0,p->writes_tex0,p->restore_frame_mask,(unsigned long long)p->restore_zbuf);for(unsigned q=0;q<p->quad_count;q++)for(unsigned k=0;k<p->quads[q].vertex_count;k++){const gh_effect_trans_vertex*v=p->quads[q].vertices+k;fprintf(dump,"vertex %u %u %u %d %d %u %u %u %08X\n",i,q,k,v->x12_4,v->y12_4,v->z,v->u12_4,v->v12_4,v->rgba);}}C(!fclose(dump));}
/* Wholepool outergates need neither storage norbackend; actualpaused/hidden
 * particles are omitted, with no invented blankdraw callback. */
C(!gh_effects_trans_begin_002fb310(&call));put((uint8_t*)&work+0x5e0,0x10000000);gh_effects_trans_bindings absent={.work=&work};C(!gh_game_effects_trans_002fb310(&call,&absent)&&call.complete&&!call.enqueued);put((uint8_t*)&work+0x5e0,0);C(!gh_effects_trans_begin_002fb310(&call));put((uint8_t*)&work+0x58c,0x400);C(!gh_game_effects_trans_002fb310(&call,&absent)&&call.complete);put((uint8_t*)&work+0x58c,0);C(!gh_effect_create_esp_abort_native(e,a.slot,a.serial));C(!gh_effects_trans_begin_002fb310(&call));tb.display=NULL;tb.emit=NULL;tb.context=NULL;C(!gh_game_effects_trans_002fb310(&call,&tb)&&call.complete&&!call.enqueued);tb.display=&display;core09_grid(&producer,&b,&tb,core,cn);gh_effect_create_forget_on_owner_destroy(e);gh_disc_close(disc);free(e);free(esp);free(emit);free(core);free(roombytes);free(elf);puts("PASS actualR100 type6 seven semanticpasses/25tap geometry+Chopcolour/ONEOTLIFO, missingprovider+latefailure retry no duplicate, gates/empty; noGPU/rendercompletionclaim");return 0;}
