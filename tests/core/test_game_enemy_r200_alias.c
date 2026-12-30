#include "game_player_frame.h"
#include "game_player_attack_hitarea.h"
#include "game_hitarea_internal.h"
#include "game_hitarea_frame.h"
#include "enemy_se_banks.h"
#include "game_enemy_ems.h"
#include "game_enemy_retire.h"
#include "game_enemy_other_move.h"
#include "game_effect_release.h"
#include "game_room_death_dispatch.h"
#include "game_enemy_route_graph.h"
#include "game_enemy_request.h"
#include "game_enemy_row2.h"
#include "game_enemy_move.h"
#include "game_actor_motion_step.h"
#include "game_enemy_turn.h"
#include "game_actor_sequence.h"
#include <math.h>
#include "game_camera_envelope.h"
#include "game_world_light.h"
#include "game_ray_static.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
static uint64_t hash(const uint8_t*p,size_t n){uint64_t h=UINT64_C(14695981039346656037);for(size_t i=0;i<n;i++)h=(h^p[i])*UINT64_C(1099511628211);return h;}
static uint32_t word(const uint8_t *p)
{
 uint32_t result;memcpy(&result,p,4);return result;
}
static void put(uint8_t *p,uint32_t n){memcpy(p,&n,4);}

static gh_actor_motion_status release_weapon_effect(void *context,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *frontier)
{
 unsigned slot;return gh_game_effect_release_00306200(context,actor,kind,mode,frontier,&slot)?
    GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;
}
/* Consume original260B30 inputs on the SAME fully constructed actor, model,
 * room parts, Give objects and collision rows used by the production caller. */
