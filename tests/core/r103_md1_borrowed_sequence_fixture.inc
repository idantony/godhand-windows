#include "game_actor_motion_call.h"
#include "game_actor_motion_step.h"

static float r103_borrowed_sample(const uint8_t *p){float f;memcpy(&f,p+0x430,4);return f;}

typedef struct {gh_enemy_entry *lender;unsigned calls,cf,ce,d6,b4;int pause;} r103_borrowed_sound;
static gh_actor_motion_status r103_borrowed_sound_proof(void *opaque,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *pc)
{
 r103_borrowed_sound *seen=opaque;gh_sequence_sound_proof proof;
 CHECK(gh_actor_motion_sequence_sound_proof(request,&proof)&&proof.model==request->model&&
  proof.resource==seen->lender->resource.bytes&&proof.resource_bytes==seen->lender->resource.file_extent);
 gh_actor_motion *motion=(gh_actor_motion *)request->sequence_owner;
 const uint32_t saved_handle=motion->b.borrowed_resource_handle;
 motion->b.borrowed_resource_handle^=0x40000000u;
 CHECK(!gh_actor_motion_sequence_sound_proof(request,&proof));motion->b.borrowed_resource_handle=saved_handle;
 gh_motion_sound_request copy=*request;CHECK(!gh_actor_motion_sequence_sound_proof(&copy,&proof));
 const size_t sequence=motion->sequence_offset;motion->sequence_offset++;
 CHECK(!gh_actor_motion_sequence_sound_proof(request,&proof));motion->sequence_offset=sequence;
 const uint8_t published=seen->lender->published;seen->lender->published=0;
 CHECK(!gh_actor_motion_sequence_sound_proof(request,&proof));seen->lender->published=published;
 CHECK(gh_actor_motion_sequence_sound_proof(request,&proof));
 const int boss=seen->lender->request.dependency_kind==0x214;
 if(boss||seen->lender->request.dependency_kind==0x20a){
  if(boss){
   void **slot=&seen->lender->b.init->enemy_r103_boss[0];
   CHECK(*slot==&seen->lender->object);*slot=NULL;
   CHECK(!gh_actor_motion_sequence_sound_proof(request,&proof));*slot=&seen->lender->object;
   motion->b.borrowed_resource_snapshot_known=1;
   CHECK(!gh_actor_motion_sequence_sound_proof(request,&proof));motion->b.borrowed_resource_snapshot_known=0;
   CHECK(gh_actor_motion_sequence_sound_proof(request,&proof));
  }
  const int impact=word(request->model->root.bytes+0x2f4)==0x00030801;
  CHECK(proof.borrowed_grab_impact==impact&&!proof.bank&&proof.source_program==request->program);
  if(impact)CHECK(request->program==0x11c&&word(request->sequence_record)==0x011c0019&&!proof.record_index);
  const gh_actor_motion_invocation issued=motion->original_call;
  motion->original_call.release_previous=0;CHECK(!gh_actor_motion_sequence_sound_proof(request,&proof));
  motion->original_call=issued;motion->original_call.blend_frames^=3;
  CHECK(!gh_actor_motion_sequence_sound_proof(request,&proof));motion->original_call=issued;
  ++seen->lender->resource.source.generation;CHECK(!gh_actor_motion_sequence_sound_proof(request,&proof));
  --seen->lender->resource.source.generation;
  motion->pending_sound.program++;CHECK(!gh_actor_motion_sequence_sound_proof(request,&proof));
  motion->pending_sound.program--;CHECK(gh_actor_motion_sequence_sound_proof(request,&proof));
 }
 ++seen->calls;seen->cf+=request->program==0xcf;seen->ce+=request->program==0xce;
 seen->d6+=request->program==0xd6;seen->b4+=request->program==0xb4;
 *handle=0;*pc=seen->pause?0x2cba48:0;
 return seen->pause?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;
}
/* Real EM04 MD1 factory and native C1 borrowed clips. This verifies SEQ
 * provenance/snapshot lifetime; the sound sink does not claim PCM playback. */
