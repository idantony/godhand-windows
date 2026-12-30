#include "game_player_frame.h"
#include "game_player_root_delta.h"
#include "game_roulette.h"
#include "../../src/assets/elf_file_span.h"
#include "game_player_idle_input.h"
#include "game_enemy_factory.h"
#include "game_actor_motion_call.h"
#include "game_actor_motion_ik.h"
#include "game_effect_create.h"
#include "game_esp_create.h"
#include "game_effects_frame.h"
#include "game_camera_envelope.h"
#include "game_hitarea_frame.h"
#include "game_collision_pair_queries.h"
#include "game_scene_exit_leaves.h"
#include "game_om307.h"
#include "game_om_initialize.h"
#include "game_om346.h"
#include "game_om322.h"
#include "game_om323.h"
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#include <math.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL %d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t w(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static void put(void*p,uint32_t n){memcpy(p,&n,4);}
#include "player_retained_fall_fixture.inc"
#include "r101_short_death_fixture.inc"
#include "short_grab_death_fixture.inc"
#include "paired_grab_death_fixture.inc"
#include "r101_dying_dispatch_fixture.inc"
/* Optional ISO-backed regression. The ordinary ELF-only entry remains useful
 * for guards; this path uses original models, SEQ and live EST constructors. */
typedef struct {
 gh_actor_motion motion;gh_actor_motion_call call;gh_actor_motion_bindings bindings;
 gh_effect_release_bindings effects;unsigned attempts,released,blocked;
} grab_release_probe;
static gh_actor_motion_status grab_release_effect(void *opaque,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *pc)
{
 grab_release_probe *p=opaque;++p->attempts;
 if(!kind&&!p->blocked){p->blocked=1;*pc=0x306200;return GH_ACTOR_MOTION_UNSUPPORTED;}
 unsigned slot=0;
 if(gh_game_effect_release_00306200(&p->effects,actor,kind,mode,pc,&slot))
  return GH_ACTOR_MOTION_CALLEE;
 ++p->released;return GH_ACTOR_MOTION_OK;
}
static gh_player_init_status grab_release_begin(void *opaque,const gh_player_motion_request *r,
 uint32_t *pc)
{
 grab_release_probe *p=opaque;C(r->release_previous_sequence==1);
 if(!p->call.active){
  p->bindings.resource=r->resource;p->bindings.resource_bytes=r->resource_bytes;
  const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(&p->call,
   &p->motion,&p->bindings,r->motion_offset,r->sequence_candidate_offset,
   r->start_frame_bits,r->blend_frames,r->flags,r->release_previous_sequence);
  if(status){*pc=p->call.frontier;return GH_PLAYER_INIT_UNSUPPORTED;}
 }
 const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(&p->call);
 *pc=p->call.frontier;return status?GH_PLAYER_INIT_UNSUPPORTED:GH_PLAYER_INIT_OK;
}
static uint8_t *grab_release_load(gh_disc *disc,const char *path,size_t *size)
{
 size_t index;gh_disc_entry entry;
 C(!gh_disc_find(disc,path,&index)&&!gh_disc_entry_at(disc,index,&entry));
 uint8_t *bytes=malloc(*size=(size_t)entry.size);
 C(bytes&&!gh_disc_read(disc,index,0,bytes,*size));return bytes;
}
typedef struct {
 const gh_title_player_view *owner;
 unsigned calls;
} wake_effect_probe;

static gh_player_frame_status begin_wake_effect(void *context,const gh_player_frame_effect_request *r,
 uint32_t *frontier)
{
 wake_effect_probe *probe=context;
 C(r->actor==probe->owner&&!r->parameter_bits&&r->kind==0x4d&&!r->mode&&r->selector==-1);
 const gh_effect_create_request request={.bank=r->parameter_bits,.index=(uint32_t)r->kind,
  .actor=r->actor,.mode=(int32_t)r->mode,.selector=r->selector};
 gh_effect_create_call call={0};
 C(!gh_effect_create_actor_sequence_0014fb48(&call,&request,r->sequence_scale));
 C(call.active&&call.configuration_nested_scale==w(r->actor->bytes+0x114));
 ++probe->calls;*frontier=0x3066d0;
 return GH_PLAYER_FRAME_UNSUPPORTED;
}

static void test_wake_effect_sequence(const uint8_t *pl,size_t bytes)
{
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);
 gh_boot_work work={0};
 gh_game_title_player player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
 C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 put(raw+0x2fc,0x01000000);put(raw+0x2f4,0x01010401);put(raw+0x114,0x3f800000);
 raw[0x3ae]=1;raw[0x3b1]=0x4d;raw[0x3b8]=0xff;raw[0x3b9]=7;
 gh_actor_model model={.root=player.view};wake_effect_probe probe={.owner=&player.view};
 C(bytes>=0x524);
 const gh_player_frame_bindings b={.player=&player,.init=init,.work=&work,.model=&model,
  .resource=pl,.resource_bytes=bytes,.effect_create=begin_wake_effect,.effect_context=&probe};
 gh_game_player_frame f={.b=b,.bound=1,.stage=24,.state_entry=0x11b280,
  .pending_motion={.player=&player,.model=&model,.work=&work,.resource=pl,.resource_bytes=bytes,
  .motion_offset=w(pl+0x51c),.sequence_candidate_offset=w(pl+0x174)}};
 C(gh_game_player_frame_00108ab0(&f,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&
   f.frontier==0x306528&&!probe.calls&&!f.sequence_effect_index);
 f.pending_motion.sequence_candidate_offset=w(pl+0x520);
 C(gh_game_player_frame_00108ab0(&f,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&
   f.frontier==0x3066d0&&probe.calls==1&&!f.sequence_effect_index);
 /* A stale sequence binding cannot dispatch the pending slot on retry. */
 --f.pending_motion.resource_bytes;
 C(gh_game_player_frame_00108ab0(&f,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&
   f.frontier==0x306528&&probe.calls==1&&!f.sequence_effect_index);
 free(init);
}

static void test_wake_attachments(gh_game_title_player *player,const gh_effect_create_bindings *bindings,
 const uint8_t *elf,size_t elf_size)
{
 uint8_t *raw=player->view.bytes;
 put(raw+0x2fc,0x01000000);put(raw+0x2f4,0x01010401);put(raw+0x114,0x3f800000);
 const gh_effect_create_request r={.index=0x4d,.actor=&player->view,.selector=-1};
 gh_effect_create_call call={0};
 C(!gh_effect_create_actor_sequence_0014fb48(&call,&r,w(raw+0x114)));
 C(!gh_game_effect_create_00306528(&call,bindings)&&call.complete&&call.count==14);
 /* Once created, a part attachment can outlive the motion that emitted it. */
 put(raw+0x2f4,0);
 gh_effects_frame_globals globals={0};gh_camera_envelope envelope={0};uint32_t pc=0;
 C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size)&&
   !gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&pc));
 C(!gh_effect_create_bind_trail_pools(bindings->storage.effects,bindings->model->pools));
 const gh_esp_create_bindings children={.storage=bindings->storage,.random=bindings->random,
  .work=bindings->work,.policy=GH_STATIC_BINARY32_REFERENCE,.globals=&globals,.atan_coeff=envelope.atan_coeff};
 unsigned emitters=0,sprites=0,trails=0,split_atlases=0;
 for(unsigned slot=0;slot<256;slot++){
  gh_effect_emitter_view view;
  if(gh_effect_create_emitter_at(bindings->storage.effects,slot,&view)||
     w(view.payload+0x18c)!=0x004d0000u)continue;
  C(view.initialized&&gh_effect_player_attachment_emitter_is_bound(&view));
  if(view.record.bytes[0x133]==0)++sprites;
  if(view.record.bytes[0x133]==9){
   gh_esp_create_call create={0};gh_effect_esp_view child;
   C(!gh_esp_create_begin_00300e30(&create,slot,view.serial));
   C(!gh_game_esp_create_00300e30(&create,&children)&&create.complete&&create.allocated);
   C(!gh_effect_create_esp_at(bindings->storage.effects,create.slot,&child)&&child.initialized);
   const int split=view.record.bytes[0x12d]==2;
   C(child.payload[0x249]==view.record.bytes[0x18d]&&w(child.payload+0x2e4)==4&&
     w(child.payload+0x2e0)==(unsigned)split&&child.record.bytes==view.record.bytes);
   split_atlases+=(unsigned)split;++trails;
  }
  ++emitters;
  view.part=view.model->parts;
  C(!gh_effect_player_attachment_emitter_is_bound(&view));
 }
 C(emitters==14&&sprites==10&&trails==4&&split_atlases==2);
}