static void verify_alias_attack_area(gh_enemy_actor *enemy,const gh_effect_release_bindings *release)
{
 gh_enemy_entry *entry=&enemy->entry;uint8_t *p=entry->object.view.bytes;
 const uint32_t dependency=word(p+0x564);
 if(dependency!=0x227&&dependency!=0x228)return;
 C(enemy->stage==13&&gh_enemy_entry_model_is_r200(&entry->initialize.model.model));
 gh_actor_model *model=&entry->initialize.model.model;
 C(model->part_count>0x18&&enemy->motion.motion.b.model==model&&
   enemy->motion.motion.b.resource==entry->resource.bytes);
 uint8_t *saved=malloc(entry->object.view.size);C(saved);memcpy(saved,p,entry->object.view.size);
 float node14[3],node18[3];memcpy(node14,model->parts[0x14].alias_f0,12);memcpy(node18,model->parts[0x18].alias_f0,12);
 gh_enemy202_move state={.enemy=enemy,.runtime={entry,&enemy->b,&enemy->nodes,&enemy->hitareas,&enemy->motion.motion,&enemy->timers},.pending_ai_pc=0x21a538};
 const uint8_t *node;gh_collision_pair_shape box;
 C(!gh_hitarea_node_at(&enemy->hitareas.units[4],0,&node,&box));
 gh_game_mt rng=entry->b.init->random;
 /* Public operation must reject missing borrowed providers before any actor,
  * shape, RNG or owner lookup can dereference them. */
 uint64_t actor_before_bindings=hash(p,entry->object.view.size),shape_before_bindings=hash(box.record,GH_COLLISION_RECORD_BYTES);
 gh_boot_work *work=entry->b.work;entry->b.work=NULL;C(gh_enemy_attack_area_00260b30(&state)==GH_ACTOR_MOTION_ARGUMENT);entry->b.work=work;
 gh_room_pools *pools=entry->b.pools;entry->b.pools=NULL;C(gh_enemy_attack_area_00260b30(&state)==GH_ACTOR_MOTION_ARGUMENT);entry->b.pools=pools;
 gh_game_init_state *init=entry->b.init;entry->b.init=NULL;C(gh_enemy_attack_area_00260b30(&state)==GH_ACTOR_MOTION_ARGUMENT);entry->b.init=init;
 gh_hitarea_shape_bindings shapes=enemy->hitareas.b;
 enemy->hitareas.b.math=NULL;C(gh_enemy_attack_area_00260b30(&state)==GH_ACTOR_MOTION_ARGUMENT);enemy->hitareas.b=shapes;
 enemy->hitareas.b.pairs=NULL;C(gh_enemy_attack_area_00260b30(&state)==GH_ACTOR_MOTION_ARGUMENT);enemy->hitareas.b=shapes;
 C(hash(p,entry->object.view.size)==actor_before_bindings&&hash(box.record,GH_COLLISION_RECORD_BYTES)==shape_before_bindings&&!memcmp(&rng,&init->random,sizeof(rng)));
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 const unsigned variants[]={0,1,255};
 for(unsigned mode=0;mode<4;mode++)for(unsigned phase=1;phase<=2;phase++)for(unsigned variant=0;variant<3;variant++){
  C(!fesetround(modes[mode]));
  memcpy(p,saved,entry->object.view.size);put(p+0x2f4,0x00011500u|(variants[variant]<<24));put(p+0x16ec,0);put(p+0x76c,0x3f800000);
  memcpy(p+0x3ac,&(uint16_t){(uint16_t)phase},2);
  for(unsigned params=0x1870;params<=0x1884;params+=0x14){
   put(p+params,1);put(p+params+4,20);put(p+params+8,0x37);put(p+params+12,UINT32_MAX);
   memcpy(p+params+16,&(uint16_t){0},2);
  }
  state.reaction_resource_offset=0x144;
  C(!gh_enemy_attack_area_00260b30(&state));
  C(word(box.record+0x130)==0&&word(box.record+0x134)==0x3fa66666&&word(box.record+0x138)==0);
  C(word(box.record+0x1f0)==0x3f800000&&word(box.record+0x1f4)==0x3f000000&&word(box.record+0x1f8)==0x3f800000);
  C(word(enemy->hitareas.units[4].bytes+0x4c)==20&&
    !memcmp(enemy->hitareas.units[4].bytes+0x46,"\x37\x00",2));
  C(!memcmp(enemy->hitareas.units[4].bytes+0x10,enemy->hitareas.b.math->zero_vector,12));
  C(!memcmp(&rng,&entry->b.init->random,sizeof(rng))&&fegetround()==modes[mode]);
  if(dependency!=0x228)continue;
  state.reaction_resource_offset=0x1fc;
  put(p+0x1870,7);put(p+0x1884,7);
  const float own[]={10,2,20},point14[]={14,7,25},point18[]={12,8,23};
  memcpy(entry->object.view.alias_f0,own,12);
  memcpy(model->parts[0x14].alias_f0,point14,12);memcpy(model->parts[0x18].alias_f0,point18,12);
  put(p+0x100,0);put(p+0x104,0);put(p+0x108,0);
  for(unsigned mirror=0;mirror<2;mirror++){
   p[0x17c3]=(uint8_t)mirror;
   C(!gh_enemy_attack_area_00260b30(&state));
   C(word(box.record+0x130)==0x40000000&&word(box.record+0x134)==0&&word(box.record+0x138)==0x40400000);
   C(word(box.record+0x1f0)==0x3fc00000&&word(box.record+0x1f4)==0x3f800000&&word(box.record+0x1f8)==0x3fc00000);
   C(word(enemy->hitareas.units[4].bytes+0x4c)==20&&fegetround()==modes[mode]);
   put(p+0x104,0x3fc90fdb);C(!gh_enemy_attack_area_00260b30(&state));
   float local[3];memcpy(local,box.record+0x130,12);
   C(fabsf(local[0]+3)<0.00001f&&local[1]==0&&fabsf(local[2]-2)<0.00001f&&fegetround()==modes[mode]);
   put(p+0x104,0);
  }
  /* Invalid node14 must reject the two-node path atomically, while its real
   * original mirror6 path does not borrow node14 at all. */
  uint8_t *correct14=model->parts[0x14].alias_f0;
  model->parts[0x14].alias_f0=model->parts[0x18].alias_f0;p[0x17c3]=0;
  uint64_t before=hash(box.record,GH_COLLISION_RECORD_BYTES),actor_before=hash(p,entry->object.view.size);
  C(gh_enemy_attack_area_00260b30(&state)==GH_ACTOR_MOTION_UNSUPPORTED&&state.frontier==0x260a10);
  C(hash(box.record,GH_COLLISION_RECORD_BYTES)==before&&hash(p,entry->object.view.size)==actor_before&&!memcmp(&rng,&entry->b.init->random,sizeof(rng)));
  p[0x17c3]=1;C(!gh_enemy_attack_area_00260b30(&state));model->parts[0x14].alias_f0=correct14;
  p[0x17c3]=0;
  uint8_t *correct18=model->parts[0x18].bytes;model->parts[0x18].bytes=model->parts[0x14].bytes;
  before=hash(box.record,GH_COLLISION_RECORD_BYTES);
  C(gh_enemy_attack_area_00260b30(&state)==GH_ACTOR_MOTION_UNSUPPORTED&&state.frontier==0x260a10&&hash(box.record,GH_COLLISION_RECORD_BYTES)==before);
  model->parts[0x18].bytes=correct18;C(!gh_enemy_attack_area_00260b30(&state));
  /* A copied model, wrong resource companion, wrong original row or params
   * cannot turn the new shape admission into a generic profile bypass. */
  gh_actor_model *copy=malloc(sizeof(*copy));C(copy);*copy=*model;copy->native_identity=copy;
  enemy->motion.motion.b.model=copy;before=hash(box.record,GH_COLLISION_RECORD_BYTES);
  C(gh_enemy_attack_area_00260b30(&state)==GH_ACTOR_MOTION_UNSUPPORTED&&state.frontier==0x260b30&&hash(box.record,GH_COLLISION_RECORD_BYTES)==before);
  enemy->motion.motion.b.model=model;free(copy);
  const uint8_t *resource=entry->initialize.model.resource;entry->initialize.model.resource=resource+4;
  C(gh_enemy_attack_area_00260b30(&state)==GH_ACTOR_MOTION_UNSUPPORTED&&state.frontier==0x260b30);entry->initialize.model.resource=resource;
  state.reaction_resource_offset=0x22c;
  C(gh_enemy_attack_area_00260b30(&state)==GH_ACTOR_MOTION_UNSUPPORTED&&state.frontier==0x260b30);state.reaction_resource_offset=0x1fc;
  const unsigned params=phase&2u?0x1884:0x1870;put(p+params+4,15);
  C(gh_enemy_attack_area_00260b30(&state)==GH_ACTOR_MOTION_UNSUPPORTED&&state.frontier==0x260b30);put(p+params+4,20);
  put(p+params,6);C(gh_enemy_attack_area_00260b30(&state)==GH_ACTOR_MOTION_UNSUPPORTED&&state.frontier==0x260b30);put(p+params,7);
  C(!gh_enemy_attack_area_00260b30(&state)&&!memcmp(&rng,&entry->b.init->random,sizeof(rng))&&fegetround()==modes[mode]);
 }
 memcpy(p,saved,entry->object.view.size);free(saved);
 memcpy(model->parts[0x14].alias_f0,node14,12);memcpy(model->parts[0x18].alias_f0,node18,12);
 /* Real21F658 uses t1=0, so it must retain the actual oldSEQ and resource
  * through2A84A8 before rebinding the SAME motion/model to its chosen row. */
 gh_actor_motion *motion=&enemy->motion.motion;gh_actor_motion_bindings next=motion->b;
 next.effect=release_weapon_effect;next.context=(void *)release;
 const unsigned row=dependency==0x228?0x1fc:0x6b8;
 const size_t motion_offset=word(entry->resource.bytes+row),sequence_offset=word(entry->resource.bytes+row+8);
 gh_actor_motion_call call={0};
 C(!gh_actor_motion_call_open_parameters_002a8578(&call,motion,&next,motion_offset,sequence_offset,0,10,0,1));
 C(call.current==motion&&call.next.model==model&&call.next.resource==entry->resource.bytes&&call.release_previous);
 gh_actor_motion_status opened=gh_actor_motion_call_step_002a8578(&call);
 if(opened)fprintf(stderr,"alias%04X attackOPEN status%d pc%08X callstage%u motionstage%u detail%u\n",dependency,opened,call.frontier,call.stage,motion->stage,motion->detail);
 C(!opened&&call.complete&&motion->b.model==model&&motion->b.resource==entry->resource.bytes&&motion->sequence_offset==sequence_offset);
 uint64_t opened_actor=hash(p,entry->object.view.size);
 C(!gh_actor_motion_call_step_002a8578(&call)&&hash(p,entry->object.view.size)==opened_actor&&!memcmp(&rng,&entry->b.init->random,sizeof(rng)));
 printf("PASS actual R200 alias%04X Give rows/geometry/RNG and borrowed node/profile ownership\n",dependency);
}
#include "em02_default_6c_fixture.inc"
typedef struct {unsigned sounds,aborts;int block;int16_t program;} take_probe;
static gh_actor_motion_status take_sound(void *ctx,const gh_motion_sound_request *r,uint32_t *h,uint32_t *pc){
 take_probe *x=ctx;x->sounds++;C(r->bank==0&&r->program==x->program&&!r->other_actor);*h=0;
 if(x->block){x->block=0;*pc=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;}return GH_ACTOR_MOTION_OK;
}
static gh_player_frame_status take_abort(void *ctx,const gh_player_frame_bindings *b,uint32_t *pc){
 (void)b;take_probe*x=ctx;x->aborts++;*pc=0x126770;return GH_PLAYER_FRAME_UNSUPPORTED;
}
#include "r200_recovery_voice_fixture.inc"
#include "r200_approach_fixture.inc"
#include "r200_stamp0_idle_square3_fixture.inc"
static void verify_em0c_take(gh_enemy_ems *owner,gh_enemy_ems_live *live,const gh_enemy_actor_bindings *b,const gh_bundle *room,const uint8_t *elf,size_t elfbytes,unsigned profile){
 const unsigned second=profile==1||profile==3, normal=profile>=2;
 const int timed_light=profile==11,typed_light=profile==10;
 gh_enemy_actor *enemy=live->enemy202;gh_game_init_state *init=b->entry.init;uint8_t*p=live->actor->view.bytes;
 C(gh_enemy_ems_r200_take_model(owner,&live->actor->view)==live->model);
 gh_title_player_view copied=live->actor->view;C(!gh_enemy_ems_r200_take_model(owner,&copied));
 /* The original constructor leaves the pending voice handle (+1620)
  * and other later Init fields alone. Supply initialized player storage. */
 gh_game_title_player player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 put(raw+0x548,0x00640064);put(raw+0x5a8,0x3f800000);put(raw+0x54c,0);put(raw+0x15d0,0);
 gh_hitarea_object take;uint32_t pc=0;int present,index;C(!gh_hitarea_object_create_001fe218(init,&player.view,0,&take,&present,&pc)&&present);
 float take_matrix[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
 uint32_t offset[3]={0};C(!gh_hitarea_add_sphere_001fdaf0(&take,&b->shapes,(const uint8_t*)take_matrix,offset,0x41200000,&index,&pc));
 C(!gh_hitarea_object_set_active_001fd668(&take,1,&pc));
 C(!gh_actor_model_update_hierarchy_00149eb8(live->model,GH_STATIC_BINARY32_REFERENCE));
 put(p+0x2f4,0x00011500);put(p+0x76c,normal?0x3f99999a:0x3ff00000);memcpy(p+0x3ac,&(uint16_t){1},2);
 if(normal){
  /* Recorded R200 stamp0/EM1A and stamp1/EM02 caller arguments. The
   * existing producer constructs Give geometry, applies 1.2x and publishes. */
  if(profile<5){const unsigned stamp=profile==2?0u:1u;
   C(enemy->entry.request.entry_number==stamp&&
     enemy->entry.request.dependency_kind==(stamp?0x202u:0x21au));}
  put(p+0x1870,second?2:0);put(p+0x1874,second?60:timed_light?15:20);
  put(p+0x1878,second?0x3e:timed_light?0x3d:0x37);put(p+0x187c,typed_light?0:UINT32_MAX);
  memcpy(p+0x1880,&(uint16_t){typed_light?0xf0:0},2);
 }else C(!gh_enemy_em0c_attack_parameters_0021fa24(&enemy->entry,second?2:0));
 gh_enemy202_move move={.enemy=enemy,.runtime={&enemy->entry,&enemy->b,&enemy->nodes,&enemy->hitareas,&enemy->motion.motion,&enemy->timers},.pending_ai_pc=0x21a538};C(!gh_enemy_attack_area_00260b30(&move));
 const unsigned power=word(enemy->hitareas.units[4].bytes+0x4c),damage=second?power-power/4:power;
 fprintf(stderr,"TAKE_FIXTURE second%u emitted%u params%u scale%08X flags%u\n",second,word(enemy->hitareas.units[4].bytes+0x4c),word(p+0x1874),word(p+0x76c),word(p+0x3ac));
 C(power==(normal?(second?72u:timed_light?18u:24u):(second?37u:18u)));
 /* Isolated caller fixture: the borrowed stack matrix remains alive until
  * Take shapes are cleared. Match both collider and actor query origins. */
 {const uint8_t *node,*matrix;gh_collision_pair_shape give;
  C(!gh_hitarea_node_at(&enemy->hitareas.units[4],0,&node,&give)&&
    !gh_collision_pair_shape_source_matrix(&give,&matrix));
  memcpy(take_matrix+12,matrix+48,12);
  memcpy(player.view.alias_f0,live->actor->view.alias_f0,16);
 }
 C(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc));
 {const uint8_t *node;gh_collision_pair_shape give,take_shape,hit;uint32_t distance;int matched=0;
  C(!gh_hitarea_node_at(&enemy->hitareas.units[4],0,&node,&give)&&
    !gh_hitarea_node_at(&take,0,&node,&take_shape));
  for(unsigned i=0;i<word(give.record+0xd8);i++){
   C(!gh_collision_pair_shape_hit_at(&give,i,&hit,&distance));
   if(hit.index==take_shape.index&&hit.serial==take_shape.serial)matched=1;
  }
  C(matched);
 }
 uint32_t pauses[2];C(!gh_hitarea_pause_words_from_elf(elf,elfbytes,pauses));
 gh_hitarea_frame ledger={0};gh_hitarea_frame_bindings lb={.tables=b->actors,.boot_elf=elf,.boot_elf_size=elfbytes,.current_player=&player.view,.player_pause_words=pauses};
 C(!gh_hitarea_frame_resume_bound_001fdfd8(init,b->entry.work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&pc));
 const gh_title_player_view *source=NULL;C(!gh_hitarea_object_last_hit_actor(&take,&source)&&source==&live->actor->view&&word(take.bytes+0x4c)==power);
 C(word(take.bytes+0x40)==((second&&!normal)||typed_light?0u:UINT32_MAX)&&
   (take.bytes[0x44]|(unsigned)take.bytes[0x45]<<8)==((second&&!normal)||typed_light?0xf0u:0u)&&
   (take.bytes[0x46]|(unsigned)take.bytes[0x47]<<8)==(second?0x3eu:normal&&!timed_light?0x37u:0x3du));
 /* The contact owns its published packet after the source returns to idle
  * and replaces attack parameters. This is the qa6709 ownership gap. */
 uint8_t producer_before[0x28];memcpy(producer_before,p+0x1870,sizeof(producer_before));
 const uint32_t source_state=word(p+0x2f4),source_timer=word(p+0x5f4);
 if(profile>=5){put(p+0x2f4,0);put(p+0x5f4,9);memset(p+0x1870,0,sizeof(producer_before));}
 gh_scene_at_manager at={0};C(!gh_scene_at_initialize_units_002c0f90(&at,room,b->entry.room_heap,0x200,1));
 take_probe probe={.block=1,.program=(second&&!normal)||typed_light?0xf0:0x6e};gh_player_frame_bindings pb={.player=&player,.work=b->entry.work,.init=init,.save=b->entry.save,.elf=elf,.elf_bytes=elfbytes,.scene_at=&at,.take_object=&take,.take_binding_known=1,.enemies=owner,.model=live->model,.damage_sound=take_sound,.damage_sound_context=&probe,.damage_abort=take_abort,.damage_context=&probe};
 /* Isolated 109928 caller fixture: prior player frame stages are out of scope.
  * Sound callback observes original caller request; DSP already has its own target. */
 gh_game_player_frame frame={.b=pb,.bound=1,.stage=10};
 /* Test-constructed host lifecycle boundary, not gameplay retirement:
  * remove manager publication while retaining the exact physical storage.
  * Authentication must fail before HP/sound, then resume after restoration. */
 int boundary_slot=enemy->entry.slot;
 gh_game_title_player *published_actor=init->enemy_actors[boundary_slot];
 uint8_t published_byte=init->enemies[boundary_slot*20+16];
 int published_entry=enemy->entry.published;
 uint32_t boundary_hp=word(raw+0x548),boundary_heat=word(init->heat+4);
 init->enemy_actors[boundary_slot]=NULL;init->enemies[boundary_slot*20+16]=0;enemy->entry.published=0;
 C(!gh_enemy_ems_r200_take_model(owner,&live->actor->view));
 for(unsigned retry=0;retry<2;retry++){
  C(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&
    frame.frontier==0x12c0f8&&frame.frontier_line>0&&frame.damage_stage==4&&frame.pending_damage==(int32_t)damage&&
    word(raw+0x548)==boundary_hp&&word(init->heat+4)==boundary_heat&&!probe.sounds&&!probe.aborts);
 }
 init->enemy_actors[boundary_slot]=published_actor;init->enemies[boundary_slot*20+16]=published_byte;enemy->entry.published=published_entry;
 C(gh_enemy_ems_r200_take_model(owner,&live->actor->view)==live->model);
 if(second||normal){
  /* Reject cue/bank mismatches for both recorded default and typed override sources. */
  for(unsigned wrong=0;wrong<2;wrong++){
   if(wrong)put(take.bytes+0x40,normal&&!typed_light?0:1);else memcpy(take.bytes+0x44,&(uint16_t){normal&&!typed_light?1:0xf1},2);
   for(unsigned retry=0;retry<2;retry++)C(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&
      frame.frontier==0x12c0f8&&frame.damage_stage==4&&word(raw+0x548)==boundary_hp&&
      word(init->heat+4)==boundary_heat&&!probe.sounds&&!probe.aborts);
   put(take.bytes+0x40,normal&&!typed_light?UINT32_MAX:0);memcpy(take.bytes+0x44,&(uint16_t){normal&&!typed_light?0:0xf0},2);
  }
 }
 if(normal){
  /* Already at the committed Take stage: reject a mismatched retained split
   * twice without HP, heat or sound, then restore the real division result. */
  put(raw+0x160c,(second?power/4:0)+1);
  for(unsigned retry=0;retry<2;retry++)C(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&
    frame.frontier==0x12c0f8&&frame.damage_stage==4&&word(raw+0x548)==boundary_hp&&
    word(init->heat+4)==boundary_heat&&!probe.sounds&&!probe.aborts);
  put(raw+0x160c,second?power/4:0);
 }
 if(profile>=5){
  const size_t extent=enemy->entry.resource.file_extent;
  --enemy->entry.resource.file_extent;
  for(unsigned retry=0;retry<2;++retry)C(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&
    frame.frontier==0x12c0f8&&frame.damage_stage==4&&word(raw+0x548)==boundary_hp&&
    word(init->heat+4)==boundary_heat&&!probe.sounds&&!probe.aborts);
  enemy->entry.resource.file_extent=extent;
  const unsigned kind=take.bytes[0x46]|(unsigned)take.bytes[0x47]<<8;
  for(unsigned bad=0;bad<3;++bad){
   const uint32_t flags=word(take.bytes+0x60),retained=word(raw+0x160c);
   if(!bad)put(take.bytes+0x60,0);
   if(bad==1)memcpy(take.bytes+0x46,&(uint16_t){0x55},2);
   if(bad==2)put(raw+0x160c,1);
   for(unsigned retry=0;retry<2;++retry)C(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&
    frame.frontier==0x12c0f8&&frame.damage_stage==4&&word(raw+0x548)==boundary_hp&&
    word(init->heat+4)==boundary_heat&&!probe.sounds&&!probe.aborts);
   put(take.bytes+0x60,flags);memcpy(take.bytes+0x46,&(uint16_t){(uint16_t)kind},2);put(raw+0x160c,retained);
  }
 }
 C(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x2cba48&&frame.damage_stage==6&&frame.pending_damage==(int32_t)damage);
 uint32_t hp=word(raw+0x548),heat=word(init->heat+4);C((hp>>16)<100&&probe.sounds==1&&word(raw+0x160c)==(second?power/4:0));
 /* Fixed initialized-save fixture: existing damage_hp applies its normal
  * low-rank 0.6 * 0.75 factor to committed 18/28/24/54, independently
  * yielding deductions 8/13/11/24 (not the unscaled Take power). */
 const unsigned expected_hp[]={92,87,89,76,89,89,89,89,89,89,89,92,89,89,89};
 C(profile<sizeof(expected_hp)/sizeof(expected_hp[0])&&(hp>>16)==expected_hp[profile]);
 /* A source can stop being published after HP. Retrying sound keeps HP/score. */
 int slot=enemy->entry.slot;uint8_t old=init->enemies[slot*20+16];init->enemies[slot*20+16]=0;
 if(!profile){
  put(raw+0x1620,1);
  for(unsigned retry=0;retry<2;retry++){
   C(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&
     frame.frontier==0x2cbba0&&frame.damage_stage==8&&word(raw+0x548)==hp&&
     word(init->heat+4)==heat&&probe.sounds==2&&!probe.aborts);
  }
  put(raw+0x1620,0);
 }
 C(gh_game_player_frame_00108ab0(&frame,&pb)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x126770&&frame.damage_stage==11&&word(raw+0x548)==hp&&word(init->heat+4)==heat&&probe.sounds==2&&probe.aborts==1);
 init->enemies[slot*20+16]=old;
 C(!gh_hitarea_object_clear_shapes_001fd580(&take,&present,&pc)&&!gh_hitarea_object_release_empty_001fe278(&take,&pc));
 C(!gh_hitarea_forget_actor_native(init,&player.view));C(!gh_scene_at_units_release(&at));
 if(profile>=5){put(p+0x2f4,source_state);put(p+0x5f4,source_timer);memcpy(p+0x1870,producer_before,sizeof(producer_before));}
 printf("TAKE_RESULT profile%u stamp%u dependency%u power%u pending%u residual%u hp%u sounds%u\n",
   profile,enemy->entry.request.entry_number,enemy->entry.request.dependency_kind,power,damage,
   word(raw+0x160c),hp>>16,probe.sounds);
 printf("PASS genuine R200 Give%X/%u collision ledger, typed bank/cue/source negatives, HP commit and sound-failure retry after publication loss; callback seam only\n",second?0x3e:normal?0x37:0x3d,power);
}
/* Capture the real SEQ cue at the consumer boundary. Zero is the
 * original no-free-voice result, so the test never opens an audio device. */
