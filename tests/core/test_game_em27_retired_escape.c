#include "game_enemy_retire.h"
#include "game_enemy_row2.h"
#include "game_om_initialize.h"
#include "game_effects_frame.h"
#include "game_camera_projection.h"
#include "game_effects_trans.h"
#include "game_effect_node.h"
#include "game_esp14.h"
#include "game_player_frame.h"
#include "game_player_attack_hitarea.h"
#include "game_hitarea_frame.h"
#include "enemy_se_banks.h"
#include "game_enemy_ems.h"
#include "game_effect_release.h"
#include "game_effect_attack.h"
#include "game_room_death_dispatch.h"
#include "game_enemy_request.h"
#include "game_enemy_move.h"
#include "game_enemy_damage.h"
#include "game_enemy_entry.h"
#include "game_enemy_guard_motion.h"
#include "game_enemy_counter_timer.h"
#include "game_actor_sequence.h"
#include "game_player_targets.h"
#include "game_camera_envelope.h"
#include "game_world_light.h"
#include "game_ray_static.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;
 gh_disc_entry e;
 C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));
 *n=(size_t)e.size;
 uint8_t*p=malloc(*n);
 C(p&&!gh_disc_read(d,i,0,p,*n));
 return p;
 }
static uint64_t hash(const uint8_t*p,size_t n){uint64_t h=UINT64_C(14695981039346656037);
 for(size_t i=0;i<n;i++)h=(h^p[i])*UINT64_C(1099511628211);
 return h;
 }
static uint32_t word(const uint8_t *p)
{
 uint32_t result;
 memcpy(&result,p,4);
 return result;
}
static void put(uint8_t *p,uint32_t n){memcpy(p,&n,4);
 }

static void check_runtime227_mirror_backend(gh_enemy_actor *enemy)
{
 gh_actor_motion *current=&enemy->motion.motion;
 gh_actor_model *model=current->b.model;uint8_t *p=model->root.bytes;
 const gh_actor_motion saved=*current;const gh_game_mt random=enemy->entry.b.init->random;
 uint8_t *actor=malloc(model->root.size),*parts=malloc(model->part_count*0x220);
 C(actor&&parts);memcpy(actor,p,model->root.size);
 for(unsigned i=0;i<model->part_count;++i)memcpy(parts+i*0x220,model->parts[i].bytes,0x220);
 static const size_t rows[]={0x98,0xb0,0xb8,0xc0,0xdc,0xe4};
 static const unsigned blends[]={0,2,3,5,10};
 unsigned binds=0;uint32_t unmirrored[6];
 for(unsigned row=0;row<6;++row)for(unsigned blend=0;blend<5;++blend)for(unsigned candidate=0;candidate<4;++candidate)for(unsigned mirror=0;mirror<3;++mirror){
  memcpy(p,actor,model->root.size);*current=saved;model->motion_owner=current;
  for(unsigned i=0;i<model->part_count;++i)memcpy(model->parts[i].bytes,parts+i*0x220,0x220);
  /* Backend capability is independent of the later AI state and276468 source.
   * No SEQ dispatch is bypassed: this checks bind plus real pose sampling only. */
  put(p+0x2f4,0x03021400);p[0x17c3]=0;
  const size_t mtb=word(current->b.resource+rows[row]),original_seq=word(current->b.resource+rows[row]+4);
  const size_t seq=candidate==0?original_seq:candidate==1?original_seq+4:candidate==2?mtb:SIZE_MAX;
  gh_actor_motion_call call={0};uint32_t pc=0;
  C(gh_actor_motion_parameters_supported(&current->b,mtb,seq,0,blends[blend],mirror==2?0x42u:mirror?2u:0u));
  C(!gh_actor_motion_call_open_parameters_002a8578(&call,current,&current->b,mtb,seq,0,blends[blend],mirror==2?0x42u:mirror?2u:0u,1));
  gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(&call);
  if(status)fprintf(stderr,"BACKEND row%zx blend%u mirror%u status%d pc%08X stage%u\n",rows[row],blends[blend],mirror,status,call.frontier,call.stage);
  C(!status&&call.complete&&call.release_previous&&current->sequence_valid==(candidate==0)&&current->flags==(mirror==2?0x42u:mirror?2u:0u));
  C(!gh_actor_motion_sample_00158328(current,GH_STATIC_BINARY32_REFERENCE,&pc)&&!pc);
  for(unsigned j=0;j<6;++j){
   const uint32_t value=word(p+(j<3?0x310+j*4:0x340+(j-3)*4));
   if(!mirror)unmirrored[j]=value;
   else C(value==(unmirrored[j]^((j==0||j==4||j==5)?0x80000000u:0u)));
  }
  C(!memcmp(&random,&enemy->entry.b.init->random,sizeof(random)));
  gh_actor_motion after=*current;
  C(!gh_actor_motion_call_step_002a8578(&call)&&!memcmp(&after,current,sizeof(after)));++binds;
 }
 memcpy(p,actor,model->root.size);*current=saved;model->motion_owner=current;
 for(unsigned i=0;i<model->part_count;++i)memcpy(model->parts[i].bytes,parts+i*0x220,0x220);
 const size_t mtb=word(current->b.resource+0x98),seq=word(current->b.resource+0x9c);
 for(unsigned bad=0;bad<11;++bad){
  gh_actor_motion_bindings b=current->b;gh_boot_work other=*b.work;
  const unsigned published=enemy->entry.published;const uint32_t handle=enemy->entry.handle;const size_t extent=enemy->entry.resource.file_extent;
  const gh_model_view script=model->script;const uint32_t part_count=model->part_count;const int16_t link=model->parts[0].mirror;
  const uint8_t self=model->parts[0].mirror_is_self;
  if(bad==0)b.resource++;if(bad==1)b.work=&other;if(bad==2)enemy->entry.published=0;
  if(bad==3)enemy->entry.resource.file_extent--;if(bad==4)model->script.bytes++;
  if(bad==10)model->part_count=256;
  if(bad==8)enemy->entry.handle++;if(bad==9)model->script.size--;
  if(bad==5){model->parts[0].mirror_is_self=0;model->parts[0].mirror=(int16_t)model->part_count;}
  C(!gh_actor_motion_parameters_supported(&b,mtb,bad==6?b.resource_bytes-3:seq,0,3,bad==7?6:2));
  enemy->entry.published=published;enemy->entry.handle=handle;enemy->entry.resource.file_extent=extent;model->script=script;model->part_count=part_count;
  model->parts[0].mirror=link;model->parts[0].mirror_is_self=self;
 }
 C(!gh_actor_motion_parameters_supported(&current->b,mtb,seq,0x3f800000u,3,2));
 free(actor);free(parts);
 printf("PASS runtime227 actualMD0 mirror/NULL-alias backend %u real bind/sample+root reflection vectors, original C1/retry, AI-independent flags2 only,12 owner/resource/part/candidate-bounds/flags/start rejects, unchangedMT\n",binds);
}

static gh_actor_motion_status release_effect(void *context,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *frontier)
{
 unsigned slot;
 return gh_game_effect_release_00306200(context,actor,kind,mode,frontier,&slot)?
    GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;
}
#include "ambient_ems_retirement_fixture.inc"

static gh_player_frame_status paused_motion(void *context,const gh_player_motion_request *request,
 int *ended,uint32_t *frontier)
{
 unsigned *calls=context;
 C(request&&request->player&&request->player->view.bytes);
 ++*calls;
 *ended=0;
 *frontier=0x157c18;
 return GH_PLAYER_FRAME_UNSUPPORTED;
}
typedef struct {unsigned calls;int pause;int16_t program;unsigned bank;} stamp9_6b_sound_probe;
static gh_actor_motion_status stamp9_6b_record_sound(void *context,const gh_motion_sound_request *r,uint32_t *handle,uint32_t *pc){
 stamp9_6b_sound_probe *q=context;C(r&&r->actor&&r->model);q->calls++;q->program=r->program;q->bank=r->bank;
 if(q->pause==1||(q->pause==2&&r->bank==1)){*pc=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;}*handle=q->calls;*pc=0;return GH_ACTOR_MOTION_OK;
}
static void stamp9_6b_reject_fixture(gh_enemy_actor *e,const gh_title_player_view *player,const uint8_t *elf,size_t n,const gh_object_opacity_environment *opacity,const char *label){
 gh_game_mt random=e->entry.b.init->random;uint8_t *a=e->entry.object.view.bytes;
 uint32_t state=word(a+0x2f4),flags=word(a+0x16d0);
 gh_enemy202_move move={.stage=10,.pending_ai_pc=0x23b968};C(!gh_enemy202_move_bind_opacity(&move,opacity));
 gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,e,player,elf,n);
 C(status&&word(a+0x2f4)==state&&word(a+0x16d0)==flags&&!memcmp(&random,&e->entry.b.init->random,sizeof(random)));
 printf("REJECT %s status=%d pc=%08x no-state-or-RNG-change\n",label,status,move.frontier);
}
typedef struct {unsigned sentinel_calls;int pause;} turn_release_probe;
static gh_actor_motion_status turn_release(void *context,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *pc)
{
 turn_release_probe *probe=context;C(actor&&actor->bytes);
 if(kind==321){C(mode==2);++probe->sentinel_calls;
  if(probe->pause){*pc=0x306200;return GH_ACTOR_MOTION_UNSUPPORTED;}}
 *pc=0;return GH_ACTOR_MOTION_OK;
}
#define CHECK C
#include "registered_unarmed_take_fixture.inc"
#include "registered_ground_retirement_fixture.inc"
#include "linked_voice_test.inc"
#include "linked_sequence_capture.inc"
#include "registered_reaction_voice_rig.inc"
#include "r103_md2_timed_voice_fixture.inc"
#include "registered_critical_voice_fixture.inc"
#undef CHECK
#include "registered_scenery_impact_fixture.inc"
#include "registered_card_turn_fixture.inc"
#include "registered_card_air_fixture.inc"
#include "registered_card_triangle_fixture.inc"
#include "registered_card_fall_fixture.inc"
#include "registered_card_counter_fixture.inc"
#include "registered_card_exhaustion_fixture.inc"

/* Reuse this fixture's already loaded R101 EMS, model, pools and owner.
 * Only this unit-test continuation selects 6B; the gameplay replay remains raw input. */
/* Publish a real square through 1FDFD8 for the two exchanged EM27 actors. */
/* Skill 29 must publish Give12 from the player's own attack box.
 * The four inactive cylinders are also required by 10A438. */
static void emit_em27_triangle(gh_enemy_actor *enemy,gh_title_player_view *player,
 gh_hitarea_object give[5],const float matrix[16])
{
 uint8_t *pl=player->bytes;
 uint32_t pc=0,zero[3]={0},size[3]={0x3f800000,0x3f000000,0x3f800000};
 memcpy(pl+0x80,matrix,64);memset(pl+0x100,0,12);
 put(pl+0x3ac,1);put(pl+0x1610,0x3f800000);put(pl+0x1680,0x000a000a);
 for(unsigned side=0;side<2;side++){
  put(pl+0x1660+4*side,1);put(pl+0x1668+4*side,12);
  put(pl+0x1670+4*side,0x12);put(pl+0x1678+4*side,0);
 }
 for(unsigned i=0;i<5;i++){
  int present=0,index=0;
  C(!gh_hitarea_object_create_001fe0e8(enemy->entry.b.init,player,0,&give[i],&present,&pc)&&present);
  if(i<4){
   C(!gh_hitarea_add_cylinder_001fdc00(&give[i],&enemy->b.shapes,pl+0x80,zero,zero,
      0x3f000000,0x3f000000,&index,&pc));
  }else C(!gh_hitarea_add_box_001fd9d8(&give[i],&enemy->b.shapes,pl+0x80,zero,zero,size,&index,&pc));
  put(pl+0x5b4+8*i,(uint32_t)index);
  C(!gh_hitarea_object_set_active_001fd668(&give[i],0,&pc));
 }
 C(!gh_player_attack_hitarea_0010a438(player,give,&pc));
}

static void publish_em27_strike(gh_enemy_actor *candidate,gh_game_title_player *actor,gh_title_player_view *secondary,
 gh_title_player_view *player,const uint8_t *elf,size_t elfBytes,unsigned power,
 gh_hitarea_object give[5],gh_hitarea_object *take,float matrices[2][16],
 gh_hitarea_frame_bindings *out_lb,uint32_t pause[2])
{
  gh_game_init_state *init=candidate->entry.b.init;
  gh_boot_work *work=candidate->entry.b.work;
  int present,index;uint32_t pc=0;
  C(!gh_hitarea_object_create_001fe218(init,&actor->view,1,take,&present,&pc)&&present);
  float gm[16]={1,0,0,0,0,1,0,0,0,0,1,0,1000,0,1001,1};
  float tm[16]={1,0,0,0,0,1,0,0,0,0,1,0,1000,0,1000,1};uint32_t offset[3]={0};
  memcpy(matrices[0],gm,sizeof(gm));memcpy(matrices[1],tm,sizeof(tm));
  if(power==12)emit_em27_triangle(candidate,player,give,matrices[0]);
  else{
   C(!gh_hitarea_object_create_001fe0e8(init,secondary?secondary:player,0,give,&present,&pc)&&present);
   put(give->bytes+0x40,secondary?UINT32_MAX:0);put(give->bytes+0x44,secondary?(power==50?0x00300000:0x002e0000):power==6?0x0007000a:0x00070064);put(give->bytes+0x4c,power);
   C(!gh_hitarea_add_sphere_001fdaf0(give,&candidate->b.shapes,(const uint8_t *)matrices[0],offset,0x40000000,&index,&pc));
   C(!gh_hitarea_object_set_active_001fd668(give,1,&pc));
  }
  C(!gh_hitarea_add_sphere_001fdaf0(take,&candidate->b.shapes,(const uint8_t *)matrices[1],offset,0x40000000,&index,&pc));
  C(!gh_hitarea_object_set_active_001fd668(take,1,&pc));
  C(!gh_collision_pairs_step_002b9d58(candidate->b.shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc));
  C(!gh_hitarea_pause_words_from_elf(elf,elfBytes,pause));
  gh_hitarea_frame ledger={0};gh_hitarea_frame_bindings lb={.tables=candidate->b.actors,
      .boot_elf=elf,.boot_elf_size=elfBytes,.current_player=player,.player_pause_words=pause};
  put((uint8_t *)work+0xac,0);put((uint8_t *)work+0xb0,0);put(init->object_pool+0xacd0,0);
  C(!gh_frame_counter_advance(work));
  gh_hitarea_status published=gh_hitarea_frame_resume_bound_001fdfd8(init,work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&pc);
  if(published)fprintf(stderr,"TRIANGLE227 contact status%u pc%08X phase%u slot%u target%u\n",published,pc,ledger.phase,ledger.slot,ledger.target);
  C(!published);
  const gh_title_player_view *source=NULL;
  C(!gh_hitarea_object_last_hit_actor(take,&source)&&source==(secondary?secondary:player));
  *out_lb=lb;
}

#include "r101_stamp9_idle_square_standing_fixture.inc"

