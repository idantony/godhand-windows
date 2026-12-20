/* Run31 wake. The two opening pairs precede all SEQ events. */
typedef struct {
 gh_enemy_entry *entry;
 gh_se_voice_engine *voices;
 linked_voice_environment env;
 linked_voice_random random;
 uint32_t handles[6];
 unsigned issued,parked;
} twin_air_audio;

static gh_actor_motion_status twin_air_cue(void *opaque,const gh_motion_sound_request *request,
 uint32_t *voice,uint32_t *pc)
{
 twin_air_audio *audio=opaque;
 const unsigned i=audio->issued;
 static const int programs[]={4,0xf6,0xf7,0x14,0x8d,0xae};
 CHECK(i<6&&request->model==&audio->entry->initialize.model.model&&
  request->actor==(i<4?&audio->entry->object.view:&request->model->root)&&
  request->sequence_owner==(i<4?NULL:request->model->motion_owner)&&
  request->bank==(i==0||i==3)&&request->program==programs[i]);
 if(i>=4)CHECK(!request->sequence_record_index&&request->sequence_record[0]==(i==4?3:1));
 if(i<4&&!audio->parked){
  audio->parked=1;*voice=0;*pc=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 gh_se_voice_info info;
 uint32_t *key=audio->handles+i;
 const gh_voice_status status=gh_se_voice_request_attached_sequence(audio->voices,audio,key,
   request->model,-1,request->bank,request->program,0,0,linked_voice_probe,&audio->env,
   linked_voice_draw,&audio->random,key,i>=4?request:NULL);
 if(status)fprintf(stderr,"twin audio %u status%u pc%X\n",i,status,gh_se_voice_frontier(audio->voices));
 CHECK(!status&&*key&&!gh_se_voice_query(audio->voices,*key,&info)&&info.pending&&!info.native_voice);
 static const unsigned slots[]={3,120,121,16,92,103};
 static const unsigned rates[]={11025,18000,16000,11025,16000,14000};
 static const unsigned frames[]={17082,34870,53438,39287,31844,13448};
 CHECK(info.sample_slot==slots[i]&&info.rate==rates[i]&&info.frames==frames[i]);
 audio->parked=0;*voice=*key;++audio->issued;*pc=0;return GH_ACTOR_MOTION_OK;
}

#include "r103_twin_air_contact_fixture.inc"

/* Bind EM14's 24F638 clip and retain a power-ten body packet for
 * the live receiver. Restore the interrupted air case afterwards. */
static int check_twin_heavy_contact(gh_enemy_ems *owner,gh_enemy_actor *sender,gh_title_player_view *player,
 const uint8_t *elf,size_t elf_size,gh_se_voice_engine *voices,const gh_effect_create_bindings *effects)
{
 gh_actor_motion *m=&sender->motion.motion;
 const gh_actor_motion prior=*m;
 const gh_actor_model model=*m->b.model;
 gh_hitarea_object *give=&sender->hitareas.units[5];
 const size_t n=sender->entry.object.view.size;
 uint8_t *p=sender->entry.object.view.bytes,*copy=malloc(n),*parts=malloc(model.part_count*0x220);
 CHECK(copy&&parts&&give->size>=0x50&&word(give->bytes+0x4c)==1);
 memcpy(copy,p,n);
 for(unsigned i=0;i<model.part_count;i++)memcpy(parts+i*0x220,model.parts[i].bytes,0x220);
 memcpy(p+0x2f4,&(uint32_t){0x301},4);p[0x17c3]=0;
 memcpy(p+0x548,&(uint32_t){(541u<<16)|621},4);
 memcpy(p+0x17b4,&(uint32_t){80},4);memcpy(p+0x17ac,&(uint32_t){621},4);
 memcpy(p+0x16d0,&(uint32_t){0x04201002},4);memcpy(p+0x16d4,&(uint32_t){0x08001000},4);
 gh_actor_motion_call bind={0};
 const uint8_t *r=m->b.resource;
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r+0x548),
       word(r+0x54c),0,2,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 p[0x2f6]=1;memcpy(p+0x430,&(float){6},4);memcpy(p+0x54c,&(float){3},4);
 uint32_t pc;int ended;
 CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
       !ended&&(word(p+0x3ac)&0xffff)==5);
 memcpy(give->bytes+0x4c,&(uint32_t){10},4);
 CHECK(!check_twin_air_contact(owner,sender,player,elf,elf_size,voices,effects,TWIN_HEAVY,3,0));
 CHECK(!check_twin_air_contact(owner,sender,player,elf,elf_size,voices,effects,TWIN_PINCER,5,0));
 memcpy(give->bytes+0x4c,&(uint32_t){1},4);
 memcpy(p,copy,n);*m=prior;*m->b.model=model;
 for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+i*0x220,0x220);
 free(parts);free(copy);
 return 0;
}

