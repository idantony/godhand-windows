#include "game_effects_frame.h"
#include "game_effect_attack.h"
#include "game_effect_node.h"
#include "game_enemy_move.h"
#include "game_actor_sequence.h"
#include "game_actor_motion_step.h"
#include "game_actor_motion_ik.h"
#include "game_enemy_manager.h"
#include "game_ray_static.h"
#include "game_camera_envelope.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL %d %s\n",__LINE__,#x);exit(1);}}while(0)
#define GH_R200_CHECK C
#include "test_r200_entry_fixture.h"
static uint32_t w(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static uint32_t clock_word(void*p){return ++*(uint32_t*)p;}
static gh_actor_motion_status sequence_release(void *context,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *frontier)
{
 unsigned slot;gh_effect_status status=gh_game_effect_release_00306200(context,actor,kind,mode,frontier,&slot);
 return !status?GH_ACTOR_MOTION_OK:status==GH_EFFECT_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE;
}
/* Operation-level bindings start with the genuine R101 factory/model/SEQ.
 * HitArea construction itself is the existing production initializer. */
static void r101_card_attack_area(gh_test_r200_entry *f,gh_actor_motion *motion,
 const void *elf,size_t elf_bytes)
{
 gh_enemy_entry *entry=f->entry;uint8_t *p=entry->object.view.bytes;
 uint8_t *saved=malloc(entry->object.view.size);C(saved);memcpy(saved,p,entry->object.view.size);
 gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,elf_bytes)&&
  !gh_game_math_static_initialize_003079c8(&math,&f->work,1,0xffff));
 uint32_t pc=0;C(!gh_hitarea_objects_construct_001fde00(f->init,&pc)&&!gh_game_object_pool_reset_001fdea8(f->init));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,f->heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_enemy_entry_tail tail={.entry=entry};gh_enemy_hp hp={.tail=&tail};
 gh_enemy_motion em={.hp=&hp};gh_enemy_pose pose={.motion=&em};gh_enemy_shadow shadow={.pose=&pose};
 gh_enemy_solids solids={.shadow=&shadow};gh_enemy_node_cache nodes={.solids=&solids};
 gh_enemy_timers timers={.nodes=&nodes};gh_enemy_behavior behavior={.timers=&timers,.stage=2};
 gh_enemy_hitareas hits={0};gh_hitarea_shape_bindings bindings={.pairs=&pairs,.math=&math,.policy=GH_STATIC_BINARY32_REFERENCE};
 C(gh_enemy_hitareas_initialize_00207018(&hits,&behavior,&bindings)==GH_ACTOR_MOTION_UNSUPPORTED&&hits.stage==4&&hits.frontier==0x26b9e8);
 gh_enemy202_move state={.runtime={.entry=entry,.motion=motion,.hitareas=&hits},.pending_ai_pc=0x21a538};
 memcpy(p+0x3ac,&(uint16_t){1},2);
 memcpy(p+0x76c,&(uint32_t){0x3f800000},4);
 const uint32_t params[]={1,20,0x37,UINT32_MAX,0};memcpy(p+0x1870,params,sizeof(params));
 const uint8_t *node;gh_collision_pair_shape box;C(!gh_hitarea_node_at(&hits.units[4],0,&node,&box));
 const gh_game_mt rng=f->init->random;
 for(unsigned bad=0;bad<6;bad++){
  uint8_t record[GH_COLLISION_RECORD_BYTES];memcpy(record,box.record,sizeof(record));
  uint8_t app=entry->request.appearance;const size_t seq=motion->sequence_offset;
  const uint8_t *resource=entry->initialize.model.resource;
  if(bad==0)entry->request.appearance++;
  if(bad==1)motion->sequence_offset+=4;
  if(bad==2)entry->initialize.model.resource++;
  if(bad==3)memcpy(p+0x1878,&(uint32_t){0x3e},4);
  if(bad==4)memcpy(p+0x187c,&(uint32_t){0},4);
  if(bad==5)memcpy(p+0x1880,&(uint32_t){1},4);
  C(gh_enemy_attack_area_00260b30(&state)==GH_ACTOR_MOTION_UNSUPPORTED&&state.frontier==0x260b30&&
    !memcmp(record,box.record,sizeof(record))&&!memcmp(&rng,&f->init->random,sizeof(rng)));
  entry->request.appearance=app;motion->sequence_offset=seq;entry->initialize.model.resource=resource;
  memcpy(p+0x1870,params,sizeof(params));
 }
 C(!gh_enemy_attack_area_00260b30(&state)&&!memcmp(&rng,&f->init->random,sizeof(rng)));
 C(w(hits.units[4].bytes+0x4c)==20&&(hits.units[4].bytes[0x46]==0x37)&&
   w(box.record+0x1f0)==0x3f800000&&w(box.record+0x1f4)==0x3f000000&&w(box.record+0x1f8)==0x3f800000);
 C(!gh_enemy_hitareas_abort_prefix(&hits)&&!gh_game_object_pool_release_001fdfa8(f->init,&pc));
 C(!gh_collision_pairs_sweep_002ba250(&pairs,&pc)&&!gh_collision_pairs_sweep_002ba250(&pairs,&pc)&&!gh_collision_pairs_release(&pairs));
 memcpy(p,saved,entry->object.view.size);free(saved);
 puts("PASS registered R101 MD0 row144 profile1 Give37/20, original HitArea initializer, source/SEQ/parameter negatives and unchanged RNG");
}
static void run_room(gh_disc*d,unsigned room_id,unsigned stamp,unsigned member,int interrupted){
 const int r101_card=room_id==0x101&&(stamp==9||stamp==10||stamp==11||stamp==21)&&(member==0x2c||member==0x2b||member==0x31||member==0x46||member==0x5a);
 const int default_em00=room_id==0x100&&stamp==10&&(member==0x2c||member==0x5a||member==0x2b||member==0x46);
 gh_test_r200_entry*f=room_id==0x200?gh_test_r200_entry_create(d,stamp):gh_test_room_entry_create(d,room_id,"em/em02.dat",stamp);
 /* This fixture owns only the common entry, with no enclosing actor. */
 C(!gh_enemy_actor_from_entry(f->entry)&&!gh_enemy_actor_motion_owner(&f->entry->initialize.model.model));
 size_t cn;uint8_t*core=gh_test_r200_asset(d,"etc/core.dat",&cn);
 size_t en=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(en);C(elf&&!gh_disc_read_boot_elf(d,0,elf,en));
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,en));
 gh_bundle room;size_t ri;gh_disc_entry re;
 C(!gh_disc_find(d,room_id==0x200?"st2/r200.dat":room_id==0x100?"st1/r100.dat":"st1/r101.dat",&ri)&&!gh_disc_entry_at(d,ri,&re)&&!gh_bundle_open(f->room_data,(size_t)re.size,&room));
 gh_game_effects*e=calloc(1,sizeof(*e));uint8_t*esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 C(e&&esp&&emit&&!gh_game_effects_initialize_00305a68(e,esp,0x100180,emit,0x26060,core,cn,&room));
 C(!gh_effect_create_bind_trail_pools(e,&f->pools));
 /* This operation fixture starts after the separately tested ambient refresh. */
 e->field414=1;
 gh_effects_frame_globals g={0};C(!gh_effects_frame_globals_from_elf(&g,elf,en));
 gh_camera_envelope camera={0};uint32_t frontier=0;
 C(!gh_game_camera_envelope_from_elf(&camera,elf,en,&frontier));
 gh_actor_model*m=&f->entry->initialize.model.model;
 if(room_id==0x101&&(stamp==10||stamp==11)){
  /* This isolated effect fixture ends before 207D90. Supply its retained
   * drop, then reject a mismatched live item and the fixed keycard. */
  C(!gh_effect_r101_em27_attack_owner(m,&f->entry->object.view));
  f->entry->exchange_item=interrupted?0x3c3:0x9c1;
  memcpy(m->root.bytes+0x560,&(uint32_t){0x3e3},4);
  C(!gh_effect_r101_em27_attack_owner(m,&f->entry->object.view));
  memcpy(m->root.bytes+0x560,&(uint32_t){f->entry->exchange_item},4);
  C(gh_effect_r101_em27_attack_owner(m,&f->entry->object.view));
 }
 const int alias=member!=0x2d;
 gh_game_scene_tables actors={0};if(alias)C(!gh_scene_actors_0012e670(&actors,&room));
 const unsigned expected_rows=(member==0x2b||member==0x46)?6:member==0x31?11:4;
 const uint32_t effect_scale=alias?0x3f99999au:0x3f800000u;
 memcpy(m->root.bytes+0x114,&effect_scale,4);
 /* Distinct root orientation/translation and part basis prove 302B58 uses
  * the root basis with part-15 translation for EST flag 00400000. */
 const float root[16]={0,1,0,0,-1,0,0,0,0,0,1,0,3,4,5,1};
 float part[16]={0};for(unsigned i=0;i<4;i++)part[i*5]=1;
 part[12]=7;part[13]=8;part[14]=9;
 memcpy(m->root.bytes+0x80,root,64);
 for(unsigned i=0;i<m->part_count;i++){
  part[12]=i==15?7:7+(float)i;part[13]=i==15?8:8+(float)i;part[14]=i==15?9:9+(float)i;
  memcpy(m->parts[i].bytes+0x80,part,64);
 }
 gh_effect_create_bindings cb={.storage={.actor_match=gh_effect_create_actor_match,.context=e,.effects=e,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060},.work=&f->work,.random=&f->init->random,.model=m,.atan_coeff=camera.atan_coeff};
 gh_effect_create_request request={.bank=0x58,.index=member,.actor=&f->entry->object.view,.mode=0,.selector=-1};
 gh_effect_create_call create={0};
 gh_actor_motion motion={0};
 if(!alias){
  if(room_id==0x101||room_id==0x100){
   /* Decode the genuine EM02 SEQ at its authored effect frame. Its next
    * sound is frame3; this bounded frame1 producer needs no sound substitute. */
   int special;C(!gh_enemy_manager_step_rates_00290250(f->init,1,&special));
   gh_actor_motion_bindings mb={.model=m,.resource=f->entry->resource.bytes,
    .resource_bytes=f->entry->resource.file_extent,.work=&f->work,
    .effect=sequence_release,.context=&cb.storage,.ik_globals=&ik};
   C(!gh_actor_motion_begin_002a8578(&motion,&mb,w(mb.resource+0x98),w(mb.resource+0x9c),0));
   C(!gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&frontier));
   gh_actor_motion_call open={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&open,&motion,&mb,
    w(mb.resource+0x6b0),w(mb.resource+0x6b4),0,10,0,1));
   C(!gh_actor_motion_call_step_002a8578(&open)&&open.complete);
   const float effect_frame=1;memcpy(m->root.bytes+0x430,&effect_frame,4);
   C(!gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&frontier));
   C((w(m->root.bytes+0x3ac)>>16)==1);
   const uint8_t *queued=m->root.bytes+0x3b0;
   C(queued[0]==0x58&&queued[1]==0x2d&&queued[8]==0xff&&queued[9]==3&&!w(queued+4));
   request.bank=queued[0];request.index=queued[1];
   memcpy(m->root.bytes+0x80,root,64);
   for(unsigned i=0;i<m->part_count;i++){
    part[12]=i==15?7:7+(float)i;part[13]=i==15?8:8+(float)i;part[14]=i==15?9:9+(float)i;
    memcpy(m->parts[i].bytes+0x80,part,64);
   }
  }
  if(room_id==0x100){
   C(stamp==11&&member==0x2d&&f->entry->request.dependency_kind==0x203&&
     f->entry->request.appearance==5&&motion.sequence_offset==2716416);
   const uint32_t state=0x00011500;memcpy(m->root.bytes+0x2f4,&state,4);
   gh_enemy202_move producer={.runtime={.entry=f->entry,.motion=&motion},
      .pending_ai_pc=0x21a538,.impact_bindings=cb};
   producer.reaction_resource_offset=0xffff;
   const gh_game_mt before=f->init->random;
   uint8_t *queue=m->root.bytes+0x3b0;queue[1]=0x2c;
   C(gh_enemy_sequence_effects_0014fb48(&producer)==GH_ACTOR_MOTION_UNSUPPORTED&&
      producer.frontier==0x14fb48&&!w(emit+0x26000)&&!memcmp(&before,&f->init->random,sizeof(before)));
   queue[1]=0x2d;
   const size_t sequence=motion.sequence_offset;motion.sequence_offset+=4;
   C(gh_enemy_sequence_effects_0014fb48(&producer)==GH_ACTOR_MOTION_UNSUPPORTED&&
      !producer.death_effect_create.active&&!w(emit+0x26000));
   motion.sequence_offset=sequence;
   C(!gh_enemy_sequence_effects_0014fb48(&producer)&&producer.death_effect_create.complete&&
      producer.death_effect_create.row==expected_rows);
  }else{
   C(!gh_effect_create_actor_sequence_in_room_0014fb48(&create,&request,effect_scale,&f->work));
   C(!gh_game_effect_create_00306528(&create,&cb)&&create.complete&&create.row==expected_rows);
  }
 }else{
  const unsigned row=(member==0x2c||member==0x5a)?0x144:(member==0x2b||member==0x46)?0x19c:0x6b8;
  const unsigned delta=member==0x2c||member==0x2b?4:8;
  int special;C(!gh_enemy_manager_step_rates_00290250(f->init,1,&special));
  gh_actor_motion_bindings mb={.model=m,.resource=f->entry->resource.bytes,
      .resource_bytes=f->entry->resource.file_extent,.work=&f->work,.effect=sequence_release,.context=&cb.storage,.ik_globals=&ik};
  /* The real initial rest SEQ establishes the playback multiplier that
   * precedes an attack in the original constructor/Move route. Run that
   * provider instead of fabricating3A8, then perform genuine oldSEQ release. */
  gh_actor_motion_status motion_status=gh_actor_motion_begin_002a8578(&motion,&mb,w(mb.resource+0x98),w(mb.resource+0x9c),0);
  if(motion_status)fprintf(stderr,"stamp%02X member%02X restBEGIN status%d frontier%08X detail%u stage%u\n",stamp,member,motion_status,motion.frontier,motion.detail,motion.stage);
  C(!motion_status&&!gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&frontier));
  gh_actor_motion_call open={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&open,&motion,&mb,w(mb.resource+row),w(mb.resource+row+delta),0,10,0,1));
  motion_status=gh_actor_motion_call_step_002a8578(&open);
  if(motion_status)fprintf(stderr,"stamp%02X member%02X attackOPEN status%d frontier%08X detail%u stage%u\n",stamp,member,motion_status,open.frontier,motion.detail,open.stage);
  C(!motion_status&&open.complete);
  /* Original effect records are at time0, except6B8 time1. Every sound in
   * these five original SEQs begins at frame>=5, so no sound provider is
   * replaced or suppressed in this bounded producer fixture. */
  if(r101_card&&member==0x31){
   int ended=0;
   C(!gh_actor_motion_step_00157c18(&motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&frontier)&&!ended&&
     !(w(m->root.bytes+0x3ac)>>16)&&w(m->root.bytes+0x430)==0x3f800000u);
   C(!gh_actor_motion_step_00157c18(&motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&frontier)&&!ended&&
     w(m->root.bytes+0x430)==0x40000000u);
  }else{
   const float time=member==0x31?1.0f:0.0f;memcpy(m->root.bytes+0x430,&time,4);
   C(!gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&frontier));
  }
  if((w(m->root.bytes+0x3ac)>>16)!=1)fprintf(stderr,"stamp%02X member%02X queue%u valid%u seq%zX time%08X rate%08X speed%08X gate%02X\n",stamp,member,w(m->root.bytes+0x3ac)>>16,motion.sequence_valid,motion.sequence_offset,w(m->root.bytes+0x430),w(m->root.bytes+0x444),w(m->root.bytes+0x3a8),m->root.bytes[0x420]);
  C((w(m->root.bytes+0x3ac)>>16)==1);
  const uint8_t *queued=m->root.bytes+0x3b0;
  C(queued[0]==0x58&&queued[1]==member&&queued[8]==0xff&&queued[9]==3&&!w(queued+4));
  /* Pose provider input is independent of the animation sampler under test. */
  memcpy(m->root.bytes+0x80,root,64);
  for(unsigned i=0;i<m->part_count;i++){
   part[12]=i==15?7:7+(float)i;part[13]=i==15?8:8+(float)i;part[14]=i==15?9:9+(float)i;
   memcpy(m->parts[i].bytes+0x80,part,64);
  }
  gh_enemy202_move producer={.runtime={.entry=f->entry,.motion=&motion},.impact_bindings=cb};
  producer.reaction_resource_offset=0xffff; /* Not an operation identity. */
  uint32_t ai=(r101_card||default_em00)?0x00011500u:0xff011500u;memcpy(m->root.bytes+0x2f4,&ai,4);
  if(r101_card||default_em00){
   if(r101_card&&(member==0x2c||member==0x5a)){
    /* The strike still owns its Give after the frame-zero queue drains. */
    const float sampled=motion.sequence_time;
    motion.sequence_time=22.5f;
    memcpy(m->root.bytes+0x41c,&motion.sequence_time,4);
    memcpy(m->root.bytes+0x3ae,&(uint16_t){0},2);
    C(!gh_effect_registered_em27_short_record(m,&f->entry->object.view));
    r101_card_attack_area(f,&motion,elf,en);
    motion.sequence_time=sampled;
    memcpy(m->root.bytes+0x41c,&sampled,4);
    memcpy(m->root.bytes+0x3ae,&(uint16_t){1},2);
   }
   producer.pending_ai_pc=0x21a538;
   if(r101_card){
    C(gh_effect_r101_em27_attack_owner(m,&f->entry->object.view));
    C(gh_effect_registered_r101_em27_short_owner(m,&f->entry->object.view)==(stamp==9));
    gh_title_player_view clone=f->entry->object.view;
    C(!gh_effect_registered_r101_em27_short_owner(m,&clone)&&!gh_effect_r101_em27_attack_owner(m,&clone));
   }
   gh_effect_create_call legacy={0};
   const gh_effect_status legacy_status=gh_effect_create_actor_sequence_in_room_0014fb48(&legacy,&request,effect_scale,&f->work);
   if(default_em00&&(member==0x2c||member==0x5a))C(!legacy_status&&legacy.active);
   else C(legacy_status==GH_EFFECT_UNSUPPORTED&&!legacy.active);
   gh_effect_create_request wrong=request;wrong.index=default_em00?0x31:member==0x5a?0x2c:0x5a;
   C(gh_effect_create_actor_sequence_model_0014fb48(&create,&wrong,effect_scale,m)==GH_EFFECT_UNSUPPORTED&&!create.active);
   uint8_t *queue=m->root.bytes+0x3b0;const uint8_t saved_member=queue[1];
   const gh_game_mt before_bad=f->init->random;
   queue[1]=(uint8_t)wrong.index;
   C(gh_enemy_sequence_effects_0014fb48(&producer)==GH_ACTOR_MOTION_UNSUPPORTED&&producer.frontier==0x14fb48&&
     !w(emit+0x26000)&&!memcmp(&before_bad,&f->init->random,sizeof(before_bad)));
   queue[1]=saved_member;producer.frontier=0;
   const size_t sequence=motion.sequence_offset;
   motion.sequence_offset=default_em00?sequence+4:w(mb.resource+(member==0x31?0x14c:row+(delta==4?8:4)));
   C(gh_enemy_sequence_effects_0014fb48(&producer)==GH_ACTOR_MOTION_UNSUPPORTED&&!producer.death_effect_create.active&&
     !w(emit+0x26000)&&!memcmp(&before_bad,&f->init->random,sizeof(before_bad)));
   motion.sequence_offset=sequence;producer.frontier=0;
   if(r101_card&&member!=0x31){
    const uint8_t *record=gh_effect_registered_em27_short_record(m,&f->entry->object.view);
    C(record&&record[8]==member);
    motion.original_call.release_previous=0;
    C(!gh_effect_registered_em27_short_record(m,&f->entry->object.view));
    motion.original_call.release_previous=1;
    motion.original_call.candidate_offset+=4;
    C(!gh_effect_registered_em27_short_record(m,&f->entry->object.view));
    motion.original_call.candidate_offset-=4;
    C(!memcmp(&before_bad,&f->init->random,sizeof(before_bad)));
   }
   if(r101_card&&member==0x31){
    C(motion.motion.offset==0x297400&&sequence==0x29b780&&motion.sequence_time==1&&
      w(m->root.bytes+0x41c)==0x3f800000u&&(w(m->root.bytes+0x3ac)&0xffffu)==0xc0);
    const gh_actor_motion saved=motion;
    const gh_object_view resource=f->entry->resource;
    for(unsigned bad=0;bad<12;bad++){
     switch(bad){
      case 0:motion.original_call.release_previous=0;break;
      case 1:motion.original_call.blend_frames=3;break;
      case 2:motion.original_call.flags=2;break;
      case 3:motion.original_call.candidate_offset=w(mb.resource+0x6bc);break;
      case 4:f->entry->resource.source.generation++;break;
      case 5:motion.sequence_time=0;break;
      case 6:m->root.bytes[0x410]&=0x7f;break;
      case 7:motion.sequence_window=0;break;
      case 8:motion.original_call.resource++;break;
      case 9:motion.motion.offset+=4;break;
      case 10:motion.sequence_effect_gate=0;break;
      case 11:motion.sequence_time=2;memcpy(m->root.bytes+0x41c,&motion.sequence_time,4);break;
     }
     C(gh_enemy_sequence_effects_0014fb48(&producer)==GH_ACTOR_MOTION_UNSUPPORTED&&
       producer.frontier==0x14fb48&&!producer.death_effect_create.active);
     C(gh_effect_create_actor_sequence_model_0014fb48(&create,&request,effect_scale,m)==GH_EFFECT_UNSUPPORTED&&
       !create.active&&!w(emit+0x26000)&&!memcmp(&before_bad,&f->init->random,sizeof(before_bad)));
     motion=saved;f->entry->resource=resource;m->root.bytes[0x410]|=0x80;producer.frontier=0;
     memcpy(m->root.bytes+0x41c,&motion.sequence_time,4);
    }
   }
  }
  gh_game_mt before=f->init->random;
  gh_boot_work *work=f->entry->b.work;f->entry->b.work=NULL;
  C(gh_enemy_sequence_effects_0014fb48(&producer)==GH_ACTOR_MOTION_ARGUMENT);f->entry->b.work=work;
  gh_game_init_state *init=f->entry->b.init;f->entry->b.init=NULL;
  C(gh_enemy_sequence_effects_0014fb48(&producer)==GH_ACTOR_MOTION_ARGUMENT);f->entry->b.init=init;
  gh_room_pools *pools=f->entry->b.pools;f->entry->b.pools=NULL;
  C(gh_enemy_sequence_effects_0014fb48(&producer)==GH_ACTOR_MOTION_ARGUMENT);f->entry->b.pools=pools;
  producer.runtime.motion=NULL;C(gh_enemy_sequence_effects_0014fb48(&producer)==GH_ACTOR_MOTION_ARGUMENT);producer.runtime.motion=&motion;
  const size_t sequence=motion.sequence_offset;motion.sequence_offset+=4;
  C(gh_enemy_sequence_effects_0014fb48(&producer)==GH_ACTOR_MOTION_UNSUPPORTED&&producer.frontier==0x14fb48);motion.sequence_offset=sequence;
  uint8_t queue_flags=m->root.bytes[0x3b9];m->root.bytes[0x3b9]=7;
  C(gh_enemy_sequence_effects_0014fb48(&producer)==GH_ACTOR_MOTION_UNSUPPORTED&&producer.frontier==0x14fb48);m->root.bytes[0x3b9]=queue_flags;
  C(!w(emit+0x26000)&&!memcmp(&before,&f->init->random,sizeof(before)));
  gh_actor_model *copy=malloc(sizeof(*copy));C(copy);*copy=*m;copy->native_identity=copy;
  C(gh_effect_create_actor_sequence_model_0014fb48(&create,&request,effect_scale,copy)==GH_EFFECT_UNSUPPORTED&&!create.active);
  const uint8_t room_resource=f->entry->resource_from_room;f->entry->resource_from_room=!room_resource;
  C(gh_effect_create_actor_sequence_model_0014fb48(&create,&request,effect_scale,m)==GH_EFFECT_UNSUPPORTED&&!create.active);f->entry->resource_from_room=room_resource;
  if(stamp==0x0b){gh_effect_create_request wrong_member=request;wrong_member.index=member==0x31?0x46:0x31;
   C(gh_effect_create_actor_sequence_model_0014fb48(&create,&wrong_member,effect_scale,m)==GH_EFFECT_UNSUPPORTED&&!create.active);}
  if(default_em00){
   gh_title_player_view clone=f->entry->object.view;gh_effect_create_request bad_actor=request;bad_actor.actor=&clone;
   C(gh_effect_create_actor_sequence_model_0014fb48(&create,&bad_actor,effect_scale,m)==GH_EFFECT_UNSUPPORTED&&!create.active);
   const gh_model_view script=m->script;m->script.bytes++;
   C(gh_effect_create_actor_sequence_model_0014fb48(&create,&request,effect_scale,m)==GH_EFFECT_UNSUPPORTED&&!create.active);m->script=script;
   const size_t extent=f->entry->resource.file_extent;--f->entry->resource.file_extent;
   C(gh_effect_create_actor_sequence_model_0014fb48(&create,&request,effect_scale,m)==GH_EFFECT_UNSUPPORTED&&!create.active);f->entry->resource.file_extent=extent;
   C(!w(emit+0x26000)&&!memcmp(&before,&f->init->random,sizeof(before)));
  }
  C(!gh_effect_create_actor_sequence_model_0014fb48(&producer.death_effect_create,&request,effect_scale,m));
  gh_effect_create_bindings wrong=cb;wrong.model=copy;
  C(gh_game_effect_create_00306528(&producer.death_effect_create,&wrong)==GH_EFFECT_UNSUPPORTED&&
      producer.death_effect_create.frontier==0x303a30&&!w(emit+0x26000)&&!memcmp(&before,&f->init->random,sizeof(before)));
  free(copy);
  if(r101_card&&member==0x31){
   motion.original_call.release_previous=0;
   C(gh_game_effect_create_00306528(&producer.death_effect_create,&cb)==GH_EFFECT_UNSUPPORTED&&
     producer.death_effect_create.frontier==0x303a30&&!w(emit+0x26000)&&!memcmp(&before,&f->init->random,sizeof(before)));
   motion.original_call.release_previous=1;
  }
  /* A later scalar mutation cannot renormalize a suspended original call. */
  const uint32_t unit=0x3f800000u;memcpy(m->root.bytes+0x114,&unit,4);
  C(!gh_enemy_sequence_effects_0014fb48(&producer)&&producer.death_effect_create.complete&&producer.death_effect_create.row==expected_rows);
  C(producer.death_effect_create.configuration_nested_scale==effect_scale);
  memcpy(m->root.bytes+0x114,&effect_scale,4);
  before=f->init->random;uint32_t mask=w(emit+0x26000);
  C(!gh_enemy_sequence_effects_0014fb48(&producer)&&w(emit+0x26000)==mask&&!memcmp(&before,&f->init->random,sizeof(before)));
  if(r101_card&&member==0x31&&interrupted){
   /* Original emitters survive a later action change until 306200. */
   memset(m->root.bytes+0x2f4,0,4);motion.original_call.complete=0;
   C(gh_effect_create_actor_sequence_model_0014fb48(&create,&request,effect_scale,m)==GH_EFFECT_UNSUPPORTED&&!create.active);
   C(gh_enemy_sequence_effects_0014fb48(&producer)==GH_ACTOR_MOTION_UNSUPPORTED&&producer.frontier==0x14fb48&&
     w(emit+0x26000)==mask&&!memcmp(&before,&f->init->random,sizeof(before)));
  }
 }
 C(!gh_effect_create_bind_trail_pools(e,&f->pools));
 gh_effect_view est;C(!gh_effect_est_at_00306030(e,0x58,member,&est)&&w(est.bytes+4)==expected_rows);
 uint64_t expected_types=0;
 for(unsigned i=0;i<expected_rows;i++){
  expected_types|=UINT64_C(1)<<est.bytes[16+i*0x2f0+0x133];
  gh_effect_emitter_view v;C(!gh_effect_create_emitter_at(e,i,&v)&&gh_effect_r200_attack_emitter_is_bound(e,&v));
  C(v.record.bytes==est.bytes+16+i*0x2f0&&v.part==m->parts+v.record.bytes[0xbe]&&v.model==m&&w(v.payload+0x1e0)==effect_scale);
  size_t old_size=f->entry->object.view.size;f->entry->object.view.size=0x214;C(!gh_effect_r200_attack_emitter_is_bound(e,&v));f->entry->object.view.size=old_size;
  if(room_id==0x101||default_em00){
   const uint8_t published=f->entry->published;f->entry->published=0;
   C(!gh_effect_r200_attack_emitter_is_bound(e,&v));f->entry->published=published;
   const uint32_t tag=w(v.payload+0x18c),wrong_tag=member==0x2c?0x002d0058:0x002c0058;
   memcpy(v.payload+0x18c,&wrong_tag,4);C(!gh_effect_r200_attack_emitter_is_bound(e,&v));
   memcpy(v.payload+0x18c,&tag,4);
   const uint32_t wrong_bank=0x002d0059;
   memcpy(v.payload+0x18c,&wrong_bank,4);C(!gh_effect_r200_attack_emitter_is_bound(e,&v));
   memcpy(v.payload+0x18c,&tag,4);
   const uint32_t dependency=w(m->root.bytes+0x564),wrong_dependency=0x203;
   memcpy(m->root.bytes+0x564,&wrong_dependency,4);C(!gh_effect_r200_attack_emitter_is_bound(e,&v));
   memcpy(m->root.bytes+0x564,&dependency,4);
   const size_t extent=f->entry->resource.file_extent;f->entry->resource.file_extent=0;
   C(!gh_effect_r200_attack_emitter_is_bound(e,&v));f->entry->resource.file_extent=extent;
   C(gh_effect_r200_attack_emitter_is_bound(e,&v));
  }
  gh_effect_emitter_view bad=v;bad.serial++;C(!gh_effect_r200_attack_emitter_is_bound(e,&bad));
  bad=v;bad.part=m->parts+(v.record.bytes[0xbe]?0:1);C(!gh_effect_r200_attack_emitter_is_bound(e,&bad));
  uint8_t copied[0x2f0];memcpy(copied,v.record.bytes,sizeof(copied));bad=v;bad.record.bytes=copied;C(!gh_effect_r200_attack_emitter_is_bound(e,&bad));
 }
 gh_game_scene_aux profile={0};uint32_t clock=0,ratio=0;
 C(!gh_effects_frame_set_speed_00292f38(&g,f->init,&ratio,0x3f800000));
 gh_effects_frame_bindings fb={.storage=cb.storage,.work=&f->work,.init=f->init,.globals=&g,.profile=&profile,.clock=clock_word,.clock_context=&clock,.atan_coeff=camera.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.actors=alias?&actors:NULL};
 const uint32_t unit=0x3f800000;memcpy((uint8_t*)&f->work+0x574,&unit,4);
 gh_game_effects_frame frame={0};uint64_t types=0;unsigned position_checked=0,detached=0,orphan=0,recycled=0,stopped=0;int borrowed=0;
 for(unsigned step=0;step<256;step++){
  gh_effect_status status=gh_game_effects_frame_update_0030f228(&frame,&fb);
  if(status)fprintf(stderr,"step%u frontier%08X stage%u emitter%u/%u ESP%u/%u\n",step,frame.frontier,frame.stage,frame.emitter_index,frame.emitter_stage,frame.esp_index,frame.esp_stage);
  C(!status);
  for(unsigned i=0;i<256;i++){
   gh_effect_emitter_view v;if(gh_effect_create_emitter_at(e,i,&v)||!v.initialized||!(w(v.payload+0x114)&0x800000))continue;
   float matrix[16];C(!gh_effect_node_world_matrix_native(e,1,i,v.serial,matrix,GH_STATIC_BINARY32_REFERENCE,&frontier));
   const unsigned index=v.record.bytes[0xbe];float expected[16];memcpy(expected,m->parts[index].bytes+0x80,64);
   for(unsigned j=12;j<15;j++)C(fabsf(matrix[j]-expected[j])<0.00001f);
   const float *basis=(w(v.record.bytes+4)&0x400000u)?root:expected;
   for(unsigned j=0;j<12;j++)C(fabsf(matrix[j]-basis[j])<0.00001f);position_checked++;
  }
  for(unsigned i=0;i<1024;i++){
   gh_effect_esp_view v;if(gh_effect_create_esp_at(e,i,&v)||!v.initialized)continue;
   C(gh_effect_attack_esp_is_bound(e,&v));types|=UINT64_C(1)<<v.type;
   gh_effect_esp_view bad=v;bad.serial++;C(!gh_effect_attack_esp_is_bound(e,&bad));
   if(v.parent_emitter<0){detached++;gh_effect_emitter_view parent;if(gh_effect_create_emitter_at(e,v.emitter_slot,&parent)||parent.serial!=v.emitter_serial)orphan++;}
  }
  C(!gh_effect_create_actor_has_live_refs(e,&f->entry->object.view,&borrowed));
  if(interrupted&&borrowed&&types==expected_types&&!stopped){
   unsigned selected;C(!gh_game_effect_release_00306200(&cb.storage,&f->entry->object.view,0,2,&frontier,&selected));
   for(unsigned slot=0;slot<1024;slot++){
    gh_effect_esp_view v;if(gh_effect_create_esp_at(e,slot,&v)||!v.initialized)continue;
    C(v.parent_emitter==-1&&gh_effect_r200_attack_esp_is_bound(e,&v));
   }
   stopped=1;
  }
  if(!interrupted&&orphan&&!recycled){
   gh_effect_create_call again={0};
   C(!((alias||room_id==0x100)?gh_effect_create_actor_sequence_model_0014fb48(&again,&request,effect_scale,m):
      gh_effect_create_actor_sequence_in_room_0014fb48(&again,&request,effect_scale,&f->work)));
   C(!gh_game_effect_create_00306528(&again,&cb)&&again.complete);recycled=1;
  }
  if(step>64&&!borrowed){printf("natural release at %u\n",step);break;}
 }
 fprintf(stderr,"member%02X position%u types%llX detached%u emitmask%08X borrowed%d\n",member,position_checked,(unsigned long long)types,detached,w(emit+0x26000),borrowed);
 C(position_checked&&types==expected_types&&detached&&(interrupted?stopped:(orphan&&recycled)));
 C(!gh_effect_create_actor_has_live_refs(e,&f->entry->object.view,&borrowed)&&!borrowed);
 gh_effect_create_forget_on_owner_destroy(e);gh_scene_ray_triangle_state_release(&actors);free(e);free(esp);free(emit);free(elf);free(core);
 gh_test_r200_entry_destroy(f);
 printf("PASS room%04X stamp%02X CORE58:%02X all%u originalrows, actualSEQproducer/scale/owner retry, native detached provenance and natural lifetime\n",room_id,stamp,member,expected_rows);
}