static void stamp9_recovery_fixture(gh_disc *disc,gh_enemy_ems *owner,gh_game_init_state *init,
 gh_boot_work *work,const uint8_t *elf,size_t elfBytes)
{
 gh_enemy_ems_set_call spawn={0};gh_game_title_player *actor=NULL;uint32_t pc=0;
 C(!gh_enemy_ems_set_002952d0(owner,&spawn,9,&actor,&pc)&&actor);
 uint32_t handle=0;C(!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&handle);
 gh_enemy_ems_live live;C(!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202&&live.model);
 C(gh_enemy_entry_model_is_registered(live.model)&&word(actor->view.bytes+0x564)==0x227);
 C(live.enemy202->entry.request.entry_number==9&&live.enemy202->entry.request.dependency_kind==0x200&&live.enemy202->entry.request.dependency_flags==1);
 uint8_t *player_bytes=calloc(1,GH_TITLE_PLAYER_BYTES);C(player_bytes);
 gh_game_title_player player={.view={.bytes=player_bytes,.size=GH_TITLE_PLAYER_BYTES,.alias_f0=player_bytes+0xb0}};
 float player_position[4]={-13.146f,-.5f,-6.0571f,1};memcpy(player.view.alias_f0,player_position,sizeof(player_position));player_bytes[0x54a]=100;
 check_r101_stamp9_idle_square_standing(live.enemy202,actor,&player,elf,elfBytes);
 uint8_t *a=actor->view.bytes;put(a+0x2f4,0x6b00);put(a+0x16d0,word(a+0x16d0)|0x8000);a[0x17c3]=0;put(a+0x6ec,0);
 gh_game_camera *previous_camera=init->active_camera;
 gh_game_pl_camera plcam={0};C(!gh_game_camera_construct_pl_00139bc8(&plcam,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=plcam.identity;float eye[3]={-13,1,-2},target[3]={-13,0,-6};memcpy(plcam.fields+0x200,target,12);memcpy(plcam.fields+0x210,eye,12);
 gh_object_opacity_environment opacity={.init=init,.camera=&plcam,.current_player=&player.view,.player_binding_known=1};
 gh_actor_motion_bindings saved_binding=live.enemy202->motion.motion.b;
 stamp9_6b_sound_probe sounds={0};live.enemy202->motion.motion.b.sound=stamp9_6b_record_sound;live.enemy202->motion.motion.b.sound_context=&sounds;

 gh_enemy_actor *candidate=live.enemy202;
 a[0x2f6]=2;stamp9_6b_reject_fixture(candidate,&player.view,elf,elfBytes,&opacity,"phase2");a[0x2f6]=0;
 a[0x2f7]=1;stamp9_6b_reject_fixture(candidate,&player.view,elf,elfBytes,&opacity,"variant1");a[0x2f7]=0;
 a[0x17c3]=2;stamp9_6b_reject_fixture(candidate,&player.view,elf,elfBytes,&opacity,"invalid mirror");a[0x17c3]=0;
 put(a+0x6ec,1);stamp9_6b_reject_fixture(candidate,&player.view,elf,elfBytes,&opacity,"weapon");put(a+0x6ec,0);
 put(a+0x564,0x228);stamp9_6b_reject_fixture(candidate,&player.view,elf,elfBytes,&opacity,"wrong-runtime");put(a+0x564,0x227);
 candidate->entry.request.dependency_flags=0;stamp9_6b_reject_fixture(candidate,&player.view,elf,elfBytes,&opacity,"wrong-authored-flags");candidate->entry.request.dependency_flags=1;
 candidate->entry.request.entry_number=8;stamp9_6b_reject_fixture(candidate,&player.view,elf,elfBytes,&opacity,"wrong-authored-stamp");candidate->entry.request.entry_number=9;
 candidate->entry.published=0;stamp9_6b_reject_fixture(candidate,&player.view,elf,elfBytes,&opacity,"unpublished");candidate->entry.published=1;
 gh_actor_model foreign=*live.model;gh_actor_model *real_model=candidate->motion.motion.b.model;
 candidate->motion.motion.b.model=&foreign;stamp9_6b_reject_fixture(candidate,&player.view,elf,elfBytes,&opacity,"foreign-motion-owner");candidate->motion.motion.b.model=real_model;
 const uint8_t *real_resource=candidate->motion.motion.b.resource;candidate->motion.motion.b.resource=real_resource+4;
 stamp9_6b_reject_fixture(candidate,&player.view,elf,elfBytes,&opacity,"foreign-resource");candidate->motion.motion.b.resource=real_resource;
 C(gh_enemy_entry_model_is_registered(live.model));
 gh_game_mt motion_oracle=init->random;uint32_t motion_draw;C(!gh_game_mt_next_0030f348(&motion_oracle,&motion_draw));
 static const uint16_t default_rows[]={0x3c4,0x3cc,0x3d4,0x3dc,0x3ec};
 for(unsigned i=0;i<5;i++){gh_motion_view mv;const gh_object_view *resource=&candidate->entry.resource;C(resource->file_extent>=default_rows[i]+8u&&!gh_motion_open_mtb3(resource->bytes,resource->file_extent,word(resource->bytes+default_rows[i]),&mv));}
 gh_enemy202_move move={.stage=10,.pending_ai_pc=0x23b968};C(!gh_enemy202_move_bind_opacity(&move,&opacity));
 gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,live.enemy202,&player.view,elf,elfBytes);


 C(!status&&move.original_returned&&move.reaction_resource_offset==default_rows[motion_draw%5u]&&move.substate67_motion.release_previous==1&&move.substate67_motion.blend_frames==10);
 C(!memcmp(&motion_oracle,&init->random,sizeof(motion_oracle)));
 printf("FOCUSED status=%d pc=%08x stage=%u row=%x release=%u phase=%u\n",status,move.frontier,move.substate67_stage,move.reaction_resource_offset,move.substate67_motion.release_previous,a[0x2f6]);

 unsigned frame;
 for(frame=1;!status&&frame<150&&((word(a+0x2f4)&0xffff)==0x6b00);frame++){
  C(!gh_frame_counter_advance(work));move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x23b968};C(!gh_enemy202_move_bind_opacity(&move,&opacity));
  status=gh_enemy202_move_00208be0(&move,live.enemy202,&player.view,elf,elfBytes);
 }
 printf("END frame=%u status=%d pc=%08x state=%08x sounds=%u bank=%u program=%d stage=%u\n",frame,status,move.frontier,word(a+0x2f4),sounds.calls,sounds.bank,sounds.program,move.substate67_stage);

 C(!status&&move.original_returned&&frame<150&&(word(a+0x2f4)&0xffff)!=0x6b00);
 /* Original moveMotion-end continuation: exercise fallback, pause its cue,
  * and resume after the selector has changed the original state bytes. */
 put(a+0x2f4,0x00016b00);put(a+0x5f0,1);a[0x3ac]=(uint8_t)((a[0x3ac]&~3u)|1u);a[0x1864]=0;
 gh_game_mt oracle=init->random;uint32_t cue_draw;C(!gh_game_mt_next_0030f348(&oracle,&cue_draw));
 const int16_t expected_program=(int16_t)(word(a+0x424)+((cue_draw&1u)?10u:11u));
 sounds.pause=1;unsigned before_calls=sounds.calls;
 move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x23b968,.substate67_stage=105};C(!gh_enemy202_move_bind_opacity(&move,&opacity));
 status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
 C(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2cba48&&move.substate67_stage==109&&move.substate67_phase==0x6b);
 C((word(a+0x2f4)&0xffff)!=0x6b00&&!word(a+0x5f0)&&sounds.calls==before_calls+1&&sounds.bank==1&&sounds.program==expected_program);
 C(!memcmp(&oracle,&init->random,sizeof(oracle)));uint32_t selected=word(a+0x2f4);
 status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
 C(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2cba48&&word(a+0x2f4)==selected&&!memcmp(&oracle,&init->random,sizeof(oracle)));
 sounds.pause=0;status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
 C(!status&&move.original_returned&&word(a+0x2f4)==selected&&!memcmp(&oracle,&init->random,sizeof(oracle)));
 printf("PASS original default row/blend10/release1, natural phase1 fallback, cue bank1 program%d, paused retry no duplicate MT/state\n",expected_program);

 /* 23C324 calls 276468 for the current model, including after exchange.
  * The mirror changes the flags without changing selection or draw count. */
 put(a + 0x2f4, 0x6b00);
 a[0x17c3] = 1;
 motion_oracle = init->random;
 C(!gh_game_mt_next_0030f348(&motion_oracle, &motion_draw));
 move = (gh_enemy202_move){.stage = 10, .pending_ai_pc = 0x23b968};
 C(!gh_enemy202_move_bind_opacity(&move, &opacity));
 C(!gh_enemy202_move_00208be0(&move, candidate, &player.view, elf, elfBytes) && move.original_returned &&
   move.reaction_resource_offset == default_rows[motion_draw % 5u] && move.substate67_motion.flags == 2 &&
   move.substate67_motion.release_previous &&
   !memcmp(&motion_oracle, &init->random, sizeof(motion_oracle)));

 live.enemy202->motion.motion.b.sound=saved_binding.sound;
 live.enemy202->motion.motion.b.sound_context=saved_binding.sound_context;
 /* Original 214298: same registered stamp9 resource, both turn signs and
  * 276468 mirror choices. No room/stamp override is used by the caller. */
 for(unsigned mirror=0;mirror<2;mirror++)for(unsigned direction=0;direction<2;direction++){
  put(a+0x2f4,0x01000800);a[0x17c3]=(uint8_t)mirror;put(a+0x104,0);
  float from[3],dest[3],turn;memcpy(from,actor->view.alias_f0,12);memcpy(dest,from,12);
  dest[0]+=direction?1.0f:-1.0f;dest[2]+=1.0f;memcpy(a+0x16a0,dest,12);
  C(!gh_player_target_angle_002da038(elf,elfBytes,from,dest,0,3.14159274f,&turn,&pc));
  const size_t row=((turn>0)^mirror)?0xe4:0xdc;
  gh_motion_view clip;C(!gh_motion_open_mtb3(candidate->entry.resource.bytes,
     candidate->entry.resource.file_extent,word(candidate->entry.resource.bytes+row),&clip));
  if(mirror&&!direction){
   /* Public parameter validation must reject inconsistent registered-resource
    * metadata before dereferencing even an otherwise matching row pointer. */
   gh_object_view good=candidate->entry.resource;
   const uint8_t *model_resource=candidate->entry.initialize.model.resource;
   gh_actor_motion_bindings b=candidate->motion.motion.b;b.resource=good.bytes;
   b.resource_bytes=good.file_extent;
   const size_t motion=word(good.bytes+row),seq=word(good.bytes+row+4);
   candidate->entry.resource.file_extent_known=0;
   C(!gh_actor_motion_parameters_supported(&b,motion,seq,0,5,2));
   candidate->entry.resource=good;candidate->entry.resource.size=0xe0;
   C(!gh_actor_motion_parameters_supported(&b,motion,seq,0,5,2));
   candidate->entry.resource=good;candidate->entry.resource.bytes=NULL;
   candidate->entry.initialize.model.resource=NULL;b.resource=NULL;
   C(gh_enemy_entry_model_is_registered(live.model));
   C(!gh_actor_motion_parameters_supported(&b,motion,seq,0,5,2));
   candidate->entry.resource=good;candidate->entry.initialize.model.resource=model_resource;
  }
  if(!mirror&&!direction){
   /* The registered contract rejects bad resource/work/model before a call. */
   for(unsigned bad=0;bad<3;bad++){
    gh_actor_motion_bindings good=candidate->motion.motion.b;
    gh_boot_work foreign_work=*work;gh_actor_model foreign_model=*live.model;
    if(bad==0)candidate->motion.motion.b.resource++;
    if(bad==1)candidate->motion.motion.b.work=&foreign_work;
    if(bad==2)candidate->motion.motion.b.model=&foreign_model;
    gh_enemy202_move rejected={.stage=10,.pending_ai_pc=0x214298};
    gh_game_mt rng=init->random;
    gh_actor_motion_status rejected_status=gh_enemy202_move_00208be0(&rejected,candidate,&player.view,elf,elfBytes);
    C(rejected_status&&rejected.frontier==0x214298&&!rejected.substate67_motion.active&&a[0x2f6]==0);
    C(!memcmp(&rng,&init->random,sizeof(rng)));candidate->motion.motion.b=good;
   }
  }
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x214298};
  turn_release_probe release={.pause=1};
  gh_actor_motion_bindings release_binding=candidate->motion.motion.b;
  size_t sequence_count=candidate->motion.motion.sequence_valid?
      (size_t)(candidate->motion.motion.b.resource[candidate->motion.motion.sequence_offset+0x16]|
      (unsigned)candidate->motion.motion.b.resource[candidate->motion.motion.sequence_offset+0x17]<<8):0;
  if(!mirror&&!direction){
   candidate->motion.motion.b.effect=turn_release;candidate->motion.motion.b.context=&release;
   a[0x570]=65;a[0x571]=1;put(a+0x574,2);
   status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
   C(status&&move.frontier==0x306200&&move.substate67_motion.active&&
     !move.substate67_motion.complete&&move.substate67_motion.index==sequence_count&&
     move.substate67_motion.stage==1&&!a[0x2f6]&&release.sentinel_calls==1);
   release.pause=0;
  }
  status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
  printf("TURN mirror%u sign%u status%d pc%08x stage%u row%zx release%u complete%u phase%u\n",
      mirror,direction,status,move.frontier,move.substate67_stage,row,
      move.substate67_motion.release_previous,move.substate67_motion.complete,a[0x2f6]);
  C(move.substate67_motion.complete&&move.substate67_motion.release_previous==1&&a[0x2f6]==1);
  C(move.substate67_motion.motion_offset==word(candidate->entry.resource.bytes+row)&&
    move.substate67_motion.candidate_offset==word(candidate->entry.resource.bytes+row+4)&&
    move.substate67_motion.flags==(mirror?2:0)&&move.substate67_motion.blend_frames==5&&
    !move.substate67_motion.start_frame_bits);
  gh_actor_motion after=candidate->motion.motion;gh_game_mt rng=init->random;
  C(!gh_actor_motion_call_step_002a8578(&move.substate67_motion));
  C(!memcmp(&after,&candidate->motion.motion,sizeof(after))&&!memcmp(&rng,&init->random,sizeof(rng)));
  C(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x26ef60&&move.substate67_stage==8);
  if(!mirror&&!direction){
   C(release.sentinel_calls==2&&a[0x570]==255&&a[0x571]==255);
   candidate->motion.motion.b.effect=release_binding.effect;
   candidate->motion.motion.b.context=release_binding.context;
  }
 }
 /* The final mirrored turn is still playing. Finish that issued call
  * before subsequent movement tests replace it with another animation. */
 {
   gh_actor_motion *turn_motion = &candidate->motion.motion;
   const gh_actor_motion_bindings prior = turn_motion->b;
   stamp9_6b_sound_probe cues = {0};
   turn_motion->b.sound = stamp9_6b_record_sound;
   turn_motion->b.sound_context = &cues;
   int ended = 0;
   for (unsigned frame = 0; !ended && frame < turn_motion->motion.frames + 3u; ++frame)
     C(!gh_actor_motion_step_00157c18(turn_motion, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc));
   C(ended && gh_actor_motion_ended_sample(turn_motion));
   turn_motion->b.sound = prior.sound;
   turn_motion->b.sound_context = prior.sound_context;
 }
 /* Complete the existing214298->2705D8 call on this registered owner.
  * Only the already implemented zero-pending branch is admitted. */
 for (unsigned choice = 0; choice < 4; choice++) {
   put(a + 0x2f4, 0x01010800);
   a[0x1864] = 0;
   put(a + 0x738, 0);
   put(a + 0x16c0, choice == 0 ? 0x3f800000u : 0);
   put(a + 0x1734, choice == 1 ? 0x3f800000u : 0);
   put(a + 0x104, 0);
   float from[3], dest[3];
   memcpy(from, actor->view.alias_f0, 12);
   memcpy(dest, from, 12);
   dest[0] += 1;
   dest[2] += choice == 3 ? -1.0f : 1.0f;
   memcpy(a + 0x16a0, dest, 12);
   float turn;
   C(!gh_player_target_angle_002da038(elf, elfBytes, from, dest, 0, 3.14159274f, &turn, &pc));
   const unsigned expected = choice == 0 ? 0x13 : choice == 1 ? 0x89 : turn > 1.5707964f ? 8 : 0;
   gh_game_mt rng = init->random;
   move = (gh_enemy202_move){.stage = 10, .pending_ai_pc = 0x214298, .substate67_stage = 60};
   status = gh_enemy202_move_00208be0(&move, candidate, &player.view, elf, elfBytes);
   fprintf(stderr, "SELECT choice%u status%d pc%08X stage%u state%08X expected%02X\n", choice, status,
           move.frontier, move.substate67_stage, word(a + 0x2f4), expected);
   C(status == GH_ACTOR_MOTION_UNSUPPORTED && move.frontier == (choice < 2 ? 0x26ef60u : 0x262cdcu) &&
     move.substate67_stage == (choice < 2 ? 8u : 59u));
   C(a[0x2f4] == 0 && a[0x2f5] == expected && !a[0x2f6] && !a[0x2f7] && !a[0x1864]);
   C(!memcmp(&rng, &init->random, sizeof(rng)));
   printf("PASS registered214298->2705D8 choice%u next%02X no-extra-MT; retained-tail%08X\n", choice,
          expected, move.frontier);
 }
 put(a + 0x16c0, 0);
 put(a + 0x1734, 0);
 for (unsigned reject = 0; reject < 4; reject++) {
   put(a + 0x2f4, 0x01010800);
   a[0x1864] = 0;
   gh_actor_motion_bindings good = candidate->motion.motion.b;
   gh_boot_work foreign_work = *work;
   gh_actor_model foreign_model = *live.model;
   if (reject == 0)
     a[0x1864] = 1;
   if (reject == 1)
     candidate->motion.motion.b.resource++;
   if (reject == 2)
     candidate->motion.motion.b.work = &foreign_work;
   if (reject == 3)
     candidate->motion.motion.b.model = &foreign_model;
   move = (gh_enemy202_move){.stage = 10, .pending_ai_pc = 0x214298, .substate67_stage = 60};
   gh_game_mt rng = init->random;
   status = gh_enemy202_move_00208be0(&move, candidate, &player.view, elf, elfBytes);
   C(status && move.frontier == (reject ? 0x214298u : 0x2705d8u) && word(a + 0x2f4) == 0x01010800u);
   C(!memcmp(&rng, &init->random, sizeof(rng)));
   candidate->motion.motion.b = good;
 }
 a[0x1864] = 0;
 check_runtime227_mirror_backend(candidate);
 /* Authored original movement vectors, including both retained variant2 rows. */
 static const uint32_t movement_states[]={0,0x20000,0x700,0x01000700,0x500,0x600,0x900,0x01000900,0x02000900,0x02000900};
 static const size_t movement_rows[]={0x98,0xb0,0xb8,0xb8,0xb0,0xc0,0xcc,0xd4,0xcc,0xd4};
 for(unsigned movement=0;movement<10;movement++)for(unsigned mirror=0;mirror<2;mirror++){
  gh_actor_motion *idle=&candidate->motion.motion;
  size_t row=movement_rows[movement];
  if(mirror&&(movement==6||movement==7))row=row==0xcc?0xd4:0xcc;
  const size_t mtb=word(candidate->entry.resource.bytes+row),seq=word(candidate->entry.resource.bytes+row+4);
  put(a+0x2f4,movement_states[movement]);
  a[0x17c3]=(uint8_t)mirror;put(a+0x6ec,0);
  C(gh_actor_motion_parameters_supported(&idle->b,mtb,seq,0,10,mirror?2:0));
  const unsigned action = movement_states[movement] & 0xffffu;
  if (action == 0x500 || action == 0x600 || action == 0x700) {
    const unsigned flags = 2u * mirror;
    C(!gh_actor_motion_parameters_supported(&idle->b, mtb, seq + 4, 0, 10, flags));
    C(!gh_actor_motion_parameters_supported(&idle->b, mtb + 4, seq, 0, 10, flags));
    C(!gh_actor_motion_parameters_supported(&idle->b, mtb, seq, 0, 3, flags));
    C(!gh_actor_motion_parameters_supported(&idle->b, mtb, seq, 0, 10, flags ^ 2u));
    const uint16_t room = candidate->entry.entry_room;
    candidate->entry.entry_room ^= 1;
    C(!gh_actor_motion_parameters_supported(&idle->b, mtb, seq, 0, 10, flags));
    candidate->entry.entry_room = room;
    const uint8_t variant = a[0x2f7];
    a[0x2f7] = 2;
    C(!gh_actor_motion_parameters_supported(&idle->b, mtb, seq, 0, 10, flags));
    a[0x2f7] = variant;
  }
  if(mirror){
    /* Every locomotion issuer above and 2147D0 require a matched pair. */
    const int checked = action == 0x900 || action == 0x700 || action == 0x600 || action == 0x500;
    C(!!gh_actor_motion_parameters_supported(&idle->b, mtb, seq + 4, 0, 10, 2) == !checked);
    C(!!gh_actor_motion_parameters_supported(&idle->b, mtb, seq, 0, 3, 2) == !checked);
    C(!gh_actor_motion_parameters_supported(&idle->b, mtb, seq, 0x3f800000u, 10, 2));
    candidate->entry.published = 0;
    C(!gh_actor_motion_parameters_supported(&idle->b, mtb, seq, 0, 10, 2));
    candidate->entry.published = 1;
  }
  gh_actor_motion_call idle_open={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&idle_open,idle,&idle->b,mtb,seq,0,10,mirror?2:0,1));
  C(!gh_actor_motion_call_step_002a8578(&idle_open)&&idle_open.complete&&idle_open.release_previous);
  C(!gh_actor_motion_seek_start_for_motion(&idle->b,mtb,seq,0,10,mirror?2:0));
 }
 /* Same authenticated request200->runtime227 owns the existing default16
  * opening and phase1 call. No room/stamp-specific execution seam. */
 const uint16_t saved_heat=(uint16_t)(candidate->entry.b.save.bytes[0x1c]|
     (unsigned)candidate->entry.b.save.bytes[0x1d]<<8);
 live.enemy202->motion.motion.b.sound=stamp9_6b_record_sound;
 live.enemy202->motion.motion.b.sound_context=&sounds;sounds.pause=0;
 const uint32_t sixc_player_state=word(player.view.bytes+0x2f4);
 /* Actual43AF74 selects the shared six-row 6C default; raw t1=0 releases old SEQ. */
 for(unsigned mirror=0;mirror<2;mirror++)for(unsigned pick=0;pick<6;pick++){
  uint32_t seed=0,draw=0;gh_game_mt expected;
  for(;;seed++){gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;C(!gh_game_mt_next_0030f348(&expected,&draw));if(draw%6==pick)break;}
  candidate->entry.b.save.bytes[0x1c]=candidate->entry.b.save.bytes[0x1d]=0;
  put(a+0x2f4,0x6c00);a[0x17c3]=(uint8_t)mirror;a[0x1864]=0;put(a+0x6ec,0);put(a+0x738,0);put(a+0x16c0,0);put(a+0x1734,0);
  put(a+0x16ec,0);put(a+0x760,0);put(player.view.bytes+0x2f4,0);
  const unsigned before_sixc_sound=sounds.calls;
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x23c620,.player_aux_698_known=1};
  C(!gh_enemy202_move_bind_opacity(&move,&opacity));
  status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
  if(status)fprintf(stderr,"REGISTERED6C pick%u status%d pc%08X stage%u\n",pick,status,move.frontier,move.substate67_stage);
  C(!status&&move.original_returned&&a[0x2f6]==1&&move.reaction_resource_offset==0x3c4+8*pick&&move.substate67_motion.complete);
  C(move.substate67_motion.motion_offset==word(candidate->entry.resource.bytes+0x3c4+8*pick)&&move.substate67_motion.candidate_offset==word(candidate->entry.resource.bytes+0x3c8+8*pick)&&move.substate67_motion.release_previous==1&&move.substate67_motion.blend_frames==10);
  /* A first-frame cue can draw once more, separately from row selection. */
  if(sounds.calls!=before_sixc_sound){C(sounds.calls==before_sixc_sound+1);C(!gh_game_mt_next_0030f348(&expected,&draw));}
  C(!memcmp(&expected,&init->random,sizeof(expected)));
  printf("PASS registered6C original row%03X/release1 actual resource\n",0x3c4+8*pick);
 }
 put(player.view.bytes+0x2f4,sixc_player_state);
 for(unsigned rank=0;rank<2;rank++)for(unsigned mirror=0;mirror<2;mirror++){
  uint8_t *save=candidate->entry.b.save.bytes;save[0x1c]=save[0x1d]=rank?0x7f:0;
  put(a+0x2f4,0x1600);a[0x17c3]=0;put(a+0x6ec,0);put(a+0x738,0);
  put(a+0x16c0,0);put(a+0x1734,0);put(a+0x17cc,0);put(a+0x618,0x42c80000u);
  for(unsigned bad=0;bad<10;bad++){
   gh_actor_motion_bindings good=candidate->motion.motion.b;gh_actor_model foreign=*live.model;
   gh_boot_work foreign_work=*work;gh_object_view good_resource=candidate->entry.resource;
   const unsigned published=candidate->entry.published;
   if(bad==0)candidate->motion.motion.b.model=&foreign;
   if(bad==1)candidate->motion.motion.b.resource++;
   if(bad==2)put(a+0x6ec,1);
   if(bad==3)candidate->motion.motion.b.work=&foreign_work;
   if(bad==4)candidate->entry.published=0;
   if(bad==5)a[0x2f7]=1;
   if(bad==6)a[0x2f6]=2;
   if(bad==7)candidate->entry.resource.file_extent_known=0;
   if(bad==8)candidate->entry.resource.size=0x140;
   if(bad==9)candidate->entry.resource.kind=0x203;
   const uint32_t rejected_state=word(a+0x2f4);
   gh_enemy202_move rejected={.stage=10,.pending_ai_pc=0x21fd50};gh_game_mt rng=init->random;
   const gh_actor_motion_status rejected_status=gh_enemy202_move_00208be0(&rejected,candidate,&player.view,elf,elfBytes);
   const int rejected_at_boundary=bad==4?
      rejected_status==GH_ACTOR_MOTION_ARGUMENT&&!rejected.frontier:
      rejected_status&&rejected.frontier==0x21fd50;
   if(!rejected_at_boundary||rejected.substate67_motion.active||word(a+0x2f4)!=rejected_state)
    fprintf(stderr,"UNARMED16_REJECT rank%u mirror%u bad%u status%u pc%08X active%u state%08X/%08X registered%u published%u\n",
      rank,mirror,bad,(unsigned)rejected_status,rejected.frontier,rejected.substate67_motion.active,
      word(a+0x2f4),rejected_state,gh_enemy_entry_model_is_registered(candidate->motion.motion.b.model),candidate->entry.published);
   C(rejected_at_boundary&&!rejected.substate67_motion.active&&word(a+0x2f4)==rejected_state);
   C(!memcmp(&rng,&init->random,sizeof(rng)));candidate->motion.motion.b=good;candidate->entry.resource=good_resource;
   candidate->entry.published=published;put(a+0x6ec,0);a[0x17c3]=0;put(a+0x2f4,0x1600);
  }
  a[0x17c3]=(uint8_t)mirror;
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x21fd50,.player_aux_698_known=1};
  C(!gh_enemy202_move_bind_opacity(&move,&opacity));
  status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
  fprintf(stderr,"UNARMED16 rank%u status%d pc%08X stage%u phase%u row%zx seq%zx\n",
      rank,status,move.frontier,move.substate67_stage,a[0x2f6],move.substate67_motion.motion_offset,move.substate67_motion.candidate_offset);
  C(!status&&move.original_returned&&a[0x2f6]==1&&move.substate67_motion.complete);
  C(move.substate67_motion.motion_offset==word(candidate->entry.resource.bytes+0x138)&&
    move.substate67_motion.candidate_offset==word(candidate->entry.resource.bytes+(rank?0x140:0x13c))&&
    move.substate67_motion.release_previous&&move.substate67_motion.blend_frames==10&&
    move.substate67_motion.flags==(mirror?2u:0u));
  C(word(a+0x1874)==5&&word(a+0x1878)==0x3d&&word(a+0x1888)==10&&word(a+0x188c)==0x37);
  unsigned frames=0;
  while(frames++<180&&(word(a+0x2f4)&0xffffu)==0x1600){
   C(!gh_frame_counter_advance(work));move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x21fd50,.player_aux_698_known=1};
   C(!gh_enemy202_move_bind_opacity(&move,&opacity));
   status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
   if(status)break;
  }
  fprintf(stderr,"UNARMED16 END rank%u frames%u status%d pc%08X stage%u state%08X\n",rank,frames,status,move.frontier,move.substate67_stage,word(a+0x2f4));
  C(!status&&frames<180&&(word(a+0x2f4)&0xffffu)!=0x1600);
 }
 /* Original21FD50 FINISH retains a hit request until2705D8 consumes it. */
 const uint32_t saved_player_state=word(player.view.bytes+0x2f4);
 for(unsigned trial=0;trial<8;trial++){
  uint8_t *save=candidate->entry.b.save.bytes;save[0x1c]=save[0x1d]=(trial==2||trial==3)?0x7f:0;
  put(a+0x2f4,0x00011600);a[0x17c3]=0;a[0x1864]=trial==6?2:1;
  put(a+0x6ec,0);put(a+0x738,0);put(a+0x16c0,0);put(a+0x1734,0);
  put(a+0x16ec,trial==4?1:0);put(a+0x760,trial==5?0x40000000u:0);
  put(a+0x16d4,0x08000400);put(a+0x104,0);
  float target[3];memcpy(target,actor->view.alias_f0,12);target[0]+=1;target[2]+=1;memcpy(a+0x16a0,target,12);
  put(player.view.bytes+0x2f4,trial==0?0x601:trial==7?0x501:0);
  gh_game_mt_seed_0030f2b0(&init->random,trial+7);gh_game_mt expected_rng=init->random;
  unsigned next=trial==0||trial==4||trial==5||trial==7?0:0x6c;uint32_t draw=0;
  if(trial==2||trial==3){C(!gh_game_mt_next_0030f348(&expected_rng,&draw));if(draw&1u)next=0;}
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x21fd50,.substate67_stage=205,.state71_exit=1};
  status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
  if(trial==6){C(status&&move.frontier==0x2705d8&&word(a+0x2f4)==0x00011600&&a[0x1864]==2);}
  else{C(move.frontier!=0x2705d8&&word(a+0x2f4)==next*0x100&&!a[0x1864]);}
  C(!memcmp(&expected_rng,&init->random,sizeof(expected_rng)));
  if(trial==6)puts("PASS registered16 unknown pending2 rejected with unchanged state/MT");
  else printf("PASS registered16 pending trial%u next%02X MTdraws%u frontier%08X\n",trial,next,(trial==2||trial==3)?1:0,move.frontier);
 }
 /* Original21A538 default pairs preserve the mirror at start0/blend10.
  * The caller has already selected these values; binding consumes no MT. */
 const unsigned default15_rows[]={0x12c,0x144,0x150,0x18c,0x19c,0x1ac,0x21c};
 gh_actor_motion_bindings default15_binding=candidate->motion.motion.b;
 turn_release_probe default15_release={0};
 candidate->motion.motion.b.effect=turn_release;candidate->motion.motion.b.context=&default15_release;
 for(unsigned r=0;r<sizeof(default15_rows)/sizeof(default15_rows[0]);r++)for(unsigned top=0;top<2;top++){
  const size_t row=default15_rows[r];put(a+0x2f4,0x1500);a[0x17c3]=1;put(a+0x6ec,0);
  gh_actor_motion *m=&candidate->motion.motion;
  const size_t mtb=word(candidate->entry.resource.bytes+row),seq=word(candidate->entry.resource.bytes+row+(top?8:4));
  C(gh_actor_motion_parameters_supported(&m->b,mtb,seq,0,10,2));
  C(!gh_actor_motion_parameters_supported(&m->b,mtb,seq,0x3f800000u,10,2));
  C(gh_actor_motion_parameters_supported(&m->b,mtb,seq,0,3,2));
  C(gh_actor_motion_parameters_supported(&m->b,mtb,seq+4,0,10,2));
  C(!gh_actor_motion_seek_start_for_motion(&m->b,mtb,seq,0,10,2));
  const gh_game_mt before=init->random;gh_actor_motion_call call={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&call,m,&m->b,mtb,seq,0,10,2,1));
  C(!m->original_call.complete&&!m->original_call.melee.motion_row);
  const gh_melee_directory issued={word(a+0x564),(uint16_t)row,(uint16_t)(row+(top?8:4))};
  call.melee=issued;
  gh_actor_motion_status opened=gh_actor_motion_call_step_002a8578(&call);
  C(m->original_call.melee.dependency==issued.dependency&&m->original_call.melee.motion_row==row&&
    m->original_call.melee.sequence_row==issued.sequence_row);
  if(opened||!call.complete)fprintf(stderr,"DEFAULT15 row%zx top%u status%d pc%08X stage%u\n",row,top,opened,call.frontier,call.stage);
  C(!opened&&call.complete&&call.release_previous);
  C(!memcmp(&before,&init->random,sizeof(before)));
  if(row==0x144&&top){
   /* 21FC4C samples the late SEQ10 after Give. A transformation
    * interrupts this pending attack through 12C530 without a draw. */
   uint8_t *score=candidate->entry.b.save.bytes+0x1c;
   const uint32_t previous=word(score),player_mode=word(player.view.bytes+0x15f4);
   memcpy(score,&(uint16_t){4000},2);put(player.view.bytes+0x15f4,player_mode|0x1000);
   put(a+0x2f4,0x11500);put(a+0x16d0,0x4200002);put(a+0x16d4,0x8000400);
   put(a+0x5f4,0);put(a+0x5fc,0);put(a+0x16c4,0);
   memcpy(a+0x430,&(float){33.75f},4);
   int ended=0;uint32_t pc=0;
   C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
     !ended&&m->sequence_time==33.75f&&(word(a+0x3ac)&0xffffu)==0x50);
   for(unsigned bad=0;bad<3;bad++){
    gh_enemy202_move failed={.stage=10,.pending_ai_pc=0x21a538,.substate67_stage=166};
    if(bad==0)m->original_call.release_previous=0;
    if(bad==1)put(a+0x41c,0);
    if(bad==2)m->original_call.candidate_offset+=4;
    C(gh_enemy202_move_00208be0(&failed,candidate,&player.view,elf,elfBytes)&&
      failed.frontier==0x21f8f8&&word(a+0x2f4)==0x11500&&!memcmp(&before,&init->random,sizeof(before)));
    m->original_call.release_previous=1;m->original_call.candidate_offset=seq;memcpy(a+0x41c,&m->sequence_time,4);
   }
   gh_enemy202_move follow={.stage=10,.pending_ai_pc=0x21a538,.substate67_stage=166};
   status=gh_enemy202_move_00208be0(&follow,candidate,&player.view,elf,elfBytes);
   C(status&&follow.frontier==0x26ef60&&word(a+0x2f4)==0x6c00&&!memcmp(&before,&init->random,sizeof(before)));
   put(score,previous);put(player.view.bytes+0x15f4,player_mode);
  }
  /* The actual last SEQ sample controls 21F8B8 for either variant,
   * including rows which never request a trail effect. */
  put(a+0x2f4,0x11500);put(a+0x16d0,0x04200002);put(a+0x16d4,0x08000400);
  put(a+0x16c0,0);put(a+0x1734,0);put(a+0x16ec,0);put(a+0x17cc,0);put(a+0x1704,0);
  candidate->entry.b.save.bytes[0x1c]=candidate->entry.b.save.bytes[0x1d]=0;
  put(a+0x760,0x3db2ba00);put(a+0x738,0);put(player.view.bytes+0x2f4,0x00010101);
  a[0x1864]=1;
  const float end=(float)(m->motion.frames-1);
  memcpy(a+0x430,&end,4);
  int ended=0;uint32_t pc=0;
  C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&ended);
  const uint32_t sample=word(a+0x3ac);
  for(unsigned bad=0;bad<8;bad++){
   gh_enemy202_move tail={.stage=10,.pending_ai_pc=0x21a538,.substate67_stage=166,.state71_exit=1};
   m->original_call.melee = issued;
   if (bad == 3)
     m->original_call.melee.dependency ^= 1;
   if (bad == 4)
     m->original_call.melee.sequence_row += 12;
   if (bad == 5)
     m->original_call.melee.motion_row = 0xfffc;
   if (bad == 6)
     m->original_call.melee.sequence_row = 0;
   if(!bad)m->original_call.candidate_offset+=4;
   if(bad==1)put(a+0x3ac,sample^0x10u);
   if(bad==2)a[0x436]=0;
   status=gh_enemy202_move_00208be0(&tail,candidate,&player.view,elf,elfBytes);
   if(bad<7)C(status&&word(a+0x2f4)==0x11500&&a[0x1864]==1);
   else{
    if(word(a+0x2f4)!=0x6c00||a[0x1864])
     fprintf(stderr,"SHORT_END row%zx variant%u pc%X state%X pending%u flags%X end%u dt%g\n",
        row,top,tail.frontier,word(a+0x2f4),a[0x1864],sample,a[0x436],m->step_dt);
    C(word(a+0x2f4)==0x6c00&&!a[0x1864]);
   }
   C(!memcmp(&before,&init->random,sizeof(before)));
   m->original_call.candidate_offset=seq;put(a+0x3ac,sample);a[0x436]=1;
  }
 }
 candidate->motion.motion.b.effect=default15_binding.effect;
 candidate->motion.motion.b.context=default15_binding.context;
 /* Original24CB40 front reaction releases the actual prior SEQ before
  * binding2D8/2DC; a paused cleanup must retain the invocation and MT. */
 {
  gh_actor_motion *m=&candidate->motion.motion;
  const gh_actor_motion_bindings saved=m->b;turn_release_probe cleanup={.pause=1};
  m->b.effect=turn_release;m->b.context=&cleanup;
  put(a+0x2f4,1);a[0x17c3]=0;put(a+0x17b4,3);put(a+0x6ec,0);
  a[0x570]=65;a[0x571]=1;put(a+0x574,2);
  const gh_game_mt before=init->random;
  move=(gh_enemy202_move){.stage=8,.pending_ai_pc=0x24c3c8,.state1_phase=7,
      .reaction_resource_offset=0x2d8};
  status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
  C(status&&move.frontier==0x306200&&move.substate67_motion.active&&
    !move.substate67_motion.complete&&move.substate67_motion.release_previous&&
    move.state1_phase==7&&!a[0x2f6]&&cleanup.sentinel_calls==1);
  C(!memcmp(&before,&init->random,sizeof(before)));
  cleanup.pause=0;
  status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
  C(move.substate67_motion.complete&&move.substate67_motion.release_previous&&
    move.substate67_motion.motion_offset==word(candidate->entry.resource.bytes+0x2d8)&&
    move.substate67_motion.candidate_offset==word(candidate->entry.resource.bytes+0x2dc)&&
    move.substate67_motion.blend_frames==2&&!move.substate67_motion.start_frame_bits&&
    cleanup.sentinel_calls==2&&a[0x570]==255&&a[0x571]==255);
  C(!memcmp(&before,&init->random,sizeof(before)));
  m->b.effect=saved.effect;m->b.context=saved.context;
 }
 /* Actual registered row144 attack end: the measured pending1/heat1
  * enters the existing6C branch without consuming another MT word. */
 gh_actor_motion *short_motion=&candidate->motion.motion;
 for(unsigned attack_row=0;attack_row<15;++attack_row){
 /* All three short attacks retain 21A538 after the last sample. */
 const int strike=attack_row==0||attack_row==1||attack_row==3;
 const int reaction=attack_row==5||attack_row==6,counter=attack_row==7,evade=attack_row==8||attack_row==9,grab_attempt=attack_row==10,flip=attack_row>=11,mirror=attack_row>=13,completed=strike||reaction||counter||evade||grab_attempt||flip;
 const unsigned original_row=flip?(attack_row&1u?0x618:0x620):grab_attempt?0x50c:evade?0xec:counter?0x3a4:reaction?(attack_row==5?0x2e0:0x2e8):attack_row==4?0xb8:attack_row==3?0x150:attack_row==2?0x518:attack_row?0x1ac:0x144;
 const uint32_t return_state=flip?0x00011401:grab_attempt?0x00014b00:evade?(attack_row==9?0x00010a00:0x01010a00):counter?0x01036900:reaction?0x00010101:attack_row==4?0x01010700:attack_row==2?0x00014d00:0x00011500;
 put(a+0x2f4,flip?0x00001401:return_state);a[0x17c3]=(uint8_t)mirror;put(a+0x6ec,0);
 if(flip){a[0x3ac]=0;a[0x3ad]=(uint8_t)(original_row==0x618?2:0);}
 if(flip&&mirror){
  const size_t mtb=word(candidate->entry.resource.bytes+original_row),seq=word(candidate->entry.resource.bytes+original_row+4);
  C(gh_actor_motion_parameters_supported(&short_motion->b,mtb,seq,0,3,2));
  C(!gh_actor_motion_parameters_supported(&short_motion->b,mtb,seq,0x3f800000u,3,2));
  C(gh_actor_motion_parameters_supported(&short_motion->b,mtb,seq,0,2,2));
  C(gh_actor_motion_parameters_supported(&short_motion->b,mtb,seq+4,0,3,2));
 }
 /* 306200 releases the preceding 144 trail before the next bind. */
 turn_release_probe cleanup={0};
 const gh_actor_motion_bindings prior=short_motion->b;
 short_motion->b.effect=turn_release;short_motion->b.context=&cleanup;
 gh_actor_motion_call short_open={0};
 C(!gh_actor_motion_call_open_parameters_002a8578(&short_open,short_motion,&short_motion->b,
   word(candidate->entry.resource.bytes+original_row),word(candidate->entry.resource.bytes+original_row+4),attack_row==9?0x40a00000u:0,(evade||flip)?3:(strike||counter||grab_attempt||attack_row==4)?10:reaction?2:0,evade?0x40:mirror?2:0,completed||attack_row==4));
 gh_actor_motion_status opened=gh_actor_motion_call_step_002a8578(&short_open);
 if(opened||!short_open.complete)fprintf(stderr,"ATTACK_RETURN_BIND row%X status%u pc%08X stage%u motion_pc%08X\n",
   original_row,(unsigned)opened,short_open.frontier,short_open.stage,short_motion->frontier);
 C(!opened&&short_open.complete);
 /* The outgoing trail comes from the SEQ table. The separate
  * +570 sentinel was consumed by the earlier cleanup. */
 if(attack_row==1)C(short_open.index==1&&!cleanup.sentinel_calls);
 short_motion->b.effect=prior.effect;short_motion->b.context=prior.context;
 if(evade)C(gh_actor_motion_seek_start_for_motion(&short_motion->b,short_open.motion_offset,
   short_open.candidate_offset,short_open.start_frame_bits,short_open.blend_frames,short_open.flags)==(attack_row==9));
 candidate->entry.b.save.bytes[0x1c]=candidate->entry.b.save.bytes[0x1d]=0;
 const gh_actor_motion_invocation original_call=short_motion->original_call;
 const uint32_t original_distance = word(a + 0x618);
 /* At exactly 3 units the first choice is observable on its own. */
 if (attack_row == 4)
   put(a + 0x618, 0x41100000u);
 if(grab_attempt){
  /* The same exchanged owner keeps 50C through the initial TAIL.
   * Nothing requests 262AA8 before the authored 10 interval. */
  const gh_game_mt before=init->random;
  uint8_t *score=candidate->entry.b.save.bytes+0x1c;const uint32_t previous=word(score);
  memcpy(score,&(uint16_t){4000},2);put(a+0x3ac,0);put(a+0x17cc,0);put(a+0x16c4,0);
  put(a+0x16d0,0x04200002u);put(a+0x16d4,0x08000400u);put(a+0x2f4,0x14b00);
  for(unsigned bad=0;bad<3;bad++){
   gh_enemy202_move attempt={.stage=10,.pending_ai_pc=0x234d30,.substate67_stage=180};
   if(!bad)short_motion->original_call.release_previous=0;
   if(bad==1)short_motion->original_call.candidate_offset+=4;
   status=gh_enemy202_move_00208be0(&attempt,candidate,&player.view,elf,elfBytes);
   C(status&&attempt.frontier==(bad<2?0x26f1d8u:0x26ef60u)&&
     word(a+0x2f4)==0x14b00&&!memcmp(&before,&init->random,sizeof(before)));
   short_motion->original_call=original_call;
  }
  put(score,previous);
 }
 if (grab_attempt) {
   /* An ended caller bit cannot replace the actual 157C18 sample. */
   gh_enemy202_move early = {
       .stage = 10, .pending_ai_pc = 0x234d30, .substate67_stage = 174, .state71_exit = 1};
   const gh_game_mt before = init->random;
   a[0x1864] = 1;
   C(gh_enemy202_move_00208be0(&early, candidate, &player.view, elf, elfBytes) &&
     early.frontier == 0x2705d8 && word(a + 0x2f4) == return_state &&
     !memcmp(&before, &init->random, sizeof(before)));
 }
 if (strike || grab_attempt || attack_row == 4) {
   int ended = 0;
   uint32_t pc = 0;
   const float end = (float)(short_motion->motion.frames - 1);
   memcpy(a + 0x430, &end, 4);
   C(!gh_actor_motion_step_00157c18(short_motion, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && ended &&
     short_motion->sequence_time == end);
 }
 for(unsigned trial=0;trial<(completed?9u:attack_row==2?6u:5u);trial++){
  put(a+0x2f4,return_state);a[0x1864]=trial==1?2:trial==5||trial==8?0:1;put(a+0x738,0);
  put(a+0x16c0,0);put(a+0x1734,0);put(a+0x16ec,0);put(a+0x760,0x3db2ba00);
  if(completed)put(a+0x17cc,0);
  put(a+0x16d0,0x04200002);put(a+0x1704,0);put(player.view.bytes+0x2f4,0x00010101);
  const size_t seq=short_motion->sequence_offset;const uint8_t app=candidate->entry.request.appearance;
  const uint8_t *resource=candidate->entry.initialize.model.resource;
  if(trial==2)short_motion->sequence_offset+=4;
  if(trial==3){if(completed)candidate->entry.published=0;else candidate->entry.request.appearance++;}
  if(trial==4&&!completed)candidate->entry.initialize.model.resource++;
  gh_game_mt rng=init->random;
  move=(gh_enemy202_move){.stage=(reaction||flip)?8:10,.pending_ai_pc=flip?0x259a88:grab_attempt?0x234d30:evade?0x214de0:counter?0x23afd8:reaction?0x24da80:attack_row==4?0x213ea8:attack_row==2?0x236190:0x21a538,
    .substate67_stage=flip?233:grab_attempt?174:evade?245:counter?109:attack_row==4?203:attack_row==2?238:166,.state71_exit=1};
  if(completed){
   if(reaction)move.state1_phase=13; /* The real per-frame invocation companion is cleared. */
   if(flip)move.state1_phase=6; /* Resume after24C0F0's caller prelude clears pending. */
   short_motion->original_call=original_call;
   if(trial==4)short_motion->original_call.resource++;
   if(trial==5)short_motion->original_call.release_previous=0;
   if(trial==6)short_motion->original_call.blend_frames=(evade||flip)?4:3;
   if(trial==7)short_motion->original_call.complete=0;
  }
  status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
  if(!trial&&(move.frontier==0x2705d8||word(a+0x2f4)!=0x6c00u||a[0x1864]))
   fprintf(stderr,"RETURN_CONTRACT row%X state%08X status%u pc%08X outer%u phase1%u substate%u pending%u call%u/%u/%u\n",
     original_row,word(a+0x2f4),(unsigned)status,move.frontier,move.stage,move.state1_phase,
     move.substate67_stage,a[0x1864],short_motion->original_call.complete,
     short_motion->original_call.blend_frames,short_motion->original_call.release_previous);
  if(completed&&trial==8)C(move.frontier!=0x2705d8&&
      (!word(a+0x2f4)||word(a+0x2f4)==0x800u)&&!a[0x1864]);
  else if(trial&&!(attack_row==2&&trial==5))C(status&&word(a+0x2f4)==return_state);
  else C(move.frontier!=0x2705d8&&word(a+0x2f4)==(trial==5?0u:0x00006c00u)&&!a[0x1864]);
  C(!memcmp(&rng,&init->random,sizeof(rng)));
  short_motion->sequence_offset=seq;candidate->entry.request.appearance=app;
  if(completed){candidate->entry.published=1;short_motion->original_call=original_call;}
  candidate->entry.initialize.model.resource=resource;
 }
 printf("PASS registered R101 row%X attack-return pending1 to6C/no extra MT; pending2/SEQ/factory/resource rejected\n",original_row);
 if(attack_row==4){
  /* The non-forced chase may call 2705D8 on an unfinished sample.
   * Both 214184 and 2141EC retain the same registered B8/BC call. */
  const uint32_t saved_distance=original_distance;
  C(short_motion->motion.offset==0x181140&&short_motion->sequence_offset==0x1831c0);
  uint32_t pc = 0;
  int ended = 0;
  put(a + 0x430, 0);
  C(!gh_actor_motion_step_00157c18(short_motion, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !ended);
  const uint32_t endpoint = word(a + 0x430);
  for (unsigned trial = 0; trial < 13; ++trial) {
    put(a + 0x2f4, 0x10700);
    put(a + 0x618, trial == 2 || trial == 3 ? 0x41100000u : 0x41100001u);
    a[0x1864] = trial == 1 ? 1 : 0;
    short_motion->original_call = original_call;
    if (trial == 4)
      short_motion->original_call.release_previous = 0;
    if (trial == 5)
      short_motion->original_call.blend_frames = 9;
    if (trial == 6)
      short_motion->original_call.candidate_offset += 4;
    if (trial == 7)
      candidate->entry.published = 0;
    if (trial == 8)
      short_motion->original_call.complete = 0;
    if (trial == 9)
      short_motion->original_call.flags ^= 2;
    put(a + 0x430, trial == 10 ? endpoint + 1 : endpoint);
    if (trial == 11)
      a[0x2f7] = 1;
    if (trial == 12)
      put(a + 0x2f4, 0);
    const uint32_t previous = word(a + 0x2f4);
    const gh_game_mt before = init->random;
    move = (gh_enemy202_move){.stage = 10,
                              .pending_ai_pc = 0x213ea8,
                              .substate67_stage = trial == 2 ? 203 : 207,
                              .state71_exit = 1};
    status = gh_enemy202_move_00208be0(&move, candidate, &player.view, elf, elfBytes);
    if (trial >= 2)
      C(status && word(a + 0x2f4) == previous);
    else {
      C(move.frontier != 0x2705d8 && !a[0x1864]);
      C(trial == 1 ? word(a + 0x2f4) == 0x6c00 : (!word(a + 0x2f4) || word(a + 0x2f4) == 0x800u));
    }
    C(!memcmp(&before, &init->random, sizeof(before)));
    candidate->entry.published = 1;
  }
  short_motion->original_call = original_call;
  /* A second far decision on idle requires a real wrap, even if 436
   * is still positive from an earlier stride. */
  const float last = (float)(short_motion->motion.frames - 1);
  memcpy(a + 0x430, &last, 4);
  C(!gh_actor_motion_step_00157c18(short_motion, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && ended);
  put(a + 0x618, 0x41100001u);
  put(a+0x2f4,0);a[0x1864]=0;gh_game_mt idle_rng=init->random;
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x213ea8,.substate67_stage=207,.state71_exit=1};
  status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
  C(move.frontier!=0x2705d8&&!memcmp(&idle_rng,&init->random,sizeof(idle_rng)));
  put(a+0x618,saved_distance);
 }
 }
 /* Actual214DE0 ended-call boundary: table4363AC selects215330, then227
  * skips228's special test and215374 draws before215924 selects16. Both
  * original start variants and mirrors must retain that invocation through
  * the changed destination into215C60/2705D8. Pending1 then selects6C. */
 for(unsigned variant=0;variant<2;variant++)for(unsigned mirror=0;mirror<2;mirror++){
  put(a+0x2f4,variant?0x01000a00u:0x0a00u);a[0x17c3]=(uint8_t)mirror;put(a+0x6ec,0);
  gh_actor_motion_call evade_open={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&evade_open,short_motion,&short_motion->b,
     word(candidate->entry.resource.bytes+0xec),word(candidate->entry.resource.bytes+0xf0),
     variant?0:0x40a00000u,3,mirror?0x42:0x40,1));
  C(!gh_actor_motion_call_step_002a8578(&evade_open)&&evade_open.complete);
  a[0x2f6]=1;a[0x1864]=1;put(a+0x738,0);put(a+0x16c0,0);put(a+0x1734,0);
  put(a+0x16ec,0);put(a+0x760,0x3db2ba00);put(a+0x17cc,0);put(a+0x16d4,0x08000400);
  gh_game_mt expected;uint32_t draw=0;
  for(unsigned seed=1;;seed++){
   gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
   C(!gh_game_mt_next_0030f348(&expected,&draw));if(draw&1u)break;
  }
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x214de0,.substate67_stage=243};
  status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
  if(move.frontier==0x2705d8||word(a+0x2f4)!=0x6c00u||memcmp(&expected,&init->random,sizeof(expected)))
   fprintf(stderr,"RETREAT_CHOOSE variant%u mirror%u status%u pc%08X state%08X stage%u MT%u/%u\n",
       variant,mirror,(unsigned)status,move.frontier,word(a+0x2f4),move.substate67_stage,init->random.index,expected.index);
  C(move.frontier!=0x2705d8&&word(a+0x2f4)==0x6c00u&&!a[0x1864]&&
     !memcmp(&expected,&init->random,sizeof(expected)));
 }
 puts("PASS original227 retreat CHOOSE consumes one MT, writes16 then original pending1 selector6C, both starts/mirrors");
 /* Original patched table explicitly sends runtime227 to24D12C/540/544. */

 put(a+0x2f4,0x00020001);put(a+0x17b4,3);put(a+0x6ec,0);a[0x17c3]=0;
 const size_t rear_motion=word(candidate->entry.resource.bytes+0x540),rear_seq=word(candidate->entry.resource.bytes+0x544);
 for(unsigned bad=0;bad<6;bad++){
  gh_actor_motion_bindings wrong=short_motion->b;gh_actor_model copied=*live.model;
  uint8_t app=candidate->entry.request.appearance;
  if(bad==0)wrong.model=&copied;
  if(bad==1)wrong.resource++;
  if(bad==2)wrong.resource_bytes--;
  if(bad==3)candidate->entry.request.appearance++;
  if(bad==4)put(a+0x17b4,6);
  C(!gh_actor_motion_parameters_supported(&wrong,rear_motion+(bad==5?4:0),rear_seq,0x41200000,2,0x40));
  candidate->entry.request.appearance=app;put(a+0x17b4,3);
 }
 for(unsigned mirror=0;mirror<2;mirror++)for(unsigned start=0;start<2;start++){
  a[0x17c3]=(uint8_t)mirror;
  C(gh_actor_motion_parameters_supported(&short_motion->b,rear_motion,rear_seq,start?0x41200000:0,2,mirror?0x42:0x40));
 }
 a[0x17c3]=0;put(a+0x2f4,0x00020001);put(a+0x17b4,3);put(a+0x17cc,0);put(a+0x5b4,0);
 const gh_game_mt rear_before=init->random;gh_game_mt rear_expected=rear_before;uint32_t rear_draw;
 for(unsigned i=0;i<3;i++)C(!gh_game_mt_next_0030f348(&rear_expected,&rear_draw));
 sounds.pause=1;sounds.calls=0;short_motion->b.sound=stamp9_6b_record_sound;short_motion->b.sound_context=&sounds;
 turn_release_probe rear_release={0};short_motion->b.effect=turn_release;short_motion->b.context=&rear_release;
 move=(gh_enemy202_move){.stage=8,.pending_ai_pc=0x24c3c8,.state1_phase=6};
 status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
 fprintf(stderr,"REGISTERED REAR pause status%d pc%08X phase%u statephase%u callstage%u complete%u motion%zx seq%zx\n",status,move.frontier,move.state1_phase,a[0x2f6],move.substate67_motion.stage,move.substate67_motion.complete,short_motion->motion.offset,short_motion->sequence_offset);
 C(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2cba48&&a[0x2f6]==2&&
   move.substate67_motion.complete&&short_motion->motion.offset==rear_motion&&short_motion->sequence_offset==rear_seq);
 gh_game_mt paused=init->random;C(memcmp(&paused,&rear_before,sizeof(paused)));
 status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
 C(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2cba48&&!memcmp(&paused,&init->random,sizeof(paused)));
 sounds.pause=0;status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
 C(move.frontier!=0x24d0f0&&a[0x2f6]==3&&!memcmp(&rear_expected,&init->random,sizeof(rear_expected)));
 puts("PASS registered R101 Square rear original540/544/start0or10/blend2, source negatives and paused-cue retry without duplicate MT");
 /* Same registered540/544 completion reaches the unchanged selector. */
 put(a+0x2f4,0x00030001);a[0x1864]=0;put(a+0x738,0);put(a+0x16c0,0);put(a+0x1734,0);
 const size_t good_rear_sequence=short_motion->sequence_offset;
 short_motion->sequence_offset+=4;gh_game_mt rear_return_rng=init->random;
 move=(gh_enemy202_move){.stage=8,.pending_ai_pc=0x24c3c8,.state1_phase=37};
 status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
 C(status&&move.frontier==0x2705d8&&word(a+0x2f4)==0x00030001&&!memcmp(&rear_return_rng,&init->random,sizeof(rear_return_rng)));
 short_motion->sequence_offset=good_rear_sequence;
 status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
 C(move.frontier!=0x2705d8&&!a[0x2f4]&&!a[0x1864]&&!memcmp(&rear_return_rng,&init->random,sizeof(rear_return_rng)));
 puts("PASS registered R101 rear completion selector, wrongSEQ retry and unchanged MT");
 short_motion->b.effect=saved_binding.effect;short_motion->b.context=saved_binding.context;
 /* A genuine published contact supplies the original case0 heading probe.
  * Rear capability must not redirect a forward source into540/544. */
 {
  const gh_hitarea_object original_take=candidate->hitareas.units[0];
  gh_hitarea_object give[5],take;uint32_t pc=0;
  const gh_title_player_view manual_player=player.view;
  uint8_t *geometry_player=calloc(1,GH_TITLE_PLAYER_BYTES);C(geometry_player);
  C(!gh_title_player_construct_00107e40(geometry_player,GH_TITLE_PLAYER_BYTES,&player.view));
  put(geometry_player+0x548,0x00640064);
  memcpy(geometry_player+0x2fe,&(uint16_t){0x100},2);
  put(geometry_player+0x2f4,0x10b00);put(geometry_player+0x5fc,0);
  float actor_position[4],player_position[4];
  const uint32_t cooldown=word(a+0x54c),actor_flags=word(a+0x250),player_flags=word(player.view.bytes+0x250);
  put(a+0x54c,0);put(a+0x250,actor_flags&~0x8000u);put(player.view.bytes+0x250,player_flags&~0x8000u);
  memcpy(actor_position,actor->view.alias_f0,16);memcpy(player_position,player.view.alias_f0,16);
  const float far_actor[4]={1000,0,1000,1},far_player[4]={1000,0,1001,1};
  memcpy(actor->view.alias_f0,far_actor,16);memcpy(player.view.alias_f0,far_player,16);
  gh_hitarea_frame_bindings lb;uint32_t pause[2];float matrices[2][16];
  publish_em27_strike(candidate,actor,NULL,&player.view,elf,elfBytes,3,give,&take,matrices,&lb,pause);
  candidate->hitareas.units[0]=take;turn_release_probe release={0};
  short_motion->b.effect=turn_release;short_motion->b.context=&release;
  short_motion->b.sound=stamp9_6b_record_sound;short_motion->b.sound_context=&sounds;
  check_card_stun(disc,candidate,&player.view,&opacity,elf,elfBytes);
  check_registered_card_turn(candidate,&player.view,elf,elfBytes);
  check_card_exhaustion(disc,candidate,&player.view,give,&lb,elf,elfBytes);
  check_registered_card_triangle(disc,candidate,&player.view,give,&lb,elf,elfBytes);
  check_card_fall_pair(disc,candidate,&player.view,elf,elfBytes);
  check_card_counter(disc,candidate,&player.view,&opacity,elf,elfBytes);
  for(unsigned rear=0;rear<2;rear++){
   put(a+0x2f4,0x0101);put(a+0x104,rear?0x40490fdbu:0);a[0x17c3]=0;
   put(a+0x17b4,6);put(a+0x6ec,0);put(a+0x17cc,0);put(a+0x1704,0);
   const gh_game_mt before=init->random;gh_game_mt expected=before;uint32_t draw=0;
   if(!rear)C(!gh_game_mt_next_0030f348(&expected,&draw));sounds.pause=1;
   move=(gh_enemy202_move){.stage=8,.pending_ai_pc=0x24da80,.state1_phase=6};
   status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
   C(status&&move.frontier==0x2cba48&&move.substate67_motion.complete&&move.substate67_motion.release_previous);
   const size_t row=rear?0x540u:(draw&1u)?0x2e8u:0x2e0u;
   C(move.substate67_motion.motion_offset==word(candidate->entry.resource.bytes+row)&&
     move.substate67_motion.candidate_offset==word(candidate->entry.resource.bytes+row+4)&&
     move.substate67_motion.flags==(rear?0x40u:0u)&&a[0x2f6]==(rear?2u:0u));
   C(!memcmp(&expected,&init->random,sizeof(expected)));
  }
  sounds.pause=0;candidate->hitareas.units[0]=original_take;
  C(!gh_hitarea_shapes_abort_object(give,&pc)&&!gh_hitarea_shapes_abort_object(&take,&pc));
  C(!gh_hitarea_object_release_empty_001fe278(give,&pc)&&!gh_hitarea_object_release_empty_001fe278(&take,&pc));
  memcpy(actor->view.alias_f0,actor_position,16);memcpy(player.view.alias_f0,player_position,16);
  put(a+0x54c,cooldown);put(a+0x250,actor_flags);put(player.view.bytes+0x250,player_flags);
  player.view=manual_player;free(geometry_player);
  short_motion->b.effect=saved_binding.effect;short_motion->b.context=saved_binding.context;
 }
 /* Original43E38C->24E72C gives227 the same Triangle rear540/544
  * contract. Keep a completed invocation valid after a destination changes. */
 for(unsigned mirror=0;mirror<2;mirror++){
  put(a+0x2f4,0x00020101);a[0x17c3]=(uint8_t)mirror;put(a+0x17b4,6);
  put(a+0x6ec,0);put(a+0x738,0);put(a+0x5b4,0);put(a+0x17cc,0);put(a+0x1704,0);
  put(a+0x16c0,0);put(a+0x1734,0);a[0x1864]=0;
  short_motion->b.effect=turn_release;turn_release_probe release={0};short_motion->b.context=&release;
  short_motion->b.sound=stamp9_6b_record_sound;short_motion->b.sound_context=&sounds;
  if(!mirror)for(unsigned bad=0;bad<6;bad++){
   const gh_object_view resource=candidate->entry.resource;
   const gh_actor_motion_bindings binding=short_motion->b;gh_actor_model copied=*live.model;
   const unsigned published=candidate->entry.published;
   if(bad==0)candidate->entry.resource.kind=0x203;
   if(bad==1)candidate->entry.resource.file_extent=0x544;
   if(bad==2)short_motion->b.model=&copied;
   if(bad==3)a[0x2f7]=1;
   if(bad==4)put(a+0x6ec,1);
   if(bad==5)candidate->entry.published=0;
   const uint32_t state=word(a+0x2f4);const gh_game_mt rng=init->random;
   move=(gh_enemy202_move){.stage=8,.pending_ai_pc=0x24da80,.state1_phase=6};
   status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
   C(status&&!move.substate67_motion.active&&word(a+0x2f4)==state&&
     !memcmp(&rng,&init->random,sizeof(rng)));
   candidate->entry.resource=resource;short_motion->b=binding;candidate->entry.published=published;
   put(a+0x2f4,0x00020101);put(a+0x6ec,0);
  }
  sounds.pause=1;const gh_game_mt before=init->random;gh_game_mt expected=before;uint32_t draw;
  for(unsigned n=0;n<3;n++)C(!gh_game_mt_next_0030f348(&expected,&draw));
  move=(gh_enemy202_move){.stage=8,.pending_ai_pc=0x24da80,.state1_phase=6};
  C(!gh_enemy202_move_bind_opacity(&move,&opacity));
  status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
  if(move.frontier!=0x2cba48)fprintf(stderr,"TRIANGLE227 mirror%u status%d pc%08X phase%u state%08X\n",mirror,status,move.frontier,move.state1_phase,word(a+0x2f4));
  C(status&&move.frontier==0x2cba48&&move.state1_phase==31&&
    move.substate67_motion.complete&&move.substate67_motion.release_previous&&
    move.substate67_motion.motion_offset==rear_motion&&move.substate67_motion.candidate_offset==rear_seq&&
    move.substate67_motion.flags==(mirror?0x42u:0x40u)&&move.substate67_motion.blend_frames==2&&
    !move.substate67_motion.start_frame_bits&&!memcmp(&before,&init->random,sizeof(before)));
  status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
  C(status&&move.frontier==0x2cba48&&!memcmp(&before,&init->random,sizeof(before)));
  sounds.pause=0;status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
  C(!status&&move.original_returned&&a[0x2f6]==3&&!memcmp(&expected,&init->random,sizeof(expected)));
  const gh_actor_motion_invocation invocation=short_motion->original_call;
  for(unsigned bad=0;bad<3;bad++){
   put(a+0x2f4,0x01001600);a[0x17c3]=(uint8_t)!mirror;put(a+0x1704,0);
   short_motion->original_call=invocation;const size_t seq=short_motion->sequence_offset;
   if(bad==0)short_motion->original_call.complete=0;
   if(bad==1)short_motion->sequence_offset+=4;
   const gh_game_mt rng=init->random;
   move=(gh_enemy202_move){.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x24da80,.state1_phase=38};
   C(!gh_enemy202_move_bind_opacity(&move,&opacity));
   status=gh_enemy202_move_00208be0(&move,candidate,&player.view,elf,elfBytes);
   if(bad<2)C(status&&word(a+0x2f4)==0x01001600u);
   else{
    if(status||!move.original_returned)fprintf(stderr,"TRIANGLE227 continuation mirror%u status%d pc%08X phase%u stage%u state%08X\n",mirror,status,move.frontier,move.state1_phase,move.substate67_stage,word(a+0x2f4));
    C(!status&&move.original_returned&&word(a+0x2f4)==0x01001600u);
   }
   C(!memcmp(&rng,&init->random,sizeof(rng)));short_motion->sequence_offset=seq;
  }
 }
 short_motion->b.effect=saved_binding.effect;short_motion->b.context=saved_binding.context;
 /* Original short-hold escape callback with the genuine registered factory9. */
 put(a+0x2f4,0x01001d01);put(player.view.bytes+0x2f4,0x00010a01);
 gh_game_mt grant_random=init->random;
 gh_title_player_view forged_card=actor->view;
 C(!gh_enemy_ems_begin_em27_escape(owner,handle,&forged_card,&player.view));
 C(gh_enemy_ems_begin_em27_escape(owner,handle,&actor->view,&player.view));
 const uint16_t appearance=candidate->entry.request.appearance;
 candidate->entry.request.appearance++;
 C(!gh_enemy_ems_begin_em27_escape(owner,handle,&actor->view,&player.view));
 candidate->entry.request.appearance=appearance;
 C(gh_enemy_ems_begin_em27_escape(owner,handle,&actor->view,&player.view)&&
   !memcmp(&grant_random,&init->random,sizeof(grant_random)));
 gh_enemy_ems_end_em27_escape(owner,&player.view);
 puts("PASS registered factory9 original escape grant, forged companion/appearance reject, unchanged MT");
 /* Real original counter awards ten Heat on normal difficulty. Wrong state
  * and an unpublished owner must reject without touching Heat or MT. */
 uint8_t counter_heat[sizeof(init->heat)],counter_save[0x20];
 memcpy(counter_heat,init->heat,sizeof(counter_heat));
 memcpy(counter_save,candidate->entry.b.save.bytes,sizeof(counter_save));
 memset(init->heat,0,sizeof(init->heat));put(init->heat,0x42f00000);
 candidate->entry.b.save.bytes[0x1f]=1;put(a+0x2f4,0x01001d01);
 uint32_t heat_pc=0;
 C(gh_enemy_counter_heat_002a9978(candidate,&heat_pc)&&heat_pc==0x2a9978&&!word(init->heat+4));
 put(a+0x2f4,0x01011d01);candidate->entry.published=0;
 C(gh_enemy_counter_heat_002a9978(candidate,&heat_pc)&&!word(init->heat+4));
 candidate->entry.published=1;
 C(!gh_enemy_counter_heat_002a9978(candidate,&heat_pc)&&word(init->heat+4)==0x41200000&&
   !memcmp(&grant_random,&init->random,sizeof(grant_random)));
 memcpy(init->heat,counter_heat,sizeof(counter_heat));
 memcpy(candidate->entry.b.save.bytes,counter_save,sizeof(counter_save));
 puts("PASS registered factory9 counter original Heat10, wrong phase/owner reject and unchanged MT");
 put(player.view.bytes+0x2f4,saved_player_state);put(a+0x16ec,0);put(a+0x760,0);a[0x1864]=0;
 candidate->entry.b.save.bytes[0x1c]=(uint8_t)saved_heat;candidate->entry.b.save.bytes[0x1d]=(uint8_t)(saved_heat>>8);
 live.enemy202->motion.motion.b.sound=saved_binding.sound;
 live.enemy202->motion.motion.b.sound_context=saved_binding.sound_context;
 C(!verify_registered_unarmed_take(owner,&candidate->b,elf,elfBytes,9,2,40,0x3f,
    UINT32_MAX,0,0x3fc00000,60,80));
 C(!verify_registered_unarmed_take(owner,&candidate->b,elf,elfBytes,9,0,5,0x3d,
    UINT32_MAX,0,0x3fc00000,7,97));
 init->active_camera=previous_camera;
 free(player_bytes);
}

