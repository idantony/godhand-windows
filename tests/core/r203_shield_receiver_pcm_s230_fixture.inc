#include "game_actor_motion_r203_shield_hold.h"
typedef struct{r203_tail_audio*audio;gh_actor_motion*motion;unsigned cues,ground,impact,rejected;}r203_shield_pcm_probe;
static gh_actor_motion_status r203_shield_pcm_sound(void*opaque,const gh_motion_sound_request*r,uint32_t*handle,uint32_t*pc)
{
 r203_shield_pcm_probe*probe=opaque;gh_sequence_sound_proof proof={0};C(gh_actor_motion_sequence_sound_proof(r,&proof)&&!proof.source_bank);
 const unsigned program=proof.source_program;C(program==0xd0||program==0x11c||program==0x123);
 if(program==0x11c){
  probe->motion->original_call.release_previous=0;
  C(gh_actor_attached_sound_motion(&probe->audio->adapter,r,handle,pc)==GH_ACTOR_MOTION_UNSUPPORTED&&!*handle);
  C(!gh_actor_attached_sound_cancel_request(&probe->audio->adapter,r));probe->motion->original_call.release_previous=1;probe->rejected++;
 }
 const gh_actor_motion_status reserved=gh_actor_attached_sound_motion(&probe->audio->adapter,r,handle,pc);
 if(reserved)fprintf(stderr,"R203 PL00 borrowed155C program%X reservation e%d pc%X\n",program,reserved,*pc);
 C(!reserved&&*handle);gh_se_voice_info info={0};C(!gh_se_voice_query(probe->audio->voices,*handle,&info)&&info.pending);
 const gh_game_mt pending=probe->audio->adapter.b.random[0];const gh_voice_status submitted=gh_se_voice_update(probe->audio->voices);
 if(submitted)fprintf(stderr,"R203 PL00 borrowed155C program%X PCM e%d pc%X\n",program,submitted,gh_se_voice_frontier(probe->audio->voices));
 C(!submitted&&!gh_se_voice_query(probe->audio->voices,*handle,&info)&&info.native_voice&&!info.pending&&info.frames&&
   info.rate==(program==0x11c?16000u:program==0x123?18000u:11025u)&&
   !memcmp(&pending,probe->audio->adapter.b.random,sizeof(pending)));
 if(program==0x11c)probe->ground++;if(program==0x123)probe->impact++;probe->cues++;
 C(!gh_se_voice_abort_attached_owner(probe->audio->voices,&probe->audio->adapter));return GH_ACTOR_MOTION_OK;
}
static void verify_r203_shield_receiver_pcm(gh_disc*disc,gh_enemy_ems*owner,const gh_enemy_actor_bindings*b,
 r203_tail_audio*audio,gh_sound_scene*scene)
{
 gh_game_title_player*attacker=NULL;uint32_t handle=0,pc=0;gh_enemy_ems_live live={0};
 C(!gh_enemy_manager_get_00290868(b->entry.init,2,&attacker)&&attacker&&!gh_enemy_ems_handle_for_actor(owner,attacker,&handle)&&
   !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);gh_enemy_entry*entry=&live.enemy202->entry;
 size_t pn=0;uint8_t*pl=load(disc,"pl/pl00.dat",&pn);gh_bundle bundle={0};gh_bundle_entry md={0},texture={0};
 C(!gh_bundle_open(pl,pn,&bundle)&&!gh_bundle_find(&bundle,"MD",0,&md)&&!gh_bundle_find(&bundle,"TM3",0,&texture));
 gh_stage_slots global_slots={0},room_slots={0};gh_game_objects*global=NULL,*room_objects=NULL;int added=0;
 C(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&room_objects)&&
   !gh_stage_slots_reset(&global_slots,b->entry.room_heap)&&!gh_stage_slots_reset(&room_slots,b->entry.room_heap)&&
   !gh_game_objects_add_pinned_001fece0(global,0x100,pl,pn,&added)&&added&&!gh_game_objects_set_file_extent(global,0x100,pl,pn));
 gh_game_title_player player={0};gh_game_player_factory factory={0};uint8_t serial=0x81;int present=0;
 const gh_player_factory_bindings fb={.player=&player,.pools=b->entry.pools,.global_objects=global,.room_objects=room_objects,
   .work=b->entry.work,.disc=disc,.save=b->entry.save,.factory_serial=&serial};
 C(!gh_game_player_factory_create_0030fa98(&factory,&fb,&present)&&present&&factory.complete);
 gh_actor_model model={0};int original=0;C(gh_actor_model_initialize_00149738(&model,&player.view,b->entry.work,b->entry.pools,
   &md,&texture,0,0,GH_STATIC_BINARY32_REFERENCE,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&model.parts_ready);
 gh_effect_release_bindings release={.effects=b->entry.effects,.esp=b->entry.effects->esp_storage,.esp_bytes=b->entry.effects->esp_storage_bytes,
   .emitters=b->entry.effects->emitter_storage,.emitter_bytes=b->entry.effects->emitter_storage_bytes};
 gh_actor_motion motion={0};gh_actor_motion_bindings initial={.model=&model,.work=b->entry.work,.resource=pl,.resource_bytes=pn,
   .ik_globals=b->ik,.effect=stage2_release_weapon_effect,.context=&release};
 C(!gh_actor_motion_begin_initial_00157568(&motion,&initial,word(pl+0x28),word(pl+0x2c)));
 r203_shield_pcm_probe probe={.audio=audio,.motion=&motion};const gh_game_mt saved_mt=b->entry.init->random;
 const gh_bundle_entry old_seh=scene->seh;scene->seh=(gh_bundle_entry){0}; /* dry PCM component */
 gh_actor_motion_bindings borrow=initial;borrow.resource=entry->resource.bytes;borrow.resource_bytes=entry->resource.size;
 borrow.borrowed_resource_owner=live.model;borrow.borrowed_resource_entry=entry;borrow.borrowed_resource_pools=b->entry.pools;
 borrow.borrowed_resource_handle=handle;borrow.sound=r203_shield_pcm_sound;borrow.sound_context=&probe;
 put(player.view.bytes+0x2f4,0x1401);gh_actor_motion_call call={0};
 C(!gh_actor_motion_call_open_parameters_002a8578(&call,&motion,&borrow,word(entry->resource.bytes+0x1558),
   word(entry->resource.bytes+0x155c),0,0,0,1)&&!gh_actor_motion_call_step_002a8578(&call)&&call.complete);
 put(player.view.bytes+0x2f4,0x11401);put(player.view.bytes+0x3a8,word(player.view.bytes+0x440));int ended=0;
 for(unsigned frame=0;frame<80&&!ended;frame++)C(!gh_actor_motion_step_00157c18(&motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc));
 C(ended&&probe.cues==5&&probe.ground==2&&probe.impact==2&&probe.rejected==2&&!memcmp(&saved_mt,&b->entry.init->random,sizeof(saved_mt)));
 scene->seh=old_seh;C(!gh_actor_model_release(&model)&&!gh_game_player_factory_release_prefix(&factory));
 gh_game_objects_destroy(global);gh_game_objects_destroy(room_objects);free(pl);
 puts("PASS R203 PL00 real1558/155C D0@6+11C/123@17/40 all5 native PCM;wrongC1 rejects;noMT");
}
