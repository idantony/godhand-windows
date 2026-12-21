#include "game_enemy_r203_shield_wait.h"
typedef struct{r203_tail_audio*audio;gh_actor_motion*motion;unsigned preparing,cues,footsteps,rejected;}r203_shield_wait_audio;
static gh_actor_motion_status r203_shield_wait_sound(void*opaque,const gh_motion_sound_request*r,uint32_t*handle,uint32_t*pc)
{
 r203_shield_wait_audio*a=opaque;*handle=*pc=0;
 gh_game_scene_tables empty_audio_scene={0};gh_actor_attached_sound isolated={0};
 /* Same engine/controller/MT; a bounded component adapter uses the original
  * valid empty geometry owner, keeping PCM separate from room occlusion. */
 C(!gh_actor_attached_sound_bind(&isolated,&a->audio->adapter.b)&&
   !gh_actor_attached_sound_bind_scene_tables(&isolated,&empty_audio_scene));
 if(a->preparing){gh_sequence_sound_proof proof={0};C(gh_actor_motion_sequence_sound_proof(r,&proof));return GH_ACTOR_MOTION_OK;}
 if(r->sequence_owner){gh_sequence_sound_proof proof={0};C(gh_actor_motion_sequence_sound_proof(r,&proof));
  if(!proof.source_bank){C(proof.source_program==0xaa&&!r->bank);
   C(!gh_actor_attached_sound_motion(&isolated,r,handle,pc)&&*handle);
   gh_se_voice_info step={0};C(!gh_se_voice_update(a->audio->voices)&&
    !gh_se_voice_query(a->audio->voices,*handle,&step)&&step.native_voice&&!step.pending&&step.frames);
   C(!gh_se_voice_abort_attached_owner(a->audio->voices,&isolated));a->footsteps++;return GH_ACTOR_MOTION_OK;}
  C(proof.source_bank==1&&proof.source_program==16&&proof.record_index==0);
 }else C(gh_enemy_r203_shield_recovery_sound_request(r->model,r));
 const gh_game_mt mt=a->audio->adapter.b.random[0];const size_t candidate=a->motion->original_call.candidate_offset;
 a->motion->original_call.candidate_offset++;
 C(gh_actor_attached_sound_motion(&isolated,r,handle,pc)==GH_ACTOR_MOTION_UNSUPPORTED&&!*handle&&
   !memcmp(&mt,a->audio->adapter.b.random,sizeof(mt)));
 C(!gh_actor_attached_sound_cancel_request(&isolated,r));a->motion->original_call.candidate_offset=candidate;a->rejected++;
 const gh_actor_motion_status reserved=gh_actor_attached_sound_motion(&isolated,r,handle,pc);
 if(reserved)fprintf(stderr,"R203 wait cue%d seq%d reserve e%d pc%X\n",r->program,r->sequence_owner!=NULL,reserved,*pc);
 C(!reserved&&*handle);gh_se_voice_info info={0};C(!gh_se_voice_query(a->audio->voices,*handle,&info)&&info.pending);
 const gh_voice_status submitted=gh_se_voice_update(a->audio->voices);
 if(submitted)fprintf(stderr,"R203 wait cue%d PCM e%d pc%X\n",r->program,submitted,gh_se_voice_frontier(a->audio->voices));
 const gh_voice_status queried=gh_se_voice_query(a->audio->voices,*handle,&info);fprintf(stderr,"WAIT_PCM program%d query%d pending%d native%d rate%u slot%u frames%u mt%d\n",r->program,queried,info.pending,info.native_voice,info.rate,info.sample_slot,info.frames,memcmp(&mt,a->audio->adapter.b.random,sizeof(mt)));
 C(!submitted&&!queried&&!info.pending&&info.native_voice&&info.rate==11025&&info.frames&&
   info.sample_slot==(r->program==16?14u:(unsigned)r->program)&&!memcmp(&mt,a->audio->adapter.b.random,sizeof(mt)));
 C(!gh_se_voice_abort_attached_owner(a->audio->voices,&isolated));a->cues++;return GH_ACTOR_MOTION_OK;
}
static void verify_r203_shield_wait(gh_enemy_ems*owner,const gh_enemy_actor_bindings*b,const gh_bundle*room,
 gh_scene_nearcheck*nav,gh_scene_at_manager*areas,const gh_object_opacity_environment*opacity,
 gh_title_player_view*player,const void*elf,size_t elf_size,r203_tail_audio*audio,gh_sound_scene*scene,gh_enemy_se_banks*banks)
{
 gh_game_title_player*root=NULL;uint32_t handle=0;gh_enemy_ems_live live={0};
 C(!gh_enemy_manager_get_00290868(b->entry.init,2,&root)&&root&&!gh_enemy_ems_handle_for_actor(owner,root,&handle)&&
   !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);gh_enemy_actor*e=live.enemy202;
 gh_actor_motion*m=&e->motion.motion;uint8_t*p=root->view.bytes;uint8_t*saved=malloc(root->view.size);C(saved);
 memcpy(saved,p,root->view.size);const gh_actor_motion old=*m;const gh_game_mt saved_mt=b->entry.init->random;
 const gh_bundle_entry old_seh=scene->seh;scene->seh=(gh_bundle_entry){0};
 gh_enemy_se_banks*old_banks=e->entry.b.banks;e->entry.b.banks=banks;
 const gh_enemy_weapon_init*left=gh_enemy_timers_held_weapon(&e->timers);C(left&&left->weapon);
 const uint32_t shield_state=word(left->weapon->object.view.bytes+0x2f4);float player_xyz[3];memcpy(player_xyz,player->alias_f0,12);
 memcpy(player->alias_f0,(const float[3]){40,0,40},12);
 const gh_effect_release_bindings release={b->entry.effects,b->entry.effects->esp_storage,b->entry.effects->emitter_storage,
   b->entry.effects->esp_storage_bytes,b->entry.effects->emitter_storage_bytes,gh_effect_create_actor_match,b->entry.effects};
 gh_cloth_templates templates={0};gh_cloth_runtime_globals globals={0};gh_player_shared_vector pivot={0};
 C(!gh_cloth_templates_from_elf(&templates,elf,elf_size)&&!gh_cloth_templates_initialize_00100fb8(&templates,1,0xffff)&&
   !gh_cloth_runtime_from_elf(&globals,elf,elf_size)&&!gh_cloth_runtime_initialize_00107de0(&globals,1,0xffff)&&
   !gh_player_shared_vector_from_elf(&pivot,elf,elf_size));
 const gh_cloth_step_bindings cloth={.templates=&templates,.globals=&globals,.random=&b->entry.init->random,.actors=b->actors,
   .matrix_policy=GH_STATIC_BINARY32_REFERENCE,.random_policy=GH_FRAME_CHOP_REFERENCE};
 for(unsigned source=0;source<3;source++)for(unsigned mirror=0;mirror<2;mirror++)for(unsigned bit=0;bit<2;bit++){
  memcpy(p,saved,root->view.size);*m=old;p[0x17c3]=(uint8_t)mirror;put(p+0x2f4,source?0x1600:0x5700);
  r203_shield_wait_audio probe={.audio=audio,.motion=m,.preparing=1};m->b.sound=r203_shield_wait_sound;m->b.sound_context=&probe;
  m->b.effect=r203_combat_local_release;m->b.context=(void*)&release;
  gh_actor_motion_call prior={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&prior, m, &m->b,
                                                   word(m->b.resource + (source == 1   ? 0x1140
                                                                         : source == 2 ? 0x117c
                                                                                       : 0x1550)),
                                                   word(m->b.resource + (source == 1   ? 0x1144
                                                                         : source == 2 ? 0x1180
                                                                                       : 0x1554)),
                                                   0, source ? 10 : 0, source ? 2u * mirror : 0, 1) &&
    !gh_actor_motion_call_step_002a8578(&prior));
  p[0x2f6] = 1;
  int ended = 0;
  uint32_t pc = 0;
  for (unsigned frame = 0; frame < 120 && !ended; frame++)
    C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc));
  C(ended && m->motion.frames == (source == 1 ? 101u : source == 2 ? 86u : 71u));
  put(p + 0x2f4, 0x6c00);
  probe.preparing = 0;
  unsigned seed=0;gh_game_mt expected;uint32_t draw;
  do{gh_game_mt_seed_0030f2b0(&expected,++seed);C(!gh_game_mt_next_0030f348(&expected,&draw));}while((draw&1u)!=bit);
  gh_game_mt_seed_0030f2b0(&b->entry.init->random,seed);const unsigned row=bit?0x13e8:0x13f0;
  unsigned frames=0;
  for(;frames<140&&p[0x2f5]==0x6c;frames++){
   gh_enemy202_move move={.stage=10,.pending_ai_pc=0x23c620};
   C(!gh_enemy202_move_bind_navigation(&move,nav)&&!gh_enemy202_move_bind_scene_jump(&move,areas,room)&&
    !gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy204_move_bind_springs(&move,&cloth,&pivot));
   const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,e,player,elf,elf_size);
   if(status)fprintf(stderr,"R203 wait row%X mirror%u frame%u e%d pc%X sub%u state%X\n",row,mirror,frames,status,move.frontier,move.substate67_stage,word(p+0x2f4));
   C(!status&&move.original_returned);
   if(!frames){C(move.reaction_resource_offset==row&&m->motion.offset==word(m->b.resource+row)&&
     m->sequence_offset==word(m->b.resource+row+4)&&m->original_call.complete&&m->original_call.release_previous&&
     m->original_call.blend_frames==10&&m->original_call.flags==2u*mirror);
    e->entry.resource.source.generation++;const gh_game_mt same=b->entry.init->random;const uint64_t raw=hash(p,root->view.size);
    gh_enemy202_move denied={.stage=10,.pending_ai_pc=0x23c620};
    C(gh_enemy202_move_00208be0(&denied,e,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
      raw==hash(p,root->view.size)&&!memcmp(&same,&b->entry.init->random,sizeof(same)));e->entry.resource.source.generation--;
   }
  }
  C(frames==(bit?91u:78u)&&p[0x2f5]!=0x6c&&probe.cues==1&&probe.rejected==1&&probe.footsteps==(bit?3u:0u));
 }
 memcpy(p,saved,root->view.size);*m=old;free(saved);put(left->weapon->object.view.bytes+0x2f4,shield_state);
 memcpy(player->alias_f0,player_xyz,12);scene->seh=old_seh;e->entry.b.banks=old_banks;b->entry.init->random=saved_mt;
 puts("PASS R203 shield real1550end->6C,13E8/13F0bothMTbits+mirrors,full91/78Move+goto,local10/11/16+COREAAnativePCM,source/C1 rejects");
}