static void run(gh_disc *disc,unsigned stamp,unsigned member,int interrupted)
{
 run_room(disc,0x200,stamp,member,interrupted);
}
int main(int argc,char **argv)
{
 C(argc==2);
 gh_disc *disc;
 C(!gh_disc_open(argv[1],&disc));
 run(disc,1,0x2d,0);
 run(disc,0x11,0x2d,0);
 const unsigned members[]={0x2c,0x5a,0x2b,0x46,0x31};
 for(unsigned i=0;i<5;i++){
  run(disc,0x15,members[i],0);
  if(i<4)run(disc,0x0b,members[i],0);
 }
 run(disc,1,0x2d,1);
 run(disc,0x0b,0x2c,1);
 run(disc,0x15,0x31,1);
 run_room(disc,0x101,5,0x2d,0);
 run_room(disc,0x101,5,0x2d,1);
 run_room(disc,0x101,9,0x2c,0);
 run_room(disc,0x101,9,0x2c,1);
 run_room(disc,0x101,9,0x2b,0);
 run_room(disc,0x101,9,0x2b,1);
 run_room(disc,0x101,9,0x5a,0);
 run_room(disc,0x101,9,0x5a,1);
 run_room(disc,0x101,9,0x46,0);
 run_room(disc,0x101,9,0x46,1);
 run_room(disc,0x101,9,0x31,0);
 run_room(disc,0x101,9,0x31,1);
 /* Both live R101 exchanges issue the same four normal and alternate
  * 144 / 19C trails, even if the attack ends before the EST. */
 for(unsigned interrupted=0;interrupted<2;interrupted++){
  for(unsigned stamp=10;stamp<=11;stamp++){
   run_room(disc,0x101,stamp,0x46,interrupted);
   run_room(disc,0x101,stamp,0x31,interrupted);
  }
  run_room(disc,0x101,21,0x2c,interrupted);
  run_room(disc,0x101,21,0x2b,interrupted);
  run_room(disc,0x101,21,0x5a,interrupted);
  run_room(disc,0x101,21,0x46,interrupted);
 }
 run_room(disc,0x100,11,0x2d,0);
 run_room(disc,0x100,11,0x2d,1);
 run_room(disc,0x100,10,0x2c,0);
 run_room(disc,0x100,10,0x2c,1);
 run_room(disc,0x100,10,0x5a,0);
 run_room(disc,0x100,10,0x5a,1);
 run_room(disc,0x100,10,0x2b,0);
 run_room(disc,0x100,10,0x2b,1);
 run_room(disc,0x100,10,0x46,0);
 run_room(disc,0x100,10,0x46,1);
 gh_disc_close(disc);
 return 0;
}
