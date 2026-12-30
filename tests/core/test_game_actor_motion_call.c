#include "game_actor_motion_call.h"
#include "game_enemy_motion_pair.h"
#include "game_actor_motion_ik.h"
#include "game_actor_sequence.h"
#include "game_effect_release.h"
#include "game_effect_create.h"
#include "game_enemy_factory.h"
#include "game_enemy_model.h"
#include "game_enemy_move.h"
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t rd(const uint8_t*p){uint32_t x;memcpy(&x,p,4);return x;}
static void wr(uint8_t*p,uint32_t x){memcpy(p,&x,4);}
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
typedef struct {gh_effect_release_bindings effects;unsigned calls,completed,block42,block53,block0;int32_t kinds[64];uint32_t modes[64];} bridge;
static gh_actor_motion_status release_effect(void*ctx,const gh_title_player_view*actor,int32_t kind,uint32_t mode,uint32_t*f){bridge*b=ctx;b->calls++;if((kind==42&&b->block42)||(kind==53&&b->block53)||(!kind&&b->block0)){if(kind==42)b->block42=0;else if(kind==53)b->block53=0;else b->block0=0;*f=0x306200;return GH_ACTOR_MOTION_UNSUPPORTED;}
 unsigned slot=0;gh_effect_status e=gh_game_effect_release_00306200(&b->effects,actor,kind,mode,f,&slot);if(e)return GH_ACTOR_MOTION_CALLEE;C(b->completed<64);b->kinds[b->completed]=kind;b->modes[b->completed++]=mode;return GH_ACTOR_MOTION_OK;}
