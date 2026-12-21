#pragma clang diagnostic push
#pragma clang diagnostic error "-Wshadow"
#include "game_actor_motion_r202_grab_receiver.h"
#include "game_player_frame.h"
static unsigned r202_grab_receiver_enabled,r202_grab_receiver_cues;
static gh_enemy_ems *r202_grab_receiver_owner;
static gh_actor_motion_status r202_grab_receiver_stop_sound(void *unused,const gh_motion_sound_request *q,uint32_t *handle,uint32_t *pc)
{
 (void)unused;gh_sequence_sound_proof proof={0};C(gh_actor_motion_sequence_sound_proof(q,&proof)&&gh_actor_motion_bound_r202_pair(q->sequence_owner)&&proof.borrowed_r104_pair==1&&proof.source_program==0xd0&&!proof.record_index);
 ++r202_grab_receiver_cues;*handle=0;*pc=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;
}
static void verify_r202_grab_receiver(gh_enemy_actor *enemy,const gh_title_player_view *view,
 const gh_object_opacity_environment *opacity,const gh_cloth_step_bindings *cloth,
 gh_player_shared_vector *pivot,const gh_player_target_bindings *targets,
 const gh_enemy_actor_bindings *b,const void *elf,size_t elf_size)
{
 (void)opacity;(void)cloth;(void)pivot;(void)targets;r202_grab_receiver_cues=0;r202_melee_fx_globals=(gh_effects_frame_globals){0};C(!gh_effects_frame_globals_from_elf(&r202_melee_fx_globals,elf,elf_size));C(r202_grab_receiver_owner&&gh_actor_motion_r202_paired_lender(&enemy->entry.initialize.model.model));
 /* QA11013 proves129718 arg1; this component supplies its receiver state.
  * It does not claim to repeat the service callback or bypass missing CF. */
 size_t pl_size=0;uint8_t *pl=load(r202_next_disc,"pl/pl00.dat",&pl_size);gh_bundle pack={0};gh_bundle_entry md={0},tm={0};
 C(!gh_bundle_open(pl,pl_size,&pack)&&!gh_bundle_find(&pack,"MD",0,&md)&&!gh_bundle_find(&pack,"TM3",0,&tm));
 gh_stage_slots global_slots={0},room_slots={0};gh_game_objects *global=NULL,*room_objects=NULL;int added=0;
 C(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&room_objects)&&!gh_stage_slots_reset(&global_slots,b->entry.room_heap)&&!gh_stage_slots_reset(&room_slots,b->entry.room_heap)&&!gh_game_objects_add_pinned_001fece0(global,0x100,pl,pl_size,&added)&&added&&!gh_game_objects_set_file_extent(global,0x100,pl,pl_size));
 for(unsigned phase=1;phase<=5;phase+=2){
 gh_game_title_player actual={0};gh_game_player_factory factory={0};uint8_t serial=0x80;int present=0;
 const gh_player_factory_bindings factory_bindings={.player=&actual,.pools=b->entry.pools,.global_objects=global,.room_objects=room_objects,.work=b->entry.work,.disc=r202_next_disc,.save=b->entry.save,.factory_serial=&serial};
 C(!gh_game_player_factory_create_0030fa98(&factory,&factory_bindings,&present)&&present&&factory.complete);
 gh_game_title_player *player=&actual;view=&actual.view;C((word(view->bytes+0x2fc)>>16)==0x100);
 if(phase==1){
 put(view->bytes+0x2f4,0x901);gh_player_frame_bindings fb={.player=player,.work=b->entry.work,.init=b->entry.init,.enemies=r202_grab_receiver_owner,.grab_attacker=&enemy->entry.object.view,.grab_attacker_handle=enemy->entry.handle,.grab_resource=enemy->entry.resource,.elf=elf,.elf_bytes=elf_size,.auxiliary_bindings_known=1};
 gh_game_player_frame frame={.b=fb,.bound=1,.stage=14,.state_entry=0x11a820};
 const uint64_t generation=fb.grab_resource.source.generation;fb.grab_resource.source.generation^=1;frame.b=fb;
 C(gh_game_player_frame_00108ab0(&frame,&fb)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x11a820);fb.grab_resource.source.generation=generation;
 frame=(gh_game_player_frame){.b=fb,.bound=1,.stage=14,.state_entry=0x11a820};
 C(gh_game_player_frame_00108ab0(&frame,&fb)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x1351d8&&frame.state_entry==0x11bf20);
 /* Missing real solid binding is kept as a dependency, never acknowledged. */

 }
  put(view->bytes+0x2f4,0x901u|((phase-1u)<<16));view->bytes[0x570]=view->bytes[0x571]=255;put(view->bytes+0x574,2);
  gh_actor_model model={0};int original=0;gh_actor_model_status made=gh_actor_model_initialize_00149738(&model,view,b->entry.work,b->entry.pools,&md,&tm,0,0,GH_STATIC_BINARY32_REFERENCE,&original);C((made==GH_ACTOR_MODEL_OK||made==GH_ACTOR_MODEL_UNSUPPORTED)&&model.parts_ready);
  const gh_object_view *resource=&enemy->entry.resource;
  gh_actor_motion_bindings mb={.model=&model,.work=b->entry.work,.resource=resource->bytes,.resource_bytes=resource->size,.ik_globals=b->ik,.save=b->entry.save,.save_binding_known=1,.sound=r202_grab_receiver_stop_sound,.borrowed_resource_owner=&enemy->entry.initialize.model.model,.borrowed_resource_entry=&enemy->entry,.borrowed_resource_pools=b->entry.pools,.borrowed_resource_handle=enemy->entry.handle};
  gh_actor_motion motion={.b=mb,.bound=1,.complete=1};model.motion_owner=&motion;gh_actor_motion_call call={0};const size_t row=0x1a7cu+4u*(phase-1u);
  if(phase!=1){/* Obtain previous-frame3A8 from a real native sample. */
   put(view->bytes+0x2f4,0x901);gh_actor_motion_call prior={0};uint32_t pc=0;int ended=0;
   C(!gh_actor_motion_call_open_parameters_002a8578(&prior,&motion,&mb,word(resource->bytes+0x1a7c),word(resource->bytes+0x1a80),0,0,0,1)&&!gh_actor_motion_call_step_002a8578(&prior)&&prior.complete);
   view->bytes[0x2f6]=1;C(!gh_actor_motion_step_00157c18(&motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
   put(view->bytes+0x2f4,0x901u|((phase-1u)<<16));
  }
  C(!gh_actor_motion_call_open_parameters_002a8578(&call,&motion,&mb,word(resource->bytes+row),word(resource->bytes+row+4),0,phase==1?0:3,0,1)&&!gh_actor_motion_call_step_002a8578(&call)&&call.complete);
  view->bytes[0x2f6]=(uint8_t)phase;C(gh_actor_motion_bound_r202_pair(&motion));const gh_game_mt random=b->entry.init->random;
  const uint32_t handle=motion.b.borrowed_resource_handle;motion.b.borrowed_resource_handle^=0x10000u;C(!gh_actor_motion_bound_r202_pair(&motion));motion.b.borrowed_resource_handle=handle;
  motion.original_call.blend_frames++;C(!gh_actor_motion_bound_r202_pair(&motion));motion.original_call.blend_frames--;
  enemy->entry.resource.source.generation^=1;C(!gh_actor_motion_bound_r202_pair(&motion));enemy->entry.resource.source.generation^=1;
  motion.b.borrowed_resource_snapshot_known=1;C(!gh_actor_motion_bound_r202_pair(&motion));motion.b.borrowed_resource_snapshot_known=0;C(gh_actor_motion_bound_r202_pair(&motion)&&!memcmp(&random,&b->entry.init->random,sizeof(random)));
  uint32_t pc=0;int ended=0;gh_actor_motion_status status=0;
  for(unsigned step=0;step<(phase==1?7u:1u);++step){status=gh_actor_motion_step_00157c18(&motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);if(status)break;}
  if(phase==1)C(status==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x2cba48&&r202_grab_receiver_cues==1);
  else{C(!status&&!ended);if(phase==3)C(r202_opening_half(view->bytes+0x3ae)==1&&view->bytes[0x3b0]==0xa8&&view->bytes[0x3b1]==0x19&&word(view->bytes+0x3b4)==UINT32_MAX&&view->bytes[0x3b8]==0&&view->bytes[0x3b9]==1);}
  /* Explicit host-only abort of each unfinished independent component. */
  model.motion_owner=NULL;C(!gh_actor_model_release(&model)&&!gh_game_player_factory_release_prefix(&factory));fprintf(stderr,"PASS R202 borrowed phase%u row%zX C1/identity/SEQ boundary%X\n",phase,row,pc);
 }
 gh_game_objects_destroy(room_objects);gh_game_objects_destroy(global);free(pl);puts("PASS R202 receiver selector9 real EMS rejection/11BF20 frontier1351D8; three real borrowed C1 cases and original A8:19 queue, no fake sound/effect success");
}

#pragma clang diagnostic pop
