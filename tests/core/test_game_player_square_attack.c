#include "game_player_square_attack.h"
#include "game_player_square_input.h"
#include "game_player_idle_input.h"
#include "game_player_door_probe.h"
#include "game_actor_motion_call.h"
#include "game_actor_motion_step.h"
#include "game_actor_motion_ik.h"
#include "disc.h"
#include "player_combo_expected.inc"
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
 unsigned triangle,alias,style3;
 uint32_t expected_start,expected_blend;
} bridge;
static gh_player_init_status capture_motion(void*ctx,const gh_player_motion_request*r,uint32_t*f)
{
 *(gh_player_motion_request*)ctx=*r;*f=0x2a8578;return GH_PLAYER_INIT_UNSUPPORTED;
}
static gh_player_init_status begin_motion(void*ctx,const gh_player_motion_request*r,uint32_t*f)
{
 bridge *b=ctx;
 b->begins++;
 if(b->alias==2)C(r->start_frame_bits==b->expected_start&&r->blend_frames==b->expected_blend);
 else if(b->alias)C(r->start_frame_bits==0x3f800000u);
 else if(b->triangle)C(r->motion_offset==word(r->resource+0x110)&&
    r->sequence_candidate_offset==word(r->resource+0x118)&&r->start_frame_bits==0x40a00000u&&
    r->blend_frames==(b->style3?5u:7u)&&
    r->flags==0x40&&r->release_previous_sequence);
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
static gh_actor_motion_status record_effect(void *context,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *frontier)
{
 bridge *b=context;
 C(actor==&b->bindings.model->root);
 (void)kind;(void)mode;*frontier=0;
 return GH_ACTOR_MOTION_OK; /* Recording transport, not an in-game effect implementation. */
}
static gh_actor_motion_status sound(void *context,const gh_motion_sound_request *r,uint32_t *handle,uint32_t *frontier)
{
 bridge *b=context;
 C(r->actor==&b->bindings.model->root&&r->model==b->bindings.model&&!r->part);
 if(b->alias==2){++b->sounds;*handle=17;return GH_ACTOR_MOTION_OK;}
 if(b->triangle){
  C(num(b->bindings.model->root.bytes+0x430)==(b->sounds?12.0f:8.0f));
  C(r->bank==0&&r->program==(b->sounds?243:203));
  ++b->sounds;*handle=17;return GH_ACTOR_MOTION_OK;
 }
 C(r->bank==0&&r->program==(b->sounds<2?203:24));
 b->sounds++;
 if(b->sounds==1){*frontier=0x2cba48;return GH_ACTOR_MOTION_BUSY;}
 *handle=17;
 return GH_ACTOR_MOTION_OK;
}
typedef struct {
 unsigned calls;
 uint32_t start,blend;
} alias_retry;

static gh_player_init_status alias_begin(void *context,
 const gh_player_motion_request *request,uint32_t *frontier)
{
 alias_retry *retry=context;
 C(request->start_frame_bits==retry->start&&request->blend_frames==retry->blend);
 if(!retry->calls++){
  *frontier=0x2a8578;
  return GH_PLAYER_INIT_UNSUPPORTED;
 }
 *frontier=0;
 return GH_PLAYER_INIT_OK;
}

typedef struct {
 uint32_t skill,family,power;
 uint16_t rows[4],shape[2],effect[2],cue[2];
 uint32_t start,blend_override;
} batch_clip;
static batch_clip expected_clip_at(unsigned index)
{
 for(unsigned group=0;group<sizeof(gh_expected_combo_cases)/sizeof(gh_expected_combo_cases[0]);++group){
  const gh_expected_combo_case *c=&gh_expected_combo_cases[group];
  if(index>=c->count){index-=c->count;continue;}
  batch_clip result={.skill=c->skills[index],.family=c->skills[0],.power=c->power[index],
      .start=c->start,.blend_override=c->blend_override};
  memcpy(result.rows,c->rows,sizeof(result.rows));memcpy(result.shape,c->shape,sizeof(result.shape));
  memcpy(result.effect,c->effect,sizeof(result.effect));memcpy(result.cue,c->cue,sizeof(result.cue));
  return result;
 }
 C(0);
 return (batch_clip){0};
}
static void check_combo_cues(const uint8_t *pl,size_t n)
{
 unsigned checked=0,accepted=0,literals=0;
 for(unsigned j=0;j<GH_EXPECTED_COMBO_SKILLS;++j){
  const batch_clip expected=expected_clip_at(j);
  const size_t motion=word(pl+expected.rows[0]);
  for(unsigned variant=1;variant<=3;++variant){
   const size_t sequence=word(pl+expected.rows[variant]);
   if(expected.rows[0]==expected.rows[variant])continue;
   C(sequence<=n&&n-sequence>=0x20&&!memcmp(pl+sequence,"SEQ",4));
   const uint32_t header=word(pl+sequence+12);
   const size_t start=header&0xffff,count=header>>16;
   C(start<=n-sequence&&count<=(n-sequence-start)/12);
   for(size_t i=0;i<count;++i){
    const uint8_t *record=pl+sequence+start+i*12;
    const int match=word(record)>>16==0xca&&word(record+4)==4&&!word(record+8);
    C(gh_player_combo_motion_ca_cue(expected.skill,pl,n,motion,sequence,i,record)==match);
    const int e2 = (expected.skill == 84 && i == 0) || (expected.skill == 52 && i == 1);
    C(gh_player_combo_motion_e2_cue(expected.skill, pl, n, motion, sequence, i, record) == e2);
    if (e2) {
      ++literals;
      C(word(record) == (expected.skill == 84 ? 0x00e2000au : 0x00e2000bu));
      C(!gh_player_combo_motion_e2_cue(37, pl, n, motion, sequence, i, record));
      C(!gh_player_combo_motion_e2_cue(expected.skill, pl, n, motion + 1, sequence, i, record));
      C(!gh_player_combo_motion_e2_cue(expected.skill, pl, n, motion, sequence + 1, i, record));
      C(!gh_player_combo_motion_e2_cue(expected.skill, pl, n, motion, sequence, i ^ 1, record));
      C(!gh_player_combo_motion_e2_cue(expected.skill, pl, sequence + start + 12 * count - 1, motion,
                                       sequence, i, record));
      for (unsigned k = 0; k < 12; ++k) {
        uint8_t changed[12];
        memcpy(changed, record, sizeof(changed));
        changed[k] ^= 1;
        C(!gh_player_combo_motion_e2_cue(expected.skill, pl, n, motion, sequence, i, changed));
      }
    }
    ++checked;
    if(!match)continue;
    ++accepted;
    if(expected.skill==37)C(i==1&&word(record)==0x00ca0009);
    C(!gh_player_combo_motion_ca_cue(53,pl,n,motion,sequence,i,record));
    C(!gh_player_combo_motion_ca_cue(expected.skill,pl,n,motion+1,sequence,i,record));
    C(!gh_player_combo_motion_ca_cue(expected.skill,pl,n,motion,sequence+1,i,record));
    C(!gh_player_combo_motion_ca_cue(expected.skill,pl,n,motion,sequence,count,record));
    C(!gh_player_combo_motion_ca_cue(expected.skill,pl,sequence+start+12*count-1,
         motion,sequence,i,record));
    C(!gh_player_combo_motion_ca_cue(expected.skill,pl,n,motion,SIZE_MAX,i,record));
    if(expected.skill==4)C(!gh_player_combo_motion_ca_cue(95,pl,n,motion,sequence,i,record));
    for(unsigned k=0;k<12;++k){
     uint8_t changed[12];memcpy(changed,record,sizeof(changed));changed[k]^=1;
     C(!gh_player_combo_motion_ca_cue(expected.skill,pl,n,motion,sequence,i,changed));
    }
   }
  }
 }
 C(checked==727&&accepted==100&&literals==6);
}
static void check_saved_skill_dispatch(const gh_player_frame_bindings *original)
{
 static const uint16_t rooms[]={0x100,0x103,0x104,0x200};
 static const unsigned slots[]={0,2,3};
 unsigned requests=0;
 gh_player_frame_bindings b=*original;
 uint8_t *p=b.player->view.bytes;
 uint8_t backup[GH_TITLE_PLAYER_BYTES],save[GH_CORE_SAVE_BYTES];
 memcpy(backup,p,sizeof(backup));memcpy(save,b.save.bytes,sizeof(save));
 const uint16_t saved_room=b.work->room;
 b.save=(gh_core_save_view){save,sizeof(save)};
 for(unsigned room=0;room<4;++room)for(unsigned j=0;j<GH_EXPECTED_COMBO_SKILLS;++j)
 for(unsigned style=0;style<5;++style)for(unsigned slot_index=0;slot_index<3;++slot_index){
  ++requests;
  const batch_clip expected=expected_clip_at(j);
  const unsigned set=3,slot=slots[slot_index];
  b.work->room=rooms[room];
  memcpy(save+0x1d0+set*0x24,&(uint32_t){slot+1},4);
  memcpy(save+0x1b0+set*0x24+slot*4,&expected.skill,4);
  memcpy(p+0x5e0,&(uint32_t){(set<<16)|slot},4);
  memcpy(p+0x5f2,&(uint16_t){style},2);
  memcpy(p+0x2f4,&(uint32_t){0xb00},4);
  memcpy(p+0x5e8,&(uint32_t){0x72},4);
  b.initialize_motion=NULL;
  gh_player_square_attack call={0};
  C(gh_player_square_attack_begin_00126918(&call,&b)==GH_PLAYER_FRAME_UNSUPPORTED);
  C(call.frontier==0x2a8578&&call.stage==1&&call.skill==expected.skill);
  C(gh_player_combo_motion_supported(expected.skill));
  C(gh_player_combo_motion_alias(expected.skill,expected.family));
  C(!gh_player_combo_motion_alias(expected.skill,0xff));
  const uint32_t start=expected.start;
  const unsigned blend=expected.blend_override?expected.blend_override:style==3?5:7;
  C(call.motion.motion_offset==word(b.resource+expected.rows[0]));
  C(call.motion.sequence_candidate_offset==word(b.resource+expected.rows[style<3?1:style==3?2:3]));
  C(call.motion.start_frame_bits==start&&call.motion.blend_frames==blend);
  C(call.motion.flags==0x40&&call.motion.release_previous_sequence);
  for(unsigned side=0;side<2;++side){
   C(word(p+0x1660+4*side)==expected.shape[side]);
   C(word(p+0x1668+4*side)==expected.power);
   C(word(p+0x1670+4*side)==expected.effect[side]);
   C(!word(p+0x1678+4*side));
   uint16_t cue;
   memcpy(&cue,p+0x1680+2*side,2);
   C(cue==expected.cue[side]);
  }
  C(word(p+0x5e8)==0x72); /* The outer frame writes actual ID only on success. */
  if(start){
   gh_actor_motion_bindings seek={.model=b.model,.work=b.work,
       .resource=b.resource,.resource_bytes=b.resource_bytes};
   C(gh_actor_motion_seek_start_for_motion(&seek,call.motion.motion_offset,
       call.motion.sequence_candidate_offset,start,call.motion.blend_frames,0x40));
   C(!gh_actor_motion_seek_start_for_motion(&seek,call.motion.motion_offset,
       call.motion.sequence_candidate_offset,start,call.motion.blend_frames,0));
   C(!gh_actor_motion_seek_start_for_motion(&seek,call.motion.motion_offset,
       call.motion.sequence_candidate_offset,start,blend==5?7:5,0x40));
   C(!gh_actor_motion_seek_start_for_motion(&seek,call.motion.motion_offset,
       call.motion.sequence_candidate_offset,start^1u,call.motion.blend_frames,0x40));
   const uint32_t effect=word(p+0x1674);
   memcpy(p+0x1674,&(uint32_t){0xffff},4);
   C(!gh_actor_motion_seek_start_for_motion(&seek,call.motion.motion_offset,
       call.motion.sequence_candidate_offset,start,call.motion.blend_frames,0x40));
   memcpy(p+0x1674,&effect,4);
   C(!gh_actor_motion_seek_start_for_motion(&seek,call.motion.motion_offset+4,
       call.motion.sequence_candidate_offset,start,blend,0x40));
   C(!gh_actor_motion_seek_start_for_motion(&seek,call.motion.motion_offset,
       call.motion.sequence_candidate_offset+4,start,blend,0x40));
   const size_t root_size=b.model->root.size;
   b.model->root.size=0x1677;
   C(!gh_actor_motion_seek_start_for_motion(&seek,call.motion.motion_offset,
       call.motion.sequence_candidate_offset,start,blend,0x40));
   b.model->root.size=root_size;
   p[0x2f6]=1;
   C(!gh_actor_motion_seek_start_for_motion(&seek,call.motion.motion_offset,
       call.motion.sequence_candidate_offset,start,call.motion.blend_frames,0x40));
   p[0x2f6]=0;
  }
  alias_retry retry={.start=start,.blend=call.motion.blend_frames};
  b.initialize_motion=alias_begin;b.motion_context=&retry;
  C(gh_player_square_attack_begin_00126918(&call,&b)==GH_PLAYER_FRAME_UNSUPPORTED);
  C(call.stage==1&&retry.calls==1&&word(p+0x5e0)==((set<<16)|slot));
  C(!gh_player_square_attack_begin_00126918(&call,&b));
  C(call.stage==2&&retry.calls==2&&word(p+0x5e0)==((set<<16)|(slot+1)));
  C(!gh_player_square_attack_begin_00126918(&call,&b)&&retry.calls==2);
  C(call.skill==expected.skill&&word(p+0x5e8)==0x72);
 }
 C(requests==4*GH_EXPECTED_COMBO_SKILLS*5*3);
 check_combo_cues(b.resource,b.resource_bytes);
 C(!gh_player_combo_motion_supported(53)&&!gh_player_combo_motion_supported(0xff));
 C(!gh_player_combo_motion_alias(53,52)&&!gh_player_combo_motion_alias(100,29));
 /* The new non-contiguous style row is bounded before any request is
  * published; an MTB3 pointer is not accepted in place of an ordinary SEQ. */
 memcpy(save+0x1d0+3*0x24,&(uint32_t){3},4);
 memcpy(save+0x1b0+3*0x24+2*4,&(uint32_t){94},4);
 memcpy(p+0x5e0,&(uint32_t){0x30002},4);
 memcpy(p+0x5f2,&(uint16_t){3},2);
 b.initialize_motion=NULL;b.resource_bytes=0x98b;
 gh_player_square_attack short_row={0};
 C(gh_player_square_attack_begin_00126918(&short_row,&b)==GH_PLAYER_FRAME_ARGUMENT);
 C(short_row.frontier==0x126ad4&&!short_row.stage&&!short_row.bindings);
 b.resource_bytes=original->resource_bytes;
 uint8_t *wrong_resource=malloc(b.resource_bytes);
 C(wrong_resource);memcpy(wrong_resource,b.resource,b.resource_bytes);
 b.resource=wrong_resource;
 memcpy(wrong_resource+0x988,&(uint32_t){word(wrong_resource+0xe0)},4);
 gh_player_square_attack wrong_seq={0};
 C(gh_player_square_attack_begin_00126918(&wrong_seq,&b)==GH_PLAYER_FRAME_UNSUPPORTED);
 C(wrong_seq.frontier==0x1293c0&&!wrong_seq.stage&&!wrong_seq.bindings);
 b.resource=original->resource;free(wrong_resource);
 C(word(p+0x5e0)==0x30002);
 /* The alias still has to match its own actual dispatch word. */
 uint8_t *wrong_elf=malloc(b.elf_bytes);
 C(wrong_elf);memcpy(wrong_elf,b.elf,b.elf_bytes);
 const uint8_t *saved_elf=b.elf;
 const size_t ph=word(wrong_elf+28);
 uint16_t stride,count;
 memcpy(&stride,wrong_elf+42,2);memcpy(&count,wrong_elf+44,2);
 size_t dispatch_offset=SIZE_MAX;
 for(unsigned i=0;i<count;++i){
  C(ph+(size_t)(i+1)*stride<=b.elf_bytes);
  const uint8_t *segment=wrong_elf+ph+(size_t)i*stride;
  const uint32_t address=0x41cb80+101*4,start=word(segment+8),size=word(segment+16);
  if(word(segment)==1&&address>=start&&(uint64_t)address+4<=(uint64_t)start+size)
   dispatch_offset=word(segment+4)+address-start;
 }
 C(dispatch_offset!=SIZE_MAX&&dispatch_offset+4<=b.elf_bytes);
 memcpy(wrong_elf+dispatch_offset,&(uint32_t){0},4);
 b.elf=wrong_elf;b.initialize_motion=NULL;
 memcpy(save+0x1d0+3*0x24,&(uint32_t){3},4);
 memcpy(save+0x1b0+3*0x24+2*4,&(uint32_t){101},4);
 memcpy(p+0x5e0,&(uint32_t){0x30002},4);
 gh_player_square_attack wrong={0};
 C(gh_player_square_attack_begin_00126918(&wrong,&b)==GH_PLAYER_FRAME_UNSUPPORTED);
 C(wrong.frontier==0x126a50&&!wrong.stage&&!wrong.bindings&&word(p+0x5e0)==0x30002);
 b.elf=saved_elf;free(wrong_elf);
 /* Unknown dispatches must not silently become the switch's default row. */
 b.initialize_motion=NULL;
 memcpy(save+0x1b0+3*0x24+2*4,&(uint32_t){0xff},4);
 memcpy(p+0x5e0,&(uint32_t){0x30002},4);
 gh_player_square_attack rejected={0};
 C(gh_player_square_attack_begin_00126918(&rejected,&b)==GH_PLAYER_FRAME_UNSUPPORTED);
 C(rejected.frontier==0x1269e0&&!rejected.stage&&!rejected.bindings&&word(p+0x5e0)==0x30002);
 memcpy(save+0x1d0+3*0x24,&(int32_t){-1},4);
 gh_player_square_attack wrapped={0};
 C(gh_player_square_attack_begin_00126918(&wrapped,&b)==GH_PLAYER_FRAME_UNSUPPORTED);
 C(wrapped.frontier==0x2a8578&&wrapped.stage==1&&!wrapped.skill&&!word(p+0x5e0));
 b.work->room=saved_room;memcpy(p,backup,sizeof(backup));
}
static void check_native_one_frame_aliases(const gh_player_frame_bindings *original,
 bridge *backend)
{
 gh_player_frame_bindings b=*original;
 uint8_t save[GH_CORE_SAVE_BYTES];
 memcpy(save,b.save.bytes,sizeof(save));b.save=(gh_core_save_view){save,sizeof(save)};
 uint8_t *p=b.player->view.bytes;
 backend->alias=1;
 const unsigned slots[]={0,2,3};
 for(unsigned skill=13;skill<=15;++skill)for(unsigned style=0;style<=3;style+=3)
 for(unsigned index=0;index<3;++index){
  const unsigned slot=slots[index],set=3;
  memcpy(save+0x1d0+set*0x24,&(uint32_t){slot+1},4);
  memcpy(save+0x1b0+set*0x24+4*slot,&skill,4);
  memcpy(p+0x5e0,&(uint32_t){(set<<16)|slot},4);
  memcpy(p+0x5f2,&(uint16_t){style},2);
  memcpy(p+0x2f4,&(uint32_t){0xb00},4);
  memcpy(p+0x5e8,&(uint32_t){0x72},4);
  gh_player_square_attack call={0};
  backend->block=1;
  const unsigned begins=backend->begins;
  C(gh_player_square_attack_begin_00126918(&call,&b)==GH_PLAYER_FRAME_UNSUPPORTED);
  C(call.stage==1&&backend->begins==begins+1);
  C(!gh_player_square_attack_begin_00126918(&call,&b));
  C(call.stage==2&&call.skill==skill&&backend->begins==begins+2);
  C(backend->motion.start_frame_bits==0x3f800000u&&num(p+0x430)==1.0f);
  C(backend->motion.blend_frames==(style==3?5u:7u));
  C(backend->motion.sequence_offset==word(b.resource+(style==3?0x3fc:0x3f8)));
  C(word(p+0x5e0)==((set<<16)|(slot+1))&&word(p+0x5e8)==0x72);
  C(!gh_player_square_attack_begin_00126918(&call,&b)&&backend->begins==begins+2);
 }
 backend->alias=0;
}

int main(int argc,char**argv){
 unsigned batch_failures=0,batch_completed=0;
 C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t rn,pn;uint8_t*room_bytes=load(d,"st1/r100.dat",&rn),*pl=load(d,"pl/pl00.dat",&pn);size_t en=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(en),*copy=malloc(pn);C(elf&&copy&&!gh_disc_read_boot_elf(d,0,elf,en));memcpy(copy,pl,pn);gh_disc_close(d);gh_bundle room,bundle;gh_bundle_entry md,texture;C(!gh_bundle_open(room_bytes,rn,&room)&&!gh_bundle_open(pl,pn,&bundle)&&!gh_bundle_find(&bundle,"MD",0,&md)&&!gh_bundle_find(&bundle,"TM3",0,&texture));
 int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};for(unsigned mode=0;mode<8+5*GH_EXPECTED_COMBO_SKILLS;mode++){
  gh_heap*heap;C(!gh_heap_create(16*1024*1024,&heap));gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));gh_scene_at_manager at={0};C(!gh_scene_at_initialize_units_002c0f90(&at,&room,heap,0x100,1));gh_game_scene_tables actors={0};C(!gh_scene_actors_0012e670(&actors,&room));
  gh_game_init_state*init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);gh_boot_work work={0};work.room=0x100;uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_game_title_player player={0};C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));gh_actor_model model={0};int original;C(gh_actor_model_initialize_00149738(&model,&player.view,&work,&pools,&md,&texture,0,0,GH_STATIC_BINARY32_REFERENCE,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&model.parts_ready&&model.part_count==32);
  /* This focused consumer needs canonical32skeletalparts only. Whole model
   * packets/PlayerInit are not fabricated as complete for this test. */
  raw[0x2ff]=1; /* Original player kind0100, required by typed seek. */ raw[0x570]=raw[0x571]=255;gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,en));bridge backend={0};gh_frame_random random={0};C(!gh_frame_seed_0031ceb8(&random,&init->random,GH_FRAME_CHOP_REFERENCE));backend.bindings=(gh_actor_motion_bindings){.model=&model,.resource=pl,.resource_bytes=pn,.work=&work,.ik_globals=&ik,.sequence_random=&random,.sound=sound,.sound_context=&backend,.effect=record_effect,.context=&backend};size_t idle=word(pl+0x28);C(!gh_actor_motion_begin_002a8578(&backend.motion,&backend.bindings,idle,idle,0));uint32_t pc;int ended;C(!gh_actor_motion_step_00157c18(&backend.motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!gh_actor_model_update_hierarchy_00149eb8(&model,GH_STATIC_BINARY32_REFERENCE));
  uint8_t save[GH_CORE_SAVE_BYTES]={0};
  gh_core_save_view save_view={save,sizeof(save)};
  C(!gh_core_save_system_init(save_view)&&!gh_core_save_game_init(save_view,&work));
  C(word(save+0x1b0)==0&&word(save+0x1d0)>0);
  backend.bindings.save=save_view;backend.bindings.save_binding_known=1;
  const float rate=1;
  const gh_player_frame_bindings bindings={.player=&player,.work=&work,.init=init,
   .current_player=&player.view,.elf=elf,.elf_bytes=en,.model=&model,.resource=pl,
   .resource_bytes=pn,.rate=&rate,.initialize_motion=begin_motion,.motion_context=&backend,
   .save=save_view,.numeric_policy=GH_CAMERA_NATIVE_BINARY32_REFERENCE};
  if(!mode)check_saved_skill_dispatch(&bindings);
  if(mode>=8){
   const batch_clip selected=expected_clip_at((mode-8)/5);
   const batch_clip *clip=&selected;
   const unsigned style=(mode-8)%5,blend=clip->blend_override?clip->blend_override:style==3?5:7;
   memcpy(save+0x1d0+3*0x24,&(uint32_t){3},4);
   memcpy(save+0x1b0+3*0x24+2*4,&clip->skill,4);
   memcpy(raw+0x5e0,&(uint32_t){0x30002},4);
   memcpy(raw+0x5f2,&(uint16_t){style},2);
   memcpy(raw+0x2f4,&(uint32_t){0xb00},4);
   backend.alias=2;backend.expected_start=clip->start;backend.expected_blend=blend;backend.block=1;
   gh_player_square_attack call={0};
   C(gh_player_square_attack_begin_00126918(&call,&bindings)==GH_PLAYER_FRAME_UNSUPPORTED);
   gh_player_frame_status begin=gh_player_square_attack_begin_00126918(&call,&bindings);
   if(begin)fprintf(stderr,"batch begin skill%u style%u status%d frontier%08X\n",clip->skill,style,begin,call.frontier);
   if(begin){++batch_failures;goto release_fixture;}
   C(call.stage==2&&call.skill==clip->skill&&backend.begins==2);
   C(word(raw+0x430)==clip->start);
   const size_t row=clip->rows[style<3?1:style==3?2:3];
   C(backend.motion.sequence_offset==word(pl+row));
   C(backend.motion.sequence_valid==(row!=clip->rows[0]));
   C(!gh_player_square_attack_begin_00126918(&call,&bindings)&&backend.begins==2);
   unsigned steps=0;
   do{
    gh_actor_motion_status status=gh_actor_motion_step_00157c18(&backend.motion,rate,
      GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
    if(status)fprintf(stderr,"batch step skill%u style%u frame%.3f status%d frontier%08X\n",clip->skill,style,num(raw+0x430),status,pc);
    if(status){++batch_failures;goto release_fixture;}
    C(++steps<1000);
   }while(!ended);
   ++batch_completed;
   fprintf(stderr,"batch completed skill%u style%u frames%u sounds%u\n",clip->skill,style,steps,backend.sounds);
   goto release_fixture;
  }

  const unsigned triangle=mode>=4;
  backend.triangle=triangle;backend.style3=mode>=8;
  memcpy(raw+0x5f2,&(uint16_t){backend.style3?3:0},2);
  if(triangle){
   int selected;
   raw[0x622]=3;
   C(word(save+0x1d4)==29&&word(save+0x1f4)==1);
   memcpy(raw+0x15f4,&(uint32_t){0x20},4);
   const gh_player_idle_input_bindings idle_bindings={
    .frame={.player=&player,.work=&work,.init=init,.save=save_view,
       .current_player=&player.view,.auxiliary_bindings_known=1},
    .targets={.pools=&pools,.actors=&actors,.player=&player.view,.elf=elf,.elf_bytes=en}};
   gh_player_idle_input idle_input={0};
   gh_player_frame_status selected_status=gh_game_player_idle_input_00123938(&idle_input,&idle_bindings,&selected);
   if(selected_status)fprintf(stderr,"Triangle input status %d pc %x\n",selected_status,idle_input.frontier);
   C(!selected_status&&selected&&!idle_input.frontier&&raw[0x2f5]==0x0b&&raw[0x5e2]==1&&!raw[0x5e0]);
  }
  gh_player_square_attack call={0};
  backend.block=1;
  C(!fesetround(modes[mode%4])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
  C(gh_player_square_attack_begin_00126918(&call,&bindings)==GH_PLAYER_FRAME_UNSUPPORTED&&
    call.frontier==0x2a8578&&call.stage==1&&backend.begins==1&&!raw[0x5e0]);
  if(triangle){
   /* The selected hit sides identify skill29 before saved5E8 changes.
    * Test both original style blends and reject malformed native seeks. */
   const uint32_t state=word(raw+0x2f4),cursor=word(raw+0x5e0);
   const uint32_t blend=backend.style3?5:7;
   gh_player_motion_request captured={0};
   gh_player_frame_bindings style_bindings=bindings;
   style_bindings.initialize_motion=capture_motion;style_bindings.motion_context=&captured;
   memcpy(raw+0x5f2,&(uint16_t){3},2);
   gh_player_square_attack style_call={0};
   C(gh_player_square_attack_begin_00126918(&style_call,&style_bindings)==GH_PLAYER_FRAME_UNSUPPORTED);
   C(captured.start_frame_bits==0x40a00000u&&captured.blend_frames==5&&
      captured.sequence_candidate_offset==word(pl+0x11c));
   memcpy(raw+0x2f4,&(uint32_t){0xb00},4);
   C(gh_actor_motion_seek_start(&backend.bindings,0x40a00000u,5,0x40));
   C(!gh_actor_motion_seek_start(&backend.bindings,0x40a00000u,7,0x40));
   memcpy(raw+0x5f2,&(uint16_t){0},2);
   C(gh_actor_motion_seek_start(&backend.bindings,0x40a00000u,blend,0x40));
   memcpy(raw+0x5e0,&(uint32_t){3},4);
   C(gh_actor_motion_seek_start(&backend.bindings,0x40a00000u,blend,0x40));
   C(!gh_actor_motion_seek_start(&backend.bindings,0x40800000u,blend,0x40));
   C(!gh_actor_motion_seek_start(&backend.bindings,0x40a00000u,backend.style3?7:5,0x40));
   C(!gh_actor_motion_seek_start(&backend.bindings,0x40a00000u,blend,0));
   memcpy(raw+0x1674,&(uint32_t){7},4);
   C(!gh_actor_motion_seek_start(&backend.bindings,0x40a00000u,blend,0x40));
   memcpy(raw+0x1674,&(uint32_t){0x12},4);
   raw[0x2f6]=1;C(!gh_actor_motion_seek_start(&backend.bindings,0x40a00000u,blend,0x40));
   const size_t size=model.root.size;model.root.size=0x1683;
   raw[0x2f6]=0;C(!gh_actor_motion_seek_start(&backend.bindings,0x40a00000u,blend,0x40));
   model.root.size=size;memcpy(raw+0x2f4,&state,4);memcpy(raw+0x5e0,&cursor,4);
  }
  gh_player_frame_status e=gh_player_square_attack_begin_00126918(&call,&bindings);
  if(e)fprintf(stderr,"Begin %d frontier %X native %X detail %X\n",e,call.frontier,backend.motion.frontier,backend.motion.detail);
  C(!e&&call.stage==2&&raw[0x5e0]==1&&raw[0x434]==0x40&&word(raw+0x1668)==(triangle?12u:3u)&&
    word(raw+0x166c)==(triangle?12u:3u)&&word(raw+0x1670)==(triangle?0x12u:7u)&&
    word(raw+0x1674)==(triangle?0x12u:7u)&&word(raw+0x1680)==(triangle?0x000a000au:0x00640064u)&&
    word(raw+0x1660)==triangle&&call.skill==(triangle?29:0));
  C(!gh_player_square_attack_begin_00126918(&call,&bindings)&&backend.begins==2);
  fprintf(stderr,"clip skill%u motion%zx seq%zx frames%u\n",call.skill,call.motion.motion_offset,
     backend.motion.sequence_offset,backend.motion.motion.frames);
  C(backend.motion.motion.frames==(triangle?49u:19u)&&backend.motion.sequence_valid&&
    backend.motion.sequence_offset==(triangle?word(pl+0x118):0x96520u)&&!memcmp(raw+0x310,raw+0x320,12));
  C(num(raw+0x430)==(triangle?5.0f:0.0f)&&num(raw+0x438)==(backend.style3?5.0f:7.0f));
  unsigned strike_frames=0;int moved=0;
  for(unsigned i=0;i<(triangle?20u:10u);i++){
   float before=num(raw+0x430);
   gh_actor_motion_status step=gh_actor_motion_step_00157c18(&backend.motion,rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
   if(step==GH_ACTOR_MOTION_BUSY){
    C(pc==0x2cba48&&random.auxiliary_word==0xb4f5&&backend.sounds==1);
    step=gh_actor_motion_step_00157c18(&backend.motion,rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
    C(random.auxiliary_word==0xb4f5&&backend.sounds==2);
   }
   if(step)fprintf(stderr,"Step %u frame %.3f status %d frontier %X\n",i,before,step,pc);
   C(!step&&!ended);
   if(!i&&!triangle)C(num(raw+0x330)==0&&num(raw+0x334)==0&&num(raw+0x338)==0);
   moved|=num(raw+0x330)!=0||num(raw+0x334)!=0||num(raw+0x338)!=0;
   unsigned active=raw[0x3ac]&3;
   strike_frames+=active!=0;
   if(triangle)C(active==(before>=13&&before<=15?1u:0u));
   else C(active==(before>=6&&before<=8?2u:0u));
  }
  C((triangle?(strike_frames==3&&backend.sounds==2):(strike_frames==2&&backend.sounds==3&&moved))&&fegetround()==modes[mode%4]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);
  C(!fesetround(FE_TONEAREST));
  if(!mode)check_native_one_frame_aliases(&bindings,&backend);
 release_fixture:
  C(!gh_actor_model_release(&model)&&!gh_scene_actors_reset_0012e800(&actors)&&
    !gh_scene_at_units_release(&at)&&!gh_game_room_pools_release(&pools)&&
    !gh_heap_used(heap)&&!gh_heap_destroy(heap));
  free(init);
 }
 C(!batch_failures&&batch_completed==5*GH_EXPECTED_COMBO_SKILLS);
 C(!memcmp(pl,copy,pn));free(copy);free(elf);free(pl);free(room_bytes);
 puts("PASS actual PL00 neutral Triangle skill29 and Square skill0, original motion, SEQ strike windows and FEnv");
 return 0;
}