static void test_grab_native_release(const char *iso,const uint8_t *elf,size_t elf_size)
{
 gh_disc *disc;C(!gh_disc_open(iso,&disc));size_t rn,pn,cn,en,dn;
 uint8_t *room_bytes=grab_release_load(disc,"st1/r100.dat",&rn);
 uint8_t *pl=grab_release_load(disc,"pl/pl00.dat",&pn);
 uint8_t *core=grab_release_load(disc,"etc/core.dat",&cn);
 uint8_t *em=grab_release_load(disc,"em/em02.dat",&en);
 uint8_t *devil=grab_release_load(disc,"em/em20.dat",&dn);gh_disc_close(disc);
 test_wake_effect_sequence(pl,pn);
 gh_bundle room,bundle;gh_bundle_entry md,tm;
 C(!gh_bundle_open(room_bytes,rn,&room)&&!gh_bundle_open(pl,pn,&bundle)&&
   !gh_bundle_find(&bundle,"MD",0,&md)&&!gh_bundle_find(&bundle,"TM3",0,&tm));
 /* Find an unmodified authored old SEQ whose release list includes kind0.
  * Nothing in the original asset or its tables is patched for this test. */
 size_t old_motion=0,old_seq=0;
 for(size_t row=0x28;row<0x800&&!old_seq;row+=4){
  const size_t motion=w(pl+row),seq=w(pl+row+4);
  if(motion>pn||4>pn-motion||memcmp(pl+motion,"mtb3",4)||
     seq>pn||0x18>pn-seq||memcmp(pl+seq,"SEQ\0",4))continue;
  const unsigned offset=pl[seq+0x14]|(unsigned)pl[seq+0x15]<<8;
  const unsigned count=pl[seq+0x16]|(unsigned)pl[seq+0x17]<<8;
  if(!count||seq+offset>pn||(size_t)count*12>pn-seq-offset)continue;
  for(unsigned i=0;i<count;++i)if(!w(pl+seq+offset+i*12)){
   old_motion=motion;old_seq=seq;break;
  }
 }
 C(old_seq);const unsigned sound_count=pl[old_seq+0xe]|(unsigned)pl[old_seq+0xf]<<8;
 static const struct {
   uint32_t state;
   unsigned row;
 } camera_clips[] = {{0x1700, 0x494}, {0x01001700, 0x4bc}, {0x3400, 0x8b8}, {0x3500, 0x954}};
 for (unsigned target = 0; target < 4 + sizeof(camera_clips) / sizeof(camera_clips[0]); ++target) {
   gh_heap *heap;
   C(!gh_heap_create(16 * 1024 * 1024, &heap));
   gh_room_pools pools = {0};
   C(!gh_game_room_pools_initialize_002a5d80(&pools, &room, heap));
   uint8_t raw[GH_TITLE_PLAYER_BYTES] = {0}, attacker_raw[GH_EM202_BYTES] = {0};
   gh_game_title_player player = {0};
   gh_title_player_view attacker = {0};
   C(!gh_title_player_construct_00107e40(raw, sizeof(raw), &player.view) &&
     !gh_enemy202_construct_00201fa0(attacker_raw, sizeof(attacker_raw), &attacker));
   put(raw + 0x2fc, 0x01000000);
   put(raw + 0x2f4, 0x00012b00);
   raw[0x570] = raw[0x571] = 255;
   gh_boot_work work = {.room = 0x100};
   gh_actor_model model = {0};
   int original;
   C(gh_actor_model_initialize_00149738(&model, &player.view, &work, &pools, &md, &tm, 0, 0,
                                        GH_STATIC_BINARY32_REFERENCE,
                                        &original) == GH_ACTOR_MODEL_UNSUPPORTED &&
     model.parts_ready);
   gh_game_effects *effects = calloc(1, sizeof(*effects));
   uint8_t *esp = calloc(1, 0x100180), *emitters = calloc(1, 0x26060);
   C(effects && esp && emitters);
   C(!gh_game_effects_initialize_00305a68(effects, esp, 0x100180, emitters, 0x26060, core, cn, &room));
   gh_game_init_state *init = calloc(1, sizeof(*init));
   C(init);
   gh_game_mt_seed_0030f2b0(&init->random, 123);
   const gh_effect_create_request request = {
       .bank = 0, .index = 0x39, .actor = &player.view, .mode = 0, .selector = -1};
   gh_effect_create_call create = {0};
   const gh_effect_create_bindings eb = {.storage = {.effects = effects,
                                                     .esp = esp,
                                                     .esp_bytes = 0x100180,
                                                     .emitters = emitters,
                                                     .emitter_bytes = 0x26060},
                                         .work = &work,
                                         .model = &model,
                                         .random = &init->random};
   C(!gh_effect_create_begin(&create, &request) && !gh_game_effect_create_00306528(&create, &eb));
   unsigned live = 0;
   for (unsigned slot = 0; slot < 256; ++slot) {
     gh_effect_emitter_view v;
     if (!gh_effect_create_emitter_at(effects, slot, &v) && v.initialized) {
       C(gh_effect_player_attachment_emitter_is_bound(&v) && !w(v.payload + 0x110) &&
         !(w(v.payload + 0x114) & 0x40000000u));
       ++live;
     }
   }C(live);
  gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_size));
  grab_release_probe probe={.effects={.effects=effects,.esp=esp,.esp_bytes=0x100180,
   .emitters=emitters,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=effects}};
  probe.bindings=(gh_actor_motion_bindings){.model=&model,.resource=pl,.resource_bytes=pn,
    .work=&work,.ik_globals=&ik,.effect=grab_release_effect,.context=&probe};
  C(!gh_actor_motion_begin_002a8578(&probe.motion,&probe.bindings,old_motion,old_seq,0));
  C(probe.motion.sequence_valid&&probe.motion.sequence_offset==old_seq);
  const gh_game_mt before=init->random;
  put(attacker_raw+0x2fc,0x02020000);put(attacker_raw+0x564,0x200);
  memcpy(attacker_raw+0x640,&(uint16_t){target?31:20},2);
  put(raw+0x2f4,0x00000a01);put(raw+0x548,0x00010064);
  gh_game_collision_solids solids={0};
  gh_player_frame_bindings b={.player=&player,.init=init,.work=&work,.model=&model,
   .current_player=&player.view,.grab_attacker=&attacker,.grab_resource={.bytes=em,.size=en,.file_extent=en,.file_extent_known=1},
   .solids=&solids,.elf=elf,.elf_bytes=elf_size,.auxiliary_bindings_known=1,
   .initialize_motion=grab_release_begin,.motion_context=&probe};
  gh_game_player_frame frame={.b=b,.bound=1,.stage=15,.state_entry=0x11c348,.hurt_phase=2};
  gh_player_motion_request devil_request={.player=&player,.model=&model,.work=&work,
   .resource=devil,.resource_bytes=dn,.motion_offset=w(devil+0x1da0),
   .sequence_candidate_offset=w(devil+0x1da4),.release_previous_sequence=1};
  if (target >= 4) {
    const unsigned row = camera_clips[target - 4].row;
    C(pn >= row + 8);
    put(raw + 0x2f4, camera_clips[target - 4].state);
    devil_request.resource = pl;
    devil_request.resource_bytes = pn;
    devil_request.motion_offset = w(pl + row);
    devil_request.sequence_candidate_offset = w(pl + row + 4);
  }
  uint32_t pc=0;
  if(target==3){
   /* Deliberately wrong C0 control demonstrates why echoing the request
    * would miss this regression: the new SEQ binds but all old ESTs survive. */
   probe.bindings.resource=devil;probe.bindings.resource_bytes=dn;
   C(!gh_actor_motion_call_open_parameters_002a8578(&probe.call,&probe.motion,&probe.bindings,
      devil_request.motion_offset,devil_request.sequence_candidate_offset,0,0,0,0)&&
     !gh_actor_motion_call_step_002a8578(&probe.call)&&probe.call.complete&&!probe.attempts);
   unsigned unstopped=0;for(unsigned slot=0;slot<256;++slot){gh_effect_emitter_view v;
    if(!gh_effect_create_emitter_at(effects,slot,&v)&&v.initialized)
     unstopped+=(unsigned)!(w(v.payload+0x114)&0x40000000u);
   }
   C(unstopped==live&&!memcmp(&before,&init->random,sizeof(before)));
   printf("PASS wrong C0 control actually rebinds while retaining all%u old liveESTs\n",live);
  }else{
  if(target<2)C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x306200);
  else C(grab_release_begin(&probe,&devil_request,&pc)==GH_PLAYER_INIT_UNSUPPORTED&&pc==0x306200);
  C(probe.blocked&&!probe.call.complete&&probe.motion.sequence_valid&&
    probe.motion.b.resource==pl&&probe.motion.sequence_offset==old_seq&&!raw[0x2f6]);
  unsigned stopped=0;for(unsigned slot=0;slot<256;++slot){gh_effect_emitter_view v;
   if(!gh_effect_create_emitter_at(effects,slot,&v)&&v.initialized)
    stopped+=(unsigned)!!(w(v.payload+0x114)&0x40000000u);
  }C(!stopped);
  if(target<2)C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x124ec0);
  else C(!grab_release_begin(&probe,&devil_request,&pc));
  C(probe.call.complete&&probe.motion.complete&&probe.motion.sequence_valid&&
    probe.motion.b.resource==(target<2?em:target>=4?pl:devil)&&
    probe.motion.sequence_offset==w((target<2?em:target>=4?pl:devil)+(target<2?0x524:target>=4?camera_clips[target-4].row+4:0x1da4)));
  stopped=0;for(unsigned slot=0;slot<256;++slot){gh_effect_emitter_view v;
   if(!gh_effect_create_emitter_at(effects,slot,&v)&&v.initialized)
    stopped+=(unsigned)!!(w(v.payload+0x114)&0x40000000u);
  }C(stopped==live&&!memcmp(&before,&init->random,sizeof(before)));
  const unsigned attempts=probe.attempts,released=probe.released;
  C(!gh_actor_motion_call_step_002a8578(&probe.call)&&probe.attempts==attempts&&probe.released==released);
  /* 2A84A8 has no sound calls: authored old sounds are neither replayed nor
   * globally killed. The old original SEQ remains readable until rebind. */
  C((pl[old_seq+0xe]|(unsigned)pl[old_seq+0xf]<<8)==sound_count&&w(raw+0x548)==0x00010064);
  printf("PASS native grab release target%u oldSEQ%zx sounds%u liveEST%u stopped%u retry attempts%u releases%u unchanged HP/MT\n",
   target,old_seq,sound_count,live,stopped,attempts,released);
  }
  if(!target)test_wake_attachments(&player,&eb,elf,elf_size);
  gh_effect_create_forget_on_owner_destroy(effects);
  C(!gh_actor_model_release(&model)&&!gh_game_room_pools_release(&pools)&&!gh_heap_destroy(heap));
  free(effects);free(esp);free(emitters);free(init);
 }
 free(room_bytes);free(pl);free(core);free(em);free(devil);
}
static void test_west31_grab_follow(const uint8_t *elf,size_t elf_size)
{
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);
 uint8_t raw[GH_TITLE_PLAYER_BYTES],enemy_raw[GH_EM202_BYTES];
 gh_game_title_player player={0};gh_title_player_view attacker={0};gh_boot_work work={0};
 gh_game_collision_solids solids={0};
 for(unsigned escape=0;escape<2;++escape)for(unsigned mode=0;mode<11;++mode){
  memset(raw,0,sizeof(raw));memset(enemy_raw,0,sizeof(enemy_raw));
  C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
  C(!gh_enemy202_construct_00201fa0(enemy_raw,sizeof(enemy_raw),&attacker));
  work.room=0x100;put(raw+0x2f4,escape?0x00013900:0x00010a01);put(raw+0x548,0x00010064);
  memcpy(raw+0x56e,&(uint16_t){2},2);
  put(enemy_raw+0x2fc,0x02020000);put(enemy_raw+0x564,0x200);
  memcpy(enemy_raw+0x640,&(uint16_t){31},2);enemy_raw[0x1650]=0;put(enemy_raw+0x16c4,0);
  put(enemy_raw+0x2f4,escape?0x01001d01:0x4d00);memcpy(enemy_raw+0x550,(float[3]){.25f,-.125f,.5f},12);
  gh_game_mt_seed_0030f2b0(&init->random,4);const gh_game_mt random=init->random;
  gh_player_frame_bindings b={.player=&player,.init=init,.work=&work,.current_player=&player.view,
   .grab_attacker=&attacker,.solids=&solids,.elf=elf,.elf_bytes=elf_size,.auxiliary_bindings_known=1};
  if(mode==1)work.room=0x101;
  if(mode==2)put(enemy_raw+0x564,0x203);
  if(mode==3)memcpy(enemy_raw+0x640,&(uint16_t){30},2);
  if(mode==4)enemy_raw[0x1650]=1;
  if(mode==5)put(enemy_raw+0x16c4,6);
  if(mode==6)put(enemy_raw+0x214,0x4479c0);
  if(mode==7)attacker.original_vtable214=0x4479c0;
  if(mode==8)put(enemy_raw+0x2fc,0x02030000);
  if(mode==9)attacker.size=0x16c7;
  if(mode==10)b.grab_attacker=NULL;
  uint8_t before[GH_TITLE_PLAYER_BYTES];memcpy(before,raw,sizeof(before));
  const uint32_t entry=escape?0x117600:0x11c348;
  gh_game_player_frame frame={.b=b,.bound=1,.stage=15,.state_entry=entry};
  C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED);
  if(mode){C(frame.frontier==entry&&!memcmp(before,raw,sizeof(before)));}
  else{
   C(frame.frontier==0x124ec0&&frame.hurt_phase==(escape?4:5)&&raw[0x56e]==(escape?2:1)&&
     w(raw+0x54c)==0x40a00000&&w(raw+0x548)==0x00010064&&init->enemies[0x53c]==2&&
     !memcmp(player.view.alias_f0,escape?(float[3]){0,0,0}:(float[3]){.25f,-.125f,.5f},12));
   if(escape)C(w(init->enemies+0x514)>=2&&(w(raw+0x15f4)&0x80000u));
   memcpy(before,raw,sizeof(before));
   C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&
     frame.frontier==0x124ec0&&!memcmp(before,raw,sizeof(before)));
  }
  C(!memcmp(&random,&init->random,sizeof(random)));
 }
 free(init);
 puts("PASS R100 stamp31 selectorA and117600 escape, original phase1/camera retry, unchanged1HP/MT and20 typed identity rejects");
}
typedef struct {unsigned cameras,samples;} retired_escape_probe;
static gh_player_frame_status retired_escape_camera(void *opaque,const gh_actor_model *model,uint32_t *pc)
{retired_escape_probe *p=opaque;C(model);++p->cameras;*pc=0;return GH_PLAYER_FRAME_OK;}
static gh_player_frame_status retired_escape_sample(void *opaque,const gh_player_motion_request *request,int *ended,uint32_t *pc)
{retired_escape_probe *p=opaque;C(request&&request->player&&ended);++p->samples;*pc=0x157c18;return GH_PLAYER_FRAME_UNSUPPORTED;}
static void test_retired_escape_phase1(const uint8_t *elf,size_t elf_size)
{
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);
 for(unsigned trial=0;trial<4;++trial){
  uint8_t raw[GH_TITLE_PLAYER_BYTES];gh_game_title_player player={0};memset(raw,0,sizeof(raw));
  C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
  put(raw+0x2f4,trial==2?0x00003900:0x00013900);put(raw+0x548,0x00010064);
  memcpy(raw+0x56e,&(uint16_t){3},2);memcpy(player.view.alias_f0,(float[3]){2,3,4},12);
  gh_boot_work work={.room=trial==3?0x101:0x100};gh_actor_model model={0};gh_game_collision_solids solids={0};
  retired_escape_probe probe={0};gh_game_mt_seed_0030f2b0(&init->random,4);const gh_game_mt random=init->random;
  gh_player_frame_bindings b={.player=&player,.init=init,.work=&work,.solids=&solids,.model=&model,
   .current_player=&player.view,.grab_attacker_retired=trial!=1,.grab_camera=retired_escape_camera,
   .advance_motion=retired_escape_sample,.motion_context=&probe,.elf=elf,.elf_bytes=elf_size};
  gh_game_player_frame frame={.b=b,.bound=1,.stage=15,.state_entry=0x117600};
  uint8_t before[GH_TITLE_PLAYER_BYTES];memcpy(before,raw,sizeof(raw));
  C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED);
  if(trial)C(frame.frontier==0x117600&&!memcmp(before,raw,sizeof(raw))&&!probe.cameras&&!probe.samples);
  else{
   C(frame.frontier==0x157c18&&frame.hurt_phase==6&&probe.cameras==1&&probe.samples==1&&
     raw[0x56e]==3&&w(raw+0x548)==0x00010064&&!memcmp(player.view.alias_f0,(float[3]){2,3,4},12));
   memcpy(before,raw,sizeof(raw));
   C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x157c18&&
     probe.cameras==1&&probe.samples==2&&!memcmp(before,raw,sizeof(raw)));
  }
  C(!memcmp(&random,&init->random,sizeof(random)));
 }
 free(init);puts("PASS typed retired escape phase1 NULLattacker skips follow, motion frontier retry onceprefix, no fake actor/HP/MT mutation");
}
typedef struct {gh_title_player_view view;unsigned owners,effects;int reject;} roulette_owner_fixture;
static gh_player_target_status roulette_resolve(void *context,uint32_t handle,gh_title_player_view *out,uint32_t *pc)
{roulette_owner_fixture *f=context;C(handle==123);*out=f->view;*pc=0;return GH_PLAYER_TARGET_OK;}
static const gh_title_player_view *roulette_owner(void *context,uint32_t handle)
{roulette_owner_fixture *f=context;C(handle==123);++f->owners;return f->reject?NULL:&f->view;}
static gh_player_frame_status roulette_light(void *context,const gh_player_frame_effect_request *request,uint32_t *pc)
{roulette_owner_fixture *f=context;++f->effects;C(request->actor==&f->view&&request->kind==0x61&&request->mode==6&&request->selector==-1);*pc=0x306528;return GH_PLAYER_FRAME_UNSUPPORTED;}
static void test_r103_roulette_owner(const uint8_t *elf,size_t elf_size)
{
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0},enemy[GH_TITLE_PLAYER_BYTES]={0};
 gh_game_title_player player={0},stale_boss={0};
 C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 roulette_owner_fixture fixture={.view={.bytes=enemy,.size=sizeof(enemy),.alias_f0=enemy+0x1680,.original_vtable214=0x4479c8},.reject=1};
 stale_boss.view=fixture.view;init->enemy_r103_boss[0]=&stale_boss;
 gh_boot_work work={.room=0x103};gh_player_tail_target_slot slot={.known=1};
 gh_player_idle_input_bindings input={.targets={.player=&player.view,.resolve=roulette_resolve,.context=&fixture,.elf=elf,.elf_bytes=elf_size}};
 gh_player_frame_bindings b={.player=&player,.work=&work,.init=init,.current_player=&player.view,.elf=elf,.elf_bytes=elf_size,
  .idle_input_bindings=&input,.target_644=&slot,.roulette_target_owner=roulette_owner,.effect_create=roulette_light,.effect_context=&fixture};
 put(raw+0x2f4,0x00012b00);put(raw+0x640,123);
 gh_game_player_frame frame={.b=b,.bound=1,.stage=15,.state_entry=0x114608,.hurt_phase=4};
 C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x12cc70);
 C(fixture.owners==1&&!fixture.effects&&!w(raw+0x644)&&!slot.view);
 fixture.reject=0;
 C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x306528);
 C(fixture.owners==2&&fixture.effects==1&&w(raw+0x644)==123&&slot.view==&fixture.view&&slot.expected_guest_token==123);
 C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x306528);
 C(fixture.owners==2&&fixture.effects==2&&slot.view==&fixture.view);
 free(init);
}
static gh_player_frame_status shot_exit_effect(void *ctx,const gh_player_frame_effect_request *r,uint32_t *pc)
{
 unsigned *calls=ctx;
 C(r->actor&&r->kind==0x2e&&r->mode==UINT32_MAX&&r->selector==-1);
 *pc=0x306528;
 return ++*calls==1?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_OK;
}