static unsigned attack_emitters(gh_game_effects *effects,int stopped)
{
 unsigned count=0;for(unsigned i=0;i<256;++i){gh_effect_emitter_view v;
  if(!gh_effect_create_emitter_at(effects,i,&v)&&v.initialized&&gh_effect_r200_attack_emitter_is_bound(effects,&v))
   count+=(unsigned)(!!(rd(v.payload+0x114)&0x40000000u)==stopped);}
 return count;
}
static void em02_call(const gh_bundle *room,const uint8_t *data,size_t n,const uint8_t *core,size_t cn,
 const uint8_t *elf,size_t en)
{
 gh_bundle_entry md,tm;C(!gh_enemy_bundle_find(data,n,"MD",1,&md)&&!gh_enemy_bundle_find(data,n,"TM3",1,&tm));
 const size_t rows[]={0x630,0x5c0,0x370,0x378,0x380,0x388};
 for(unsigned target=0;target<6;++target)for(unsigned mirror=0;mirror<2;++mirror)for(unsigned skip=0;skip<2;++skip){
  const unsigned landing=target==1,death=target>=2;
  gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(16*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,room,heap));
  uint8_t raw[GH_EM202_BYTES]={0};gh_title_player_view view;C(!gh_enemy202_construct_00201fa0(raw,sizeof(raw),&view));
  wr(raw+0x2fc,0x02020000);wr(raw+0x564,0x203);raw[0x640]=19;raw[0x641]=0;
  wr(raw+0x2f4,0x00011500);wr(raw+0x16c4,0);raw[0x1650]=0;raw[0x570]=raw[0x571]=255;
  gh_boot_work work={.room=0x100};gh_actor_model model={0};int original;
  C(gh_actor_model_initialize_00149738(&model,&view,&work,&pools,&md,&tm,0,0,GH_STATIC_BINARY32_REFERENCE,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&model.parts_ready);
  gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,en));
  gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
  C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,room));
  bridge observer={.effects={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060,
    .actor_match=gh_effect_create_actor_match,.context=effects}};
  gh_actor_motion_bindings b={.model=&model,.resource=data,.resource_bytes=n,.work=&work,.ik_globals=&ik,.effect=release_effect,.context=&observer};
  gh_actor_motion current={0};const size_t old_motion=rd(data+0x6b0),old_seq=rd(data+0x6b4);
  C(!gh_actor_motion_begin_002a8578(&current,&b,old_motion,old_seq,0)&&current.sequence_valid);
  unsigned kind0=0;const unsigned table=data[old_seq+0x14]|(unsigned)data[old_seq+0x15]<<8;
  const unsigned count=data[old_seq+0x16]|(unsigned)data[old_seq+0x17]<<8;
  for(unsigned i=0;i<count;++i)kind0+=(unsigned)!rd(data+old_seq+table+i*12);C(kind0);
  gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,123);
  gh_effect_create_request request={.bank=0x58,.index=0x2d,.actor=&model.root,.selector=-1};gh_effect_create_call create={0};
  gh_effect_create_bindings eb={.storage=observer.effects,.work=&work,.random=&random,.model=&model};
  C(!gh_effect_create_actor_sequence_in_room_0014fb48(&create,&request,0x3f800000,&work)&&!gh_game_effect_create_00306528(&create,&eb)&&create.complete);
  const unsigned live=attack_emitters(effects,0);C(live==4&&!attack_emitters(effects,1));const gh_game_mt before=random;
  /* All four 58:2D rows stay attached after the original attack.
   * Changing placement data cannot rescue a stale emitter. */
  raw[0x640] = 0xe3;
  raw[0x1650] = 0x79;
  C(attack_emitters(effects, 0) == live);
  for (unsigned i = 0; i < live; i++) {
    gh_effect_emitter_view v;
    C(!gh_effect_create_emitter_at(effects, i, &v) && gh_effect_r200_attack_emitter_is_bound(effects, &v));
    gh_effect_emitter_view stale = v;
    stale.serial++;
    C(!gh_effect_r200_attack_emitter_is_bound(effects, &stale));
    stale = v;
    stale.creator_identity++;
    C(!gh_effect_r200_attack_emitter_is_bound(effects, &stale));
    stale = v;
    stale.part = model.parts + 14;
    C(!gh_effect_r200_attack_emitter_is_bound(effects, &stale));
  }
  raw[0x640] = 19;
  raw[0x1650] = 0;
  wr(raw + 0x2f4, death ? 0x00000102 : landing ? 0x00020801 : 0x00020a01);
  raw[0x17c3] = (uint8_t)mirror;
  wr(raw + 0x548, target ? 0x0000004a : 0x0006004a);
  wr(raw + 0x17b4, death ? 10 : 0);
  const size_t row = rows[target], motion = rd(data + row), seq = rd(data + row + 4);
  gh_actor_motion_call call = {0};
  const uint32_t blend_frames = death     ? 5
                                : landing ? 3
                                          : 0,
                 duration = death     ? 0x40a00000
                            : landing ? 0x40400000
                                      : 0;
  observer.block0=1;const unsigned attempts=observer.calls;
   C(!gh_actor_motion_call_open_parameters_002a8578(&call,&current,&b,motion,seq,0,blend_frames,(uint16_t)(mirror*2),!skip));
  if(skip){
   C(!gh_actor_motion_call_step_002a8578(&call)&&call.complete&&observer.calls==attempts&&attack_emitters(effects,0)==live);
  }else{
   C(gh_actor_motion_call_step_002a8578(&call)==GH_ACTOR_MOTION_UNSUPPORTED&&call.frontier==0x306200&&
    !call.complete&&current.sequence_valid&&current.sequence_offset==old_seq&&current.motion.offset==old_motion&&
    attack_emitters(effects,0)==live&&!attack_emitters(effects,1));
   C(!gh_actor_motion_call_step_002a8578(&call)&&call.complete&&!attack_emitters(effects,0)&&attack_emitters(effects,1)==live);
  }
  C(current.complete&&current.sequence_valid&&current.sequence_offset==seq&&current.motion.offset==motion&&
     current.flags==mirror*2&&raw[0x434]==mirror*2&&rd(raw+0x438)==duration&&rd(raw+0x43c)==duration&&
     rd(raw+0x548)==(target?0x0000004au:0x0006004au)&&!memcmp(&before,&random,sizeof(before)));
  unsigned complete_calls=observer.calls;wr(raw+0x430,0x40e00000);
  C(!gh_actor_motion_call_step_002a8578(&call)&&observer.calls==complete_calls&&rd(raw+0x430)==0x40e00000);
  if(mirror&&!skip){
   uint8_t saved[GH_EM202_BYTES];memcpy(saved,raw,sizeof(saved));
    for(unsigned negative=0;negative<(death?22u:landing?20u:18u);++negative){
     memcpy(raw,saved,sizeof(saved));gh_actor_motion_bindings next=b;size_t m=motion,q=seq;uint32_t start=0,blend=blend_frames;uint16_t flags=2;
    model.native_identity=&model;model.root.original_vtable214=0x4479c8;model.script.bytes=md.bytes;
    if(negative==0)work.room=0x101;if(negative==1)raw[0x640]=18;if(negative==2)wr(raw+0x564,0x200);
    if(negative==3)raw[0x1650]=5;if(negative==4)wr(raw+0x16c4,6);if(negative==5)raw[0x2f6]=1;
    if(negative==6)raw[0x2f7]=1;if(negative==7)raw[0x17c3]=0;if(negative==8)flags=0x42;
    if(negative==9)blend=1;if(negative==10)start=0x3f800000;if(negative==11)q=SIZE_MAX;
    if(negative==12)m=rd(data+0x628);if(negative==13)model.native_identity=NULL;
    if(negative==14)model.root.original_vtable214=0;if(negative==15)wr(raw+0x214,0);
    if(negative==16)model.script.bytes=md.bytes+4;if(negative==17)wr(raw+0x2fc,0x02010000);
     if(negative==18)wr(raw+0x548,0x0001004a);if(negative==19)wr(raw+0x2f4,0x00020a01);
     if(negative==20)wr(raw+0x17b4,9);if(negative==21)q=rd(data+(row==0x388?0x370:row+8)+4);
    gh_actor_motion_call denied={0};C(gh_actor_motion_call_open_parameters_002a8578(&denied,&current,&next,m,q,start,blend,flags,1)&&
      !denied.active&&observer.calls==complete_calls&&current.sequence_offset==seq&&rd(raw+0x430)==0x40e00000);
    work.room=0x100;
   }
   memcpy(raw,saved,sizeof(saved));model.native_identity=&model;model.root.original_vtable214=0x4479c8;model.script.bytes=md.bytes;
    if(!target){
    /* The same original276468 mirror2 is already required in phase0,
    * whose blend3 still captures real same-part matrices and IK globals. */
   wr(raw+0x2f4,0x00000a01);gh_actor_motion_call opening={0};
   C(!gh_actor_motion_call_open_parameters_002a8578(&opening,&current,&b,rd(data+0x628),rd(data+0x62c),0,3,2,1)&&
     !gh_actor_motion_call_step_002a8578(&opening)&&opening.complete&&current.flags==2&&
     rd(raw+0x438)==0x40400000&&rd(raw+0x43c)==0x40400000&&!memcmp(&before,&random,sizeof(before)));
    }
  }
  /* End this isolated effects owner after proving the actual stop requests;
   * this is host teardown, not a claim that asynchronous ESTs were freed. */
  gh_effect_create_forget_on_owner_destroy(effects);
  C(!gh_actor_model_release(&model)&&!gh_game_room_pools_release(&pools)&&!gh_heap_destroy(heap));
  free(effects);free(esp);free(emit);
 }
  puts("PASS real EM02 MD1 rows628/630/5C0/370/378/380/388 mirror0+1: old SEQ and4 real58:2D EST stop requests, unavailable C1 release retries once, C0 retainsEST control, zero-blend/recoil/landing3/death5 retainmirror2,18+20+4x22 rejects, unchanged HP/MT");
}
typedef struct {gh_actor_model *model;unsigned calls;} em03_66_sound_probe;
/* Logical SEQ consumer only: real sequence/resource/cursor normalization,
 * no PCM or physical audio equivalence is asserted by this component. */