static int check_r103_md1_borrowed_sequence(gh_disc *disc,gh_enemy_ems **owner,
 const gh_enemy_actor_bindings *b,const uint8_t *elf,size_t elf_size)
{
 gh_game_title_player *attacker=NULL;gh_enemy_ems_live live={0};uint32_t handle,pc=0;
 CHECK(!gh_enemy_manager_get_00290868(b->entry.init,7,&attacker)&&attacker&&
  !gh_enemy_ems_handle_for_actor(*owner,attacker,&handle)&&!gh_enemy_ems_live_at(*owner,handle,&live));
 gh_enemy_entry *lender=&live.enemy202->entry;const gh_object_view resource=lender->resource;
 CHECK(gh_enemy_entry_model_is_long_grab_lender(live.model)&&
  gh_enemy_ems_default_long_grab_model(*owner,&lender->object.view)==live.model&&
  lender->initialize.model.occurrence==1&&word(resource.bytes+0x808)==3253120&&
  word(resource.bytes+0x80c)==3256128&&resource.file_extent==5274560);
 const gh_enemy_request saved_request=lender->request;lender->request.dependency_kind=0x214;
 CHECK(!gh_enemy_entry_model_is_long_grab_lender(live.model));lender->request=saved_request;
 lender->request.dependency_flags=1;CHECK(!gh_enemy_entry_model_is_long_grab_lender(live.model));lender->request=saved_request;
 const uint32_t source_generation=lender->resource.source.generation;lender->resource.source.generation++;
 CHECK(!gh_enemy_entry_model_is_long_grab_lender(live.model));lender->resource.source.generation=source_generation;
 size_t pl_size;uint8_t *pl=load(disc,"pl/pl00.dat",&pl_size);CHECK(pl);
 gh_bundle bundle;gh_bundle_entry md,texture;CHECK(!gh_bundle_open(pl,pl_size,&bundle)&&
  !gh_bundle_find(&bundle,"MD",0,&md)&&!gh_bundle_find(&bundle,"TM3",0,&texture));
 gh_game_title_player player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
 CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 gh_actor_model model={0};int original;
 const gh_actor_model_status status=gh_actor_model_initialize_00149738(&model,&player.view,b->entry.work,
  b->entry.pools,&md,&texture,0,0,GH_STATIC_BINARY32_REFERENCE,&original);
 CHECK((status==GH_ACTOR_MODEL_OK||status==GH_ACTOR_MODEL_UNSUPPORTED)&&model.parts_ready&&model.part_count==32);
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);raw[0x570]=raw[0x571]=255;
 gh_motion_ik_globals ik={0};CHECK(!gh_motion_ik_globals_from_elf(&ik,elf,elf_size));
 const gh_game_mt random_before=b->entry.init->random;gh_frame_random random={0};
 CHECK(!gh_frame_seed_0031ceb8(&random,&b->entry.init->random,GH_FRAME_CHOP_REFERENCE));
 /* Only the final MD1 death clip retains a snapshot after EMS teardown. */
 static const struct {unsigned stamp,phase,row,blend;} clips[]={
  {4,3,0xc88,3},{4,5,0xc90,3},{5,3,0xc88,3},{5,5,0xc90,3},
  {0,1,0x808,0},{0,3,0x7f8,0},{0,7,0x800,3},{0,5,0x810,3},
  {7,1,0x808,0},{7,3,0x7f8,0},{7,7,0x800,3},{7,5,0x810,3}};
 gh_actor_motion motion={0};r103_borrowed_sound seen={0};
 for(unsigned i=0;i<sizeof(clips)/sizeof(*clips);++i){
  const unsigned stamp=clips[i].stamp,phase=clips[i].phase,row=clips[i].row;
  const int paired=stamp==4||stamp==5;
  CHECK(!gh_enemy_manager_get_00290868(b->entry.init,stamp,&attacker)&&attacker&&
   !gh_enemy_ems_handle_for_actor(*owner,attacker,&handle)&&!gh_enemy_ems_live_at(*owner,handle,&live));
  lender=&live.enemy202->entry;seen.lender=lender;
  CHECK(lender->resource.bytes==resource.bytes&&lender->resource.size==resource.size);
  memcpy(raw+0x2f4,&(uint32_t){(paired?0x0801u:0x0b01u)|((phase-1)<<16)},4);
  memcpy(raw+0x548,&(uint32_t){!paired&&phase==5?100u:0x004c0064u},4);
  raw[0x570]=raw[0x571]=255;
  gh_actor_motion_bindings binding={.model=&model,.resource=resource.bytes,.resource_bytes=resource.size,
   .work=b->entry.work,.save=b->entry.save,.save_binding_known=1,.ik_globals=&ik,.sequence_random=&random,.sound=r103_borrowed_sound_proof,.sound_context=&seen,
   .borrowed_resource_owner=live.model,.borrowed_resource_entry=lender,.borrowed_resource_pools=b->entry.pools,
   .borrowed_resource_handle=handle};
  if(!stamp)CHECK(!gh_actor_motion_capture_borrowed_resource(&binding,live.model)&&!binding.borrowed_resource_snapshot_known);
  if(stamp==7)CHECK(gh_actor_motion_capture_borrowed_resource(&binding,live.model)&&binding.borrowed_resource_snapshot_known);
  motion=(gh_actor_motion){.b=binding,.bound=1,.complete=1};model.motion_owner=&motion;
  gh_actor_motion_call call={0};CHECK(!gh_actor_motion_call_open_parameters_002a8578(&call,&motion,&binding,
   word(resource.bytes+row),word(resource.bytes+row+4),0,clips[i].blend,0,1));
  const gh_actor_motion_status bound=gh_actor_motion_call_step_002a8578(&call);
  CHECK(!bound&&call.complete&&motion.original_call.complete);
  raw[0x2f6]=(uint8_t)phase;seen.pause=i==0||phase==1;
  const unsigned initial=seen.calls;
  for(unsigned tick=0;tick<110&&r103_borrowed_sample(raw)<47;++tick){
   int ended=0;const gh_actor_motion_status step=gh_actor_motion_step_00157c18(&motion,.5f,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
   if(step){fprintf(stderr,"R103_BORROW phase%u sample%.9g step%d pc%08X pending%u\n",phase,(double)r103_borrowed_sample(raw),step,pc,motion.sequence_pending);CHECK((i==0||phase==1)&&seen.pause&&pc==0x2cba48);seen.pause=0;
    CHECK(!gh_actor_motion_step_00157c18(&motion,.5f,GH_STATIC_BINARY32_REFERENCE,&ended,&pc));}
   if(ended)break;
  }
  CHECK(seen.calls>initial);
  if(paired)CHECK(seen.calls-initial==(phase==3?1+(i==0):6));
  if(!paired&&phase==5)CHECK(!!gh_actor_motion_bound_long_grab_death(&motion)==(stamp==7));
 }
 CHECK(seen.cf==4&&seen.ce>=4&&seen.d6==2&&seen.b4==2);
 /* Completed810/814 owns its immutable source after real EMS teardown. */
 CHECK(!gh_enemy_ems_release_native(owner,&pc)&&!*owner&&gh_actor_motion_bound_long_grab_death(&motion));
 const uint32_t generation=motion.b.borrowed_resource_snapshot.source.generation;
 motion.b.borrowed_resource_snapshot.source.generation++;
 CHECK(!gh_actor_motion_bound_long_grab_death(&motion));motion.b.borrowed_resource_snapshot.source.generation=generation;
 CHECK(gh_actor_motion_bound_long_grab_death(&motion));
 CHECK(!gh_actor_model_release(&model));free(pl);b->entry.init->random=random_before;
 puts("PASS real R103 EM04 MD2 C88 frame25 CORE11C and C90 six release cues, EM14 live and MD1 long-grab 808/7F8/800/810 native C1+SEQ CORE CF/CE/D6/B4 proof, retry, wrong handle/record/row/registration, snapshot after actual EMS release");return 0;
}