static gh_player_frame_status shot_exit_camera(void *ctx,const gh_player_frame_bindings *b,uint32_t *pc)
{
 unsigned *calls=ctx;
 C(!(w(b->player->view.bytes+0x15f4)&2u));
 *pc=0x124f60;
 return ++*calls==1?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_OK;
}

/* Resume at 112C50 with SEQ40, interrupt via real right-stick input,
 * then retry both exit calls. The action byte belongs to the dodge. */
static void test_shot_evade(const uint8_t *elf,size_t elf_size)
{
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);
 gh_game_init_state_initialize(init);
 gh_boot_work work={.room=0x103};
 gh_game_pl_camera camera={.identity=&init->camera,.constructed=1};
 gh_game_title_player player={0};
 for(unsigned direction=1;direction<=3;direction++){
  uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
  C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
  put(raw+0x2f4,0x12300);put(raw+0x3ac,0x40);put(raw+0x15f4,0x202);
  raw[0x61e]=1;put(raw+0x610,direction==3?0xbfc90fdb:0x3fc90fdb);
  put(raw+0x614,direction==1?0x40490fdb:0x3fc90fdb);
  unsigned effects=0,exits=0;
  gh_player_idle_input input={0};gh_player_idle_input_bindings controls={0};
  gh_player_frame_bindings b={.player=&player,.work=&work,.init=init,.camera=&camera,
   .current_player=&player.view,.elf=elf,.elf_bytes=elf_size,.auxiliary_bindings_known=1,
   .idle_input=&input,.idle_input_bindings=&controls,.effect_context=&effects,
   .effect_create=shot_exit_effect,.damage_camera_exit=shot_exit_camera,.damage_context=&exits};
  controls.frame=b;
  gh_game_player_frame shot={.b=b,.bound=1,.stage=15,.state_entry=0x112a48,.hurt_phase=10};
  const unsigned stops[]={0x306528,0x124f60,0x1fd610};
  for(unsigned i=0;i<3;i++){
   C(gh_game_player_frame_00108ab0(&shot,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&shot.frontier==stops[i]);
   C(shot.input_result&&input.phase==100&&w(raw+0x2f4)==((direction<<24)|0x600u)&&
     w(raw+0x54c)==0x40a00000&&effects==(i?2u:1u)&&exits==i);
   raw[0x61e]=0;
  }
  C(shot.stage==16&&(w(raw+0x15f4)&0x422u)==0x420u);
 }
 free(init);
 puts("PASS command14 -> three directional dodges, effect and camera retries keep the selected action");
}