static gh_actor_motion_status capture_turn_cue(void *context, const gh_motion_sound_request *request,
                                               uint32_t *handle, uint32_t *pc)
{
  gh_sequence_sound_proof cue;
  C(request->sequence_owner == context && gh_actor_motion_sequence_sound_proof(request, &cue));
  *handle = *pc = 0;
  return GH_ACTOR_MOTION_OK;
}

/* Continue a genuinely opened214298 call to its actual final sample.
 * Each refusal reuses the same call receipt; no ended flag is fabricated. */
static void verify_ordinary_turn_end(gh_enemy_ems_live *live, gh_enemy202_move *issued,
                                     const gh_title_player_view *player, const uint8_t *elf,
                                     size_t elfBytes)
{
  gh_enemy_actor *enemy = live->enemy202;
  gh_actor_motion *motion = &enemy->motion.motion;
  uint8_t *p = live->actor->view.bytes;
  const size_t n = live->actor->view.size;
  const gh_actor_model model = *live->model;
  uint8_t *early = malloc(n), *ended_actor = malloc(n), *parts = malloc(model.part_count * 0x220u);
  C(early && ended_actor && parts && model.part_count);
  for (unsigned i = 0; i < model.part_count; ++i)
    memcpy(parts + i * 0x220u, model.parts[i].bytes, 0x220);
  memcpy(early, p, n);
  const gh_actor_motion early_motion = *motion;
  const gh_game_mt mt = enemy->entry.b.init->random;
  C(issued->substate67_motion.complete && issued->substate67_motion.release_previous &&
    !gh_actor_motion_ended_sample(motion) &&
    gh_enemy_bound_turn_row(&motion->b, motion->motion.offset, motion->sequence_offset));
  motion->b.sound = capture_turn_cue;
  motion->b.sound_context = motion;
  int ended = 0;
  uint32_t pc = 0;
  for (unsigned tick = 0; !ended && tick < motion->motion.frames + 3u; ++tick)
    C(!gh_actor_motion_step_00157c18(motion, *enemy->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &ended,
                                     &pc));
  C(ended && gh_actor_motion_ended_sample(motion) && !motion->step_stage && !motion->sequence_stage &&
    !motion->sequence_pending && !memcmp(&mt, &enemy->entry.b.init->random, sizeof(mt)));
  motion->b.sound = early_motion.b.sound;
  motion->b.sound_context = early_motion.b.sound_context;
  memcpy(ended_actor, p, n);
  const gh_actor_motion final_motion = *motion;
  const int slot = enemy->entry.slot;
  gh_game_title_player *published = enemy->entry.b.init->enemy_actors[slot];
  for (unsigned fault = 0; fault < 8; ++fault) {
    memcpy(p, fault == 3 ? early : ended_actor, n);
    *motion = fault == 3 ? early_motion : final_motion;
    enemy->entry.b.init->random = mt;
    enemy->entry.b.init->enemy_actors[slot] = published;
    /* Force the original270668 escape branch, avoiding unrelated hazard,
   * pathfinding or further attack decisions after admission. */
    put(p + 0x16c0, 0x3f800000);
    put(p + 0x1734, 0);
    gh_enemy202_move resumed = *issued;
    resumed.stage = 10;
    resumed.pending_ai_pc = 0x214298;
    resumed.substate67_stage = 60;
    resumed.frontier = 0;
    resumed.substate67_motion = (gh_actor_motion_call){0};
    if (fault == 1)
      motion->motion.offset ^= 4u;
    if (fault == 2)
      motion->sequence_offset ^= 4u;
    if (fault == 4)
      motion->sequence_pending = 1;
    if (fault == 5)
      motion->original_call.blend_frames = 6;
    if (fault == 6)
      enemy->entry.b.init->enemy_actors[slot] = NULL;
    if (fault == 7)
      motion->original_call.release_previous = 0;
    const uint64_t actor_hash = hash(p, n);
    const gh_actor_motion before = *motion;
    const gh_actor_motion_status status = gh_enemy202_move_00208be0(&resumed, enemy, player, elf, elfBytes);
    if (fault) {
      C(status == GH_ACTOR_MOTION_UNSUPPORTED && resumed.frontier == 0x2705d8 &&
        resumed.substate67_stage == 60 && hash(p, n) == actor_hash &&
        !memcmp(&before, motion, sizeof(before)));
    } else {
      C(resumed.substate67_stage != 60 && resumed.frontier != 0x2705d8 && p[0x2f5] == 0x13);
    }
    C(!memcmp(&mt, &enemy->entry.b.init->random, sizeof(mt)));
  }
  enemy->entry.b.init->enemy_actors[slot] = published;
  enemy->entry.b.init->random = mt;
  memcpy(p, early, n);
  *motion = early_motion;
  *live->model = model;
  for (unsigned i = 0; i < model.part_count; ++i)
    memcpy(model.parts[i].bytes, parts + i * 0x220u, 0x220);
  free(early);
  free(ended_actor);
  free(parts);
  puts(
      "PASS genuine214298 turn end to2705D8, original-table row/SEQ, early/pending sample, invocation and registry refusals without MT changes");
}