#include "game_actor_motion_step.h"
#include "game_enemy_request.h"
#include "registered_long_death_fixture.inc"
#include "registered_ema3_retire_fixture.inc"
#include "registered_md4_paired_fixture.inc"
#include "registered_md0_escape_fixture.inc"
#include "registered_md0_counter_fx_fixture.inc"
#include "game_actor_motion_r101_md3_square_death.h"
#include "r101_md0_wave_counter_fixture.inc"
#include "r101_em00_fall_take_fixture.inc"

#include "r105_em27_combo_fixture.inc"
#include "r105_em03_recovery_fixture.inc"

static void run_room(gh_disc *disc,unsigned room_id,r105_contact_case contact){
 uint8_t *impact_om_data=NULL,*impact_om03=NULL;
 size_t roomBytes,emBytes,coreBytes;
 uint8_t*roomData=load(disc,room_id==0x105?"st1/r105.dat":"st1/r101.dat",&roomBytes),*emData=load(disc,"em/em02.dat",&emBytes),*coreData=load(disc,"etc/core_usa.bin",&coreBytes);
 size_t elfBytes=(size_t)gh_disc_boot_elf_size(disc);
 uint8_t*elf=malloc(elfBytes);
 C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elfBytes));
 /* Check every branch slot against SLUS-21503's first PT_LOAD,
  * including dependencies not present in this room. */
 C(elfBytes>=52&&word(elf+28)<=elfBytes-32);
 const uint8_t *segment=elf+word(elf+28);
 C(word(segment)==1&&word(segment+8)==0x100000u&&word(segment+16)>=0x33049cu&&
   word(segment+4)<=elfBytes&&word(segment+16)<=elfBytes-word(segment+4));
 const uint8_t *image=elf+word(segment+4);
 for(unsigned i=0;i<123;i++){
  const unsigned fixed=word(image+0x3300c0+i*4),variable=word(image+0x3302b0+i*4);
  C(gh_enemy_stun_base_00208e08(i+0x204,0)==(fixed==0x208e38?8u:fixed==0x208e40?5u:fixed==0x208f30?10u:0u));
  C(gh_enemy_stun_base_00208e08(i+0x204,1)==(variable==0x208e78?12u:variable==0x208e80?8u:variable==0x208e84?15u:0u));
 }
 C(gh_enemy_stun_base_00208e08(0x203,0)==10&&gh_enemy_stun_base_00208e08(0x27f,1)==15);
 uint64_t roomHash=hash(roomData,roomBytes),emHash=hash(emData,emBytes),coreHash=hash(coreData,coreBytes);
 gh_bundle roomBundle,coreBundle;
 C(!gh_bundle_open(roomData,roomBytes,&roomBundle)&&!gh_bundle_open(coreData,coreBytes,&coreBundle));
 gh_bundle_entry idd,ems;
 C(!gh_id_find_language_data(&coreBundle,&idd)&&!gh_bundle_find(&roomBundle,"EMS",0,&ems));
 gh_heap*heap;
 C(!gh_heap_create(64*1024*1024,&heap));
 gh_room_pools pools={0};
 C(!gh_game_room_pools_initialize_002a5d80(&pools,&roomBundle,heap));
 gh_game_init_state*init=calloc(1,sizeof(*init));
 C(init);
 gh_game_init_state_initialize(init);
 uint32_t frontier;
 C(!gh_hitarea_objects_construct_001fde00(init,&frontier));
 gh_boot_work work={0};
 work.room=(uint16_t)room_id;
 work.phase569=2;
 uint32_t seDisabled=0x20000000;
 memcpy((uint8_t*)&work+0x5e4,&seDisabled,4);
 uint8_t saveBytes[GH_CORE_SAVE_BYTES];
 gh_core_save_view save={saveBytes,sizeof(saveBytes)};
 C(!gh_core_save_system_init(save));
 uint8_t state=0;
 float rate=1;
 C(!gh_game_init_002a5b18(init,&work,&state,&rate,save));
 /* Scaled 58:02 emitter clocks read Work+574 directly. */
 work.canonical_rate574=rate=1;
 gh_id_state*ids=calloc(1,sizeof(*ids));
 C(ids&&!gh_id_system_init_002acc70(ids,&idd));
 gh_id_runtime*runtime;
 C(!gh_id_runtime_create(ids,1,&runtime)&&!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST));
 gh_game_cockpit*cockpit;
 C(!gh_game_cockpit_create(runtime,ids,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save));
 gh_game_math_globals math={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elfBytes)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_motion_ik_globals ik={0};
 C(!gh_motion_ik_globals_from_elf(&ik,elf,elfBytes));
 gh_camera_envelope camera={0};
 C(!gh_game_camera_envelope_from_elf(&camera,elf,elfBytes,&frontier));
 gh_enemy_node_names names={0};
 C(!gh_enemy_node_names_from_elf(&names,elf,elfBytes));
 gh_game_world_light light={0};
 C(!gh_game_world_light_construct_002d6d80(&light)&&!gh_game_world_light_initialize_with_heap_002d6f40(&light,&roomBundle,heap));
 gh_collision_scroll_mutation scroll={0};
 gh_game_scene_tables actors={0};
 C(!gh_scene_actors_0012e670(&actors,&roomBundle));
 gh_collision_pairs pairs={0};
 C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_collision_solids solids={0};
 gh_game_collision_solids_reset_00134690(&solids);
 gh_stage_slots globalSlots={0},roomSlots={0};
 gh_game_objects *global,*objects;
 C(!gh_game_objects_create(&globalSlots,0,&global)&&!gh_game_objects_create(&roomSlots,1,&objects)&&!gh_stage_slots_reset(&globalSlots,heap)&&!gh_stage_slots_reset(&roomSlots,heap));
 int added;
 uint8_t *devil=NULL;
 if((contact.row==0x9d0||contact.row==0x918)&&contact.power==12&&contact.counter==CASE_RANK2){
  size_t size;
  devil=load(disc,"em/em20.dat",&size);
  C(devil&&!gh_game_objects_add_pinned_001fece0(objects,0x220,devil,size,&added)&&added&&
    !gh_game_objects_set_file_extent(objects,0x220,devil,size));
 }
 C(!gh_game_objects_add_pinned_001fece0(objects,0x202,emData,emBytes,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x202,emData,emBytes));
 gh_game_prepare prepare={0};
 uint8_t gameState=0;
 C(!gh_game_prepare_002a5d40(&prepare,save,room_id,&gameState));
 gh_room_state room;
 C(!gh_room_state_select_002bebc8(&prepare,room_id,0,&room));
 gh_em_scene_placements em={0};
 int loaded;
 C(!gh_em_scene_load_native_00294b98(&em,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 uint8_t scenario=0,serial=255;
 gh_enemy_actor_bindings b={.entry={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=light.scalar+4,.save=save,.scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE},.cockpit=cockpit,.ik=&ik,.actors=&actors,.atan_coeff=camera.atan_coeff,.canonical_rate=&rate,.solids=&solids,.default_heap=heap,.node_names=&names,.shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE},.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,.weapon_scroll=&scroll};
 b.entry.boot_elf=elf;
 b.entry.boot_elf_bytes=elfBytes;

 if(room_id==0x105){
  uint8_t *particles=NULL,*emitters=NULL,*core=NULL;
  if((contact.row==0x8cc||contact.row==0x8e4||contact.row==0x930||contact.row==0x84c||contact.row==0x854||contact.row==0x85c||contact.row==0x864)&&contact.power==12){
   size_t bytes;
   core=load(disc,"etc/core.dat",&bytes);
   particles=calloc(1,0x100180);emitters=calloc(1,0x26060);
   b.entry.effects=calloc(1,sizeof(*b.entry.effects));
   C(core&&particles&&emitters&&b.entry.effects&&
     !gh_game_effects_initialize_00305a68(b.entry.effects,particles,0x100180,emitters,0x26060,core,bytes,&roomBundle));
  }
  if(contact.row)check_r105_combo(disc,&b,&room,&roomBundle,elf,elfBytes,contact);
  else check_r105_em03_recovery(&b,&room,elf,elfBytes);
  free(b.entry.effects);free(core);free(emitters);free(particles);
 }else{
 /* A bounded test fixture: only authored physical24/stamp30 is instantiated.
  * The EMS resource, native actor constructor and retirement are unchanged. */
 unsigned physical=0;
 while(physical<room.active[8]&&room.active[12+physical*24+0x13]!=30)++physical;
 C(physical<room.active[8]&&physical<64);
 uint8_t *row=room.active+12+physical*24;
 C(row[0x10]==6&&!row[0x11]&&row[0x12]==2);
 const uint8_t full_count=room.active[8];
 room.active[8]=(uint8_t)(physical+1);
 row[11]&=0x7f;
 gh_em_resource_prefix prefix={.stage=5,.prefix_complete=1,.page=room.active,.spawn_cursor=physical};
 gh_enemy_ems_bindings eb={.actor=b};
 gh_enemy_ems *owner=NULL;
 int detail=0;
 C(!gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&eb,&frontier,&detail)&&owner&&prefix.stage==9);
 gh_game_title_player *actor=NULL;
 C(!gh_enemy_manager_get_00290868(init,30,&actor)&&actor);
 uint32_t handle=0;
 C(!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&handle);
 gh_enemy_ems_live live;
 C(!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202&&live.model&&live.physical_row==physical);
 C(gh_enemy_entry_model_is_registered(live.model)&&word(actor->view.bytes+0x564)==0x227);
 stamp9_recovery_fixture(disc,owner,init,&work,elf,elfBytes);
 uint8_t *player_bytes=calloc(1,GH_TITLE_PLAYER_BYTES);
 C(player_bytes);
 gh_game_title_player player={.view={.bytes=player_bytes,.size=GH_TITLE_PLAYER_BYTES,.alias_f0=player_bytes+0xb0}};
 player_bytes[0x2f4]=1;
 player_bytes[0x2f5]=0xa;
 player_bytes[0x54a]=4;
 put(actor->view.bytes+0x2f4,0x01001d01);
  /* observed source escape producer */
 gh_title_player_view copied=actor->view;
 C(!gh_enemy_ems_begin_em27_escape(owner,handle,&copied,&player.view));
 C(!gh_enemy_ems_begin_em27_escape(owner,handle+1,&actor->view,&player.view));
 C(!gh_enemy_ems_begin_em27_escape(NULL,handle,&actor->view,&player.view));
 int slot=live.enemy202->entry.slot;
 init->enemy_actors[slot]=NULL;
 C(!gh_enemy_ems_begin_em27_escape(owner,handle,&actor->view,&player.view));
 init->enemy_actors[slot]=actor;
 const size_t extent=actor->view.size;
 actor->view.size=0x640;
 C(!gh_enemy_ems_begin_em27_escape(owner,handle,&actor->view,&player.view));
 actor->view.size=extent;
 C(gh_enemy_ems_begin_em27_escape(owner,handle,&actor->view,&player.view));
 C(gh_enemy_ems_begin_em27_escape(owner,handle,&actor->view,&player.view));
 player_bytes[0x2f4]=0;
 player_bytes[0x2f5]=0x39;
 player_bytes[0x2f6]=1;
 C(!gh_enemy_ems_retired_em27_escape(owner,handle,&player.view));
 row[0x14]=1;
  /* original death producer's RoomSave acknowledgement */
 C(!gh_enemy_ems_retired_em27_escape(owner,handle,&player.view));
 C(gh_enemy_ems_begin_em27_escape(owner,handle,&actor->view,&player.view));
 /* Carry both original 312708 mark bits into the MODE3 preflight.
  * Marking alone cannot substitute for the subsequent manager unlink. */
 put(actor->view.bytes+0x250,word(actor->view.bytes+0x250)|0xa0000002u);
 C(gh_enemy_entry_model_has_registered_resource(live.model)&&
   !gh_enemy_entry_model_has_marked_resource(live.model));
 uint8_t *esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);
 C(esp&&emitters);
 size_t effect_bytes;
 uint8_t *effect_data=load(disc,"etc/core.dat",&effect_bytes);
 const uint64_t effect_hash=hash(effect_data,effect_bytes);
 gh_game_effects *effects=calloc(1,sizeof(*effects));
 C(effects);
 C(!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,effect_data,effect_bytes,&roomBundle));
 gh_effect_release_bindings release={.effects=effects,.esp=esp,.esp_bytes=0x100180,
    .emitters=emitters,.emitter_bytes=0x26060};
 impact_om_data=verify_registered_scenery_impact(disc,&roomBundle,&room,owner,&b,elf,elfBytes,&release,0x304);
 impact_om03=verify_registered_scenery_impact(disc,&roomBundle,&room,owner,&b,elf,elfBytes,&release,0x303);
 gh_scene_dynamic_owner dynamic={.bound=1,.tables=&actors};
 ambient_ems_retirement_begin(effects,&release,live.enemy202,elf,elfBytes,0);
 gh_enemy_retire_bindings rb={.effects=effects,.dynamic=&dynamic,.release_effect=release_effect,.effect_context=&release};
 gh_enemy_full_retirement retirement={0};
 /* Genuine original unlink precedes the paused destructor preflight.  The
  * query must authenticate this allocation without publishing or rebinding it. */
 const gh_object_view escape_resource=live.enemy202->entry.resource;
 C(gh_enemy_ems_em27_escape_motion(owner,handle,&player.view,NULL));
 player_bytes[0x56e]=1;
 C(!gh_enemy_ems_em27_escape_motion(owner,handle,&player.view,NULL));
 player_bytes[0x56e]=0;
 C(!gh_enemy_ems_unlinked_em27_escape(owner,handle,&player.view,&actor->view,&escape_resource));
 gh_enemy_manager_remove removal={0};
 gh_audio_registry *unlink_registry;
 gh_se_voice_engine *unlink_voices;
 gh_se_mix unlink_mix;
 gh_audio_output *silent_output;
 int32_t silent_native_error;
 C(!gh_audio_output_create(&silent_output,&silent_native_error)&&!gh_audio_output_set_gain(silent_output,0));
 C(!gh_audio_registry_create(&unlink_registry)&&
    !gh_se_mix_boot_defaults_002c9e78(&unlink_mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
    !gh_se_voice_create(unlink_registry,silent_output,&unlink_mix,&unlink_voices));
 int removed=0;
 C(!gh_enemy_ems_remove_00290770(owner,&removal,handle,unlink_voices,&removed,&frontier)&&removed);
 C(!live.enemy202->entry.published&&live.model->ready);
 C(!gh_enemy_entry_model_is_registered(live.model)&&!gh_enemy_entry_model_has_registered_resource(live.model)&&
    gh_enemy_entry_model_has_marked_resource(live.model));
 ++live.enemy202->entry.resource.source.generation;
 C(!gh_enemy_entry_model_has_marked_resource(live.model));
 --live.enemy202->entry.resource.source.generation;
 const uint32_t marked_flags=word(actor->view.bytes+0x250);
 put(actor->view.bytes+0x250,marked_flags&~0x80000000u);
 C(!gh_enemy_entry_model_has_marked_resource(live.model));
 put(actor->view.bytes+0x250,marked_flags);
 C(gh_enemy_entry_model_has_marked_resource(live.model)&&!gh_enemy_entry_model_is_marked_em27(live.model));
 const size_t unlinked_heap=gh_heap_used(heap);
 C(gh_enemy_ems_unlinked_em27_escape(owner,handle,&player.view,&actor->view,&escape_resource));
 C(gh_enemy_ems_unlinked_em27_escape(owner,handle,&player.view,&actor->view,&escape_resource)&&
    gh_heap_used(heap)==unlinked_heap&&!live.enemy202->entry.published);
 C(!gh_enemy_ems_unlinked_em27_escape(owner,handle+1,&player.view,&actor->view,&escape_resource));
 gh_title_player_view unlinked_player_copy=player.view,unlinked_actor_copy=actor->view;
 C(!gh_enemy_ems_unlinked_em27_escape(owner,handle,&unlinked_player_copy,&actor->view,&escape_resource));
 C(!gh_enemy_ems_unlinked_em27_escape(owner,handle,&player.view,&unlinked_actor_copy,&escape_resource));
 gh_object_view changed_resource=escape_resource;
 ++changed_resource.source.generation;
 C(!gh_enemy_ems_unlinked_em27_escape(owner,handle,&player.view,&actor->view,&changed_resource));
 changed_resource=escape_resource;++changed_resource.source.owner_identity;
 C(!gh_enemy_ems_unlinked_em27_escape(owner,handle,&player.view,&actor->view,&changed_resource));
 changed_resource=escape_resource;++changed_resource.bytes;
 C(!gh_enemy_ems_unlinked_em27_escape(owner,handle,&player.view,&actor->view,&changed_resource));
 player_bytes[0x2f6]=0;
 C(!gh_enemy_ems_unlinked_em27_escape(owner,handle,&player.view,&actor->view,&escape_resource));
 player_bytes[0x2f6]=1;
 row[0x13]^=1;
 C(!gh_enemy_ems_unlinked_em27_escape(owner,handle,&player.view,&actor->view,&escape_resource));
 row[0x13]^=1;
 dynamic.bound=1;
 gh_actor_motion_status retired=gh_enemy_ems_retire_0030f8b0(owner,&retirement,handle,&rb,&frontier);
 C(!retired&&retirement.stage==7);
 ambient_ems_retirement_finish(effects,&release,&work,init,elf,elfBytes,0);
 C(gh_enemy_ems_em27_escape_motion(owner,handle,&player.view,NULL));
 C(!gh_enemy_ems_unlinked_em27_escape(owner,handle,&player.view,&actor->view,&escape_resource));
 gh_enemy_retire_bindings ema3_retire=rb;ema3_retire.voices=unlink_voices;
 registered_ema3_retire_fixture(disc,&eb,&room,elf,elfBytes,&ema3_retire);
 C(gh_enemy_ems_retired_em27_escape(owner,handle,&player.view));
 C(gh_enemy_ems_retired_em27_escape(owner,handle,&player.view));
 const size_t retired_heap=gh_heap_used(heap);
 C(!gh_enemy_ems_retire_0030f8b0(owner,&retirement,handle,&rb,&frontier)&&
    retirement.stage==7&&gh_heap_used(heap)==retired_heap);
 C(gh_enemy_ems_finish_detached_mode3(owner,&retirement,handle,NULL,&frontier)==GH_ACTOR_MOTION_ARGUMENT);
 C(gh_enemy_ems_retired_em27_escape(owner,handle,&player.view));
 C(!gh_enemy_ems_retired_em27_escape(owner,handle+1,&player.view));
 gh_title_player_view player_copy=player.view;
 C(!gh_enemy_ems_retired_em27_escape(owner,handle,&player_copy));
 gh_em_resource_prefix empty_prefix={.stage=5,.prefix_complete=1,.page=room.active,.spawn_cursor=physical+1};
 gh_enemy_ems *other_owner=NULL;
 C(!gh_enemy_ems_spawn_00294ca0(&other_owner,&empty_prefix,&room,&eb,&frontier,&detail)&&other_owner);
 C(!gh_enemy_ems_retired_em27_escape(other_owner,handle,&player.view));
 C(!gh_enemy_ems_release_native(&other_owner,&frontier));
 uint8_t count=room.active[8];
 room.active[8]=(uint8_t)physical;
 C(!gh_enemy_ems_retired_em27_escape(owner,handle,&player.view));
 room.active[8]=count;
 room.active[8]=65;
 C(!gh_enemy_ems_retired_em27_escape(owner,handle,&player.view));
 room.active[8]=count;
 uint8_t *active=room.active;
 room.active=NULL;
 C(!gh_enemy_ems_retired_em27_escape(owner,handle,&player.view));
 room.active=active;
 row[0x13]^=1;
 C(!gh_enemy_ems_retired_em27_escape(owner,handle,&player.view));
 row[0x13]^=1;
 row[0x14]=0;
 C(!gh_enemy_ems_retired_em27_escape(owner,handle,&player.view));
 row[0x14]=1;
 player_bytes[0x2f6]=0;
 C(!gh_enemy_ems_retired_em27_escape(owner,handle,&player.view));
 player_bytes[0x2f6]=1;
 unsigned motion_calls=0;
 gh_player_frame_bindings fb={.player=&player,.work=&work,.init=init,.enemies=owner,
    .grab_attacker_retired=1,.grab_attacker_handle=handle,.grab_resource=escape_resource,.advance_motion=paused_motion,.motion_context=&motion_calls};
 gh_game_player_frame frame={.b=fb,.bound=1,.stage=15,.state_entry=0x117600,.hurt_phase=6};
 /* Test-constructed suspended SAMPLE boundary: no placement/score rerun. */
 gh_player_frame_status first_step=gh_game_player_frame_00108ab0(&frame,&fb);
 C(first_step==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x157c18&&motion_calls==1&&player_bytes[0x54a]==4);
 C(gh_game_player_frame_00108ab0(&frame,&fb)==GH_PLAYER_FRAME_UNSUPPORTED&&
    frame.frontier==0x157c18&&motion_calls==2&&player_bytes[0x54a]==4);
 gh_enemy_ems_end_em27_escape(owner,&player_copy);
 C(gh_enemy_ems_retired_em27_escape(owner,handle,&player.view));
 /* Reusing the authored row must not resurrect the old handle's grant. */
 row[0x14]=0;
 gh_enemy_ems_set_call respawn={0};
 gh_game_title_player *second=NULL;
 C(!gh_enemy_ems_set_002952d0(owner,&respawn,30,&second,&frontier)&&second);
 uint32_t second_handle=0;
 C(!gh_enemy_ems_handle_for_actor(owner,second,&second_handle)&&second_handle!=handle);
 /* This time the event unlinks a living actor after only the pause
  * pass. The effect allocator must keep both later mask transitions. */
 gh_enemy_ems_live again;
 C(!gh_enemy_ems_live_at(owner,second_handle,&again)&&again.enemy202);
 put(second->view.bytes+0x250,word(second->view.bytes+0x250)|0xe0000002u);
 ambient_ems_retirement_begin(effects,&release,again.enemy202,elf,elfBytes,1);
 gh_enemy_manager_remove second_remove={0};
 C(!gh_enemy_ems_remove_00290770(owner,&second_remove,second_handle,unlink_voices,&removed,&frontier)&&removed);
 row[0x14]=1;
 gh_enemy_full_retirement second_retirement={0};
 C(!gh_enemy_ems_retire_0030f8b0(owner,&second_retirement,second_handle,&rb,&frontier));
 for(unsigned j=0;j<2;j++){
  const unsigned slot=ambient_retirement_slots[j];
  gh_effect_emitter_view pending;
  C(!gh_effect_create_emitter_at(effects,slot,&pending)&&pending.cleanup_only&&
    !pending.actor&&!pending.selector&&!pending.model&&!pending.part);
 }
 ambient_ems_retirement_frame(effects,&release,&work,init,elf,elfBytes);
 ambient_ems_retirement_finish(effects,&release,&work,init,elf,elfBytes,1);
 gh_se_voice_destroy(unlink_voices);
 gh_audio_registry_destroy(unlink_registry);
 gh_audio_output_destroy(silent_output);
 C(!gh_enemy_ems_retired_em27_escape(owner,handle,&player.view));
 C(gh_enemy_ems_em27_escape_motion(owner,handle,&player.view,NULL));
 /* Actual canonical source epoch reset invalidates the old borrowed witness,
  * even if the identical authored address is registered again.  Both actors
  * have already completed their real destructor; this is not a live reset. */
 C(!gh_stage_slots_reset(&roomSlots,heap));
 C(gh_enemy_ems_em27_escape_motion(owner,handle,&player.view,NULL)==-1);
 C(!gh_game_objects_add_pinned_001fece0(objects,0x202,emData,emBytes,&added)&&added&&
    !gh_game_objects_set_file_extent(objects,0x202,emData,emBytes));
 C(gh_enemy_ems_em27_escape_motion(owner,handle,&player.view,NULL)==-1);
 fb.grab_resource=escape_resource;
 fb.grab_attacker=&unlinked_actor_copy; /* stale bytes: must not be read */
 frame.b=fb;
 C(gh_game_player_frame_00108ab0(&frame,&fb)==GH_PLAYER_FRAME_UNSUPPORTED&&
    frame.frontier==0x117600&&motion_calls==2);
 fb.grab_attacker=NULL;
 frame.b=fb;
 gh_enemy_ems_end_em27_escape(owner,&player.view);
 C(!gh_enemy_ems_em27_escape_motion(owner,handle,&player.view,NULL));
 C(!gh_enemy_ems_retired_em27_escape(owner,handle,&player.view));
 C(gh_game_player_frame_00108ab0(&frame,&fb)==GH_PLAYER_FRAME_UNSUPPORTED&&
    frame.frontier==0x117600&&motion_calls==2);
 C(!gh_enemy_ems_begin_em27_escape(owner,handle,&player.view,&player.view));
 free(player_bytes);
 /* C2 reset remains free of live lenders; test the new factory afterwards. */
 registered_long_pair_fixture(disc,&owner,&room,init,&work,elf,elfBytes,5,&rb);
 registered_long_pair_fixture(disc,&owner,&room,init,&work,elf,elfBytes,0,&rb);
 registered_md0_escape_fixture(disc,owner,&room,init,&work,elf,elfBytes,&rb);
 registered_md0_counter_fx_fixture(disc,owner,&room,init,&work,&roomBundle,elf,elfBytes,&rb,&actors,camera.atan_coeff);
 r101_md0_wave_counter(owner,&room,init,&work,elf,elfBytes,12,effects);
 C(!verify_registered_unarmed_take(owner,&b,elf,elfBytes,12,2,30,0x3e,UINT32_MAX,0,0x3fc00000,45,85));
 r101_em00_fall_take(owner,&b,elf,elfBytes);
 check_em27_default_entry(owner,&room,init,&work,elf,elfBytes,effects);
 check_north_timed_strike(owner,&room,init,&work,elf,elfBytes,20);
 /* Re-register em20 in this room epoch for the rank-five landing. */
 size_t devil_size=0;C(!devil);
 devil=load(disc,"em/em20.dat",&devil_size);
 C(devil&&!gh_game_objects_add_pinned_001fece0(objects,0x220,devil,devil_size,&added)&&added&&
   !gh_game_objects_set_file_extent(objects,0x220,devil,devil_size));
 check_north_timed_strike(owner,&room,init,&work,elf,elfBytes,7);
 check_r101_gate_guard(owner,&room,init,&work,elf,elfBytes,10,effects);
 check_r101_gate_guard(owner,&room,init,&work,elf,elfBytes,11,effects);
 check_upper_slide_contacts(owner,init,elf,elfBytes);
 /* The bounded stamp 30 setup omitted the side MD2. Restore the original EMS page. */
 room.active[8]=full_count;
 check_north_timed_strike(owner,&room,init,&work,elf,elfBytes,33);
 {
  unsigned slot=0;
  while(slot<full_count&&room.active[12+slot*24+0x13]!=24)++slot;
  C(slot<full_count);
  uint8_t *flags=room.active+12+slot*24+11,prior=*flags;
  *flags&=0x7f;
  gh_enemy_ems_set_call set={0};gh_game_title_player *receiver=NULL;
  C(!gh_enemy_ems_set_002952d0(owner,&set,24,&receiver,&frontier)&&receiver);
  *flags=prior;
  check_upper_slide_from(owner,init,elf,elfBytes,33);
 }
 r101_md0_wave_counter(owner,&room,init,&work,elf,elfBytes,23,effects);
 check_md3_strike(owner,&room,init,&work,elf,elfBytes,28);
 check_wave4_partner(owner,&room,init,&work,elf,elfBytes,31);
 C(!gh_enemy_ems_release_native(&owner,&frontier));
 C(effect_hash==hash(effect_data,effect_bytes));
 free(effect_data);
 free(effects);
 free(esp);
 free(emitters);
 }
 C(!gh_collision_pairs_sweep_002ba250(&pairs,&frontier)&&!gh_collision_pairs_sweep_002ba250(&pairs,&frontier));
 C(!fesetround(FE_TONEAREST));
 C(!gh_collision_scroll_mutation_release(&scroll));
 gh_scene_ray_triangle_state_release(&actors);
 C(!gh_game_object_pool_release_001fdfa8(init,&frontier)&&!gh_collision_pairs_release(&pairs));
 C(!gh_game_cockpit_destroy(cockpit));
 gh_id_runtime_destroy(runtime);
 free(ids);
 gh_game_objects_destroy(objects);
 gh_game_objects_destroy(global);
 free(impact_om_data);
 free(impact_om03);
 C(!gh_game_world_light_release_presets(&light)&&!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 C(roomHash==hash(roomData,roomBytes)&&emHash==hash(emData,emBytes)&&coreHash==hash(coreData,coreBytes));
 free(init);
 free(elf);
 free(coreData);
 free(devil);free(emData);
 free(roomData);
}