static gh_actor_motion_status em03_66_sound(void *opaque,const gh_motion_sound_request *q,
 uint32_t *handle,uint32_t *frontier)
{
 em03_66_sound_probe *probe=opaque;gh_sequence_sound_proof proof;
 C(q->model==probe->model&&gh_actor_motion_sequence_sound_proof(q,&proof)&&!proof.variations);
 C(proof.source_program==0xaa||proof.source_program==0||proof.source_program==0x0d||
   proof.source_program==0x11||proof.source_program==0xb4||proof.source_program==0x8d);
 if(proof.source_program==0xaa)C(q->bank==1&&q->program==0x11);
 else C(q->bank==proof.source_bank&&q->program==proof.source_program);
 ++probe->calls;*handle=0;*frontier=0;return GH_ACTOR_MOTION_OK;
}
#include "game_ray_static.h"
#include "r104_wall_fixture.inc"

static void em03_approach_release(gh_disc *disc,const uint8_t *elf,size_t en,
 const uint8_t *core,size_t cn)
{
 size_t rn,n;uint8_t *room_data=load(disc,"st1/r104.dat",&rn),*data=load(disc,"em/em03.dat",&n);
 gh_bundle room;gh_heap *heap;gh_room_pools pools={0};
 C(!gh_bundle_open(room_data,rn,&room)&&!gh_heap_create(32*1024*1024,&heap)&&
   !gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*objects;int added;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&objects)&&
   !gh_stage_slots_reset(&gs,heap)&&!gh_stage_slots_reset(&rs,heap)&&
   !gh_game_objects_add_pinned_001fece0(objects,0x203,data,n,&added)&&added&&
   !gh_game_objects_set_file_extent(objects,0x203,data,n));
 gh_game_init_state *init=calloc(1,sizeof(*init));gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));C(init&&enemy);
 gh_game_init_state_initialize(init);C(!gh_game_enemy_reset_00290230(init));
 gh_boot_work work={.room=0x104,.canonical_rate574=1};float rate=1;uint32_t fog=0;
 wr((uint8_t *)&work+0x5e4,0x20000000);wr((uint8_t *)&work+0x55c,0x3f800000);
 uint8_t saved[GH_CORE_SAVE_BYTES]={0},scenario=0,serial=255;
 gh_enemy_entry_bindings eb={.init=init,.pools=&pools,.global_objects=global,.room_objects=objects,
   .work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=&fog,.save={saved,sizeof(saved)},
   .scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE};
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&room));
 eb.effects=effects;
 const gh_enemy_request request={.object_kind=0x203,.dependency_kind=0x250,.flags=0x80000};int original;
 gh_actor_model_status created=gh_enemy_entry_002905d0(&enemy->entry,&eb,&request,0,0,&original);
 C((created==GH_ACTOR_MODEL_OK||created==GH_ACTOR_MODEL_UNSUPPORTED)&&enemy->entry.published);
 gh_actor_model *model=&enemy->entry.initialize.model.model;C(gh_enemy_entry_model_is_registered(model));
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,en));
 bridge observer={.effects={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060,
   .actor_match=gh_effect_create_actor_match,.context=effects}};
 gh_actor_motion *motion=&enemy->motion.motion;
 gh_actor_motion_bindings b={.model=model,.resource=data,.resource_bytes=n,.work=&work,.ik_globals=&ik,
   .effect=release_effect,.context=&observer};
 enemy->b.entry=eb;enemy->b.canonical_rate=&rate;enemy->stage=13;
 uint8_t player_data[GH_TITLE_PLAYER_BYTES];gh_title_player_view player;
 C(!gh_title_player_construct_00107e40(player_data,sizeof(player_data),&player));
 for(unsigned phase=0;phase<=4;phase+=2){
  uint8_t *p=model->root.bytes;wr(p+0x2f4,(phase<<16)|0x0b00u);wr(p+0x5a8,0x3f800000);
  p[0x17c3]=0;p[0x570]=p[0x571]=255;
  memset(motion,0,sizeof(*motion));
  C(!gh_actor_motion_begin_002a8578(motion,&b,rd(data+0x1934),rd(data+0x1938),0));
  /* A real pending kind0 release, using the existing effect consumer. */
  p[0x570]=p[0x571]=0;wr(p+0x574,2);observer.block0=1;
  const unsigned completed=observer.completed;
  const uint32_t hp=rd(p+0x548);
  gh_game_mt_seed_0030f2b0(&init->random,123);const gh_game_mt before=init->random;
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x215d40,.substate67_stage=170,.substate67_phase=(uint8_t)phase};
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player,elf,en);
  C(status&&move.frontier==0x306200&&move.substate67_motion.release_previous&&
    !move.substate67_motion.complete&&motion->motion.offset==rd(data+0x1934)&&
    !memcmp(&before,&init->random,sizeof(before)));
  status=gh_enemy202_move_00208be0(&move,enemy,&player,elf,en);
  fprintf(stderr,"EM03 approach phase%u status%u pc%08X stage%u release%u completed%u\n",
    phase,(unsigned)status,move.frontier,move.substate67_stage,move.substate67_motion.release_previous,observer.completed-completed);
  C(move.substate67_motion.complete&&motion->original_call.complete&&motion->original_call.release_previous&&
    motion->motion.offset==rd(data+0x1934+phase*4)&&motion->sequence_offset==rd(data+0x1938+phase*4)&&
    observer.completed>completed&&p[0x570]==255&&p[0x571]==255&&rd(p+0x548)==hp);
  gh_actor_motion_call retire={0};
  C(!gh_actor_motion_call_open_release_002a84a8(&retire,motion,release_effect,&observer)&&
    !gh_actor_motion_call_release_step_002a84a8(&retire));
 }
 /* Exact post-selection BIND boundary of24FFAC/2505C8, using this same
  * registered R104 owner, real resources and original306200 consumer. */
 for(unsigned landing=0;landing<2;++landing)for(unsigned index=0;index<3;++index)for(unsigned mirror=0;mirror<2;++mirror){
  uint8_t *p=model->root.bytes;
  const unsigned row=(landing?0xa10u:0x9f8u)+8u*index;
  wr(p+0x2f4,landing?0x00020301u:0x0301u);wr(p+0x17b4,80);p[0x17c3]=(uint8_t)mirror;
  wr(p+0x16d0,rd(p+0x16d0)|0x04001000u);p[0x570]=p[0x571]=255;
  memset(motion,0,sizeof(*motion));
  C(!gh_actor_motion_begin_002a8578(motion,&b,rd(data+0x1934),rd(data+0x1938),0));
  p[0x570]=p[0x571]=0;wr(p+0x574,2);observer.block0=1;
  const unsigned completed=observer.completed;const uint32_t hp=rd(p+0x548);
  gh_game_mt_seed_0030f2b0(&init->random,123);const gh_game_mt before=init->random;
  gh_enemy202_move move={.stage=8,.pending_ai_pc=0x24f638,.state1_phase=13,.reaction_resource_offset=(uint16_t)row};
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player,elf,en);
  fprintf(stderr,"EM03 heavy row%X mirror%u first status%u pc%08X C%u stage%u\n",
    row,mirror,(unsigned)status,move.frontier,move.substate67_motion.release_previous,move.state1_phase);
  C(status&&move.frontier==0x306200&&move.substate67_motion.release_previous&&
    !move.substate67_motion.complete&&motion->motion.offset==rd(data+0x1934)&&
    !memcmp(&before,&init->random,sizeof(before)));
  status=gh_enemy202_move_00208be0(&move,enemy,&player,elf,en);
  fprintf(stderr,"EM03 heavy row%X mirror%u resumed status%u pc%08X phase%u complete%u\n",
    row,mirror,(unsigned)status,move.frontier,move.state1_phase,move.substate67_motion.complete);
  C(move.substate67_motion.complete&&motion->original_call.complete&&motion->original_call.release_previous&&
    motion->motion.offset==rd(data+row)&&motion->sequence_offset==rd(data+row+4)&&
    motion->start_frame_bits==0&&motion->blend_frames==(landing?5u:2u)&&motion->flags==(mirror?2:0)&&
    observer.completed>completed&&rd(p+0x548)==hp&&!memcmp(&before,&init->random,sizeof(before)));
  gh_actor_motion_call retire={0};
  C(!gh_actor_motion_call_open_release_002a84a8(&retire,motion,release_effect,&observer)&&
    !gh_actor_motion_call_release_step_002a84a8(&retire));
 }
 /* Shared23A950: real registered EM03 MD0, original rows and native SEQ.
  * This component exercises selection, C1 release/retry and all authored
  * samples. It does not substitute for the complete live Move terrain tail. */
 unsigned seeds[3]={0};
 for(unsigned seed=1;seed<1000&&(!seeds[0]||!seeds[1]||!seeds[2]);++seed){
  gh_game_mt probe;uint32_t draw;gh_game_mt_seed_0030f2b0(&probe,seed);
  C(!gh_game_mt_next_0030f348(&probe,&draw));if(!seeds[draw%3])seeds[draw%3]=seed;
 }
 C(seeds[0]&&seeds[1]&&seeds[2]);observer.completed=observer.calls=0;
 em03_66_sound_probe sound_probe={.model=model};b.sound=em03_66_sound;b.sound_context=&sound_probe;
 for(unsigned choice=0;choice<5;++choice)for(unsigned mirror=0;mirror<2;++mirror){
  static const unsigned rows[]={0xc00,0xc18,0xc20,0xc20,0xc20};
  const unsigned variant=choice<3?0:choice-2,row=rows[choice],delta=variant==2?8:4;
  uint8_t *p=model->root.bytes;
  wr(p+0x2f4,(variant<<24)|0x6600);wr(p+0x16d0,0x24200002);
  p[0x17c3]=(uint8_t)mirror;p[0x570]=p[0x571]=255;wr(p+0x6ec,0);p[0x424]=p[0x425]=0;
  memset(motion,0,sizeof(*motion));
  /* QA6674 retains the unmirrored grab C1;276468 independently supplies
   * the next66 mirror. Do not invent a cold zero-blend mirrored grab. */
  C(!gh_actor_motion_begin_002a8578(motion,&b,rd(data+0x1908),rd(data+0x190c),0));
  p[0x570]=p[0x571]=0;wr(p+0x574,2);observer.block0=1;
  const unsigned completed=observer.completed;const uint32_t hp=rd(p+0x548);
  gh_game_mt_seed_0030f2b0(&init->random,choice<3?seeds[choice]:123);
  gh_game_mt expected=init->random;uint32_t draw;
  if(!variant){C(!gh_game_mt_next_0030f348(&expected,&draw));C(draw%3==choice);}
  /* A missing rate is an explicit component seam after the new C1 binds. */
  enemy->b.canonical_rate=NULL;
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x23a950};
  const gh_game_mt initial=init->random;
  for(unsigned bad=0;bad<9;++bad){
   gh_enemy202_move rejected=move;const unsigned calls=observer.calls;
   const gh_enemy_request request_before=enemy->entry.request;
   const uint16_t room_before=work.room;const size_t bytes_before=motion->b.resource_bytes;
   if(bad==0)work.room=0x103;
   if(bad==1)enemy->entry.request.dependency_kind=0x251;
   if(bad==2)wr(p+0x564,0x251);
   if(bad==3)motion->b.borrowed_resource_snapshot_known=1;
   if(bad==4){p[0x2fe]=2;p[0x2ff]=2;}
   if(bad==5)p[0x2f6]=2;
   if(bad==6)p[0x2f7]=3;
   if(bad==7)p[0x17c3]=2;
   if(bad==8)--motion->b.resource_bytes;
   C(gh_enemy202_move_00208be0(&rejected,enemy,&player,elf,en)&&rejected.frontier==0x23a950&&
     observer.calls==calls&&!memcmp(&initial,&init->random,sizeof(initial))&&
     motion->motion.offset==rd(data+0x1908)&&!(rd(p+0x16d0)&0x400));
   work.room=room_before;enemy->entry.request=request_before;wr(p+0x564,0x250);
   motion->b.borrowed_resource_snapshot_known=0;motion->b.resource_bytes=bytes_before;
   p[0x2fe]=3;p[0x2ff]=2;p[0x2f6]=0;p[0x2f7]=(uint8_t)variant;p[0x17c3]=(uint8_t)mirror;
  }
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player,elf,en);
  C(status&&move.frontier==0x306200&&move.substate67_stage==201&&
    move.reaction_resource_offset==row&&move.substate67_phase==delta&&
    move.substate67_motion.release_previous&&!move.substate67_motion.complete&&
    motion->motion.offset==rd(data+0x1908)&&!memcmp(&expected,&init->random,sizeof(expected)));
  /* Mutating a queued pair, its mirror or captured own resource must fail
   * before any old-SEQ callback, motion rebind or additional MT draw. */
  for(unsigned bad=0;bad<3;++bad){
   gh_enemy202_move rejected=move;const unsigned calls=observer.calls;
   if(!bad)rejected.substate67_motion.candidate_offset++;
   if(bad==1)p[0x17c3]^=1;
   if(bad==2)rejected.substate67_motion.next.resource_bytes--;
   C(gh_enemy202_move_00208be0(&rejected,enemy,&player,elf,en)&&rejected.frontier==0x23a950&&
     observer.calls==calls&&!memcmp(&expected,&init->random,sizeof(expected)));
   if(bad==1)p[0x17c3]^=1;
  }
  status=gh_enemy202_move_00208be0(&move,enemy,&player,elf,en);
  C(status&&move.frontier==0x157c18&&move.substate67_motion.complete&&
    motion->original_call.complete&&motion->original_call.release_previous&&
    motion->motion.offset==rd(data+row)&&motion->sequence_offset==rd(data+row+delta)&&
    !motion->start_frame_bits&&motion->blend_frames==3&&motion->flags==2*mirror&&
    observer.completed>completed&&rd(p+0x548)==hp&&
    (rd(p+0x16d0)&0x400)&&!memcmp(&expected,&init->random,sizeof(expected)));
  /* A later Move resumes phase1 from the completed own C1, independently
   * of the preceding Move's private selection storage. */
  gh_enemy202_move continuation={.stage=10,.pending_ai_pc=0x23a950};
  const unsigned calls=observer.calls;
  C(gh_enemy202_move_00208be0(&continuation,enemy,&player,elf,en)&&continuation.frontier==0x157c18&&
    observer.calls==calls&&!memcmp(&expected,&init->random,sizeof(expected)));
  const gh_actor_motion_invocation issued=motion->original_call;
  for(unsigned bad=0;bad<4;++bad){
   gh_enemy202_move rejected={.stage=10,.pending_ai_pc=0x23a950};
   if(!bad)motion->original_call.release_previous=0;
   if(bad==1)motion->original_call.blend_frames=10;
   if(bad==2)motion->original_call.start_frame_bits=0x3f800000;
   if(bad==3)--motion->original_call.resource_bytes;
   C(gh_enemy202_move_00208be0(&rejected,enemy,&player,elf,en)&&rejected.frontier==0x23a950&&
     observer.calls==calls&&!memcmp(&expected,&init->random,sizeof(expected)));
   motion->original_call=issued;
  }
  /* Sample every frame with the production reader. C20's authored Give
   * interval12..22 and terrain interval23..74 are both observable, along
   * with exactly two original CORE58:02 records at5 and23. */
  unsigned give=0,pitch=0,effects_seen=0;int ended=0;sound_probe.calls=0;wr(p+0x420,0);
  for(unsigned frame=0;frame<160&&!ended;++frame){
   uint32_t pc=0;C(!gh_actor_motion_step_00157c18(motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc));
   const unsigned flags=p[0x3ac]|(unsigned)p[0x3ad]<<8;
   give+=!!(flags&1);pitch+=!!(flags&8);
   const unsigned count=p[0x3ae]|(unsigned)p[0x3af]<<8;
   for(unsigned i=0;i<count;++i){const uint8_t *rec=p+0x3b0+12*i;
    C(rec[0]==0x58&&rec[1]==2&&!rec[8]&&rec[9]==1&&rd(rec+4)==UINT32_MAX);++effects_seen;}
  }
  C(ended&&((row==0xc20)?(give&&pitch&&effects_seen==2):(!give&&!pitch&&!effects_seen))&&
    sound_probe.calls==(row==0xc00?0u:row==0xc18?6u:delta==4?9u:8u)&&
    !memcmp(&expected,&init->random,sizeof(expected))&&rd(p+0x548)==hp);
  /* Real endpoint, DECIDE retry: the missing canonical rate proves
   * this path cannot sample again. +738 pauses before chooser draws. */
  {
    C(gh_actor_motion_ended_sample(motion));
    const uint32_t saved738 = rd(p + 0x738), saved27c = rd(p + 0x27c);
    uint8_t sample[0x138];
    memcpy(sample, p + 0x310, sizeof(sample));
    const gh_actor_motion sampled = *motion;
    const gh_game_mt sampled_mt = init->random;
    const unsigned callback_calls = observer.calls, callback_completed = observer.completed;
    const unsigned sampled_sounds = sound_probe.calls;
    wr(p + 0x738, 1);
    gh_enemy202_move paused = {.stage = 10,
                               .pending_ai_pc = 0x23a950,
                               .substate67_stage = 203,
                               .reaction_resource_offset = (uint16_t)row,
                               .substate67_phase = (uint8_t)delta};
    for (unsigned retry = 0; retry < 2; ++retry) {
      C(gh_enemy202_move_00208be0(&paused, enemy, &player, elf, en) && paused.frontier == 0x1d0408 &&
        paused.substate67_stage == 203 && !memcmp(&sampled, motion, sizeof(sampled)) &&
        !memcmp(sample, p + 0x310, sizeof(sample)) && rd(p + 0x27c) == saved27c &&
        !memcmp(&sampled_mt, &init->random, sizeof(sampled_mt)) && observer.calls == callback_calls &&
        observer.completed == callback_completed && sound_probe.calls == sampled_sounds);
    }
    /* A flag alone is not an endpoint receipt. A changed original call
    * must not inherit the real sample. Reject before reaching +738. */
    for (unsigned bad = 0; bad < 4; ++bad) {
      gh_enemy202_move rejected = paused;
      if (bad == 0)
        p[0x436] = 0;
      if (bad == 1) {
        p[0x436] = 1;
        wr(p + 0x430, 0);
      }
      if (bad == 2)
        ++motion->original_call.candidate_offset;
      if (bad == 3)
        motion->original_call.release_previous = 0;
      const gh_actor_motion malformed = *motion;
      uint8_t rejected_sample[sizeof(sample)];
      memcpy(rejected_sample, p + 0x310, sizeof(sample));
      C(gh_enemy202_move_00208be0(&rejected, enemy, &player, elf, en) && rejected.frontier != 0x1d0408 &&
        rejected.substate67_stage == 203 && !memcmp(&malformed, motion, sizeof(malformed)) &&
        !memcmp(rejected_sample, p + 0x310, sizeof(rejected_sample)) && rd(p + 0x27c) == saved27c &&
        !memcmp(&sampled_mt, &init->random, sizeof(sampled_mt)) && observer.calls == callback_calls &&
        observer.completed == callback_completed && sound_probe.calls == sampled_sounds);
      *motion = sampled;
      memcpy(p + 0x310, sample, sizeof(sample));
    }
    wr(p + 0x738, saved738);
  }
  gh_actor_motion_call retire={0};
  C(!gh_actor_motion_call_open_release_002a84a8(&retire,motion,release_effect,&observer)&&
    !gh_actor_motion_call_release_step_002a84a8(&retire));
 }
 enemy->b.canonical_rate=&rate;
 puts("PASS registered R10423A950 all3 random outcomes+fixedv1/v2, mirrors, one/zeroMT, pendingC1 negatives/retry and complete native SEQ samples; terrain-tail live verification separate");
 check_r104_wall(disc,enemy,&player,&b,&observer,&room,elf,en);
 C(!gh_enemy_entry_abort_prefix(&enemy->entry));
 gh_game_objects_destroy(objects);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_destroy(heap));
 free(init);free(enemy);free(effects);free(esp);free(emit);free(data);free(room_data);
 puts("PASS registered R104 EM03 approach three original C1 rows and real oldSEQ/pending release consumer retry");
 puts("PASS registered R104 heavy recoil six original rows, blend2/5, mirror0/1 and actual C1 consumer pause/retry; component BIND boundary only");
}