/* Both original435940/435B40 directions belong to the same live20C
 * C1 capability. Opening a call validates parameters before any release. */
static void verify_turn_bind_parameters(gh_enemy_ems_live *live)
{
  gh_enemy_actor *enemy = live->enemy202;
  gh_actor_motion *motion = &enemy->motion.motion;
  gh_actor_model *model = live->model;
  uint8_t *p = live->actor->view.bytes;
  const uint8_t *r = enemy->entry.resource.bytes;
  const gh_actor_motion saved = *motion;
  const gh_game_mt mt = enemy->entry.b.init->random;
  const uint32_t state = word(p + 0x2f4);
  const uint8_t mirror = p[0x17c3];
  C(word(p + 0x564) == 0x20c && model->part_count > 1 && word(r + 0x85c) != word(r + 0x864) &&
    word(r + 0x860) != word(r + 0x868));
  for (unsigned side = 0; side < 2; ++side)
    for (unsigned reflected = 0; reflected < 2; ++reflected) {
      const size_t row = side ? 0x864 : 0x85c, other = side ? 0x85c : 0x864;
      put(p + 0x2f4, 0x800);
      p[0x17c3] = (uint8_t)reflected;
      const size_t mot = word(r + row), seq = word(r + row + 4);
      const unsigned flags = 2u * reflected;
      for (unsigned fault = 0; fault < 9; ++fault) {
        *motion = saved;
        gh_actor_part part = model->parts[1];
        size_t chosen_motion = mot, chosen_sequence = seq;
        uint32_t start = 0, blend = 5;
        unsigned chosen_flags = flags;
        if (fault == 1)
          chosen_sequence = word(r + other + 4);
        if (fault == 2)
          chosen_motion = word(r + other);
        if (fault == 3)
          blend = 10;
        if (fault == 4)
          chosen_flags ^= 2u;
        if (fault == 5)
          start = 0x3f800000u;
        if (fault == 6)
          model->parts[1].alias_d0 = NULL;
        if (fault == 7) {
          model->parts[1].mirror_is_self = 0;
          model->parts[1].mirror = 255;
        }
        if (fault == 8)
          chosen_flags |= 0x40u;
        const int supported = gh_actor_motion_parameters_supported(
            &motion->b, chosen_motion, chosen_sequence, start, blend, (uint16_t)chosen_flags);
        C(fault ? !supported : supported);
        gh_actor_motion_call call = {0};
        const gh_actor_motion_status result = gh_actor_motion_call_open_parameters_002a8578(
            &call, motion, &motion->b, chosen_motion, chosen_sequence, start, blend, (uint16_t)chosen_flags,
            1);
        if (fault)
          C(result && call.frontier == 0x157568 && !call.active && !call.complete &&
            !memcmp(motion, &saved, sizeof(saved)));
        else
          C(!result && call.active && !call.complete && call.release_previous &&
            call.motion_offset == mot && call.candidate_offset == seq && call.blend_frames == 5 &&
            call.flags == flags);
        model->parts[1] = part;
        C(!memcmp(&mt, &enemy->entry.b.init->random, sizeof(mt)));
      }
    }
  *motion = saved;
  put(p + 0x2f4, state);
  p[0x17c3] = mirror;
  puts(
      "PASS actual20C phase0 turn85C/864 both mirrors, crossed rows, blend/start/flags and part-link C1 refusals before release or MT");
}