static void test_roulette_rows(const uint8_t *elf,size_t elf_size)
{
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);
 uint8_t raw[GH_TITLE_PLAYER_BYTES],save_bytes[GH_CORE_SAVE_BYTES];
 gh_game_title_player player={0};gh_boot_work work={0};
 gh_core_save_view save={save_bytes,sizeof(save_bytes)};
 gh_game_action_buttons actions={0};
 gh_player_idle_input_bindings input={.targets={.player=&player.view,.elf=elf,.elf_bytes=elf_size},
   .action_buttons=&actions};
 gh_player_frame_bindings b={.player=&player,.work=&work,.init=init,.save=save,
   .current_player=&player.view,.elf=elf,.elf_bytes=elf_size,.idle_input_bindings=&input,
   .numeric_policy=GH_CAMERA_NATIVE_BINARY32_REFERENCE};
 static const uint16_t rank1_ids[]={11,14,7,2,1,3,23};
 static const uint16_t rank5_ids[]={14,1,15,2,3,7,11,23,11};
 static const uint16_t rooms[]={0x100,0x103,0x104,0x200};
 for(unsigned ri=0;ri<sizeof(rooms)/sizeof(rooms[0]);++ri)
 for(unsigned mode=0;mode<7;++mode){
  memset(raw,0,sizeof(raw));C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
  memset(&work,0,sizeof(work));work.room=mode==4?0x101:rooms[ri];
  C(!gh_core_save_system_init(save)&&!gh_core_save_game_init(save,&work));
  C(!memcmp(save_bytes+0x98,(const uint8_t[]){1,2,3,7,14,23},6)&&
    save_bytes[0x156]==2&&save_bytes[0xa8]==1&&save_bytes[0xa9]==1);
  const uint16_t score=mode==1?500:4500;
  memcpy(save_bytes+0x1c,&score,2);
  if(mode==2)memset(save_bytes+0xa8,0,6);
  if(mode==3)put((uint8_t *)&work+0x58c,0x80000);
  put(raw+0x2f4,mode==5?0x01012b00:0x00012b00);
  put(raw+0x3ac,0x100);put(raw+0x15b4,1);put(raw+0x15b0,102);
  memcpy(raw+0x548,&(uint32_t){0x000c0064},4);
  put(init->heat,0x42c80000);put(init->heat+4,0x42480000);
  gh_game_mt_seed_0030f2b0(&init->random,4);
  const gh_game_mt initial=init->random;
  gh_game_mt expected=initial;uint32_t draw;
  const unsigned count=mode==1?7:9;
  for(unsigned i=0;i<count*10;++i)C(!gh_game_mt_next_0030f348(&expected,&draw));
  gh_game_action_buttons_reset_001f72c0(&actions);
  if(mode==6){actions.entries[0].flags=1;actions.entries[0].kind=3;}
  gh_game_player_frame frame={.b=b,.bound=1,.stage=15,.state_entry=0x114608,.hurt_phase=6};
  gh_player_frame_status status=gh_game_player_frame_00108ab0(&frame,&b);
  if(mode>=3&&mode<=5){
   C(status==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==(mode==3?0x125048u:0x114608u)&&
     !w(raw+0x165c)&&!memcmp(&initial,&init->random,sizeof(initial)));
   continue;
  }
  if(mode==6){
   C(status==GH_PLAYER_FRAME_UNSUPPORTED&&!w(raw+0x165c)&&
     !memcmp(&initial,&init->random,sizeof(initial)));
   gh_game_action_buttons_reset_001f72c0(&actions);
   status=gh_game_player_frame_00108ab0(&frame,&b);
  }
  fprintf(stderr,"R%03X wheel mode%u status%u pc%08x phase%u handle%u timer%u rng%u/%u count%u\n",
    work.room,mode,status,frame.frontier,frame.hurt_phase,w(raw+0x165c),w(raw+0x15b0),
    init->random.index,expected.index,w(raw+0x165c)?actions.entries[w(raw+0x165c)-1].command_count:0);
  C(status==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x2cba48&&frame.hurt_phase==7&&
    w(raw+0x165c)&&w(raw+0x15b0)==101&&!memcmp(&expected,&init->random,sizeof(expected)));
  gh_action_prompt *wheel=actions.entries+w(raw+0x165c)-1;
  C(wheel->command_count==count&&wheel->command_table==actions.roulette_icons&&
    wheel->id_table==actions.roulette_ids&&wheel->argument_table==actions.roulette_disabled);
  const uint16_t *ids=mode==1?rank1_ids:rank5_ids;
  for(unsigned i=0;i<count;++i){
   const unsigned id=ids[i];
   C(wheel->id_table[i]==id&&wheel->argument_table[i]==
     (id==1||id==2||id==3||id==7||id==15||(mode==2&&id==23)));
  }
  C(save_bytes[0xa8]==(mode==2?0:1)&&save_bytes[0xa9]==(mode==2?0:1)&&
    (w(raw+0x548)>>16)==12);
  const uint32_t handle=w(raw+0x165c);
  C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&
    frame.frontier==0x2cba48&&w(raw+0x165c)==handle&&w(raw+0x15b0)==101&&
    !memcmp(&expected,&init->random,sizeof(expected)));
 }
 for(unsigned mode=0;mode<3;++mode){
  memset(raw,0,sizeof(raw));C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
  memset(&work,0,sizeof(work));work.room=mode==1?0x101:0x100;
  C(!gh_core_save_system_init(save)&&!gh_core_save_game_init(save,&work));
  if(mode==2)raw[0x2f7]=1;
  memcpy(raw+0x54a,&(uint16_t){12},2);
  gh_game_player_frame shot={.b=b,.bound=1,.stage=15,.state_entry=0x112a48};
  C(gh_game_player_frame_00108ab0(&shot,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&
    shot.frontier==(mode?0x112a48u:0x2a8578u)&&save_bytes[0xa8]==1&&
    save_bytes[0xa9]==(mode?1:0)&&!save_bytes[0xad]&&(w(raw+0x548)>>16)==12);
  if(!mode){
   C(shot.hurt_phase==3&&w(raw+0x54c)==0x41f00000&&w(init->enemies+0x514)>=2&&
     (w(raw+0x15f4)&0x200u));
   C(gh_game_player_frame_00108ab0(&shot,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&
     shot.frontier==0x2a8578&&save_bytes[0xa8]==1&&!save_bytes[0xa9]);
  }
 }
 /* One live target at the large-enemy boundary, then an object with
  * the same position. Mutate only a private copy of the dispatch tables. */
 uint8_t *image = malloc(elf_size);
 C(image);
 memcpy(image, elf, elf_size);
 uint8_t *range = (uint8_t *)gh_elf_file_span(image, elf_size, 0x41c910, 31 * 4);
 uint8_t *cost = (uint8_t *)gh_elf_file_span(image, elf_size, 0x41c990, 31 * 4);
 C(range && cost);
 uint8_t enemy[GH_TITLE_PLAYER_BYTES] = {0};
 roulette_owner_fixture fixture = {
     .view = {
         .bytes = enemy, .size = sizeof enemy, .alias_f0 = enemy + 0xb0, .original_vtable214 = 0x4479c8}};
 input.targets.resolve = roulette_resolve;
 input.targets.context = &fixture;
 b.elf = image;
 C(gh_reel_range_squared(0x26a, 0) == 100 && gh_reel_range_squared(0x26a, 1) == 144 &&
   gh_reel_range_squared(0x264, 1) == 81 && gh_reel_range_squared(0x265, 0) == 49);
 for (unsigned sample = 0; sample < 7; ++sample) {
   memset(raw, 0, sizeof raw);
   C(!gh_title_player_construct_00107e40(raw, sizeof raw, &player.view));
   work = (gh_boot_work){.room = 0x100};
   C(!gh_core_save_system_init(save) && !gh_core_save_game_init(save, &work));
   memcpy(save_bytes + 0x1c, &(uint16_t){500}, 2);
   put(raw + 0x2f4, 0x00012b00);
   put(raw + 0x3ac, 0x100);
   put(raw + 0x15b4, 1);
   put(raw + 0x15b0, 102);
   memcpy(raw + 0x548, &(uint32_t){0x000c0064}, 4);
   memcpy(enemy + 0x54a, &(uint16_t){20}, 2);
   memcpy(enemy + 0x2fe, &(uint16_t){sample == 2 ? 0x301 : 0x202}, 2);
   put(enemy + 0x564, sample < 2 ? 0x260 : 0x202);
   memcpy(enemy + 0xb0, (float[]){0, 0, sample == 1 ? 7.01f : sample == 2 ? 4.0f : 7.0f}, 12);
   if (sample != 3)
     put(raw + 0x640, 123);
   if (sample == 3)
     gh_reel_set_001fc170(save, 0, 25);
   if (sample == 4)
     put(range + 4, 0x125b0c);
   if (sample == 5)
     put(cost + 4, 0x125b54);
   if (sample == 6)
     put(cost + 4, 0xffffffff);
   gh_game_mt_seed_0030f2b0(&init->random, 4);
   gh_game_mt before = init->random;
   gh_game_action_buttons_reset_001f72c0(&actions);
   gh_game_player_frame frame = {.b = b, .bound = 1, .stage = 15, .state_entry = 0x114608, .hurt_phase = 6};
   C(gh_game_player_frame_00108ab0(&frame, &b) == GH_PLAYER_FRAME_UNSUPPORTED);
   if (sample == 6) {
     C(frame.frontier == 0x125b38 && !w(raw + 0x165c) && !memcmp(&before, &init->random, sizeof before));
     continue;
   }
   C(frame.frontier == 0x2cba48 && w(raw + 0x165c) == 1);
   gh_action_prompt *wheel = &actions.entries[0];
   int found = 0;
   for (unsigned i = 0; i < wheel->command_count; ++i) {
     unsigned id = wheel->id_table[i];
     if (id == (sample == 3 ? 25u : 1u)) {
       C(wheel->argument_table[i] == (sample == 1 || sample == 3 || sample == 5));
       ++found;
     }
     if (sample == 0 || sample == 2) {
       if (id == 2 || id == 7)
         C(wheel->argument_table[i]);
       if (id == 3)
         C(!wheel->argument_table[i]);
     }
   }
   C(found == 1);
 }
 b.elf = elf;
 free(image);
 free(init);
 puts("PASS original R100/R103/R104/R200 NewGame reels/stock -> native Roulette ordered options, rank bonus, 10-pass MT, disabled cost, command14 stock-once, scoped guards and retry");
}
typedef struct {unsigned sounds,aborts;int reject_sound,reject_abort;const gh_title_player_view *player;} om307_take_probe;
static gh_actor_motion_status om307_take_sound(void *ctx,const gh_motion_sound_request *r,uint32_t *handle,uint32_t *pc)
{
 om307_take_probe *probe=ctx;++probe->sounds;*handle=0;
 C(r->actor==probe->player&&!r->bank&&r->program==0x6e&&!r->other_actor);
 if(probe->reject_sound){*pc=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;}
 return GH_ACTOR_MOTION_OK;
}
static gh_player_frame_status om307_take_abort(void *ctx,const gh_player_frame_bindings *b,uint32_t *pc)
{
 om307_take_probe *probe=ctx;++probe->aborts;C(&b->player->view==probe->player);
 if(probe->reject_abort){*pc=0x126770;return GH_PLAYER_FRAME_UNSUPPORTED;}
 return GH_PLAYER_FRAME_OK;
}
#include "om307_player_reaction_fixture.inc"
static void test_om307_player_take(const uint8_t *elf,size_t elf_size,const char *iso)
{
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);
 C(!gh_hitarea_objects_construct_001fde00(init,NULL)&&!gh_game_object_pool_reset_001fdea8(init));
 gh_boot_work work={.room=0x100};gh_game_math_globals math={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_heap *heap;C(!gh_heap_create(4*1024*1024,&heap));gh_collision_pairs pairs={0};
 C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 uint8_t player_raw[GH_TITLE_PLAYER_BYTES]={0},source_raw[0xda0]={0},save[GH_CORE_SAVE_BYTES]={0};
 gh_game_title_player player={0};gh_title_player_view source;
 C(!gh_title_player_construct_00107e40(player_raw,sizeof(player_raw),&player.view)&&
   !gh_om307_construct_00188f80(source_raw,0xce0,&source));
 put(source_raw+0x2f4,0x00000202);put(source_raw+0x5a8,0x3f800000);memcpy(source_raw+0x2fe,&(uint16_t){0x307},2);
 gh_hitarea_object give,take;uint32_t pc=0;int present,index;
 C(!gh_hitarea_object_create_001fe0e8(init,&source,2,&give,&present,&pc)&&present&&
   !gh_hitarea_object_create_001fe218(init,&player.view,0,&take,&present,&pc)&&present);
 const float matrix[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};const uint32_t zero[3]={0};
 const gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 C(!gh_hitarea_add_sphere_001fdaf0(&give,&shapes,(const uint8_t *)matrix,zero,0x3f800000,&index,&pc)&&
   !gh_hitarea_add_sphere_001fdaf0(&take,&shapes,(const uint8_t *)matrix,zero,0x3f800000,&index,&pc));
 /* 10938C is the return site of the action table. Exercise the real
  * Take node in each of the three actor slots, including during attacks. */
 {
  const uint8_t *record;gh_collision_pair_shape shape;
  C(!gh_hitarea_node_at(&take,0,&record,&shape));
  const uint32_t old_flags=w(shape.record);
  uint8_t saved[sizeof(player_raw)];memcpy(saved,player_raw,sizeof(saved));
  const uint8_t active=init->heat[0x10];
  const uint32_t entries[]={0x10be18,0x10d3a8,0x10c5a8};
  for(unsigned i=0;i<3;i++)for(unsigned heat=0;heat<=1;heat++)for(unsigned hide=0;hide<=1;hide++){
   memcpy(player_raw,saved,sizeof(saved));init->heat[0x10]=(uint8_t)heat;
   put(player_raw+0x54c,0x3f800000);player_raw[0x1603]=(uint8_t)hide;
   for(unsigned j=0;j<3;j++)put(player_raw+0x67c+4*j,i==j?(uint32_t)index:UINT32_MAX);
   put(shape.record,hide?old_flags|2u:old_flags&~2u);
   gh_player_frame_bindings b={.player=&player,.init=init,.work=&work,.elf=elf,.elf_bytes=elf_size,
       .take_binding_known=1,.take_object=&take};
   gh_game_player_frame step={.b=b,.bound=1,.stage=16,.state_entry=entries[i]};
   C(gh_game_player_frame_00108ab0(&step,&b)!=GH_PLAYER_FRAME_OK&&step.post_take_index==3);
   C(w(player_raw+0x54c)==(heat?0x40a00000u:0x3f800000u));
   C((w(shape.record)&2u)==(hide?0u:2u));
  }
  put(shape.record,old_flags);memcpy(player_raw,saved,sizeof(saved));init->heat[0x10]=active;
 }
 put(give.bytes+0x40,UINT32_MAX);memcpy(give.bytes+0x46,&(uint16_t){0x53},2);put(give.bytes+0x4c,10);
 C(!gh_hitarea_object_set_active_001fd668(&give,1,&pc)&&!gh_hitarea_object_set_active_001fd668(&take,1,&pc)&&
   !gh_collision_pairs_step_002b9d58(&pairs,GH_STATIC_BINARY32_REFERENCE,&pc));
 uint32_t pauses[2];C(!gh_hitarea_pause_words_from_elf(elf,elf_size,pauses));
 gh_game_scene_tables tables={.actors_ready=1};gh_hitarea_frame ledger={0};
 const gh_hitarea_frame_bindings ledger_bindings={.tables=&tables,.boot_elf=elf,.boot_elf_size=elf_size,
   .current_player=&player.view,.player_pause_words=pauses};
 C(!gh_hitarea_frame_resume_bound_001fdfd8(init,&work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&ledger_bindings,&pc));
 const gh_title_player_view *hit_source=NULL;
 fprintf(stderr,"OM307 ledger sourceStatus%u flags%08X power%u kind%X bank%08X\n",
   gh_hitarea_object_last_hit_actor(&take,&hit_source),w(take.bytes+0x60),w(take.bytes+0x4c),w(take.bytes+0x46)&0xffffu,w(take.bytes+0x40));
 C(!gh_hitarea_object_last_hit_actor(&take,&hit_source)&&hit_source==&source&&w(take.bytes+0x4c)==10&&
   (w(take.bytes+0x46)&0xffffu)==0x53&&w(take.bytes+0x60)==3&&w(take.bytes+0x40)==UINT32_MAX);
 uint8_t take_original[0x70];memcpy(take_original,take.bytes,sizeof(take_original));
 unsigned rank2_points=0,rank=0;
 for(unsigned points=0;points<4500;points+=10){memcpy(save+0x1c,&(uint16_t){(uint16_t)points},2);
  C(!gh_core_save_game_level_001fa010((gh_core_save_view){save,sizeof(save)},elf,elf_size,&rank));
  if(rank==2){rank2_points=points;break;}}
 C(rank==2);
 for(unsigned sample=0;sample<=45;++sample){
  const int om322=sample>30&&sample<40;
  const unsigned trial=om322?sample-9:sample;
  memset(player_raw,0,sizeof(player_raw));C(!gh_title_player_construct_00107e40(player_raw,sizeof(player_raw),&player.view));
  memset(source_raw,0,sizeof(source_raw));C(!gh_om307_construct_00188f80(source_raw,0xce0,&source));
  put(source_raw+0x2f4,0x00000202);memcpy(source_raw+0x2fe,&(uint16_t){0x307},2);work.room=0x100;memcpy(take.bytes,take_original,sizeof(take_original));
  const unsigned old_hp=trial==2?1:trial==3?12:trial==18?69:91;
  const unsigned points=trial==1?4500:trial==18?0:rank2_points;
  put(player_raw+0x548,(old_hp<<16)|100u);put(player_raw+0x2f4,0x00010b00);
  memset(save,0,sizeof(save));memcpy(save+0x1c,&(uint16_t){(uint16_t)points},2);save[0x1f]=1;
  memset(init->heat,0,sizeof(init->heat));put(init->heat,0x42f00000);
  gh_game_mt_seed_0030f2b0(&init->random,17);const gh_game_mt expected=init->random;
  if(trial==4){C(!gh_om346_construct_001a0d68(source_raw,sizeof(source_raw),&source));put(source_raw+0x2f4,0x00000202);memcpy(source_raw+0x2fe,&(uint16_t){0x346},2);}
  if(trial==5)work.room=0x101;
  if(trial==6)source.size=0xcdf;
  if(trial==7)source.original_vtable214=0x423609;
  if(trial==8)put(source_raw+0x214,0x423609);
  if(trial==9)source_raw[0x2fe]=8;
  if(trial==10)put(source_raw+0x2f4,0x00000103);
  if(trial==11)memcpy(take.bytes+0x46,&(uint16_t){0x52},2);
  if(trial==12)put(take.bytes+0x4c,11);
  if(trial==13)put(take.bytes+0x40,0);
  if(trial==14)memcpy(take.bytes+0x44,&(uint16_t){1},2);
  if(trial==15)put(take.bytes+0x60,1);
  if(trial==16)put(player_raw+0x160c,1);
  if(trial==17)source.size=0xce1;
  if(trial==18)put(source_raw+0x2f4,0x00000102);
  if(trial==19)put(source_raw+0x2f4,0x00000302);
  if(trial==20)put(source_raw+0x2f4,0x00000402);
  if(trial==21)put(source_raw+0x2f4,0x00010102);
  if(trial>=40){
   work.room=0x105;
   C(!gh_om3be_construct_001b8ff8(source_raw,0x630,&source));
   memcpy(source_raw+0x2fe,&(uint16_t){0x3be},2);
   put(source_raw+0x610,trial==41?0:trial==42?0x2c:trial==45?4:3);
   if(trial==45)work.room=0x203; /* Matching values without the registered Give. */
   if(trial==43)put(source_raw+0x214,0);
   memcpy(take.bytes+0x46,&(uint16_t){0x41},2);
   put(take.bytes+0x4c,trial==44?31:trial==45?40:30);
   put(player_raw+0x548,(9u<<16)|100u);
  }else if(trial>=22){
   if(om322)C(!gh_om322_construct_00196058(source_raw,0x9e0,&source));
   else C(!gh_om323_construct_00197680(source_raw,0x9e0,&source));
   const unsigned phase=trial<=24?trial-21:trial==25?4:1;
   put(source_raw+0x2f4,(phase<<8)|2u);memcpy(source_raw+0x2fe,&(uint16_t){om322?0x322:0x323},2);
   put(source_raw+0x9d0,phase>=3?0xc0000000u:0x80000000u);
   if(trial==26)put(source_raw+0x9d0,0);
   if(trial==27)put(take.bytes+0x60,1);
   if(trial==28)put(source_raw+0x214,om322?0x424f28:0x424e18);
   if(trial==29)source_raw[0x2f6]=1;
   if(trial==30)source.size--;
  }
  om307_take_probe probe={.reject_sound=1,.reject_abort=1,.player=&player.view};
  gh_actor_model model={.root=player.view,.work=&work};model.native_identity=&model;
  gh_player_frame_bindings b={.player=&player,.work=&work,.init=init,.save={save,sizeof(save)},.elf=elf,.elf_bytes=elf_size,
    .model=&model,
    .take_object=&take,.take_binding_known=1,.damage_sound=om307_take_sound,.damage_sound_context=&probe,
    .damage_abort=om307_take_abort,.damage_context=&probe};
  gh_game_player_frame frame={.b=b,.bound=1,.stage=10,.damage_stage=trial==16?4:3,
    .pending_damage=10,.pending_damage_kind=0x53};
  C(gh_game_player_frame_00108ab0(&frame,&b)!=GH_PLAYER_FRAME_OK);
  if(trial>=40){
   if(trial>40)C(frame.frontier==0x12c0f8&&frame.damage_stage==4&&
       (w(player_raw+0x548)>>16)==9&&!w(init->heat+4)&&!probe.sounds);
   else{
    C(frame.frontier==0x2cba48&&frame.damage_stage==6&&frame.pending_damage==23&&
      w(player_raw+0x160c)==7&&!(w(player_raw+0x548)>>16)&&probe.sounds==1);
    const uint32_t heat=w(init->heat+4),score=w(save+0x1c);
    C(gh_game_player_frame_00108ab0(&frame,&b)!=GH_PLAYER_FRAME_OK&&
      frame.frontier==0x2cba48&&probe.sounds==2&&w(player_raw+0x160c)==7&&
      w(init->heat+4)==heat&&w(save+0x1c)==score);
   }
  }else if((trial>=5&&trial<=17)||trial==20||trial==21||trial>=25){C(frame.frontier==0x12c0f8&&frame.damage_stage==4&&
    (w(player_raw+0x548)>>16)==old_hp&&!w(init->heat+4)&&!probe.sounds);}
  else{
   const unsigned next_hp=trial==1?82:trial==2?0:trial==3?6:trial==18?64:85;
   fprintf(stderr,"OM307 take trial%u pc%08X stage%u hp%u expected%u pending%d residual%u heat%08X sounds%u rank2points%u\n",
     trial,frame.frontier,frame.damage_stage,w(player_raw+0x548)>>16,next_hp,frame.pending_damage,
     w(player_raw+0x160c),w(init->heat+4),probe.sounds,rank2_points);
   C(frame.frontier==0x2cba48&&frame.damage_stage==6&&(w(player_raw+0x548)>>16)==next_hp&&
     frame.pending_damage==10&&!w(player_raw+0x160c)&&w(init->heat+4)&&probe.sounds==1);
   const uint32_t heat=w(init->heat+4);const unsigned score=w(save+0x1c)&0xffffu;
   probe.reject_sound=0;put(source_raw+0x214,0); /* Later retries do not re-admit a fresh Take. */
   C(gh_game_player_frame_00108ab0(&frame,&b)!=GH_PLAYER_FRAME_OK&&frame.frontier==0x126770&&
     frame.damage_stage==11&&probe.sounds==2&&probe.aborts==1);
   C(gh_game_player_frame_00108ab0(&frame,&b)!=GH_PLAYER_FRAME_OK&&frame.frontier==0x126770&&
     probe.sounds==2&&probe.aborts==2&&(w(player_raw+0x548)>>16)==next_hp&&w(init->heat+4)==heat&&
     (w(save+0x1c)&0xffffu)==score);
   probe.reject_abort=0;
   C(gh_game_player_frame_00108ab0(&frame,&b)!=GH_PLAYER_FRAME_OK&&frame.frontier==0x1351d8&&
     frame.damage_stage==7&&w(player_raw+0x2f4)==(next_hp?0x101u:2u)&&probe.sounds==2&&
     (w(player_raw+0x548)>>16)==next_hp&&w(init->heat+4)==heat);
   if(next_hp)C(w(player_raw+0x5f4)==100&&w(player_raw+0x5f8)==150);
   if(trial==18&&iso)om307_player_native_reaction(iso,&player,&b,next_hp);
  }
  if(trial!=18||!iso)C(!memcmp(&expected,&init->random,sizeof(expected)));
 }
 /* qa6703: OM3BD's original impact sphere, Give52/raw20. The old
  * source position may already be back at home; authenticate the actor
  * class and committed Take, never the current room or exact XYZ. */
 {
  C(elf_size>0x41bb60-0xff000&&w(elf+0x1b88d8-0xff000)==0x24030052u&&
    w(elf+0x1b88dc-0xff000)==0x24060014u&&
    w(elf+0x41bb5c-0xff000)==0x10a064u&&w(elf+0x41badc-0xff000)==0x109e10u);
  work.room=0x200;
  memset(player_raw,0,sizeof(player_raw));C(!gh_title_player_construct_00107e40(player_raw,sizeof(player_raw),&player.view));
  put(player_raw+0x548,100u<<16|100u);put(player_raw+0x2f4,0x01010000u);
  memset(source_raw,0,sizeof(source_raw));C(!gh_om3bd_construct_001b87a8(source_raw,0x640,&source));
  memcpy(source_raw+0x2fe,&(uint16_t){0x3bd},2);put(source_raw+0x2f4,0x300);put(source_raw+0x5a8,0x3f800000);
  gh_hitarea_object impact;
  C(!gh_hitarea_object_set_active_001fd668(&give,0,&pc)&&
    !gh_hitarea_object_create_001fe0e8(init,&source,3,&impact,&present,&pc)&&present&&
    !gh_hitarea_add_sphere_001fdaf0(&impact,&shapes,(const uint8_t *)matrix,zero,0x40200000,&index,&pc));
  memcpy(impact.bytes+0x46,&(uint16_t){0x52},2);put(impact.bytes+0x4c,20);
  C(!gh_hitarea_object_set_active_001fd668(&impact,1,&pc)&&!gh_hitarea_object_set_active_001fd668(&take,1,&pc)&&
    !gh_collision_pairs_step_002b9d58(&pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&!gh_frame_counter_advance(&work));
  gh_hitarea_frame blast={0};
  C(!gh_hitarea_frame_resume_bound_001fdfd8(init,&work,1,GH_STATIC_BINARY32_REFERENCE,&blast,&ledger_bindings,&pc));
  const gh_title_player_view *from=NULL;
  C(!gh_hitarea_object_last_hit_actor(&take,&from)&&from==&source&&w(take.bytes+0x60)==3&&
    (w(take.bytes+0x46)&0xffffu)==0x52&&w(take.bytes+0x4c)==20&&
    w(take.bytes+0x40)==UINT32_MAX&&!(w(take.bytes+0x44)&0xffffu));
  uint8_t captured[0x70],catapult[0x640];memcpy(captured,take.bytes,sizeof(captured));memcpy(catapult,source_raw,sizeof(catapult));
  const gh_title_player_view original_source=source;
  const unsigned scores[]={0,rank2_points,4500},losses[]={7,9,14};
  for(unsigned level=0;level<3;++level)for(unsigned lethal=0;lethal<2;++lethal)for(unsigned fault=0;fault<14;++fault){
   source=original_source;memcpy(source_raw,catapult,sizeof(catapult));memcpy(take.bytes,captured,sizeof(captured));
   memset(player_raw,0,sizeof(player_raw));C(!gh_title_player_construct_00107e40(player_raw,sizeof(player_raw),&player.view));
   const unsigned hp=lethal?1:100,remaining=lethal?0:100-losses[level];
   put(player_raw+0x548,hp<<16|100u);put(player_raw+0x2f4,0x01010000u);
   memset(save,0,sizeof(save));memcpy(save+0x1c,&(uint16_t){scores[level]},2);save[0x1f]=1;
   memset(init->heat,0,sizeof(init->heat));put(init->heat,0x42f00000);
   gh_game_mt_seed_0030f2b0(&init->random,17);const gh_game_mt expected=init->random;
   const unsigned director=init->enemies[0x53b];
   if(fault==1)--source.size;
   if(fault==2)source.original_vtable214=0x4290c8;
   if(fault==3)put(source_raw+0x214,0);
   if(fault==4)memcpy(source_raw+0x2fe,&(uint16_t){0x3be},2);
   if(fault==5)put(source_raw+0x2f4,0x200);
   if(fault==6)memcpy(take.bytes+0x46,&(uint16_t){0x53},2);
   if(fault==7)put(take.bytes+0x4c,21);
   if(fault==8)put(take.bytes+0x40,0);
   if(fault==9)memcpy(take.bytes+0x44,&(uint16_t){1},2);
   if(fault==10)put(take.bytes+0x60,1);
   if(fault==13)put(source_raw+0x2f4,0x01000300u);
   om307_take_probe probe={.reject_sound=1,.reject_abort=1,.player=&player.view};
   gh_actor_model model={.root=player.view,.work=&work};model.native_identity=&model;
   const gh_player_frame_bindings b={.player=&player,.work=&work,.init=init,.save={save,sizeof(save)},
     .elf=elf,.elf_bytes=elf_size,.model=&model,.take_object=&take,.take_binding_known=1,
     .damage_sound=om307_take_sound,.damage_sound_context=&probe,.damage_abort=om307_take_abort,.damage_context=&probe};
   gh_game_player_frame frame={.b=b,.bound=1,.stage=10,.damage_stage=fault==11||fault==12?4:3,
     .pending_damage=fault==12?16:15,.pending_damage_kind=0x52};
   if(fault==11||fault==12)put(player_raw+0x160c,fault==11?4:5);
   C(gh_game_player_frame_00108ab0(&frame,&b)!=GH_PLAYER_FRAME_OK);
   if(fault){C(frame.frontier==0x12c0f8&&frame.damage_stage==4&&
     (w(player_raw+0x548)>>16)==hp&&!probe.sounds&&!w(init->heat+4)&&
     !memcmp(&expected,&init->random,sizeof(expected)));continue;}
   C(frame.frontier==0x2cba48&&frame.damage_stage==6&&frame.pending_damage==15&&
     frame.pending_damage_kind==0x52&&w(player_raw+0x160c)==5&&
     (w(player_raw+0x548)>>16)==remaining&&probe.sounds==1);
   const uint32_t heat=w(init->heat+4),score=w(save+0x1c);
   C(gh_game_player_frame_00108ab0(&frame,&b)!=GH_PLAYER_FRAME_OK&&frame.frontier==0x2cba48&&
     probe.sounds==2&&(w(player_raw+0x548)>>16)==remaining&&w(init->heat+4)==heat&&w(save+0x1c)==score);
   probe.reject_sound=0;put(source_raw+0x214,0); /* Completed admission is not repeated. */
   C(gh_game_player_frame_00108ab0(&frame,&b)!=GH_PLAYER_FRAME_OK&&frame.frontier==0x126770&&
     frame.damage_stage==11&&probe.sounds==3&&probe.aborts==1);
   C(gh_game_player_frame_00108ab0(&frame,&b)!=GH_PLAYER_FRAME_OK&&frame.frontier==0x126770&&
     probe.sounds==3&&probe.aborts==2&&w(init->heat+4)==heat&&w(save+0x1c)==score);
   probe.reject_abort=0;
   C(gh_game_player_frame_00108ab0(&frame,&b)!=GH_PLAYER_FRAME_OK&&frame.frontier==0x1351d8&&
     frame.damage_stage==7&&w(player_raw+0x2f4)==(lethal?0x102u:0x301u)&&
     (w(player_raw+0x548)>>16)==remaining&&w(player_raw+0x160c)==5&&
     w(init->heat+4)==heat&&w(save+0x1c)==score&&init->enemies[0x53b]==director&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   if(!lethal)C(w(player_raw+0x5f4)==100&&w(player_raw+0x5f8)==150);
   /* Re-enter only the ELF dispatch with the same live player.
    * Give46 selects the sixth fall for both recovery and death. */
   put(player_raw+0x5f4,0);put(player_raw+0x5f8,0);
   frame.damage_stage=13;frame.pending_damage_kind=0x46;frame.stage=10;
   C(gh_game_player_frame_00108ab0(&frame,&b)!=GH_PLAYER_FRAME_OK&&frame.frontier==0x1351d8&&
     frame.damage_stage==7&&w(player_raw+0x2f4)==(lethal?0x06000102u:0x06000301u)&&
     w(player_raw+0x5f4)==(lethal?0u:100u)&&w(player_raw+0x5f8)==(lethal?0u:150u)&&
     (w(player_raw+0x548)>>16)==remaining&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  puts("PASS actual OM3BD Give52 collision, raw20 ->15/residual5, inherited100HP ranks1/2/5, lethal table,13 refusals and sound/abort retries, no grenade director/MT");
 }
 C(!gh_hitarea_shapes_abort(init,&pc)&&!gh_game_object_pool_release_001fdfa8(init,&pc));
 int freed;C(!gh_collision_pairs_free_002a7280(&pairs,&freed)&&freed&&!gh_collision_pairs_release(&pairs)&&!gh_heap_destroy(heap));
 free(init);puts("PASS real OM307->PL00 collision ledger Give53/raw10: states0102/0202/0302, observed rank1 HP69->64, rank2/5/lethal, OM346 and OM323 substate1..3, inactive and invalid sources, CORE6E+abort retry and common53 selectors without RNG");
}

static gh_player_init_status pause_rise_bind(void *opaque,const gh_player_motion_request *request,uint32_t *pc)
{
 unsigned *calls=opaque;++*calls;
 C(request->blend_frames==10&&request->release_previous_sequence==1);
 *pc=0x2a8578;return GH_PLAYER_INIT_UNSUPPORTED;
}

static void check_rise_attack_bind(uint8_t *elf,size_t elf_bytes)
{
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);
 gh_actor_model model={0};uint8_t resource[0x524]={0};
 put(resource+0x174,100);put(resource+0x178,200);put(resource+0x51c,300);put(resource+0x520,400);
 for(unsigned trial=0;trial<4;++trial){
  gh_game_title_player player={0};uint8_t actor[GH_TITLE_PLAYER_BYTES];
  gh_boot_work work={.room=0x100};unsigned calls=0;
  C(!gh_title_player_construct_00107e40(actor,sizeof(actor),&player.view));
  actor[0x2f7]=trial==1||trial==3;
  if(trial==2)put((uint8_t *)&work,0x80);
  memset(actor+0x1660,0xbb,0x25);
  gh_player_frame_bindings b={.player=&player,.init=init,.work=&work,.elf=elf,.elf_bytes=elf_bytes,
   .model=&model,.resource=resource,.resource_bytes=sizeof(resource)-(trial==3),
   .initialize_motion=pause_rise_bind,.motion_context=&calls};
  gh_game_player_frame f={.b=b,.bound=1,.stage=15,.state_entry=0x11b280};
  C(gh_game_player_frame_00108ab0(&f,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&f.frontier==0x2a8578);
  if(trial==3){C(!calls&&!f.hurt_phase&&w(actor+0x1668)==0xbbbbbbbbu);continue;}
  C(calls==1&&f.hurt_phase==1&&f.pending_motion.motion_offset==(trial?300u:100u));
  C(f.pending_motion.sequence_candidate_offset==(trial?400u:200u));
  if(!trial){C(w(actor+0x1668)==0xbbbbbbbbu&&actor[0x1684]==0xbb);continue;}
  for(unsigned side=0;side<2;++side){
   C(w(actor+0x1660+side*4)==0x17&&w(actor+0x1668+side*4)==10);
   C(w(actor+0x1670+side*4)==0x2a&&!w(actor+0x1678+side*4));
   uint16_t cue;memcpy(&cue,actor+0x1680+side*2,2);C(cue==10);
  }
  C(!actor[0x1684]);
  put(actor+0x1668,123); /* The paused motion bind resumes after the setters. */
  C(gh_game_player_frame_00108ab0(&f,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&calls==2&&w(actor+0x1668)==123);
 }
 free(init);
}

static void check_fall_clip_rows(uint8_t *elf,size_t elf_bytes)
{
 static const unsigned variants[]={0,1,2,3,4,5,6,7,255};
 static const unsigned fixed[]={0,0x158,0x4fc,0x514,0x164,0x504,0x50c};
 static const unsigned random_rows[]={0x158,0x4fc,0x164,0x504,0x50c};
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);
 gh_game_title_player player={0};uint8_t actor[GH_TITLE_PLAYER_BYTES],resource[0x51c]={0};
 C(!gh_title_player_construct_00107e40(actor,sizeof(actor),&player.view));
 gh_actor_model model={0};gh_boot_work work={.room=0x100};
 for(unsigned i=1;i<7;++i){
  put(resource+fixed[i],0x1000u+fixed[i]);
  put(resource+fixed[i]+4,0x2000u+fixed[i]);
 }
 gh_player_frame_bindings bindings={.player=&player,.model=&model,.resource=resource,
  .resource_bytes=sizeof(resource),.elf=elf,.elf_bytes=elf_bytes,.work=&work,.init=init,
  .initialize_motion=grab_release_begin};
 for(unsigned i=0;i<sizeof(variants)/sizeof(variants[0]);++i){
  unsigned variant=variants[i],row;
  gh_game_mt_seed_0030f2b0(&init->random,703);gh_game_mt expected=init->random;
  if(variant>=1&&variant<=6)row=fixed[variant];
  else {uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw));row=random_rows[draw%5u];}
  actor[0x2f6]=0;actor[0x2f7]=(uint8_t)variant;
  gh_game_player_frame frame={.b=bindings,.bound=1,.stage=15,.state_entry=0x11add8};
  C(gh_game_player_frame_00108ab0(&frame,&bindings)==GH_PLAYER_FRAME_UNSUPPORTED);
  C(frame.frontier==0x2cba48&&frame.hurt_phase==1&&frame.pending_motion.blend_frames==2);
  C(frame.pending_motion.motion_offset==0x1000u+row&&frame.pending_motion.sequence_candidate_offset==0x2000u+row);
  C(!memcmp(&init->random,&expected,sizeof(expected)));
  C(gh_game_player_frame_00108ab0(&frame,&bindings)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x2cba48);
  C(!memcmp(&init->random,&expected,sizeof(expected)));
 }
 actor[0x2f7]=3;bindings.resource_bytes=0x51b;
 gh_game_player_frame short_row={.b=bindings,.bound=1,.stage=15,.state_entry=0x11add8};
 C(gh_game_player_frame_00108ab0(&short_row,&bindings)==GH_PLAYER_FRAME_UNSUPPORTED);
 C(short_row.frontier==0x2a8578&&!short_row.hurt_phase);
 /* The lethal caller dispatches through 41C790. Retrying the
  * following direction query must not redraw even on fallback. */
 work.room=0x105;
 gh_game_player_frame short_lethal={.b=bindings,.bound=1,.stage=15,.state_entry=0x122e90,.hurt_phase=5};
 C(gh_game_player_frame_00108ab0(&short_lethal,&bindings)==GH_PLAYER_FRAME_UNSUPPORTED&&
   short_lethal.hurt_phase==5&&short_lethal.frontier==0x2a8578);
 bindings.resource_bytes=sizeof(resource);
 for(unsigned i=0;i<sizeof(variants)/sizeof(variants[0]);++i){
  const unsigned variant=variants[i];
  actor[0x2f7]=(uint8_t)variant;
  gh_game_mt expected=init->random;
  unsigned row;
  if(variant>=1&&variant<=6)row=fixed[variant];
  else {uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw));row=random_rows[draw%5u];}
  gh_game_player_frame lethal={.b=bindings,.bound=1,.stage=15,.state_entry=0x122e90,.hurt_phase=5};
  for(unsigned attempt=0;attempt<2;++attempt){
   C(gh_game_player_frame_00108ab0(&lethal,&bindings)==GH_PLAYER_FRAME_UNSUPPORTED);
   C(lethal.frontier==0x123070&&lethal.hurt_phase==6);
   C(lethal.pending_motion.motion_offset==0x1000u+row&&lethal.pending_motion.sequence_candidate_offset==0x2000u+row);
   C(lethal.pending_motion.blend_frames==2&&lethal.pending_motion.release_previous_sequence);
   C(!memcmp(&init->random,&expected,sizeof(expected)));
  }
 }
 free(init);
}

/* Resume the real hurt caller at its input phase through the public frame API.
 * A missing post-frame node cache catches the selected state before any next
 * dodge motion can execute; this is not a direct private-helper invocation. */
#include "r400_hurt_door_input_fixture.inc"
static void check_hurt_buffered_evade(const void *elf,size_t elf_bytes)
{
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);
 gh_game_init_state_initialize(init);
 gh_game_title_player player={0};
 uint8_t actor[GH_TITLE_PLAYER_BYTES];
 gh_boot_work work={.room=0x102};
 uint8_t other_bytes[0x300]={0};
 gh_title_player_view other={.bytes=other_bytes,.size=sizeof(other_bytes)};
 enum { EMPTY, UNKNOWN, HAS_6A0, HAS_698 };
 for(unsigned auxiliary=EMPTY;auxiliary<=HAS_698;++auxiliary){
  memset(actor,0,sizeof(actor));
  C(!gh_title_player_construct_00107e40(actor,sizeof(actor),&player.view));
  put(actor+0x2f4,0x00010101u); /* Actual 11AAA0 hurt state, motion already live. */
  put(actor+0x3ac,0x40u);
  put(actor+0x548,0x00440064u); /* HP68 / max100, no damage call in this gate. */
  put(actor+0x15f4,0x10000000u);
  put(actor+0x54c,0x3f800000u);
  actor[0x627]=2;
  actor[0x61e]=1; /* Would require the intentionally absent right-stick camera. */
  put(actor+0x610,0x7fc00000u);
  put(actor+0x614,0x7fc00000u);
  if(auxiliary==HAS_698)put(actor+0x698,1);
  if(auxiliary==HAS_6A0)put(actor+0x6a0,1);
  gh_game_mt_seed_0030f2b0(&init->random,3261);
  const gh_game_mt before=init->random;
  const gh_player_frame_bindings b={.player=&player,.work=&work,.init=init,
   .current_player=&player.view,.elf=elf,.elf_bytes=elf_bytes,
   .take_binding_known=1,.auxiliary_bindings_known=auxiliary!=UNKNOWN,
   .aux_698=auxiliary==HAS_698?&other:NULL,.aux_6a0=auxiliary==HAS_6A0?&other:NULL,
   .numeric_policy=GH_CAMERA_NATIVE_BINARY32_REFERENCE};
  C(!b.camera&&!b.node_cache);
  gh_game_player_frame frame={.b=b,.bound=1,.stage=15,
   .state_entry=0x11aaa0,.hurt_phase=10};
  const gh_player_frame_status status=gh_game_player_frame_00108ab0(&frame,&b);
  C(status==GH_PLAYER_FRAME_UNSUPPORTED);
  C(w(actor+0x548)==0x00440064u&&!memcmp(&before,&init->random,sizeof(before)));
  C(actor[0x627]==2&&actor[0x61e]==1&&w(actor+0x54c)==0x3f800000u&&
    w(actor+0x610)==0x7fc00000u&&w(actor+0x614)==0x7fc00000u);
  if(auxiliary==UNKNOWN||auxiliary==HAS_6A0){
   C(frame.frontier==0x123938&&frame.stage==15&&!frame.input_result&&
     w(actor+0x2f4)==0x00010101u&&w(actor+0x15f4)==0x10000000u);
  }else{
   C(frame.frontier==0x1236e8&&frame.stage==17&&frame.input_result==1&&
     w(actor+0x2f4)==0x600u&&w(actor+0x15f4)==0x10000400u);
   C(frame.post_state.effect_phase==2&&!frame.post_state.effect_action);
  }
 }
 free(init);
 puts("PASS hurt buffered evade through 11AAA0: state 0600 before right-stick input, 698 bypassed, 6A0 and unknown ownership retained");
}

