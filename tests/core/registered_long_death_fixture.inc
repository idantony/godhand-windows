/* Genuine MD1/MD4 factory and PL00 parts; the original C1 wrapper establishes
 * the borrowed clip. Sound probe observes the call contract, not PCM. */
static void registered_long_death_fixture(gh_enemy_ems *owner,gh_room_state *room,
 gh_game_init_state *init,gh_boot_work *work,gh_enemy_ems_live *live,
 gh_game_title_player *player,gh_actor_model *model,const uint8_t *elf,size_t elf_bytes,
 const gh_enemy_retire_bindings *retire,unsigned stamp)
{
 gh_enemy_entry *entry=&live->enemy202->entry;const gh_object_view resource=entry->resource;
 const unsigned occurrence=entry->initialize.model.occurrence;const uint32_t handle=entry->handle;
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 turn_release_probe cleanup={.pause=1};stamp9_6b_sound_probe sound={.pause=1};
 gh_actor_motion_bindings bindings={.model=model,.resource=resource.bytes,.resource_bytes=resource.size,
  .work=work,.ik_globals=&ik,.effect=turn_release,.context=&cleanup,
  .sound=stamp9_6b_record_sound,.sound_context=&sound};
 C(gh_actor_motion_capture_borrowed_resource(&bindings,live->model)&&
   bindings.borrowed_resource_snapshot_known&&bindings.borrowed_resource_occurrence==occurrence);
 gh_actor_motion motion={.b=bindings,.bound=1,.complete=1};model->motion_owner=&motion;
 put(player->view.bytes+0x2f4,0x00040b01);player->view.bytes[0x54a]=player->view.bytes[0x54b]=0;
 player->view.bytes[0x570]=65;player->view.bytes[0x571]=1;put(player->view.bytes+0x574,2);
 gh_actor_motion_call call={0};
 C(!gh_actor_motion_call_open_parameters_002a8578(&call,&motion,&bindings,
   word(resource.bytes+0x810),word(resource.bytes+0x814),0,3,0,1));
 C(gh_actor_motion_call_step_002a8578(&call)==GH_ACTOR_MOTION_UNSUPPORTED&&call.frontier==0x306200);
 cleanup.pause=0;C(!gh_actor_motion_call_step_002a8578(&call)&&call.complete&&motion.original_call.complete);
 put(player->view.bytes+0x2f4,0x00050b01);player->view.bytes[0x434]|=8;
 const gh_game_mt random=init->random;const gh_actor_motion bound=motion;
 for(unsigned bad=0;bad<18;++bad){
  motion=bound;model->motion_owner=&motion;
  put(player->view.bytes+0x2f4,0x00050b01);player->view.bytes[0x54a]=0;
  switch(bad){
   case 1:motion.b.borrowed_resource_snapshot.source.generation++;break;
   case 2:motion.b.borrowed_resource_snapshot.file_extent=0x817;break;
   case 3:motion.b.borrowed_resource_occurrence=0;break;
   case 4:motion.b.borrowed_resource_md.bytes++;break;
   case 5:motion.original_call.release_previous=0;break;
   case 6:motion.original_call.resource++;break;
   case 7:motion.motion.offset++;break;
   case 8:motion.sequence_offset++;break;
   case 9:motion.blend_frames=0;break;
   case 10:motion.b.resource_bytes--;break;
   case 11:motion.b.borrowed_resource_snapshot.source.owner_identity++;break;
   case 12:motion.b.borrowed_resource_snapshot.source.generation++;motion.b.resource=(const uint8_t*)(uintptr_t)1;break;
   case 13:player->view.bytes[0x54a]=1;break;
   case 14:player->view.bytes[0x2f7]=1;break;
   case 15:motion.flags=2;break;
   case 16:motion.original_call.complete=0;break;
   case 17:{gh_boot_work other=*work;motion.b.work=&other;
    C(!gh_actor_motion_capture_borrowed_resource(&motion.b,live->model)&&motion.b.borrowed_resource_snapshot_known);
    motion.b.work=work;break;}
  }
  const int16_t original_room=work->room;
  for(unsigned r=0;r<3;++r){
   work->room=r==0?0x101:r==1?0x100:0x103;
   C(gh_actor_motion_bound_long_grab_death(&motion)==!bad);
   if(bad){uint32_t pc=0;int ended=0;C(gh_actor_motion_step_00157c18(&motion,1,
     GH_STATIC_BINARY32_REFERENCE,&ended,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x157c18);}
  }
  work->room=original_room;C(!memcmp(&random,&init->random,sizeof(random)));
 }
 motion=bound;model->motion_owner=&motion;
 put(player->view.bytes+0x2f4,0x00050b01);player->view.bytes[0x54a]=0;
 uint32_t pc=0;int ended=0;
 C(gh_actor_motion_step_00157c18(&motion,1,(gh_static_transform_policy)99,&ended,&pc)==GH_ACTOR_MOTION_UNSUPPORTED);
 gh_actor_motion_status status=GH_ACTOR_MOTION_OK;unsigned ticks=0;
 while(!status&&ticks++<96)status=gh_actor_motion_step_00157c18(&motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
 if(status!=GH_ACTOR_MOTION_UNSUPPORTED||pc!=0x2cba48)fprintf(stderr,"LONGDEATH MD%u ticks%u status%u pc%X sound%u frame%X\n",occurrence,ticks,status,pc,sound.calls,word(player->view.bytes+0x430));
 C(status==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x2cba48);
 const uint32_t sample=word(player->view.bytes+0x430);const unsigned calls=sound.calls;
 C(gh_actor_motion_step_00157c18(&motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
   word(player->view.bytes+0x430)==sample&&sound.calls==calls+1&&!memcmp(&random,&init->random,sizeof(random)));
 sound.pause=0;C(!gh_actor_motion_step_00157c18(&motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc));
 C(!memcmp(&random,&init->random,sizeof(random)));
 /* Original manager unlink/retirement changes the actor lifetime, not this
  * pinned resource registration. Never follow the retired lender pointers. */
 unsigned physical=0;while(physical<room->active[8]&&room->active[12+physical*24+0x13]!=stamp)physical++;
 C(physical<room->active[8]);uint8_t *row=room->active+12+physical*24;row[0x14]=1;
 put(entry->object.view.bytes+0x250,word(entry->object.view.bytes+0x250)|0xa0000000u);
 gh_audio_registry *registry;gh_se_voice_engine *voices;gh_se_mix mix;gh_audio_output *output;int32_t error;
 C(!gh_audio_output_create(&output,&error)&&!gh_audio_output_set_gain(output,0)&&!gh_audio_registry_create(&registry)&&
   !gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(registry,output,&mix,&voices));
 gh_enemy_manager_remove removal={0};int removed=0;
 C(!gh_enemy_ems_remove_00290770(owner,&removal,handle,voices,&removed,&pc)&&removed&&
   gh_actor_motion_bound_long_grab_death(&motion));
 gh_enemy_full_retirement retired={0};C(!gh_enemy_ems_retire_0030f8b0(owner,&retired,handle,retire,&pc)&&retired.stage==7);
 motion.b.borrowed_resource_owner=(const gh_actor_model*)(uintptr_t)1;
 motion.b.borrowed_resource_entry=(const gh_enemy_entry*)(uintptr_t)1;
 motion.b.borrowed_resource_pools=(gh_room_pools*)(uintptr_t)1;
 C(gh_actor_motion_bound_long_grab_death(&motion));
 row[0x14]=0;gh_enemy_ems_set_call set={0};gh_game_title_player *next=NULL;
 C(!gh_enemy_ems_set_002952d0(owner,&set,(int)stamp,&next,&pc)&&next);
 uint32_t next_handle=0;C(!gh_enemy_ems_handle_for_actor(owner,next,&next_handle)&&next_handle!=handle&&
   gh_actor_motion_bound_long_grab_death(&motion));
 C(!gh_actor_motion_step_00157c18(&motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc));
 gh_se_voice_destroy(voices);gh_audio_registry_destroy(registry);gh_audio_output_destroy(output);
 model->motion_owner=NULL;printf("PASS original11C608 actual MD%u borrowed810/814 C1 real sample/SEQ retry,17 source/clip/MD/C1/HP/variant negatives in3 rooms, retired lender and same-slot reuse independent; sound contract only\n",occurrence);
}