static gh_actor_motion_status pause_turn_release(void *ctx, const gh_title_player_view *actor, int32_t kind,
                                                 uint32_t mode, uint32_t *pc)
{
  unsigned *calls = ctx;
  C(actor && actor->bytes);
  if (kind == 321) {
    C(mode == 2);
    if (!(*calls)++) {
      *pc = 0x306200;
      return GH_ACTOR_MOTION_UNSUPPORTED;
    }
  }
  *pc = 0;
  return GH_ACTOR_MOTION_OK;
}

static void verify_registered_turn(gh_enemy_ems_live *live,const gh_bundle *room,const uint8_t *elf,size_t elfBytes,int sidestep)
{
 gh_enemy_actor *enemy=live->enemy202;
 uint8_t *a=live->actor->view.bytes;
 C(enemy&&word(a+0x564)==0x20c&&gh_enemy_entry_model_is_registered(live->model));
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;
 C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(player.alias_f0,live->actor->view.alias_f0,12);
 const uint32_t entry_pc=sidestep?0x2147d0u:0x214298u;
 const unsigned row_base=sidestep?0x1ed0u:0x85cu;
 put(a+0x2f4,sidestep?0x01000900u:0x0800u);a[0x17c3]=0;
 float target[3];memcpy(target,live->actor->view.alias_f0,12);target[0]+=1;target[2]+=1;memcpy(a+0x16a0,target,12);
 if(!sidestep)verify_turn_bind_parameters(live);
 /* A rejected first bind must not publish the computed turn scale. */
 const uint32_t initial_turn_scale=word(a+0x600);
 gh_enemy202_move move={.stage=10,.pending_ai_pc=entry_pc};
 gh_actor_motion before=enemy->motion.motion;
 gh_game_mt mt=enemy->entry.b.init->random;
 int slot=enemy->entry.slot;
 gh_game_title_player *published=enemy->entry.b.init->enemy_actors[slot];
 enemy->entry.b.init->enemy_actors[slot]=NULL;
 for(unsigned retry=0;retry<2;retry++){
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes)==GH_ACTOR_MOTION_UNSUPPORTED);
  C(move.frontier==entry_pc&&!move.substate67_motion.active&&!a[0x2f6]);
  C(sidestep||word(a+0x600)==initial_turn_scale);
  C(!memcmp(&before,&enemy->motion.motion,sizeof(before))&&!memcmp(&mt,&enemy->entry.b.init->random,sizeof(mt)));
 }
 enemy->entry.b.init->enemy_actors[slot]=published;
 C(gh_enemy_entry_model_is_registered(live->model));
 size_t extent=enemy->entry.resource.file_extent;
 enemy->entry.resource.file_extent=row_base;
 for(unsigned retry=0;retry<2;retry++){
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes)==GH_ACTOR_MOTION_BOUNDS);
  C(move.frontier==(sidestep?0x214bd8u:0x2146a8u)&&!move.substate67_motion.active&&!a[0x2f6]);
  C(sidestep||word(a+0x600)==initial_turn_scale);
  C(!memcmp(&before,&enemy->motion.motion,sizeof(before))&&!memcmp(&mt,&enemy->entry.b.init->random,sizeof(mt)));
 }
 enemy->entry.resource.file_extent=extent;
 if(sidestep){
  /* The public entry rejects an unpublished object before changing the call. */
  enemy->entry.published=0;
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes)==GH_ACTOR_MOTION_ARGUMENT);
  C(move.frontier==0x214bd8u&&!move.substate67_motion.active);
  enemy->entry.published=1;
  /* Removing the published slot exercises the motion's own bind guard. */
  enemy->entry.b.init->enemy_actors[slot]=NULL;
  C(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes)==GH_ACTOR_MOTION_UNSUPPORTED);
  C(move.frontier==entry_pc&&!move.substate67_motion.active&&!a[0x2f6]);
  C(!memcmp(&before,&enemy->motion.motion,sizeof(before))&&!memcmp(&mt,&enemy->entry.b.init->random,sizeof(mt)));
  enemy->entry.b.init->enemy_actors[slot]=published;
 }
 unsigned releases = 0;
 size_t pending = 0;
 if (!sidestep) {
   /* Suspend while releasing the previous effect. The pending row must
    * survive a moving target but reject a changed actor or selected side. */
   enemy->motion.motion.b.effect = pause_turn_release;
   enemy->motion.motion.b.context = &releases;
   memcpy(a + 0x570, &(uint16_t){321}, 2);
   put(a + 0x574, 2);
   C(gh_enemy202_move_00208be0(&move, enemy, &player, elf, elfBytes) == GH_ACTOR_MOTION_UNSUPPORTED);
   C(releases == 1 && move.frontier == 0x306200 && move.substate67_motion.active &&
     !move.substate67_motion.complete && !a[0x2f6]);
   pending = move.substate67_motion.motion_offset;
   const uint32_t scale = word(a + 0x600);
   for (unsigned bad = 0; bad < 3; ++bad) {
     if (!bad)
       a[0x2f7] ^= 1;
     if (bad == 1)
       ++enemy->entry.resource.source.generation;
     if (bad == 2)
       ++move.substate67_motion.candidate_offset;
     C(gh_enemy202_move_00208be0(&move, enemy, &player, elf, elfBytes) == GH_ACTOR_MOTION_UNSUPPORTED);
     C(move.frontier == 0x214298 && releases == 1 && word(a + 0x600) == scale && !a[0x2f6] &&
       !memcmp(&mt, &enemy->entry.b.init->random, sizeof(mt)));
     if (!bad)
       a[0x2f7] ^= 1;
     if (bad == 1)
       --enemy->entry.resource.source.generation;
     if (bad == 2)
       --move.substate67_motion.candidate_offset;
   }
   target[0] -= 2;
   memcpy(a + 0x16a0, target, 12);
 }
 gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player,elf,elfBytes);
 if (!sidestep) {
   C(releases == 2 && move.substate67_motion.motion_offset == pending &&
     pending == enemy->motion.motion.motion.offset);
   enemy->motion.motion.b.effect = before.b.effect;
   enemy->motion.motion.b.context = before.b.context;
   target[0] += 2;
   memcpy(a + 0x16a0, target, 12);
 }
 C(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2c2490);
 C(move.substate67_motion.complete&&move.substate67_motion.release_previous&&a[0x2f6]==1);
 size_t row=sidestep?row_base+8:row_base;
 if(!sidestep&&move.substate67_motion.motion_offset==word(enemy->entry.resource.bytes+row_base+8))row+=8;
 C(move.substate67_motion.blend_frames==(sidestep?10u:5u));
 C(move.substate67_motion.motion_offset==word(enemy->entry.resource.bytes+row));
 C(move.substate67_motion.candidate_offset==word(enemy->entry.resource.bytes+row+4));
 C(move.substate67_motion.current==&enemy->motion.motion&&enemy->motion.motion.b.model==live->model);
 gh_actor_motion after=enemy->motion.motion;mt=enemy->entry.b.init->random;
 C(!gh_actor_motion_call_step_002a8578(&move.substate67_motion));
 C(!memcmp(&after,&enemy->motion.motion,sizeof(after))&&!memcmp(&mt,&enemy->entry.b.init->random,sizeof(mt)));
 if(!sidestep)verify_ordinary_turn_end(live,&move,&player,elf,elfBytes);
 /* Retry the original turn with a linked cylinder on the live position.
  * A missing transform must leave the original bind and MT intact. */
 gh_scene_at_manager at = {0};
 C(!gh_scene_at_initialize_units_002c0f90(&at, room, enemy->entry.b.room_heap, 0x200, 1));
 C(!gh_enemy202_move_bind_scene_jump(&move, &at, room));
 gh_at_native_unit unit;
 C(!gh_scene_at_first_unit_002c30c0(&at, &unit) && unit.bytes && unit.size == 0x9c);
 uint8_t *u = unit.bytes;
 float origin[3];
 memcpy(origin, live->actor->view.alias_f0, 12);
 memset(u + 4, 0, 0x30);
 u[5] = 2;
 const float shape[] = {origin[1] - 1, 2, 1, origin[0], origin[2]};
 memcpy(u + 8, shape, sizeof(shape));
 u[0x34] = 1;
 u[0x35] = 11;
 const float destination[] = {2, 3, 4};
 memcpy(u + 0x5c, destination, sizeof(destination));
 put(u + 0x48, 1);
 const uint32_t timer = word(a + 0x1734);
 uint8_t old[12];
 memcpy(old, a + 0x6c0, 12);
 for (unsigned retry = 0; retry < 2; ++retry) {
   C(gh_enemy202_move_00208be0(&move, enemy, &player, elf, elfBytes) == GH_ACTOR_MOTION_UNSUPPORTED);
   C(move.frontier == 0x2c1d68 && word(a + 0x1734) == timer && !memcmp(old, a + 0x6c0, 12));
   C(!memcmp(&after, &enemy->motion.motion, sizeof(after)) &&
     !memcmp(&mt, &enemy->entry.b.init->random, sizeof(mt)));
 }
 put(u + 0x48, 0);
 status = gh_enemy202_move_00208be0(&move, enemy, &player, elf, elfBytes);
 C(word(a + 0x1734) == 0x43960000u && !memcmp(a + 0x6c0, destination, sizeof(destination)));
 C(!memcmp(&mt, &enemy->entry.b.init->random, sizeof(mt)));
 C(!gh_scene_at_units_release(&at));
 printf("PASS registered EM0C %s, motion row %zX, retry and previous sequence release; status %d frontier %08X\n",
        sidestep?"sidestep":"turn",row,(int)status,(unsigned)move.frontier);
}