static int check_twin_air(gh_enemy_actor *enemy,gh_title_player_view *player,
 const uint8_t *elf,size_t elf_size,const gh_effect_create_bindings *effects,gh_disc *disc,gh_enemy_ems *contact,int partner,gh_enemy_ems *all_actors)
{
 gh_enemy_entry *e=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;
 gh_game_init_state *init=e->b.init;uint8_t *p=e->object.view.bytes;
 const gh_actor_motion original=*m;const gh_object_view r=e->resource;
 uint8_t *saved=malloc(e->object.view.size);CHECK(saved);memcpy(saved,p,e->object.view.size);
 const gh_game_mt initial=init->random;gh_game_mt expected=initial;uint32_t draw;
 const uint32_t score=word(e->b.save.bytes+0x1c);memset(e->b.save.bytes+0x1c,0,2);
 memcpy(player->alias_f0,(float[]){0,0,2},12);
 memcpy(p+0x5a8,&(float){1},4);
 const gh_game_camera identity=init->camera;gh_game_camera *active=init->active_camera;
 gh_game_pl_camera camera={0};
 CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 gh_object_opacity_environment opacity={init,&camera,player,1};
 gh_cloth_templates tables={0};gh_cloth_runtime_globals globals={0};gh_player_shared_vector pivot={0};
 uint8_t springs[0x1b80];
 CHECK(enemy->tail.springs_ready&&enemy->tail.spring_records.pointer&&
  !gh_cloth_templates_from_elf(&tables,elf,elf_size)&&!gh_cloth_templates_initialize_00100fb8(&tables,1,0xffff)&&
  !gh_cloth_runtime_from_elf(&globals,elf,elf_size)&&!gh_cloth_runtime_initialize_00107de0(&globals,1,0xffff)&&
  !gh_player_shared_vector_from_elf(&pivot,elf,elf_size));
 memcpy(springs,enemy->tail.spring_records.pointer,sizeof(springs));
 const gh_cloth_step_bindings cloth={.templates=&tables,.globals=&globals,.random=&init->random,
  .actors=enemy->b.actors,.matrix_policy=GH_STATIC_BINARY32_REFERENCE,.random_policy=GH_FRAME_CHOP_REFERENCE};
 /* Neither 1AD8 nor 1AE8 encodes the actor's mirror in its C1. Both values
  * can reach 20DA18, but a non-boolean mirror is still invalid. */
 const unsigned invalid_mirror=gh_actor_motion_twin_flank_sample(m,p)||gh_twin_flank_exit_air(m,p)?2:1;
 for(unsigned bad=0;bad<13;bad++){
  gh_enemy202_move probe={.stage=8,.player_aux_698_known=1};
  const uint32_t seq=word(p+0x41c);
  if(!bad)++e->resource.source.generation;
  if(bad==1)m->original_call.release_previous^=1;
  if(bad==2)m->original_call.blend_frames++;
  if(bad==3)m->original_call.candidate_offset++;
  if(bad==4)m->b.borrowed_resource_handle=1;
  if(bad==5)++p[0x17ac];
  if(bad==6)++p[0x17b4];
  if(bad==7)++p[0x3ac];
  if(bad==8)p[0x17c3]^=invalid_mirror;
  if(bad==9)++p[0x17c8];
  if(bad==10)++p[0x2f7];
  if(bad==11)++p[0x6f0];
  if(bad==12){m->sequence_time=13;memcpy(p+0x41c,&m->sequence_time,4);}
  CHECK(gh_enemy202_move_00208be0(&probe,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
   probe.frontier==0x24c0f0&&!probe.state1_phase&&!probe.substate67_motion.active&&
   !memcmp(&init->random,&initial,sizeof(initial)));
  e->resource=r;*m=original;
  if(bad==5)--p[0x17ac];
  if(bad==6)--p[0x17b4];
  if(bad==7)--p[0x3ac];
  if(bad==8)p[0x17c3]^=invalid_mirror;
  if(bad==9)--p[0x17c8];
  if(bad==10)--p[0x2f7];
  if(bad==11)--p[0x6f0];
  if(bad==12)memcpy(p+0x41c,&seq,4);
 }
 twin_recovery_audio release={.effects=effects,.releases=1};
 twin_air_audio audio={.entry=e};
 gh_audio_registry *registry=NULL;gh_audio_output *output=NULL;int32_t native;
 gh_se_mix mix;gh_audio_token token;size_t bytes;void *bank=load(disc,"se/em14.ses",&bytes);
 CHECK(bank&&!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc)&&
   !gh_audio_output_create(&output,&native)&&!gh_audio_output_set_gain(output,0)&&
   !gh_audio_commit_se_with_external_index(registry,1,bank,bytes,disc,&token)&&
   gh_audio_token_complete(registry,token));free(bank);
 CHECK(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(registry,output,&mix,&audio.voices)&&!gh_se_voice_bind_pitch_reference(audio.voices,disc));
 m->b.effect=twin_recovery_release;m->b.context=&release;
 m->b.sound=twin_air_cue;m->b.sound_context=&audio;
 unsigned floor=0,landed=0,mirror=0,tick=0;
 for(;tick<60;tick++){
  gh_enemy202_move move={.stage=8,.player_aux_698_known=1};
  CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_enemy202_move_bind_impact(&move,effects)&&
   !gh_enemy204_move_bind_springs(&move,&cloth,&pivot));
  if(!tick){
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));mirror=draw&1u;
   for(unsigned i=0;i<4;i++){
    const gh_actor_motion_status paused=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
    if(move.frontier!=0x2cba48)fprintf(stderr,"twin air cue%u pc%X stage%u phase%u\n",
      i,move.frontier,move.stage,move.state1_phase);
    CHECK(paused==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2cba48&&move.pending_ai_pc==0x2557f8&&
     move.reaction_resource_offset==0x5d0&&audio.issued==i&&audio.parked&&p[0x17c3]==mirror&&
     !memcmp(&expected,&init->random,sizeof(expected)));
    if(!i){
     ++e->resource.source.generation;
     CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
      move.frontier==0x2557f8&&!audio.issued&&!memcmp(&expected,&init->random,sizeof(expected)));
     e->resource=r;
    }
   }
  }
  if(p[0x2f6]==2){
   /* The last airborne sample has phase 2 and still uses 5D0. After
    * binding 5D8, phase 2 persists until the landing effect completes. */
   const gh_game_mt before=init->random;
   CHECK(gh_actor_motion_bound_em00_air_recovery(m)&&m->motion.offset==word(r.bytes+0x5d0));
   move.impact_bindings.work=NULL;
   CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_CALLEE&&
    move.frontier==0x306528&&move.reaction_resource_offset==0x5d8&&p[0x2f6]==2&&
    move.death_effect_create.active&&!move.death_effect_create.complete&&move.substate67_motion.complete&&
    m->motion.offset==word(r.bytes+0x5d8)&&m->sequence_offset==word(r.bytes+0x5dc)&&
    !gh_actor_motion_bound_em00_air_recovery(m)&&!memcmp(&before,&init->random,sizeof(before)));
   move.impact_bindings.work=effects->work;
   m->original_call.candidate_offset=word(r.bytes+0x5d4);
   CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
    move.frontier==0x2557f8&&p[0x2f6]==2&&!memcmp(&before,&init->random,sizeof(before)));
   m->original_call.candidate_offset=word(r.bytes+0x5dc);
   move.death_effect_create.request.index=7;
   CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
    move.frontier==0x306900&&p[0x2f6]==2&&!memcmp(&before,&init->random,sizeof(before)));
   move.death_effect_create.request.index=2;
  }
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
  if(status)fprintf(stderr,"twin air tick%u status%u pc%X stage%u phase%u state%X\n",
    tick,status,move.frontier,move.stage,move.state1_phase,word(p+0x2f4));
  CHECK(!status&&move.original_returned&&move.spring_frame.finish.complete);
  if(!tick){
   ++e->resource.source.generation;
   CHECK(gh_se_voice_update(audio.voices)==GH_VOICE_UNSUPPORTED&&
      gh_se_voice_frontier(audio.voices)==0x2cbf78);
   e->resource=r;
  }
  CHECK(!gh_se_voice_update(audio.voices));
  if(!tick)for(unsigned i=0;i<4;i++){
   gh_se_voice_info submitted;
   CHECK(!gh_se_voice_query(audio.voices,audio.handles[i],&submitted)&&!submitted.pending&&submitted.native_voice);
  }
  if(!tick)CHECK(audio.issued==4&&!audio.parked&&word(p+0x16ec)==150&&!word(p+0x16e8));
  if(!tick&&(word(p+0x640)&0xffffu)==1)CHECK(!check_twin_5e0_collateral(all_actors,enemy,player));
  if(contact&&!tick){
   if(partner){
    CHECK(!check_twin_heavy_contact(contact,enemy,player,elf,elf_size,audio.voices,effects));
    CHECK(!check_twin_air_contact(contact,enemy,player,elf,elf_size,audio.voices,effects,TWIN_RECOVERING,2,0));
    CHECK(!check_twin_air_contact(contact,enemy,player,elf,elf_size,audio.voices,effects,TWIN_FINISHING,2,0));
    CHECK(!check_twin_air_contact(contact,enemy,player,elf,elf_size,audio.voices,effects,TWIN_COUNTER,3,0));
   }
   CHECK(!check_twin_air_contact(contact,enemy,player,elf,elf_size,audio.voices,effects,partner,partner?2:1,0));
   CHECK(!check_twin_air_contact(contact,enemy,player,elf,elf_size,audio.voices,effects,partner,3,0));
   CHECK(!check_twin_air_contact(contact,enemy,player,elf,elf_size,audio.voices,effects,partner,5,0));
   if(!partner)CHECK(!check_twin_air_contact(contact,enemy,player,elf,elf_size,audio.voices,effects,0,5,1));
  }
  if((word(p+0x2f4)&0xffffu)!=0x901)break;
  const int ground=p[0x2f6]==3;
  const unsigned row=ground?0x5d8:0x5d0;
  CHECK(gh_actor_motion_bound_em00_air_recovery(m)&&m->flags==2*mirror&&
   m->motion.offset==word(r.bytes+row)&&m->sequence_offset==word(r.bytes+row+4)&&
   m->original_call.release_previous&&m->blend_frames==(ground?0u:3u));
  if(p[0x2f6]==2){
   floor++;
   if(contact&&!partner)CHECK(!check_twin_air_contact(contact,enemy,player,elf,elf_size,audio.voices,effects,0,5,2));
  }
  if(move.reaction_resource_offset==0x5d8){
   CHECK(floor==1&&ground&&move.death_effect_create.complete&&move.death_effect_create.request.index==2);
   landed++;
  }
 }
 CHECK(floor==1&&landed==1&&audio.issued==6&&!word(p+0x2f4)&&(word(p+0x548)>>16)==word(saved+0x17ac));
 CHECK(!gh_se_voice_abort_attached_owner(audio.voices,&audio)&&!m->b.model->sound_borrowers);
 gh_se_voice_destroy(audio.voices);gh_audio_output_destroy(output);gh_audio_registry_destroy(registry);
 printf("PASS R103 boss air 5D0/5D8 mirror%u, six muted PCM submissions, resource retry and %u Move ticks\n",mirror,tick+1);
 memcpy(enemy->tail.spring_records.pointer,springs,sizeof(springs));
 init->active_camera=active;init->camera=identity;init->random=initial;
 memcpy(e->b.save.bytes+0x1c,&score,4);*m=original;memcpy(p,saved,e->object.view.size);free(saved);
 return 0;
}