int main(int argc,char**argv){
 C(argc==2);
 gh_disc *disc;
 C(!gh_disc_open(argv[1],&disc));
 static const r105_contact_case contacts[]={
  {0x39c,11,4,CASE_RANK2|1},{0x7c4,23,3,CASE_RANK2},
  {0x39c,2,12,CASE_RANK2|1},{0x39c,13,4,CASE_RANK2|CASE_MIRROR|1},
  {0x5e8,47,12,CASE_RANK2|CASE_MIRROR},
  {0x358,3,12,CASE_RANK2},{0x368,3,12,CASE_RANK2|CASE_MIRROR},{0x368,3,12,CASE_RANK2|CASE_MIRROR|1},
  {0x358,0,12,CASE_RANK2},{0x358,3,12,CASE_RANK2|CASE_MIRROR},
  {0x358,43,12,CASE_RANK2|CASE_MIRROR},{0x368,25,12,CASE_RANK2},
  {0x39c,13,4,4},{0x39c,13,4,5},
  {0x39c,13,4,1},{0x39c,19,6,1},{0x39c,13,4,CASE_INDIRECT|1},
  {0x39c,25,12,2},{0x39c,25,12,3},
  {0x39c,18,12,0},{0x39c,27,12,0},{0x39c,20,12,CASE_RANK3},
  {0x39c,22,12,CASE_RANK2|CASE_REINFORCEMENT},
  {0x39c,27,12,CASE_RANK2},{0x39c,3,12,CASE_RANK2},
  {0x39c,2,12,CASE_STREET},{0x39c,23,12,CASE_STREET},{0x39c,2,12,1},{0x7c4,2,12,0},{0x7c4,27,12,0},{0xb0,2,3,0},{0xb0,2,3,CASE_OBSCURED},
  {0x5f0,2,4,CASE_RANK2},{0x5f0,12,4,CASE_RANK2},{0x5f0,2,3,CASE_RANK2},{0x5f0,5,6,CASE_RANK2},
  {0x618,29,3,CASE_RANK2},{0x618,33,3,CASE_RANK2|CASE_DIM},{0x618,35,3,CASE_RANK2|CASE_MIRROR},
  {0x620,23,3,CASE_RANK2},{0x620,27,3,CASE_RANK2|CASE_MIRROR},
  {0x98,3,12,CASE_RANK2},{0xb0,3,12,CASE_RANK2},
  {0x98,7,12,CASE_RANK2},{0xb0,7,12,CASE_RANK2},
  {0x98,3,12,CASE_RANK2|6},{0xb0,3,12,CASE_RANK2|6},
  {0xb0,2,12,0},{0xb0,2,12,CASE_OBSCURED},{0x138,64,3,0},{0x144,17,3,0},{0x144,18,3,0},{0x144,20,3,0},{0x144,21,3,0},{0xcc,26,12,0},{0xd4,26,12,0},
  {0x138,1,3,CASE_RANK2},{0x144,8,3,CASE_RANK2},
  {0x138,54,3,CASE_RANK2|CASE_DIM},{0x144,20,3,CASE_RANK2|CASE_DIM},
  {0x2e8,37,3,CASE_RANK2|CASE_DIM},{0x50c,42,3,CASE_RANK2},
  {0x138,5,4,0},{0x1ac,5,4,0},{0x1ac,5,4,1},{0x1ac,5,4,2},{0x39c,19,6,0},
  {0x1ac,21,3,0},{0x1ac,9,6,0},{0x1ac,10,4,0},{0x150,5,3,0},
  {0x144,8,4,0},{0x144,26,12,0},{0x18c,6,3,0},{0x19c,7,6,0},{0x1ac,43,12,0},{0x138,5,12,0},{0x138,13,12,0},{0x1ac,25,12,0},
  {0x5f0,33,12,0},{0x2e0,2,12,5},{0x2e8,2,12,5},{0xec,2,12,0},
  {0x98,35,20,CASE_RANK2|CASE_INDIRECT|CASE_STREET},
  {0x98,4,12,0},{0x50c,4,12,0},{0x50c,14,12,0},{0x50c,15,12,0},{0x50c,15,12,CASE_INDIRECT},{0x50c,19,12,0},
  {0x98,6,4,0},{0x98,0,3,0},{0x98,10,6,0},{0x98,6,4,1},
  {0x98,6,4,CASE_RANK2|CASE_INDIRECT},{0x98,7,4,CASE_RANK2|CASE_INDIRECT},
  {0x50c,5,4,0},{0x50c,9,3,0},{0x50c,10,6,0},{0x50c,19,4,1},
  {0x3e4,73,4,0},{0x3c4,0,3,0},{0x3cc,40,6,0},{0x3d4,25,4,1},
  {0x3c4,0,4,CASE_6B},{0x3cc,0,4,CASE_6B},{0x3d4,0,4,CASE_6B},
  {0x3dc,29,4,CASE_6B},{0x3ec,0,4,CASE_6B},{0x3ec,29,4,CASE_6B|CASE_INDIRECT},
  {0x2e0,17,4,0},{0x2e8,17,4,CASE_INDIRECT},{0x2e0,41,4,CASE_MIRROR},
  {0x2e8,33,4,CASE_INDIRECT|CASE_MIRROR},
  {0x1ac,25,3,CASE_INDIRECT},{0x138,64,3,CASE_INDIRECT},{0x1ac,25,12,CASE_INDIRECT},
  {0x5f0,33,12,CASE_INDIRECT},{0xec,2,12,CASE_INDIRECT},{0x98,4,12,CASE_INDIRECT},
  {0x3dc,35,4,0},{0x3ec,72,4,0},{0x3ec,53,12,0},{0x2e0,2,12,1},{0x2e0,2,12,2},
  {0x2e0,2,12,3},{0x2e8,2,12,3},{0x2e0,2,12,4},{0x518,20,12,0},{0x518,20,12,1},{0x518,24,12,0},{0x138,11,12,1},
  {0x12c,15,12,CASE_RANK2|CASE_PLACED},{0x19c,20,12,CASE_RANK2|CASE_PLACED},
  {0x150,20,12,0},{0x1ac,27,12,CASE_RANK2|CASE_PLACED},
  {0x1ac,26,12,CASE_RANK2|CASE_PLACED},{0x144,21,12,CASE_RANK2|CASE_PLACED},
  {0x648,3,0,CASE_RANK2},{0x648,78,0,CASE_RANK2},
  {0x784,28,20,CASE_RANK2|CASE_REINFORCEMENT},{0x78c,28,20,CASE_RANK2|CASE_REINFORCEMENT},
  {0x3e4,72,12,CASE_REINFORCEMENT},{0x658,42,12,CASE_REINFORCEMENT},
  {0x6c4,50,20,CASE_REINFORCEMENT},
  {0x7c4,27,12,CASE_REINFORCEMENT},{0x7c4,2,12,CASE_REINFORCEMENT},
  {0x5f8,32,12,CASE_REINFORCEMENT},{0x600,32,12,CASE_REINFORCEMENT},
  {0x67c,10,12,CASE_RANK2|CASE_REINFORCEMENT},{0x684,10,12,CASE_RANK2|CASE_REINFORCEMENT},
  {0x1c0,16,12,CASE_RANK2|CASE_REINFORCEMENT},
  {0x660,28,12,CASE_RANK2|CASE_REINFORCEMENT},
  {0x660,17,12,CASE_RANK2|CASE_REINFORCEMENT},{0x3ec,22,12,CASE_RANK2|CASE_REINFORCEMENT|CASE_STREET},
  {0x6f4,39,12,CASE_RANK2|1},
  {0x6f4,39,12,CASE_RANK2},{0x6a4,42,12,CASE_RANK2},{0x6a4,28,12,CASE_RANK2|CASE_STREET},
  {0x6dc,13,12,CASE_RANK2|CASE_STREET},{0x6f4,2,12,CASE_RANK2|CASE_STREET},{0x6b0,67,12,CASE_RANK2},
  {0x69c,12,10,CASE_RANK2|CASE_REINFORCEMENT},
  {0x69c,80,12,CASE_RANK2},{0x6dc,40,12,CASE_RANK2},
  {0x69c,90,12,CASE_STREET|CASE_HEAT},{0x6a4,10,12,CASE_STREET|CASE_HEAT},
  {0x6f4,14,12,CASE_STREET|CASE_HEAT},{0x1ac,4,12,CASE_STREET|CASE_HEAT},
  {0x12c,9,12,CASE_STREET|CASE_HEAT},
  {0x19c,16,3,CASE_STREET|CASE_EXHAUST},
  {0x1b8,9,12,CASE_RANK2|CASE_REINFORCEMENT},
  {0x1b8,12,12,CASE_RANK2|CASE_REINFORCEMENT},{0x1b8,19,12,CASE_RANK2|CASE_REINFORCEMENT},
  {0x1b8,23,12,CASE_RANK2|CASE_REINFORCEMENT},
  {0x1b8,53,20,CASE_RANK2|CASE_REINFORCEMENT},{0x3c4,1,20,CASE_RANK2|CASE_REINFORCEMENT},
  {0xabc,11,20,CASE_RANK2|CASE_MD2_FIFTH},
  {0x66c,10,20,CASE_RANK2|CASE_REINFORCEMENT},{0x674,10,20,CASE_RANK2|CASE_REINFORCEMENT},
  {0x67c,5,20,CASE_RANK2|CASE_REINFORCEMENT},{0x684,5,20,CASE_RANK2|CASE_REINFORCEMENT},
  {0x5e0,5,20,CASE_RANK2|CASE_REINFORCEMENT},{0x5e0,5,20,CASE_RANK2|CASE_REINFORCEMENT|CASE_PLACED},
  {0x69c,50,20,CASE_RANK2|CASE_REINFORCEMENT},
  {0x648,2,20,CASE_RANK2|CASE_REINFORCEMENT},{0x69c,117,20,CASE_RANK2|CASE_REINFORCEMENT},
  {0x69c,6,20,CASE_RANK2|CASE_REINFORCEMENT},
  {0x658,25,20,CASE_RANK2|CASE_REINFORCEMENT},{0x838,6,20,CASE_RANK2|CASE_MD2_FIFTH},
  {0x828,46,20,CASE_RANK2|CASE_MD2_FIFTH},{0x6a4,31,20,CASE_RANK2|CASE_REINFORCEMENT},
  {0x6f4,53,20,CASE_RANK2|CASE_REINFORCEMENT},
  {0x828,2,12,CASE_RANK2|CASE_HEAT},{0x830,0,12,CASE_RANK2|CASE_HEAT},{0x8e4,14,12,CASE_RANK2|CASE_HEAT},
  {0x8e4,13,6,CASE_RANK2|CASE_HEAT|CASE_MD2_FIFTH},
  {0x930,45,12,CASE_RANK2},{0x8e4,11,12,CASE_RANK2|CASE_MD2_FIFTH},
  {0x8e4,15,12,CASE_RANK2|CASE_MIRROR},
  {0x8cc,12,12,CASE_RANK2|CASE_HEAT|CASE_MD2_FIFTH},{0x930,42,3,CASE_RANK2|CASE_HEAT|CASE_MD2_FIFTH},
  {0x9d0,2,12,CASE_RANK2|CASE_HEAT},{0x9d8,2,12,CASE_RANK2|CASE_HEAT},
  {0x9d8,45,12,CASE_RANK2|CASE_HEAT|CASE_MIRROR},{0x9d0,45,12,CASE_RANK2|CASE_HEAT|CASE_MIRROR},
  {0xb2c,62,12,CASE_RANK2|CASE_HEAT},{0xb2c,60,12,CASE_RANK2|CASE_HEAT|CASE_MD2_FIFTH},
  {0xabc,12,12,CASE_RANK2|CASE_HEAT|CASE_MD2_FIFTH},{0xabc,14,12,CASE_RANK2|CASE_HEAT|CASE_MD2_FIFTH},
  {0x84c,5,12,CASE_RANK2},{0x854,6,12,CASE_RANK2|CASE_MD2_FIFTH},
  {0x85c,9,12,CASE_RANK2|CASE_MD2_FIFTH},{0x864,10,12,CASE_RANK2},
  {0xabc,44,12,CASE_RANK2|CASE_HEAT|CASE_MD2_FIFTH},{0xabc,54,12,CASE_RANK2},{0xac4,54,12,CASE_RANK2},
  {0x8cc,10,12,CASE_RANK2|CASE_MIRROR},{0x8e4,73,12,CASE_RANK2|CASE_MIRROR},
  {0x924,10,12,CASE_RANK2|CASE_MIRROR},
  {0x918,8,12,CASE_RANK2},{0x8d8,27,12,CASE_RANK2|CASE_MD2_FIFTH},
  {0x18c,13,12,CASE_RANK2|CASE_REINFORCEMENT|CASE_STREET},{0x18c,14,12,CASE_RANK2|CASE_REINFORCEMENT|CASE_STREET},
  {0x18c,15,12,CASE_RANK2|CASE_REINFORCEMENT|CASE_STREET},
  {0x18c,13,12,CASE_RANK2|CASE_REINFORCEMENT},{0x18c,14,12,CASE_RANK2|CASE_REINFORCEMENT},{0x18c,15,12,CASE_RANK2|CASE_REINFORCEMENT},
  {0x930,34,12,CASE_RANK2|CASE_HEAT},{0x93c,2,12,CASE_RANK2|CASE_HEAT},
  {0x93c,20,12,CASE_RANK2|CASE_HEAT},{0x8e4,16,12,CASE_RANK2|CASE_HEAT|CASE_MD2_FIFTH},
  {0x930,6,12,CASE_RANK2|CASE_HEAT|CASE_MD2_FIFTH},{0x8e4,28,4,CASE_RANK2|CASE_HEAT},
  {0x9d8,45,12,CASE_RANK2|CASE_EXHAUST},{0x9d0,45,12,CASE_RANK2|CASE_EXHAUST|CASE_MIRROR},
  {0x9d0,2,12,CASE_RANK2},{0x9d0,2,12,CASE_RANK2|CASE_MD2_FIFTH},
  {0x9b0,14,6,CASE_RANK2|CASE_HEAT|CASE_MD2_FIFTH},
  {0x9c0,12,4,CASE_RANK2|CASE_HEAT|CASE_MD2_FIFTH},{0x8e4,49,3,CASE_RANK2|CASE_HEAT},
  {0x8e4,70,12,CASE_RANK2|CASE_HEAT|CASE_MD2_FIFTH},{0x9d8,44,12,CASE_RANK2|CASE_HEAT},
  {0x9d0,9,4,CASE_RANK2|CASE_HEAT|CASE_MD2_FIFTH},
  {0xc5c,1,4,CASE_RANK2|CASE_MD2_FIFTH},{0xc5c,15,6,CASE_RANK2},{0xc5c,5,12,CASE_RANK2},{0xc5c,15,12,CASE_RANK2|CASE_MD2_FIFTH},
  {0xc5c,24,12,0},{0xc5c,27,12,0},
  {0x8e4,12,12,CASE_RANK2|CASE_MD2_FIFTH},{0x8e4,15,12,CASE_RANK2},{0x8e4,12,3,CASE_RANK2},{0x8e4,10,4,CASE_RANK2|CASE_MD2_FIFTH},{0x8e4,13,6,CASE_RANK2},{0x8cc,17,12,CASE_RANK2|CASE_MD2_FIFTH},{0x930,37,12,CASE_RANK2|CASE_MD2_FIFTH},
  {0xe4,5,12,CASE_RANK2|CASE_MIRROR},{0xdc,5,12,CASE_RANK2|CASE_MIRROR},{0xdc,2,4,CASE_RANK2|CASE_MIRROR},
  {0x2e0,2,12,CASE_RANK2|CASE_MIRROR|5},{0x138,13,12,CASE_RANK2|CASE_MIRROR},
  {0x50c,6,12,CASE_RANK2|CASE_MIRROR},{0x50c,19,12,CASE_RANK2|CASE_MIRROR},
  {0x50c,6,12,CASE_RANK2|CASE_MIRROR|6},
  {0x1ac,12,12,CASE_RANK2|CASE_PLACED|CASE_REINFORCEMENT|6},
  {0x19c,15,12,CASE_RANK2|CASE_PLACED|CASE_REINFORCEMENT|6},{0xb8,30,12,CASE_RANK2|CASE_PLACED|CASE_REINFORCEMENT|6},
  {0x2e8,2,12,CASE_RANK2|CASE_PLACED|CASE_REINFORCEMENT|6},
  {0x2e0,2,12,CASE_RANK2|CASE_PLACED|CASE_REINFORCEMENT|6},{0x7c4,2,12,CASE_RANK2|CASE_REINFORCEMENT},
  {0x7c4,3,12,CASE_RANK2|CASE_REINFORCEMENT},{0x7c4,4,12,CASE_RANK2|CASE_REINFORCEMENT},{0x7c4,2,12,CASE_RANK2},
  {0x2e0,2,12,CASE_RANK2|CASE_PLACED|6},{0x19c,12,12,CASE_RANK2|CASE_PLACED|6},
  {0xcc,8,12,CASE_RANK2|CASE_PLACED|6},{0xd4,8,12,CASE_RANK2|CASE_PLACED|6},
  {0x2e8,2,12,CASE_RANK2|CASE_MIRROR|7},{0x2e0,2,12,CASE_RANK2|7},
  {0x2e0,40,12,CASE_RANK2},{0x2e0,41,12,CASE_RANK2},
  {0x2e8,32,12,CASE_RANK2|CASE_MIRROR},{0x2e8,33,12,CASE_RANK2|CASE_MIRROR},
  {0x2e8,48,12,CASE_RANK2|CASE_MIRROR},{0x2e8,48,12,CASE_RANK2|CASE_MIRROR|6},
  {0x50c,14,12,CASE_RANK2|CASE_MIRROR|CASE_DIM},{0x138,6,12,CASE_RANK2|CASE_MIRROR|CASE_DIM},
  {0x6b8,15,12,CASE_RANK2},{0x6b8,15,12,CASE_RANK2|6},
  {0x39c,19,6,CASE_RANK2|CASE_MIRROR},{0x2e0,55,4,CASE_RANK2|CASE_MIRROR},
  {0x2e0,2,12,CASE_RANK2|CASE_MIRROR|6},{0xdc,5,12,CASE_RANK2|6},
  {0x2e0,2,12,CASE_RANK2|CASE_MIRROR},{0x138,5,4,CASE_RANK2|CASE_MIRROR},
  {0x138,53,3,CASE_RANK2},
  {0x138,61,3,CASE_RANK2|CASE_ACTIVATION},{0x98,3,3,CASE_RANK2|CASE_ACTIVATION},
  {0x3a4,15,3,CASE_RANK2},{0x50c,51,3,CASE_RANK2},{0x6b8,74,3,CASE_RANK2},
  {0x50c,57,3,CASE_RANK2|CASE_ACTIVATION},
  {0x69c,95,3,CASE_RANK2|CASE_EXHAUST},{0x6dc,32,3,CASE_RANK2|CASE_EXHAUST},
  {0x2d8,8,3,CASE_RANK2|CASE_EXHAUST},{0x50c,2,3,CASE_RANK2|CASE_EXHAUST},
  {0x19c,14,3,CASE_RANK2|CASE_HEAT},{0x50c,20,3,CASE_RANK2|CASE_HEAT},
  {0x2d0,5,4,CASE_RANK2|CASE_HEAT},{0x2d8,6,3,CASE_RANK2|CASE_HEAT},
  {0x2e0,9,4,CASE_RANK2|CASE_HEAT},{0x2e8,74,4,CASE_RANK2|CASE_HEAT},
  {0xe4,6,3,0},{0xdc,0,4,0},{0xe4,10,6,0},{0xdc,6,4,1}
 };
 run_room(disc,0x105,(r105_contact_case){0x69c,59,4,CASE_PENDING_CRITICAL});
 for(unsigned i=0;i<sizeof(contacts)/sizeof(contacts[0]);i++)run_room(disc,0x105,contacts[i]);
 run_room(disc,0x105,(r105_contact_case){0});
 run_room(disc,0x101,(r105_contact_case){0});
 gh_disc_close(disc);
 puts("PASS authenticated registered EM27 owner retirement, NULL escape authorization, forged/bounds/repeat rejection");
 return 0;
}