int main(int argc,char**argv){C(argc==2);gh_disc*disc;C(!gh_disc_open(argv[1],&disc));size_t roomBytes,emBytes,coreBytes;uint8_t*roomData=load(disc,"st2/r200.dat",&roomBytes),*emData=load(disc,"em/em01.dat",&emBytes),*coreData=load(disc,"etc/core_usa.bin",&coreBytes);size_t elfBytes=(size_t)gh_disc_boot_elf_size(disc);uint8_t*elf=malloc(elfBytes);C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elfBytes));uint64_t roomHash=hash(roomData,roomBytes),emHash=hash(emData,emBytes),coreHash=hash(coreData,coreBytes);gh_bundle roomBundle,coreBundle;C(!gh_bundle_open(roomData,roomBytes,&roomBundle)&&!gh_bundle_open(coreData,coreBytes,&coreBundle));gh_bundle_entry idd,ems;C(!gh_id_find_language_data(&coreBundle,&idd)&&!gh_bundle_find(&roomBundle,"EMS",0,&ems));
 gh_heap*heap;C(!gh_heap_create(64*1024*1024,&heap));gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,&roomBundle,heap));gh_game_init_state*init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);uint32_t frontier;C(!gh_hitarea_objects_construct_001fde00(init,&frontier));gh_boot_work work={0};work.room=0x200;work.phase569=2;uint32_t seDisabled=0x20000000;memcpy((uint8_t*)&work+0x5e4,&seDisabled,4);uint8_t saveBytes[GH_CORE_SAVE_BYTES];gh_core_save_view save={saveBytes,sizeof(saveBytes)};C(!gh_core_save_system_init(save));uint8_t state=0;float rate=1;C(!gh_game_init_002a5b18(init,&work,&state,&rate,save));rate=1;
 gh_id_state*ids=calloc(1,sizeof(*ids));C(ids&&!gh_id_system_init_002acc70(ids,&idd));gh_id_runtime*runtime;C(!gh_id_runtime_create(ids,1,&runtime)&&!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST));gh_game_cockpit*cockpit;C(!gh_game_cockpit_create(runtime,ids,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save));
 gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,elfBytes)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elfBytes));gh_camera_envelope camera={0};C(!gh_game_camera_envelope_from_elf(&camera,elf,elfBytes,&frontier));gh_enemy_node_names names={0};C(!gh_enemy_node_names_from_elf(&names,elf,elfBytes));
 gh_game_world_light light={0};C(!gh_game_world_light_construct_002d6d80(&light)&&!gh_game_world_light_initialize_with_heap_002d6f40(&light,&roomBundle,heap));
 gh_collision_scroll_mutation scroll={0};
 gh_game_scene_tables actors={0};C(!gh_scene_actors_0012e670(&actors,&roomBundle));gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 gh_stage_slots globalSlots={0},roomSlots={0};gh_game_objects *global,*objects;C(!gh_game_objects_create(&globalSlots,0,&global)&&!gh_game_objects_create(&roomSlots,1,&objects)&&!gh_stage_slots_reset(&globalSlots,heap)&&!gh_stage_slots_reset(&roomSlots,heap));int added;C(!gh_game_objects_add_pinned_001fece0(objects,0x201,emData,emBytes,&added)&&added&&!gh_game_objects_set_file_extent(objects,0x201,emData,emBytes));
 gh_game_prepare prepare={0};uint8_t gameState=0;C(!gh_game_prepare_002a5d40(&prepare,save,0x200,&gameState));gh_room_state room;C(!gh_room_state_select_002bebc8(&prepare,0x200,0,&room));gh_em_scene_placements em={0};int loaded;C(!gh_em_scene_load_native_00294b98(&em,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
 /* Derive both groups and their neighbours from the retail EMS. Only
  * clear the SetEm defer bit in a copy. Never rewrite the actor stamp. */
 {
   const unsigned carriers[] = {0, 11, 16, 17, 21};
   unsigned found = 0;
   C(room.size >= 12 && room.active[8] <= 64 && room.size >= 12u + 24u * room.active[8]);
   for (unsigned i = 0; i < room.active[8]; ++i) {
     uint8_t page[36];
     memcpy(page, room.active, 12);
     memcpy(page + 12, room.active + 12 + 24 * i, 24);
     page[8] = 1;
     put(page + 20, word(page + 20) & 0x7fffffffu);
     gh_room_state one = room;
     one.active = page;
     one.size = sizeof(page);
     gh_enemy_request r;
     int spawn;
     int16_t saved;
     C(!gh_enemy_request_from_room_00294ca0(&one, 0, GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE, &r, &spawn,
                                            &saved, &frontier));
     if (!spawn)
       continue;
     int expected = 0;
     for (unsigned j = 0; j < sizeof(carriers) / sizeof(carriers[0]); ++j)
       if (r.entry_number == carriers[j]) {
         expected = 1;
         found |= 1u << j;
       }
     C(gh_enemy201_is_r200_key_carrier(&r, 0x200, r.entry_number) == expected);
     C(!gh_enemy201_is_r200_key_carrier(&r, 0x201, r.entry_number));
     C(!gh_enemy201_is_r200_key_carrier(&r, 0x200, r.entry_number ^ 1u));
     r.dependency_flags ^= 1;
     C(!gh_enemy201_is_r200_key_carrier(&r, 0x200, r.entry_number));
   }
   C(found == 31);
 }
 uint8_t scenario=0,serial=255;gh_enemy_actor_bindings b={.entry={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,.work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=light.scalar+4,.save=save,.scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE},.cockpit=cockpit,.ik=&ik,.actors=&actors,.atan_coeff=camera.atan_coeff,.canonical_rate=&rate,.solids=&solids,.default_heap=heap,.node_names=&names,.shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE},.numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,.weapon_scroll=&scroll};
 b.entry.boot_elf=elf;b.entry.boot_elf_bytes=elfBytes;
 size_t weapon_bytes;uint8_t *weapon_data=load(disc,"om/om68.dat",&weapon_bytes);
 C(!gh_game_objects_add_pinned_001fece0(objects,0x368,weapon_data,weapon_bytes,&added)&&added&&
    !gh_game_objects_set_file_extent(objects,0x368,weapon_data,weapon_bytes));
 /* A completed original preload prefix before its all-deferred scan is the
  * isolated provider input. Two unchanged deferred records isolate row11 and0B. */
 uint8_t weapon_page[12+2*24];memcpy(weapon_page,room.active,12);
 memcpy(weapon_page+12,room.active+12+17*24,24);
 memcpy(weapon_page+12+24,room.active+12+11*24,24);weapon_page[8]=2;
 gh_room_state weapon_room=room;weapon_room.active=weapon_page;weapon_room.size=sizeof(weapon_page);
 gh_em_resource_prefix prefix={.stage=5,.prefix_complete=1,.page=weapon_room.active};
 gh_enemy_ems_bindings ems_bindings={.actor=b};gh_enemy_ems *owner=NULL;int detail;
 C(!gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&weapon_room,&ems_bindings,&frontier,&detail)&&owner&&prefix.stage==9);
 gh_enemy_ems_set_call call={0};gh_game_title_player *parent=NULL;
 C(!gh_enemy_ems_set_002952d0(owner,&call,0x11,&parent,&frontier)&&parent);
 uint32_t parent_handle;C(!gh_enemy_ems_handle_for_actor(owner,parent,&parent_handle));
 gh_enemy_ems_live parent_live;C(!gh_enemy_ems_live_at(owner,parent_handle,&parent_live)&&parent_live.enemy202);
 gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon_runtime(&parent_live.enemy202->timers);
 C(held&&held->weapon->kind==0x368&&held->attach_stage==5&&held->model.ready&&
    held->model.script.mesh_count==2&&held->hit_owned==3&&word(held->weapon->object.view.bytes+0x668)==150);
 uint8_t *weapon=held->weapon->object.view.bytes;
 C(word(weapon+0x604)==16&&word(weapon+0x2f4)==0x100&&
    !memcmp(weapon+0x610,(const uint32_t[]){0x3e4ccccd,0xbcf5c28f,0x3e99999a},12)&&
    !memcmp(weapon+0x620,(const uint32_t[]){0,0x3eb2b8c2,0},12)&&
    parent_live.model->external_borrowers==1&&held->model.external_parent==parent_live.model);
 C(gh_actor_model_release(parent_live.model)==GH_ACTOR_MODEL_BUSY);
 gh_title_player_view copied_parent=parent->view;
 C(gh_enemy_weapon_attach_0026ab20(held,&copied_parent,parent_live.model,&actors,&scroll)==GH_ACTOR_MODEL_BUSY);
 gh_actor_model *foreign_model=malloc(sizeof(*foreign_model));C(foreign_model);
 *foreign_model=*parent_live.model;foreign_model->native_identity=foreign_model;
 C(gh_enemy_weapon_attach_0026ab20(held,&parent->view,foreign_model,&actors,&scroll)==GH_ACTOR_MODEL_BUSY);
 free(foreign_model);
 C(parent_live.model->external_borrowers==1);
 gh_game_mt after_ctor=init->random;gh_game_title_player *same=NULL;
 C(!gh_enemy_ems_set_002952d0(owner,&call,0x11,&same,&frontier)&&same==parent&&
    !memcmp(&after_ctor,&init->random,sizeof(after_ctor))&&parent_live.model->external_borrowers==1);
 size_t effects_bytes;uint8_t *effects_data=load(disc,"etc/core.dat",&effects_bytes);
 uint8_t *esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);gh_game_effects *effects=calloc(1,sizeof(*effects));
 C(esp&&emitters&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,effects_data,effects_bytes,&roomBundle));
 gh_effect_release_bindings effect_bindings={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060};
 work.canonical_rate574=1;
 gh_enemy_other_move move={0};C(!gh_enemy363_move_001c9860(&move,held,release_weapon_effect,&effect_bindings)&&
    move.original_returned&&weapon[0x2f6]==1);
 gh_audio_registry *registry;gh_se_voice_engine *voices;gh_se_mix mix;int unused_transport;
 C(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc)&&
    !gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
    !gh_se_voice_create(registry,(gh_audio_output *)&unused_transport,&mix,&voices));
 uint32_t weapon_handle=held->weapon->handle;
 C(!gh_enemy_ems_mark_held_weapon_00312708(owner,parent_handle,voices,&frontier)&&
    !gh_enemy_ems_held_weapon(owner,parent_handle,0)&&!held->model.external_owner&&
    !parent_live.model->external_borrowers&&(word(weapon+0x250)&0x80000002u)==0x80000002u);
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&actors,heap));
 gh_scene_meshes meshes={.pools=&pools};gh_room_death_dispatch death={0};
 gh_room_death_bindings death_bindings={.scroll_meshes=&meshes,.hitarea=init,.pairs=&pairs,.dynamic=&dynamic,
    .effects=effects,.voices=voices,.enemies=owner,.enemy={.effects=effects,.dynamic=&dynamic,.voices=voices,
        .release_effect=release_weapon_effect,.effect_context=&effect_bindings}};
 const gh_room_vector *all;C(!gh_room_registry_view(&pools,0x754c30,&all)&&all->count==2);
 /* Bounded physical suffix: keep the living parent before this cursor. Three
  * real30F8B0 visits age then destroy the weapon; no invented completion flags. */
 for(unsigned visit=0;visit<3;visit++){
    death.scan.cursor=1;C(!gh_room_death_dispatch_0030f8b0(&death,&death_bindings));
    if(visit<2)C((word(weapon+0x250)&0xe0000000u)==(visit?0xe0000000u:0xc0000000u));
 }
 gh_enemy_ems_live gone;C(!gh_enemy_ems_live_at(owner,weapon_handle,&gone)&&!gone.actor&&all->count==1);
 death.scan.cursor=1;C(!gh_room_death_dispatch_0030f8b0(&death,&death_bindings));
 /* Exercise real290770 unlink before physical mode3 for both corrected
  * aliases. The ordinary creation auth is expected to fail after unlink;
  * only the retained EMS/model/resource owner may admit destruction. */
 for(unsigned alias=0;alias<2;alias++){
    gh_game_title_player *retiring_parent=parent;
    if(alias){
        gh_enemy_ems_set_call opening={0};retiring_parent=NULL;
        C(!gh_enemy_ems_set_002952d0(owner,&opening,0x0b,&retiring_parent,&frontier)&&retiring_parent);
    }
    uint32_t retiring_handle;C(!gh_enemy_ems_handle_for_actor(owner,retiring_parent,&retiring_handle));
    gh_enemy_ems_live live;C(!gh_enemy_ems_live_at(owner,retiring_handle,&live)&&live.enemy202);
    uint32_t alias_dependency=word(retiring_parent->view.bytes+0x564);
    C(alias_dependency==(alias?0x228u:0x229u));
    gh_enemy_manager_remove remove={.release_placements=1};int removed;
    C(!gh_enemy_ems_remove_00290770(owner,&remove,retiring_handle,voices,&removed,&frontier)&&removed&&
        !live.enemy202->entry.published&&!init->enemy_top&&
        !gh_enemy_entry_model_is_r200(live.model));
    C(!gh_enemy_ems_remove_00290770(owner,&remove,retiring_handle,voices,&removed,&frontier)&&removed);
    for(unsigned visit=0;visit<3;visit++){
        death.scan.cursor=0;
        if(visit==2){
            /* A wrong retained resource companion must fail before common
             * teardown, then resume the same original invocation after repair. */
            const uint8_t *correct=live.enemy202->entry.initialize.model.resource;
            live.enemy202->entry.initialize.model.resource=weapon_data;
            gh_room_pool_status rejected=gh_room_death_dispatch_0030f8b0(&death,&death_bindings);
            fprintf(stderr,"alias%04X visit%u wrong-resource status%d frontier%08X outer%u destructor%u retiring%X flags%08X cursor%u\n",
                alias_dependency,visit,rejected,death.frontier,death.enemy.stage,death.enemy.destructor.stage,
                death.retiring_kind,word(retiring_parent->view.bytes+0x250),death.scan.cursor);
            C(rejected==GH_POOL_UNSUPPORTED&&death.frontier==0x202098&&death.enemy.destructor.stage==2);
            live.enemy202->entry.initialize.model.resource=correct;
        }
        C(!gh_room_death_dispatch_0030f8b0(&death,&death_bindings));
    }
    C(!gh_enemy_ems_live_at(owner,retiring_handle,&gone)&&!gone.actor&&all->count==0);
    printf("PASS original R200 runtime%04X real mark/manager-unlink/three-visit mode3 and wrong-resource retry\n",alias_dependency);
 }
 gh_actor_motion_status cleanup_status=gh_enemy_ems_release_native(&owner,&frontier);
 fprintf(stderr,"368 cleanup status%d frontier%08X owner%d manager%d solids%u pairlive%d\n",
    cleanup_status,frontier,owner!=NULL,init->enemy_top!=NULL,(unsigned)solids.unit_count,
    gh_collision_pair_shapes_have_live(&pairs));
 C(!cleanup_status&&!owner&&!init->enemy_top&&gh_collision_solid_units_empty(&solids));
 /* Original destruction keeps phase5 pair rows until2BA250 visits them;
  * retired native owners must not erase the original deferred queue. */
 unsigned pending_pairs=0;
 for(unsigned i=0;i<pairs.count;i++){
    uint32_t pending=word((uint8_t *)pairs.records.pointer+(size_t)i*GH_COLLISION_RECORD_BYTES);
    if(pending&0x603u){C(pending&0x200u);pending_pairs++;}
 }
 C(pending_pairs>2&&!gh_collision_pairs_sweep_002ba250(&pairs,&frontier)&&
    !gh_collision_pairs_sweep_002ba250(&pairs,&frontier)&&!gh_collision_pair_shapes_have_live(&pairs));
 C(!gh_scene_dynamic_release(&dynamic));gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);
 puts("PASS actual R200 SetEm11 OM0368 real Init/attach/Move, parent borrow, original mark and3visit weapon destruction without fabricated age flags");

 /* Every authenticated raw201 default approach: AT06 and deferred0D.
  * Read original placements and complete nativeEntryEm, never edit a stamp. */
 for(unsigned i=0;i<3;i++){
  const unsigned stamp=(unsigned[]){6,7,13}[i];uint8_t *record=room.active+12+stamp*24;
  put(record+8,word(record+8)&0x7fffffffu);
  gh_enemy_request request;int spawn;int16_t savedHP;
  C(!gh_enemy_request_from_room_00294ca0(&room,stamp,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&savedHP,&frontier)&&spawn);
  gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));gh_game_title_player *object=NULL;C(enemy);
  gh_actor_motion_status entered=gh_enemy_actor_enter_002905d0(enemy,&b,&request,0,0,&object);
  C(!entered&&object==&enemy->entry.object&&enemy->final.complete&&word(object->view.bytes+0x564)==0x201);
  verify_r200_approach(enemy,&roomBundle,elf,elfBytes,&effect_bindings);
  C(!gh_enemy_actor_shutdown_native(enemy));free(enemy);
  C(!gh_collision_pairs_sweep_002ba250(&pairs,&frontier)&&!gh_collision_pairs_sweep_002ba250(&pairs,&frontier));
 }
 const unsigned indices[]={11,17,21};
 for(unsigned branch=0;branch<3;branch++){
  uint8_t *row=room.active+12+indices[branch]*24;
  put(row+8,word(row+8)&0x7fffffffu); /* Original SetEm activation bit only. */
  gh_enemy_request request;int spawn;int16_t savedHP;
  C(!gh_enemy_request_from_room_00294ca0(&room,indices[branch],GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&savedHP,&frontier)&&spawn&&!savedHP);
  C(request.object_kind==0x201&&(request.dependency_flags&1)&&request.appearance==0);
  gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));C(enemy);gh_game_title_player *object=NULL;
  C(!fesetround(FE_TOWARDZERO));
  gh_actor_motion_status result=gh_enemy_actor_enter_002905d0(enemy,&b,&request,0,0,&object);
  printf("R200 alias stamp%02X authored%04X runtime%04X status%d frontier%08X stage%u HP%u\n",
      request.entry_number,request.dependency_kind,word(enemy->entry.object.view.bytes+0x564),result,enemy->frontier,enemy->stage,enemy->hp.hp);
  uint8_t *p=enemy->entry.object.view.bytes;
  C(word(p+0x564)==request.dependency_kind+0x27&&word(p+0x110)==0x3f99999a);
  C(enemy->hp.hp>96&&p[0x17c1]==1);
  C(enemy->motion.motion_offset==word(emData+(request.dependency_kind==0x202?0x648:0x98)));
  {
   C(!result&&object==&enemy->entry.object&&enemy->stage==13&&enemy->final.complete);
   C(word(p+0x560)==0x3c3||word(p+0x560)==0x9c1);
   gh_game_mt after=init->random;
   C(!gh_enemy_actor_enter_002905d0(enemy,&b,&request,0,0,&object)&&!memcmp(&after,&init->random,sizeof(after)));
  }
  verify_alias_attack_area(enemy,&effect_bindings);
  C(!gh_enemy_actor_shutdown_native(enemy)&&!init->enemy_top&&!init->enemy_last&&gh_collision_solid_units_empty(&solids)&&!gh_collision_pair_shapes_have_live(&pairs));free(enemy);
 }
 for(unsigned fixture=0;fixture<4;fixture++){
  const unsigned stamp=(fixture==0||fixture==3)?12:fixture-1;
  uint8_t page[36];memcpy(page,room.active,12);memcpy(page+12,room.active+12+stamp*24,24);page[8]=1;
  gh_room_state one=room;one.active=page;one.size=sizeof(page);
  gh_em_resource_prefix pre={.stage=5,.prefix_complete=1,.page=page};b.entry.effects=effects;
  gh_enemy_ems_bindings eb={.actor=b};gh_enemy_ems*em0c=NULL;int detail;C(!gh_enemy_ems_spawn_00294ca0(&em0c,&pre,&one,&eb,&frontier,&detail));
  gh_enemy_ems_set_call set={0};gh_game_title_player *actor=NULL;C(!gh_enemy_ems_set_002952d0(em0c,&set,(uint8_t)stamp,&actor,&frontier)&&actor);
  uint32_t handle;gh_enemy_ems_live live;C(!gh_enemy_ems_handle_for_actor(em0c,actor,&handle)&&!gh_enemy_ems_live_at(em0c,handle,&live));
  if(fixture==3){
   verify_registered_turn(&live,&roomBundle,elf,elfBytes,1);
  }else{
   if(fixture==1)verify_r200_stamp0_idle_square3(&live,&b,elf,elfBytes);
   if(!fixture){
    verify_em0c_take(em0c,&live,&b,&roomBundle,elf,elfBytes,0);
    verify_em0c_take(em0c,&live,&b,&roomBundle,elf,elfBytes,1);
   }else{
    verify_em0c_take(em0c,&live,&b,&roomBundle,elf,elfBytes,fixture+1);
    if(fixture==2)verify_em0c_take(em0c,&live,&b,&roomBundle,elf,elfBytes,4);
   }
   static const recovery_cue cues[]={
    {0,0x8d,NULL,92,0x95340,16000},
    {1,0x0b,"se/em1a.ses",9,0x12830,11025},
    {7,0x0a,"se/em02.ses",8,0xc9f0,11025}
   };
   verify_recovery_voice(&live,disc,&cues[fixture],0x00016c00);
   if(fixture==0){
    const recovery_cue local={10,6,"se/em0c.ses",5,0xd040,11025};
    verify_recovery_voice(&live,disc,&local,0x00016c00);
    verify_recovery_voice(&live,disc,&cues[0],0x01010800);
   }
   if(fixture==2){
    const recovery_cue other_em02[]={
     {7,0x0b,"se/em02.ses",9,0xe360,11025},
     {7,0x10,"se/em02.ses",11,0x11010,11025}
    };
    for(unsigned i=0;i<sizeof(other_em02)/sizeof(other_em02[0]);++i)
     verify_recovery_voice(&live,disc,&other_em02[i],0x00016c00);
    verify_recovery_voice(&live,disc,&cues[0],0x00016c00);
    verify_em02_default_6c(&live,&b,elf,elfBytes);
   }
   if(fixture==0)verify_registered_turn(&live,&roomBundle,elf,elfBytes,0);
  }
  C(!gh_enemy_ems_release_native(&em0c,&frontier));C(!gh_collision_pairs_sweep_002ba250(&pairs,&frontier)&&!gh_collision_pairs_sweep_002ba250(&pairs,&frontier));
 }
 /* One real EMS owner per constructor/runtime class, including both
  * recorded201 placements, normal20C/F0, timed3D and all TXE aliases.
  * Every case uses260B30 -> collision ->1FDFD8 ->109928, never a forged Take. */
 const struct {uint8_t stamp,profile;} light_cases[]={
  {6,5},{7,6},{2,7},{13,8},{14,9},{12,10},{6,11},{11,12},{21,13},{17,14}
 };
 for(unsigned i=0;i<sizeof(light_cases)/sizeof(light_cases[0]);++i){
  const unsigned stamp=light_cases[i].stamp;
  uint8_t page[36];memcpy(page,room.active,12);memcpy(page+12,room.active+12+stamp*24,24);page[8]=1;
  /* Earlier direct-constructor fixtures activated the shared alias rows.
   * Restore this fresh private page's original deferred SetEm boundary. */
  page[23]|=0x80u;
  gh_room_state one=room;one.active=page;one.size=sizeof(page);
  gh_em_resource_prefix pre={.stage=5,.prefix_complete=1,.page=page};
  gh_enemy_ems_bindings eb={.actor=b};gh_enemy_ems *typed=NULL;int detail;
  C(!gh_enemy_ems_spawn_00294ca0(&typed,&pre,&one,&eb,&frontier,&detail)&&typed);
  gh_enemy_ems_set_call set={0};gh_game_title_player *actor=NULL;
  C(!gh_enemy_ems_set_002952d0(typed,&set,(uint8_t)stamp,&actor,&frontier)&&actor);
  uint32_t handle;gh_enemy_ems_live live;
  C(!gh_enemy_ems_handle_for_actor(typed,actor,&handle)&&!gh_enemy_ems_live_at(typed,handle,&live));
  verify_em0c_take(typed,&live,&b,&roomBundle,elf,elfBytes,light_cases[i].profile);
  C(!gh_enemy_ems_release_native(&typed,&frontier)&&!typed);
  C(!gh_collision_pairs_sweep_002ba250(&pairs,&frontier)&&!gh_collision_pairs_sweep_002ba250(&pairs,&frontier));
 }
 verify_r200_player_hit_pcm(disc,&b);
 free(effects);free(emitters);free(esp);free(effects_data);
 C(!fesetround(FE_TONEAREST));
 C(!gh_collision_scroll_mutation_release(&scroll));free(weapon_data);
 gh_scene_ray_triangle_state_release(&actors);C(!gh_game_object_pool_release_001fdfa8(init,&frontier)&&!gh_collision_pairs_release(&pairs));C(!gh_game_cockpit_destroy(cockpit));gh_id_runtime_destroy(runtime);free(ids);gh_game_objects_destroy(objects);gh_game_objects_destroy(global);C(!gh_game_world_light_release_presets(&light)&&!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));C(roomHash==hash(roomData,roomBytes)&&emHash==hash(emData,emBytes)&&coreHash==hash(coreData,coreBytes));free(init);free(elf);free(coreData);free(emData);free(roomData);gh_disc_close(disc);puts("PASS actual R200 EMS/EM01 alias ctor consumers: 227/228/229 complete/idempotent with original0368 weapon; scale/motion/HP/source-immutable/scopedcleanup");return 0;}
