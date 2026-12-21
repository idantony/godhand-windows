#include "game_player_square_frame.h"
#include "game_player_attack_hitarea.h"
#include "game_effect_release.h"
#include "game_player_idle_input.h"
#include "game_player_door_probe.h"
#include "game_actor_motion_call.h"
#include "game_actor_motion_step.h"
#include "game_actor_motion_ik.h"
#include "game_enemy_factory.h"
#include "game_enemy_manager.h"
#include "game_enemy_entry.h"
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t word(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static float num(const void*p){float n;memcpy(&n,p,4);return n;}
static uint8_t*load(gh_disc*d,const char*name,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,name,&i)&&!gh_disc_entry_at(d,i,&e));uint8_t*p=malloc(*n=(size_t)e.size);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
typedef struct {
 gh_actor_motion motion;
 gh_actor_motion_call call;
 gh_actor_motion_bindings bindings;
 unsigned begins,sounds;
 int block;
 unsigned triangle;
} bridge;
static gh_player_init_status begin_motion(void*ctx,const gh_player_motion_request*r,uint32_t*f)
{
 bridge *b=ctx;
 b->begins++;
 if(b->triangle)C(r->motion_offset==0x992e0&&r->sequence_candidate_offset==0x9ad20&&
   r->start_frame_bits==0x40a00000u&&r->blend_frames==7&&r->flags==0x40&&r->release_previous_sequence);
 else C(r->motion_offset==0x955a0&&r->sequence_candidate_offset==0x96520&&
   !r->start_frame_bits&&r->blend_frames==7&&r->flags==0x40&&r->release_previous_sequence);
 if(b->block){b->block=0;*f=0x2a8578;return GH_PLAYER_INIT_UNSUPPORTED;}
 gh_actor_motion_status e=gh_actor_motion_call_open_parameters_002a8578(
  &b->call,&b->motion,&b->bindings,r->motion_offset,r->sequence_candidate_offset,
  r->start_frame_bits,r->blend_frames,r->flags,r->release_previous_sequence);
 if(!e)e=gh_actor_motion_call_step_002a8578(&b->call);
 *f=b->call.frontier;
 return e?GH_PLAYER_INIT_UNSUPPORTED:GH_PLAYER_INIT_OK;
}
static gh_actor_motion_status sound(void *context,const gh_motion_sound_request *r,uint32_t *handle,uint32_t *frontier)
{
 bridge *b=context;
 C(r->actor==&b->bindings.model->root&&r->model==b->bindings.model&&!r->part);
 if(b->triangle){
  C(r->bank==0&&r->program==(b->sounds?243:203));
  ++b->sounds;*handle=17;return GH_ACTOR_MOTION_OK;
 }
 C(r->bank==0&&r->program==(b->sounds<2?203:24));
 b->sounds++;
 if(b->sounds==1){*frontier=0x2cba48;return GH_ACTOR_MOTION_BUSY;}
 *handle=17;
 return GH_ACTOR_MOTION_OK;
}
static gh_player_frame_status advance_motion(void *context,const gh_player_motion_request *r,
 int *ended,uint32_t *frontier)
{
 bridge *b=context;
 gh_actor_motion_status e=gh_actor_motion_step_00157c18(
  &b->motion,*r->rate,GH_STATIC_BINARY32_REFERENCE,ended,frontier);
 return e?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_OK;
}
static gh_player_frame_status strike(void *context,const gh_title_player_view *player,
 gh_hitarea_object give[5],uint32_t *frontier)
{
 (void)context;
 return gh_player_attack_hitarea_0010a438(player,give,frontier)?
        GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_OK;
}
#include "r101_square_target_position_fixture.inc"
#include "r102_square_triangle_target_fixture.inc"
int main(int argc,char**argv){
 C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t rn,pn,cn;uint8_t *core=load(d,"etc/core.dat",&cn);uint8_t*room_bytes=load(d,"st1/r100.dat",&rn),*pl=load(d,"pl/pl00.dat",&pn);size_t en=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(en),*copy=malloc(pn);C(elf&&copy&&!gh_disc_read_boot_elf(d,0,elf,en));memcpy(copy,pl,pn);gh_disc_close(d);r101_target_position_fixture(elf,en);gh_bundle room,bundle;gh_bundle_entry md,texture;C(!gh_bundle_open(room_bytes,rn,&room)&&!gh_bundle_open(pl,pn,&bundle)&&!gh_bundle_find(&bundle,"MD",0,&md)&&!gh_bundle_find(&bundle,"TM3",0,&texture));
 int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};for(unsigned mode=0;mode<8;mode++){
  gh_heap*heap;C(!gh_heap_create(16*1024*1024,&heap));gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));gh_scene_at_manager at={0};C(!gh_scene_at_initialize_units_002c0f90(&at,&room,heap,0x100,1));gh_game_scene_tables actors={0};C(!gh_scene_actors_0012e670(&actors,&room));
  gh_game_init_state*init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);gh_boot_work work={0};work.room=0x100;uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_game_title_player player={0};C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));gh_actor_model model={0};int original;C(gh_actor_model_initialize_00149738(&model,&player.view,&work,&pools,&md,&texture,0,0,GH_STATIC_BINARY32_REFERENCE,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&model.parts_ready&&model.part_count==32);
  /* This focused consumer needs canonical32skeletalparts only. Whole model
   * packets/PlayerInit are not fabricated as complete for this test. */
  /* This isolated frame fixture supplies the PL00 kind normally set by its factory. */
  memcpy(raw+0x2fe,&(uint16_t){0x100},2);
  raw[0x570]=raw[0x571]=255;gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,en));bridge backend={0};gh_frame_random random={0};C(!gh_frame_seed_0031ceb8(&random,&init->random,GH_FRAME_CHOP_REFERENCE));backend.bindings=(gh_actor_motion_bindings){.model=&model,.resource=pl,.resource_bytes=pn,.work=&work,.ik_globals=&ik,.sequence_random=&random,.sound=sound,.sound_context=&backend};size_t idle=word(pl+0x28);C(!gh_actor_motion_begin_002a8578(&backend.motion,&backend.bindings,idle,idle,0));uint32_t pc;int ended;C(!gh_actor_motion_step_00157c18(&backend.motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!gh_actor_model_update_hierarchy_00149eb8(&model,GH_STATIC_BINARY32_REFERENCE));
  uint8_t save[GH_CORE_SAVE_BYTES]={0};
  gh_core_save_view save_view={save,sizeof(save)};
  C(!gh_core_save_system_init(save_view)&&!gh_core_save_game_init(save_view,&work));
  C(word(save+0x1b0)==0&&word(save+0x1d0)>0);
  const float rate=1;
  const gh_player_frame_bindings bindings={.player=&player,.work=&work,.init=init,
   .current_player=&player.view,.elf=elf,.elf_bytes=en,.model=&model,.resource=pl,
   .resource_bytes=pn,.rate=&rate,.initialize_motion=begin_motion,.motion_context=&backend,
   .save=save_view,.numeric_policy=GH_CAMERA_NATIVE_BINARY32_REFERENCE};
  gh_game_effects *effects=calloc(1,sizeof(*effects));
  uint8_t *esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);
  C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(
    effects,esp,0x100180,emitters,0x26060,core,cn,&room));
  gh_effect_release_bindings effect={.effects=effects,.esp=esp,.esp_bytes=0x100180,
   .emitters=emitters,.emitter_bytes=0x26060};
  gh_hitarea_object give[5];
  gh_collision_pairs pairs={0};
  gh_game_math_globals math={0};
  C(!gh_game_math_globals_from_elf(&math,elf,en)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
  C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
  const gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
  const uint32_t heights[]={0x3f800000,0x3f000000,0x3f000000,0x40a00000};
  const uint32_t radii[]={0x3f800000,0x3e4ccccd,0x3e4ccccd,0x3e99999a};
  const uint32_t offsets[5][3]={{0,0x3f000000,0},{0,0x3fa66666,0x3e4ccccd},
    {0,0x3f4ccccd,0x3e4ccccd},{0,0x3f800000,0xbe4ccccd},{0,0x3fa66666,0}};
  const uint32_t rotations[5][3]={{0},{0x3fc90fdb,0,0},{0x3fc90fdb,0,0},{0xbfc90fdb,0,0},{0}};
  const uint32_t box_size[]={0x3f800000,0x3f000000,0x3f800000};
  C(!gh_hitarea_objects_construct_001fde00(init,&pc)&&!gh_game_object_pool_reset_001fdea8(init));
  for(unsigned i=0;i<5;i++){
   int present=0,index=-1;
   C(!gh_hitarea_object_create_001fe0e8(init,&player.view,0,&give[i],&present,&pc)&&present);
   if(i<4)C(!gh_hitarea_add_cylinder_001fdc00(&give[i],&shapes,raw+0x80,
        offsets[i],rotations[i],heights[i],radii[i],&index,&pc));
   else C(!gh_hitarea_add_box_001fd9d8(&give[i],&shapes,raw+0x80,
        offsets[i],rotations[i],box_size,&index,&pc));
   C(index==(int)i&&!gh_hitarea_object_set_active_001fd668(&give[i],0,&pc));
  }
  gh_player_frame_bindings live=bindings;
  live.give_objects=give;live.give_binding_known=1;live.give_present_mask=31;
  live.auxiliary_bindings_known=1;live.advance_motion=advance_motion;live.effects=&effect;
  gh_player_target selected={0};
  const gh_player_target_bindings targets={.pools=&pools,.actors=&actors,.player=&player.view,.elf=elf,.elf_bytes=en};
  gh_player_square_frame_bindings attack={.frame=&live,.target_bindings=&targets,.target_640=&selected};
  gh_player_square_frame call={0};
  const unsigned triangle=mode>=4;
  backend.triangle=triangle;
  if(triangle){
   raw[0x622]=3;
   memcpy(raw+0x15f4,&(uint32_t){0x20},4);
   const gh_player_idle_input_bindings idle_bindings={.frame=live,.targets=targets};
   gh_player_idle_input idle_input={0};
   int chosen;
   C(!gh_game_player_idle_input_00123938(&idle_input,&idle_bindings,&chosen)&&chosen&&
       raw[0x5e2]==1&&raw[0x2f5]==0xb);
   raw[0x622]=0; /* Original three-frame edge buffer ages outside 10D3A8. */
   }else raw[0x2f5]=0xb;
  backend.block=1;
  C(!fesetround(modes[mode%4])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
  C(gh_game_player_square_frame_0010d3a8(&call,&attack)==GH_PLAYER_FRAME_UNSUPPORTED&&
    call.frontier==0x2a8578&&call.stage==4&&backend.begins==1&&!raw[0x5e0]);
  gh_player_frame_status e=gh_game_player_square_frame_0010d3a8(&call,&attack);
  if(e)fprintf(stderr,"initial frame stage %u frontier %X\n",call.stage,call.frontier);
  C(!e&&raw[0x2f6]==1&&raw[0x5e0]==1&&num(raw+0x430)>0&&word(raw+0x15f4)==(triangle?0x520u:0x500u));
  unsigned complete_frames=1;
  for(unsigned i=0;i<(triangle?22u:12u);i++){
   C(!gh_player_square_frame_reset(&call));
   e=gh_game_player_square_frame_0010d3a8(&call,&attack);
   if(e&&call.frontier==0x2cba48)e=gh_game_player_square_frame_0010d3a8(&call,&attack);
   if(e)break;
   complete_frames++;
  }
  if(call.frontier!=0x10a438)fprintf(stderr,"strike stage %u frontier %X after %u\n",call.stage,call.frontier,complete_frames);
  C(e==GH_PLAYER_FRAME_UNSUPPORTED&&call.frontier==0x10a438&&call.stage==14&&
    complete_frames>=4&&backend.begins==2&&backend.sounds==(triangle?2u:3u)&&(raw[0x3ac]&3)==(triangle?1u:2u));
  uint32_t time=word(raw+0x430),turn=word(raw+0x568);
  C(gh_game_player_square_frame_0010d3a8(&call,&attack)==GH_PLAYER_FRAME_UNSUPPORTED&&
    call.frontier==0x10a438&&word(raw+0x430)==time&&word(raw+0x568)==turn);
  attack.hit_area_0010a438=strike;
  C(!gh_game_player_square_frame_0010d3a8(&call,&attack)&&call.stage==17&&word(raw+0x430)==time);
  const uint8_t *node;
  gh_collision_pair_shape box;
  C(!gh_hitarea_node_at(&give[4],0,&node,&box)&&(word(box.record)&2)&&
    word(give[4].bytes+0x4c)==(triangle?12u:3u)&&give[4].bytes[0x46]==(triangle?0x12:7)&&raw[0x5e6]==1);
  const uint8_t *shape=box.record+0xe0;
  C(word(shape+0x44)==(triangle?0x3f000000u:0x3f666666u)&&word(shape+0x48)==0x3f333333u);
  C(word(shape+0x110)==(triangle?0x3fe66666u:0x3f333333u)&&
    word(shape+0x114)==(triangle?0x3fc00000u:0x3f800000u)&&
    word(shape+0x118)==(triangle?0x3fe66666u:0x3f99999au));
  unsigned active=1;
  for(unsigned i=0;i<60&&raw[0x2f5];i++){
   for(unsigned k=0;k<5;k++)C(!gh_hitarea_object_set_active_001fd668(&give[k],0,&pc));
   C(!gh_player_square_frame_reset(&call));
   e=gh_game_player_square_frame_0010d3a8(&call,&attack);
   if(e)fprintf(stderr,"retire stage %u frontier %X\n",call.stage,call.frontier);
   C(!e);
   C((word(box.record)&2)==((raw[0x3ac]&3)?2u:0u));
   active+=(raw[0x3ac]&3)!=0;
  }
  C(!raw[0x2f5]&&!raw[0x2f6]&&call.ended&&active==(triangle?3u:2u)&&raw[0x5e4]==1&&
    !raw[0x5e6]&&!word(raw+0x1668)&&!word(raw+0x166c)&&!(word(raw+0x15f4)&2));
  C(fegetround()==modes[mode%4]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);
  /* Actual4794: Circle edge3, no stick, SEQ50, set0/slot1 during Square. */
  const int16_t circle_room=work.room;
  for(unsigned room_index=0;room_index<4;++room_index){
   static const int16_t rooms[]={0x100,0x101,0x104,0x200};work.room=rooms[room_index];
   memset(raw+0x61e,0,10);raw[0x623]=3;memcpy(raw+0x3ac,&(uint16_t){0x50},2);
   memcpy(raw+0x15f4,&(uint32_t){0x20},4);memcpy(raw+0x2f4,&(uint32_t){0x00010b00},4);
   memcpy(raw+0x5e0,&(uint32_t){1},4);memset(raw+0x608,0,8);
   memset((uint8_t*)&work,0,16);memcpy((uint8_t*)&work+8,&(uint32_t){64},4);
   gh_player_square_frame circle={.stage=15};
   C(!gh_game_player_square_frame_0010d3a8(&circle,&attack)&&circle.input_result&&circle.stage==17&&
     word(raw+0x2f4)==0xb00&&word(raw+0x5e0)==0x00020000);
  }
  /* The R102 link allows R2 ahead of buffered face buttons. A held
   * trigger, missing SEQ10 or active mode must preserve readiness. */
  work.room=0x102;
  uint8_t saved_heat[sizeof(init->heat)];memcpy(saved_heat,init->heat,sizeof(saved_heat));
  for(unsigned test=0;test<6;test++){
   memset(raw+0x61e,0,10);raw[0x623]=(test==0?3:0);
   memcpy(raw+0x3ac,&(uint16_t){test==1?0x40:0x50},2);
   memcpy(raw+0x15f4,&(uint32_t){0x520},4);memcpy(raw+0x2f4,&(uint32_t){0x00010b00},4);
   memcpy((uint8_t*)&work+8,&(uint32_t){test==2?0:2},4);
   init->heat[0x10]=(uint8_t)(test==3);
   memcpy(init->heat+4,&(float){test==4?119.f:120.f},4);
   memcpy(init->heat+12,&(uint32_t){test==5?0x7fc00000:0x42f00000},4);
   memcpy(init->heat+0x14,&(uint32_t){9},4);
   gh_player_square_frame link={.stage=15};
   if(test==5){
    C(gh_game_player_square_frame_0010d3a8(&link,&attack)==GH_PLAYER_FRAME_NUMERIC&&
      link.frontier==0x2a9bc0&&link.stage==15&&word(init->heat+0x14)==9&&word(raw+0x2f4)==0x10b00);
    memcpy(init->heat+12,&(float){120},4);
   }
   const int release=test==0||test==5;
   C(!gh_game_player_square_frame_0010d3a8(&link,&attack)&&link.stage==17&&
     link.input_result==release&&word(raw+0x2f4)==(release?0x800u:0x10b00u)&&
     word(init->heat+0x14)==(release?1u:test==4?0u:9u)&&init->heat[0x10]==(test==3));
  }
  for(unsigned test=0;test<4;test++){
   /* 124260 does not restart a turn already in phase one. */
   const uint32_t initial=test==2?0x10400:0x10b00;
   memcpy(raw+0x2f4,&initial,4);memcpy(raw+0x3ac,&(uint16_t){test==3?0x40:0x50},2);
   memcpy((uint8_t*)&work+8,&(uint32_t){4},4);
   init->heat[0x10]=(uint8_t)(test==1);
   gh_player_square_frame link={.stage=15};
   C(!gh_game_player_square_frame_0010d3a8(&link,&attack)&&link.stage==17&&
     link.input_result==(test<2)&&word(raw+0x2f4)==(test<2?0x400u:initial));
  }
  memcpy(init->heat,saved_heat,sizeof(saved_heat));memset((uint8_t*)&work+8,0,4);
  work.room=circle_room;
  if(!mode)r102_square_triangle_target_fixture(&attack);
  /* ISO123AA8/1244E4: modal Square retirement, including idle and retry.
   * Run through the real stage15 input and stage16 camera consumer. */
  {
   gh_player_frame_bindings modal=live;gh_player_square_frame_bindings mb=attack;mb.frame=&modal;
   const uint32_t old_work=word((uint8_t*)&work+0x5d8),old_enemies=word(init->enemies+0x514);
   memcpy((uint8_t*)&work+0x5d8,&(uint32_t){old_work|0x2000000u},4);
   memcpy(init->enemies+0x514,&(uint32_t){1},4);
   for(unsigned test=0;test<5;test++){
    const uint32_t initial=test==0?0u:test==1?0x01010000u:0x01010b00u;
    memcpy(raw+0x2f4,&initial,4);memcpy(raw+0x3ac,&(uint16_t){0x40},2);
    memcpy(raw+0x15f4,&(uint32_t){0x20},4);memset(raw+0x61e,0,10);
    memcpy(raw+0x6a0,&(uint32_t){test==4?1u:0u},4);
    modal.auxiliary_bindings_known=(uint8_t)(test!=0&&test!=3);
    gh_player_square_frame stop_input={.stage=15};
    if(test==3){
     for(unsigned retry=0;retry<2;retry++)C(
       gh_game_player_square_frame_0010d3a8(&stop_input,&mb)==GH_PLAYER_FRAME_UNSUPPORTED&&
       stop_input.frontier==0x12bfb8&&stop_input.stage==15&&word(raw+0x2f4)==initial&&word(raw+0x15f4)==0x20);
     modal.auxiliary_bindings_known=1;
    }
    C(!gh_game_player_square_frame_0010d3a8(&stop_input,&mb)&&stop_input.stage==17&&
      stop_input.input_result==(test>=2)&&word(raw+0x2f4)==(test>=2?0u:initial)&&
      word(raw+0x15f4)==(test>=2&&test!=4?0x120u:0x20u)&&
      word(raw+0x6a0)==(test==4?1u:0u));
   }
   memcpy((uint8_t*)&work+0x5d8,&old_work,4);memcpy(init->enemies+0x514,&old_enemies,4);
   memset(raw+0x6a0,0,4);
  }

  for(unsigned i=0;i<5;i++)C(!gh_hitarea_shapes_abort_object(&give[i],&pc)&&
                             !gh_hitarea_object_release_empty_001fe278(&give[i],&pc));
  C(!gh_collision_pairs_release(&pairs));
  free(effects);free(esp);free(emitters);
  C(!fesetround(FE_TONEAREST));
  C(!gh_actor_model_release(&model)&&!gh_scene_actors_reset_0012e800(&actors)&&
    !gh_scene_at_units_release(&at)&&!gh_game_room_pools_release(&pools)&&
    !gh_heap_used(heap)&&!gh_heap_destroy(heap));
  free(init);
 }
 C(!memcmp(pl,copy,pn));free(copy);free(elf);free(pl);free(room_bytes);free(core);
 puts("PASS actual PL00 Square/Triangle 10D3A8, native Give4 power3/12, and clip retirement");
 return 0;
}
