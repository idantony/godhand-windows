#include "game_actor_motion_r203_shield_hold.h"
/* Component regression: authentic EMS2/EM06 MD0 lender and actual PL00
 * MD0. Exercise native C1 and every authored155C SEQ record; no audio
 * backend or full player-frame/battle claim is made by this fixture. */
typedef struct {gh_actor_motion*motion;unsigned sound_count;}r203_shield_receiver_probe;
static gh_actor_motion_status r203_shield_receiver_sound(void*opaque,const gh_motion_sound_request*request,
 uint32_t*handle,uint32_t*pc)
{
 r203_shield_receiver_probe*probe=opaque;gh_sequence_sound_proof proof={0};
 C(request->sequence_owner==probe->motion&&gh_actor_motion_sequence_sound_proof(request,&proof)&&
   !proof.source_bank&&proof.sequence_offset==0x2770c0&&
   (proof.source_program==0xd0||proof.source_program==0x11c||proof.source_program==0x123));
 probe->sound_count++;*handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
}
static void verify_r203_shield_receiver(gh_disc*disc,gh_enemy_ems*owner,const gh_enemy_actor_bindings*b)
{
 gh_game_title_player*attacker=NULL;uint32_t handle=0,pc=0;gh_enemy_ems_live live={0};
 C(!gh_enemy_manager_get_00290868(b->entry.init,2,&attacker)&&attacker&&
   !gh_enemy_ems_handle_for_actor(owner,attacker,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&
   live.enemy202&&gh_r203_shield_hold_owner(live.enemy202));
 gh_enemy_entry*entry=&live.enemy202->entry;
 C(word(entry->resource.bytes+0x1558)==0x274cc0&&word(entry->resource.bytes+0x155c)==0x2770c0);
 size_t pn=0;uint8_t*pl=load(disc,"pl/pl00.dat",&pn);gh_bundle bundle={0};gh_bundle_entry md={0},texture={0};
 C(!gh_bundle_open(pl,pn,&bundle)&&!gh_bundle_find(&bundle,"MD",0,&md)&&!gh_bundle_find(&bundle,"TM3",0,&texture));
 gh_stage_slots global_slots={0},room_slots={0};gh_game_objects*global=NULL,*room_objects=NULL;int added=0;
 C(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&room_objects)&&
   !gh_stage_slots_reset(&global_slots,b->entry.room_heap)&&!gh_stage_slots_reset(&room_slots,b->entry.room_heap)&&
   !gh_game_objects_add_pinned_001fece0(global,0x100,pl,pn,&added)&&added&&
   !gh_game_objects_set_file_extent(global,0x100,pl,pn));
 gh_game_title_player player={0};gh_game_player_factory factory={0};uint8_t serial=0x80;int present=0;
 const gh_player_factory_bindings fb={.player=&player,.pools=b->entry.pools,.global_objects=global,
   .room_objects=room_objects,.work=b->entry.work,.disc=disc,.save=b->entry.save,.factory_serial=&serial};
 C(!gh_game_player_factory_create_0030fa98(&factory,&fb,&present)&&present&&factory.complete);
 gh_actor_model model={0};int original=0;
 C(gh_actor_model_initialize_00149738(&model,&player.view,b->entry.work,b->entry.pools,&md,&texture,
   0,0,GH_STATIC_BINARY32_REFERENCE,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&model.parts_ready);
 gh_effect_release_bindings release={.effects=b->entry.effects,.esp=b->entry.effects->esp_storage,.esp_bytes=b->entry.effects->esp_storage_bytes,
   .emitters=b->entry.effects->emitter_storage,.emitter_bytes=b->entry.effects->emitter_storage_bytes};
 gh_actor_motion motion={0};gh_actor_motion_bindings initial={.model=&model,.work=b->entry.work,
   .resource=pl,.resource_bytes=pn,.ik_globals=b->ik,.effect=stage2_release_weapon_effect,.context=&release};
 C(!gh_actor_motion_begin_initial_00157568(&motion,&initial,word(pl+0x28),word(pl+0x2c)));
 r203_shield_receiver_probe probe={.motion=&motion};gh_frame_random sequence={.policy=GH_FRAME_CHOP_REFERENCE,.auxiliary_word=99};
 const gh_actor_motion_bindings borrow={.model=&model,.work=b->entry.work,.resource=entry->resource.bytes,
   .resource_bytes=entry->resource.size,.ik_globals=b->ik,.sound=r203_shield_receiver_sound,.sound_context=&probe,
   .sequence_random=&sequence,.effect=stage2_release_weapon_effect,.context=&release,.borrowed_resource_owner=live.model,.borrowed_resource_entry=entry,
   .borrowed_resource_pools=b->entry.pools,.borrowed_resource_handle=handle};
 put(player.view.bytes+0x2f4,0x1401);gh_actor_motion_call call={0};
 C(!gh_actor_motion_call_open_parameters_002a8578(&call,&motion,&borrow,word(entry->resource.bytes+0x1558),
   word(entry->resource.bytes+0x155c),0,0,0,1)&&!gh_actor_motion_call_step_002a8578(&call)&&call.complete&&
   gh_r203_shield_hold_bound(&motion)&&motion.motion.frames==71&&motion.motion.count==82);
 const gh_game_mt saved_mt=b->entry.init->random;
 motion.original_call.release_previous=0;C(!gh_r203_shield_hold_bound(&motion));motion.original_call.release_previous=1;
 entry->resource.source.generation++;C(!gh_r203_shield_hold_bound(&motion));entry->resource.source.generation--;
 C(gh_r203_shield_hold_bound(&motion)&&!memcmp(&saved_mt,&b->entry.init->random,sizeof(saved_mt)));
 put(player.view.bytes+0x2f4,0x11401);put(player.view.bytes+0x3a8,word(player.view.bytes+0x440));
 unsigned first=0,second=0,effect45=0;int ended=0;const float rate=1.0f;
 for(unsigned frame=0;frame<80&&!ended;frame++){
  C(!gh_actor_motion_step_00157c18(&motion,rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc));
  const unsigned flags=word(player.view.bytes+0x3ac)&0xffffu;
  if(flags&1u){C(motion.sequence_time==17.0f||motion.sequence_time==18.0f);first++;}
  if(flags&2u){C(motion.sequence_time==40.0f||motion.sequence_time==41.0f);second++;}
  if(player.view.bytes[0x3ae]){
   C(player.view.bytes[0x3ae]==1&&!player.view.bytes[0x3b0]&&player.view.bytes[0x3b1]==0x45&&
     player.view.bytes[0x3b8]==0xff&&player.view.bytes[0x3b9]==7&&!word(player.view.bytes+0x3b4));effect45++;
  }
 }
 C(ended&&probe.sound_count==5&&first==2&&second==2&&effect45==1&&
   !memcmp(&saved_mt,&b->entry.init->random,sizeof(saved_mt)));
 C(!gh_actor_model_release(&model)&&!gh_game_player_factory_release_prefix(&factory));
 gh_game_objects_destroy(global);gh_game_objects_destroy(room_objects);free(pl);
 puts("PASS R203 shield receiver actual1558/155C C1,71-frame realSEQ five CORE cues/two hit windows/effect45; release/source rejects; noMT");
}
