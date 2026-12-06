/* Canonical actual MD0 uses the existing escape capture/retirement lease. */
static void registered_md0_escape_fixture(gh_disc *disc,gh_enemy_ems *owner,
 gh_room_state *room,gh_game_init_state *init,gh_boot_work *work,
 const uint8_t *elf,size_t elf_bytes,const gh_enemy_retire_bindings *retire_bindings)
{
 (void)disc;unsigned physical=0;
 while(physical<room->active[8]&&room->active[12+physical*24+0x13]!=18)physical++;
 C(physical<room->active[8]);uint8_t *row=room->active+12+physical*24;
 C(!row[0x10]&&!row[0x11]&&row[0x12]==2);row[11]&=0x7f;
 uint32_t pc=0;gh_enemy_ems_set_call set={0};gh_game_title_player *attacker=NULL;
 C(!gh_enemy_ems_set_002952d0(owner,&set,18,&attacker,&pc)&&attacker);
 uint32_t handle=0;gh_enemy_ems_live live={0};
 C(!gh_enemy_ems_handle_for_actor(owner,attacker,&handle)&&handle&&
   !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202&&live.model&&
   live.enemy202->entry.initialize.model.occurrence==0);
 gh_enemy_entry *entry=&live.enemy202->entry;gh_actor_model *model=live.model;
 gh_actor_motion *motion=&live.enemy202->motion.motion;const gh_object_view resource=entry->resource;
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 turn_release_probe release={0};
 const gh_actor_motion_bindings binding={.model=model,.work=work,.resource=resource.bytes,
   .resource_bytes=resource.file_extent,.ik_globals=&ik,.effect=turn_release,.context=&release};
 *motion=(gh_actor_motion){.b=binding,.bound=1,.complete=1};model->motion_owner=motion;
 gh_actor_motion_call call={0};
 C(!gh_actor_motion_call_open_parameters_002a8578(&call,motion,&binding,
   word(resource.bytes+0x518),word(resource.bytes+0x51c),0,0,0,1));
 C(!gh_actor_motion_call_step_002a8578(&call)&&call.complete&&motion->sequence_valid);
 uint8_t *raw=attacker->view.bytes;put(raw+0x2f4,0x01001d01);put(raw+0x568,0);
 raw[0x3ac]=0x10;raw[0x3ad]=0;
 uint8_t *saved=malloc(attacker->view.size);C(saved);memcpy(saved,raw,attacker->view.size);
 const gh_actor_motion bound=*motion;const gh_model_view script=model->script;
 const gh_enemy_request request=entry->request;const gh_game_mt random=init->random;
 uint8_t *p=calloc(1,GH_TITLE_PLAYER_BYTES);C(p);gh_game_title_player player={0};
 C(!gh_title_player_construct_00107e40(p,GH_TITLE_PLAYER_BYTES,&player.view));put(p+0x2f4,0x0a01);put(p+0x54a,11);
 for(unsigned bad=0;bad<13;++bad){
  memcpy(raw,saved,attacker->view.size);*motion=bound;model->motion_owner=motion;
  model->native_identity=model;model->script=script;entry->request=request;entry->resource=resource;entry->published=1;
  uint32_t candidate_handle=handle;const gh_title_player_view *view=&attacker->view;
  gh_title_player_view copied=*view;
  switch(bad){
   case 1:put(raw+0x568,1);break;
   case 2:raw[0x3ac]=0;break;
   case 3:motion->original_call.release_previous=0;break;
   case 4:motion->original_call.resource++;break;
   case 5:motion->motion.offset++;break;
   case 6:model->script.bytes++;break;
   case 7:entry->resource.file_extent--;break;
   case 8:candidate_handle^=0x01000000u;break;
   case 9:view=&copied;break;
   case 10:model->native_identity=NULL;break;
   case 11:entry->request.dependency_flags=1;break;
   case 12:entry->initialize.model.occurrence=1;break;
  }
  C(gh_enemy_ems_begin_em27_escape(owner,candidate_handle,view,&player.view)==!bad);
  C(!memcmp(&random,&init->random,sizeof(random))&&word(p+0x54a)==11);
  gh_enemy_ems_end_em27_escape(owner,&player.view);entry->initialize.model.occurrence=0;
 }
 memcpy(raw,saved,attacker->view.size);*motion=bound;model->motion_owner=motion;model->native_identity=model;
 model->script=script;entry->request=request;entry->resource=resource;entry->published=1;
 C(gh_enemy_ems_begin_em27_escape(owner,handle,&attacker->view,&player.view));
 put(p+0x2f4,0x00013900);put(p+0x56e,0);
 C(gh_enemy_ems_begin_em27_escape(owner,handle,&attacker->view,&player.view));
 C(gh_enemy_ems_em27_escape_motion(owner,handle,&player.view,NULL));
 const uint32_t hp=word(raw+0x548);put(raw+0x548,0);put(raw+0x2f4,0xabcdef01);put(raw+0x618,0x42c80000);
 C(gh_enemy_ems_em27_escape_motion(owner,handle,&player.view,NULL));
 put(raw+0x548,hp);put(raw+0x2f4,0x01001d01);
 gh_audio_registry *registry;gh_se_voice_engine *voices;gh_se_mix mix;
 gh_audio_output *output;int32_t native_error;
 C(!gh_audio_output_create(&output,&native_error)&&!gh_audio_output_set_gain(output,0)&&
   !gh_audio_registry_create(&registry)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(registry,output,&mix,&voices));
 /* Original death producer acknowledges its RoomSave row before unlink. */
 row[0x14]=1;put(raw+0x250,word(raw+0x250)|0xa0000000u);
 gh_enemy_manager_remove removal={0};int removed=0;
 C(!gh_enemy_ems_remove_00290770(owner,&removal,handle,voices,&removed,&pc)&&removed);
 C(gh_enemy_ems_unlinked_em27_escape(owner,handle,&player.view,&attacker->view,&resource));
 gh_object_view stale=resource;stale.source.generation++;
 C(!gh_enemy_ems_unlinked_em27_escape(owner,handle,&player.view,&attacker->view,&stale));
 gh_enemy_full_retirement retirement={0};
 C(!gh_enemy_ems_retire_0030f8b0(owner,&retirement,handle,retire_bindings,&pc)&&retirement.stage==7);
 C(gh_enemy_ems_retired_em27_escape(owner,handle,&player.view)&&
   gh_enemy_ems_em27_escape_motion(owner,handle,&player.view,NULL));
 gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);gh_audio_output_destroy(output);
 C(!memcmp(&random,&init->random,sizeof(random)));
 row[0x14]=0;gh_enemy_ems_set_call respawn={0};gh_game_title_player *second=NULL;
 C(!gh_enemy_ems_set_002952d0(owner,&respawn,18,&second,&pc)&&second);
 const gh_game_mt after_respawn=init->random;
 fprintf(stderr,"MD0 original factory respawn MT index%u->%u; capture/lease queries separate\n",random.index,after_respawn.index);
 uint32_t next_handle=0;C(!gh_enemy_ems_handle_for_actor(owner,second,&next_handle)&&next_handle!=handle);
 C(gh_enemy_ems_em27_escape_motion(owner,handle,&player.view,NULL)&&
   !gh_enemy_ems_retired_em27_escape(owner,handle,&player.view));
 gh_enemy_ems_end_em27_escape(owner,&player.view);
 C(!gh_enemy_ems_em27_escape_motion(owner,handle,&player.view,NULL));
 C(!memcmp(&after_respawn,&init->random,sizeof(after_respawn)));free(saved);free(p);
 puts("PASS canonical MD0 actual518/51C C1 escape capture, twelve owner/caller/epoch/SEQ rejects, capture retry idempotence, unlinked and retired actor/row reuse keep independent resource clip; no HP/MT mutation by capture");
}