int main(int argc,char**argv){C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t rn,n,cn,emn;uint8_t*r=load(d,"st1/r100.dat",&rn),*data=load(d,"pl/pl00.dat",&n),*core=load(d,"etc/core.dat",&cn);size_t en=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(en),*em=load(d,"em/em02.dat",&emn);C(elf&&!gh_disc_read_boot_elf(d,0,elf,en));em03_approach_release(d,elf,en,core,cn);gh_disc_close(d);
 gh_bundle room,bundle;gh_bundle_entry md,texture;C(!gh_bundle_open(r,rn,&room)&&!gh_bundle_open(data,n,&bundle)&&!gh_bundle_find(&bundle,"MD",0,&md)&&!gh_bundle_find(&bundle,"TM3",0,&texture));em02_call(&room,em,emn,core,cn,elf,en);free(em);gh_heap*heap;C(!gh_heap_create(16*1024*1024,&heap));gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view view;C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&view));gh_boot_work work={0};gh_actor_model model={0};int original;C(gh_actor_model_initialize_00149738(&model,&view,&work,&pools,&md,&texture,0,0,GH_STATIC_BINARY32_REFERENCE,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&model.parts_ready);
 gh_game_effects*effects=calloc(1,sizeof(*effects));uint8_t*a=calloc(1,0x100180),*b=calloc(1,0x26060);C(a&&b&&effects&&!gh_game_effects_initialize_00305a68(effects,a,0x100180,b,0x26060,core,cn,&room));bridge observer={.effects={.effects=effects,.esp=a,.esp_bytes=0x100180,.emitters=b,.emitter_bytes=0x26060}};gh_motion_ik_globals globals={0};C(!gh_motion_ik_globals_from_elf(&globals,elf,en));gh_actor_motion current={0};gh_actor_motion_bindings bindings={.model=&model,.resource=data,.resource_bytes=n,.work=&work,.effect=release_effect,.context=&observer,.ik_globals=&globals};size_t motion=rd(data+0x28),seq=rd(data+0x2c);
 C(!gh_actor_motion_begin_002a8578(&current,&bindings,motion,motion,0)&&current.complete&&!current.sequence_valid&&observer.completed==1); /* cold570kind0 realcold306200 scan */
 gh_actor_motion_call call={0};C(!gh_actor_motion_call_open_002a8578(&call,&current,&bindings,motion,seq,0));C(!gh_actor_motion_call_step_002a8578(&call)&&call.complete&&current.complete&&current.sequence_valid&&current.sequence_offset==seq);
 C(current.original_call.complete&&current.original_call.release_previous&&
   current.original_call.model==&model&&current.original_call.resource==data&&
   current.original_call.motion_offset==motion&&current.original_call.candidate_offset==seq);
 wr(raw+0x430,0x40e00000);C(!gh_actor_motion_call_step_002a8578(&call)&&rd(raw+0x430)==0x40e00000); /* retryofcompletedcall, notnewinvocation */
 C(!gh_actor_motion_call_open_002a8578(&call,&current,&bindings,motion,seq,0));C(!gh_actor_motion_call_step_002a8578(&call)&&!rd(raw+0x430)); /* identicalNEWcall resetsframe */
 /* ExplicitmodifiedSEQ release-list fixture insidealreadyloadedprivateDAT.
  * SourceISO untouched; one-1 skip, thenkind42(mode2), scalar570kind53(mode0). */
 uint8_t saved[56];memcpy(saved,data+seq,56);data[seq+0x14]=0x20;data[seq+0x15]=0;data[seq+0x16]=2;data[seq+0x17]=0;wr(data+seq+0x20,UINT32_MAX);wr(data+seq+0x2c,42);data[seq+0x36]=2;raw[0x570]=53;raw[0x571]=0;wr(raw+0x574,0);observer.block42=observer.block53=1;unsigned completed=observer.completed;
 /* A nonadjacent candidate and two pauses in the previous release.
  * The row is unavailable on resume. Only the original call may supply it. */
 uint8_t pair[12] = {0};
 wr(pair, (uint32_t)motion);
 wr(pair + 4, UINT32_MAX);
 wr(pair + 8, (uint32_t)motion);
 call = (gh_actor_motion_call){0};
 C(bind_enemy_pair_002a8578(&call, &current, pair, 8, 0, 10, 0, 1) == GH_ACTOR_MOTION_UNSUPPORTED &&
   call.motion_offset == motion && call.candidate_offset == motion && call.frontier == 0x306200 &&
   call.index == 1 && current.complete && current.sequence_valid && observer.completed == completed &&
   raw[0x570] == 53);
 C(!current.original_call.complete);
 C(gh_actor_motion_call_open_002a8578(&call,&current,&bindings,motion,motion,0)==GH_ACTOR_MOTION_BUSY);wr(data+seq+0x2c,99);
 C(bind_enemy_pair_002a8578(&call, &current, NULL, 0, 0, 0, 0, 0) == GH_ACTOR_MOTION_UNSUPPORTED &&
   call.stage == 1 && call.pending_kind == 53 && current.sequence_valid &&
   observer.completed == completed + 1 && observer.kinds[completed] == 42 &&
   observer.modes[completed] == 2);
 C(!current.original_call.complete);
 raw[0x570] = 88;
 wr(raw + 0x574, 2);
 C(!bind_enemy_pair_002a8578(&call, &current, NULL, 0, 0, 0, 0, 0) && call.complete && current.complete &&
   !current.sequence_valid && observer.completed == completed + 2 && observer.kinds[completed + 1] == 53 &&
   observer.modes[completed + 1] == 0 && raw[0x570] == 255 && raw[0x571] == 255 && rd(raw + 0x574) == 2);
 C(current.original_call.complete && current.original_call.release_previous &&
   current.original_call.blend_frames == 10);
 for(unsigned retry=0;retry<8;retry++){C(!gh_actor_motion_call_step_002a8578(&call));C(observer.completed==completed+2);}
 C(current.b.model==&model&&current.b.resource==data&&current.motion.offset==motion);memcpy(data+seq,saved,56);
 /* A direct constructor rebind, including the same-shaped pair, cannot
  * borrow evidence from the previous completed explicit invocation. */
 current.bound=0;current.complete=0;current.stage=0;
 C(!gh_actor_motion_begin_002a8578(&current,&bindings,motion,motion,0)&&
   current.complete&&!current.original_call.complete);
 C(!gh_actor_motion_call_open_parameters_002a8578(&call,&current,&bindings,motion,motion,0,0,0,0)&&
   !gh_actor_motion_call_step_002a8578(&call)&&current.original_call.complete&&
   !current.original_call.release_previous);
 C(!gh_actor_model_release(&model)&&!gh_game_room_pools_release(&pools)&&!gh_heap_destroy(heap));free(effects);free(a);free(b);free(r);free(data);free(core);free(elf);puts("PASS SAME motion owner explicitnewcall vsretry, realR100/core cold306200 provider, oldSEQ/570 orderedrelease, injectedunavailableprefix retainsoriginalarguments/oldowner, actualrebind/IKcomplete; positiveSEQlist isexplicitfixture");return 0;}