static void check_root_resume(void)
{
  enum { ROTATE = 3, TRANSLATE = 9, NEXT = 27 };
  uint8_t p[0x400] = {0}, phase = ROTATE;
  gh_title_player_view view = {.bytes = p, .size = sizeof(p)};
  gh_boot_work work = {0};
  uint32_t pc = 0;
  put(p + 0x364, 0x7fc00000u);
  C(gh_player_root_step(&view, &work, &phase, ROTATE, TRANSLATE, NEXT, &pc) == GH_PLAYER_DELTA_NUMERIC &&
    pc == 0x14f9f0 && phase == ROTATE && !w(p + 0x104));
  put(p + 0x364, 0x3f000000);
  put(p + 0x110, 0x3f800000);
  put(p + 0x330, 0x3f800000);
  C(gh_player_root_step(&view, &work, &phase, ROTATE, TRANSLATE, NEXT, &pc) == GH_PLAYER_DELTA_ARGUMENT &&
    pc == 0x14f928 && phase == TRANSLATE && w(p + 0x104) == 0x3f000000);
  view.alias_f0 = p + 0x80;
  C(!gh_player_root_step(&view, &work, &phase, ROTATE, TRANSLATE, NEXT, &pc) && !pc && phase == NEXT &&
    w(p + 0x104) == 0x3f000000 && w(view.alias_f0));
  uint8_t done[sizeof(p)];
  memcpy(done, p, sizeof(p));
  C(!gh_player_root_step(&view, &work, &phase, ROTATE, TRANSLATE, NEXT, &pc) &&
    !memcmp(done, p, sizeof(p)) && phase == NEXT);
}
int main(int argc, char **argv)
{
  C(argc == 2 || argc == 3);
  check_root_resume();
  FILE *f = fopen(argv[1], "rb");
  C(f && !fseek(f, 0, SEEK_END));
  long bytes = ftell(f);
  C(bytes > 52 && !fseek(f, 0, SEEK_SET));
  uint8_t *elf = malloc((size_t)bytes);
  C(elf && fread(elf, 1, (size_t)bytes, f) == (size_t)bytes);
  fclose(f);
  check_hurt_buffered_evade(elf, (size_t)bytes);
  check_hurt_door_input(elf, (size_t)bytes);
  test_shot_evade(elf, (size_t)bytes);
  check_fall_clip_rows(elf, (size_t)bytes);
  check_rise_attack_bind(elf, (size_t)bytes);
  check_r101_dying_dispatch(elf, (size_t)bytes);
  check_r101_short_death(elf, (size_t)bytes);
  check_short_grab_death(elf, (size_t)bytes);
  check_paired_grab_death(elf, (size_t)bytes);
  check_retained_fall(elf, (size_t)bytes, 18, 92, 0, 1);
  check_retained_fall(elf, (size_t)bytes, 9, 96, 0, 1);
  check_retained_fall(elf, (size_t)bytes, 18, 100, 1, 1);
  check_retained_fall(elf, (size_t)bytes, 18, 100, 0, 0);
  gh_game_init_state *init = malloc(sizeof(*init));
  C(init);
  gh_game_init_state_initialize(init);
  gh_game_pl_camera camera = {0};
  C(!gh_game_camera_construct_pl_00139bc8(&camera, &init->camera, GH_CAMERA_NATIVE_BINARY32_REFERENCE));
  init->active_camera = &init->camera;
  uint8_t raw[GH_TITLE_PLAYER_BYTES], save[GH_CORE_SAVE_BYTES] = {0}, scenario[0x120] = {0};
  gh_game_title_player player = {0};
  gh_boot_work work = {0};
  gh_player_frame_bindings bindings = {.player = &player,
                                       .work = &work,
                                       .init = init,
                                       .camera = &camera,
                                       .save = {save, sizeof(save)},
                                       .scenario = {scenario, sizeof(scenario), NULL},
                                       .current_player = &player.view,
                                       .elf = elf,
                                       .elf_bytes = (size_t)bytes,
                                       .numeric_policy = GH_CAMERA_NATIVE_BINARY32_REFERENCE};
  const int modes[] = {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO};
  for (unsigned m = 0; m < 4; m++) {
    memset(raw, 0, sizeof(raw));
    C(!gh_title_player_construct_00107e40(raw, sizeof(raw), &player.view));
    memset(&work, 0, sizeof(work));
    work.room = 0x100;
    uint8_t *workbytes = (uint8_t *)&work;
    workbytes[0x1f1] = 127;
    workbytes[0x1f2] = 128;
    put(workbytes + 8, 0x90);
    put(raw + 0x5f8, 1);
    put(raw + 0x5f4, 0xabcdef12);
    put(raw + 0x5fc, 2);
    put(raw + 0x15d0, 0xbf000000);
    raw[0x648] = 1;
    put(raw + 0x640, 0x12345678);
    raw[0x1600] = 255;
    uint16_t half = 0x8000;
    memcpy(raw + 0x1616, &half, 2);
    C(!fesetround(modes[m]));
    feclearexcept(FE_ALL_EXCEPT);
    feraiseexcept(FE_DIVBYZERO);
    int flags = fetestexcept(FE_ALL_EXCEPT);
    gh_game_player_frame frame = {0};
    C(gh_game_player_frame_00108ab0(&frame, &bindings) == GH_PLAYER_FRAME_UNSUPPORTED &&
      frame.frontier == 0x306528 && frame.stage == 9 && frame.heat_stage == 5 && fegetround() == modes[m] &&
      fetestexcept(FE_ALL_EXCEPT) == flags);
    C(w(raw + 0x60c) == 0x467c0400 && w(raw + 0x604) == 0 && raw[0x61c] == 1 && raw[0x61d] == 1 &&
      raw[0x61f] == 1 && raw[0x61e] == 1 && raw[0x620] == 1 && w(raw + 0x610) == 0x3fc90fdb &&
      raw[0x628] == 10 && raw[0x621] == 3 && raw[0x622] == 3 && w(raw + 0x600) == 0x3f800000 &&
      w(raw + 0x5f8) == 0 && w(raw + 0x5f4) == 0xabcdef12 && w(raw + 0x5fc) == 1 &&
      w(raw + 0x15d0) == 0xbfc00000 && raw[0x1600] == 254 && w(raw + 0x640) == 0 && raw[0x648] == 0 &&
      w(raw + 0x1644) == 2 && w(raw + 0x1658) == 15);
    memcpy(&half, raw + 0x1616, 2);
    C(half == 0x7fff);
    uint8_t snapshot[GH_TITLE_PLAYER_BYTES];
    memcpy(snapshot, raw, sizeof(raw));
    memset(workbytes + 0x1f0, 0, 4);
    put(workbytes + 8, 0);
    C(gh_game_player_frame_00108ab0(&frame, &bindings) == GH_PLAYER_FRAME_UNSUPPORTED &&
      !memcmp(snapshot, raw, sizeof(raw)));
    gh_player_frame_bindings foreign = bindings;
    gh_boot_work other = work;
    foreign.work = &other;
    C(gh_game_player_frame_00108ab0(&frame, &foreign) == GH_PLAYER_FRAME_BUSY);
  }
  C(!fesetround(FE_TONEAREST));
  gh_game_player_frame frame = {0};
  put((uint8_t *)&work + 0x5d8, 0x80000000);
  uint8_t before[GH_TITLE_PLAYER_BYTES];
  memcpy(before, raw, sizeof(raw));
  C(!gh_game_player_frame_00108ab0(&frame, &bindings) && !frame.bound && !memcmp(before, raw, sizeof(raw)));
  put((uint8_t *)&work + 0x5d8, 0);
  put(init->object_pool + 0xacd0, 1);
  C(!gh_game_player_frame_00108ab0(&frame, &bindings) && !frame.bound && !memcmp(before, raw, sizeof(raw)));
  put(init->object_pool + 0xacd0, 0);
  memset(raw, 0, sizeof(raw));
  C(!gh_title_player_construct_00107e40(raw, sizeof(raw), &player.view));
  put(raw + 0x5fc, 1);
  raw[0x621] = 7;
  C(gh_game_player_frame_00108ab0(&frame, &bindings) == GH_PLAYER_FRAME_UNSUPPORTED && frame.stage == 3 &&
    frame.frontier == 0x306200 && w(raw + 0x5fc) == 0 && raw[0x621] == 6);
  C(gh_game_player_frame_00108ab0(&frame, &bindings) == GH_PLAYER_FRAME_UNSUPPORTED &&
    frame.frontier == 0x306200 && raw[0x621] == 6);
  /* Actual Heat ordinary no-effect branch, stage multiplier fallback and
  *158288 scalar sign. Full frame remains strict at next109928 consumer. */
  memset(raw, 0, sizeof(raw));
  C(!gh_title_player_construct_00107e40(raw, sizeof(raw), &player.view));
  memset(&work, 0, sizeof(work));
  work.room = 0x100;
  scenario[0x14] = 1;
  init->enemies[0x5b4] = 8;
  uint16_t phase = 3;
  memcpy(raw + 0x5f2, &phase, 2);
  phase = 4;
  memcpy(raw + 0x434, &phase, 2);
  memset(&frame, 0, sizeof(frame));
  C(gh_game_player_frame_00108ab0(&frame, &bindings) == GH_PLAYER_FRAME_UNSUPPORTED &&
    frame.frontier == 0x2c2490 && frame.stage == 10 && frame.heat_stage == 7 &&
    w(raw + 0x600) == 0x4019999a && w(raw + 0x444) == 0xbf800000 && w(raw + 0x5dc) == 0x3f800000 &&
    w(raw + 0x5a8) == 0x3f800000);
  scenario[0x14] = 0;
  /* Real heat drain/ratio classification, ready gate avoids effect when
  *phase already1. No generic success provider is supplied. */
  memset(raw, 0, sizeof(raw));
  C(!gh_title_player_construct_00107e40(raw, sizeof(raw), &player.view));
  put(raw + 0x15f4, 0x20);
  phase = 1;
  memcpy(raw + 0x5f2, &phase, 2);
  put(init->heat, 0x42c80000);
  put(init->heat + 4, 0x42a00000);
  put(init->heat + 8, 0);
  put(init->heat + 12, 0x41200000);
  init->heat[0x10] = 1;
  memset(&frame, 0, sizeof(frame));
  C(gh_game_player_frame_00108ab0(&frame, &bindings) == GH_PLAYER_FRAME_UNSUPPORTED &&
    frame.frontier == 0x2c2490 && w(init->heat + 4) < 0x42a00000 && w(init->heat + 0x14) == 1 &&
    w(raw + 0x444) == 0x3f800000);
  init->heat[0x10] = 0; /* Real history has five slots, press10 clears before enqueue2; simultaneous
  *80+10 follows10, no invented edge/repeat event processing. */
  memset(raw + 0x1644, 0, 24);
  put((uint8_t *)&work + 8, 0x80);
  for (unsigned i = 0; i < 7; i++)
    C(!gh_game_player_button_history_00126820(&player.view, &work));
  for (unsigned i = 0; i < 5; i++)
    C(w(raw + 0x1644 + i * 4) == 1);
  put((uint8_t *)&work + 8, 0x90);
  C(!gh_game_player_button_history_00126820(&player.view, &work) && w(raw + 0x1644) == 2 &&
    !w(raw + 0x1648));
  put((uint8_t *)&work + 8, 0);
  for (unsigned i = 0; i < 15; i++)
    C(!gh_game_player_button_history_00126820(&player.view, &work));
  C(w(raw + 0x1644) == 2 && !w(raw + 0x1658));
  C(!gh_game_player_button_history_00126820(&player.view, &work) && !w(raw + 0x1644));
  /* Shared exact-operation polynomial against independent longdouble atan2
  * for all signed pad pairs. This checks domain/quadrants, not EEbit identity. */
  test_roulette_rows(elf, (size_t)bytes);
  test_r103_roulette_owner(elf, (size_t)bytes);
  if (argc == 3)
    test_grab_native_release(argv[2], elf, (size_t)bytes);
  test_west31_grab_follow(elf, (size_t)bytes);
  test_retired_escape_phase1(elf, (size_t)bytes);
  test_om307_player_take(elf, (size_t)bytes, argc == 3 ? argv[2] : NULL);
  long double max_error = 0;
  for (int x = -128; x <= 127; x++)
    for (int y = -128; y <= 127; y++) {
      float angle;
      uint32_t pc;
      C(!gh_game_angle_001f8180((float)x, (float)y, &angle, GH_CAMERA_NATIVE_BINARY32_REFERENCE, &pc));
      long double expected = (x || y) ? atan2l((long double)x, (long double)y) : 0,
                  error = fabsl((long double)angle - expected);
      if (error > max_error)
        max_error = error;
      C(error < .000002L);
    }
  float untouched = 17;
  uint32_t pc;
  C(gh_game_angle_001f8180(NAN, 1, &untouched, GH_CAMERA_NATIVE_BINARY32_REFERENCE, &pc) ==
        GH_CAMERA_NUMERIC &&
    untouched == 17 && pc == 0x1f8180);
  free(init);
  free(elf);
  printf(
      "PASS original108AB0 prefix/history/gates/timers/resume/4FEnv;65536signedpadangle oracle max%.9g; exact frontier306528\n",
      (double)max_error);
  return 0;
}
