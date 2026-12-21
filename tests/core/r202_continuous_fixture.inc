/* Continuous owned EM50 actions. No native cursor or SEQ queue writes. */
static unsigned r202_continuous_mode,r202_continuous_requests,r202_continuous_local4,r202_continuous_aa,r202_continuous_effect_frames;
static uint32_t r202_continuous_programs,r202_continuous_members,r202_continuous_handles[64];
static unsigned r202_continuous_accepted,r202_continuous_prepared,r202_continuous_suppressed;
static gh_effects_frame_globals r202_melee_fx_globals;
static void r202_continuous_prepare(gh_disc *disc,gh_enemy_actor_bindings *b,const gh_bundle *room,const void *elf,size_t elf_size)
{
 r202_next_disc=disc;r202_next_bundle=room;r202_next_audio(b,elf,elf_size);
 C(!gh_enemy_se_banks_destroy(r202_melee_banks));r202_melee_banks=NULL;
 const gh_enemy_se_bindings sb={.control=&r202_melee_control,.registry=r202_melee_registry,.disc=disc,.dvd=&r202_melee_dvd,.default_heap=b->entry.room_heap,.room_heap=b->entry.room_heap,.voices=r202_next_voices};
 C(!gh_enemy_se_banks_from_startup(&sb,&r202_melee_banks));b->entry.banks=r202_melee_banks;
 b->entry.resources.sound_check=gh_enemy_se_object_sound_check;b->entry.resources.sound_context=r202_melee_banks;b->entry.resources.threads=r202_next_threads;
 put((uint8_t*)b->entry.work+0x5e4,word((uint8_t*)b->entry.work+0x5e4)&~0x20000000u);
 static const int32_t dependencies[]={0x251,0x205,0x220};
 for(unsigned i=0;i<3;++i){int32_t key=0,bank=-1;int ready=0;
  C(!gh_enemy_se_normalize_002cb3a8(r202_melee_banks,dependencies[i],&key)&&!gh_enemy_se_request_002cb278(r202_melee_banks,b->entry.work,dependencies[i],&bank)&&bank>=1);
  for(unsigned n=0;!ready&&n<100;++n)C(!gh_dvd_pump(&r202_melee_dvd)&&!gh_enemy_se_banks_update_002cf440(r202_melee_banks)&&!gh_enemy_se_ready_002cb778(r202_melee_banks,bank,&ready));C(ready);
  int32_t resolved=-1;C(!gh_enemy_se_resolve_002cb418(r202_melee_banks,dependencies[i],&resolved)&&resolved==bank);
  if(!i)C(key==0x250);fprintf(stderr,"R202 continuous bank dep%X normalized%X loaded%d\n",(unsigned)dependencies[i],(unsigned)key,bank);
 }
 r202_next_bindings=*b;r202_continuous_requests=r202_continuous_local4=r202_continuous_aa=r202_continuous_effect_frames=0;r202_continuous_programs=r202_continuous_members=0;r202_continuous_accepted=r202_continuous_prepared=r202_continuous_suppressed=0;memset(r202_continuous_handles,0,sizeof(r202_continuous_handles));
}
static gh_actor_motion_status r202_continuous_sound(void *unused,const gh_motion_sound_request *q,uint32_t *handle,uint32_t *pc)
{
 (void)unused;gh_sequence_sound_proof proof={0};C(gh_actor_motion_sequence_sound_proof(q,&proof)&&gh_actor_motion_bound_r202_melee(q->sequence_owner,r202_melee_case==4?0x16:0x15));
 float listener[4];memcpy(listener,q->actor->alias_f0,16);listener[1]+=1;listener[2]+=.25f;memcpy(r202_melee_control.listener_position_c0,listener,16);
 const gh_game_mt before=r202_next_bindings.entry.init->random;const unsigned pcm_before=r202_pcm_count;gh_motion_sound_request copy=*q;uint32_t refused=0;
 C(gh_actor_attached_sound_motion(&r202_next_adapter,&copy,&refused,pc)&&!refused&&r202_pcm_count==pcm_before&&!memcmp(&before,&r202_next_bindings.entry.init->random,sizeof(before)));
 gh_actor_motion_status status=gh_actor_attached_sound_motion(&r202_next_adapter,q,handle,pc);
 if(status){fprintf(stderr,"R202 continuous sound bank%d program%X record%zu status%u pc%X\n",q->bank,(unsigned)(uint16_t)q->program,q->sequence_record_index,status,*pc);return status;}

 ++r202_continuous_requests;r202_continuous_local4+=proof.source_bank==1&&proof.source_program==4;r202_continuous_aa+=proof.source_bank==0&&proof.source_program==0xaa;
 if(!*handle){int found=0;C(!proof.source_bank&&proof.source_program==0xaa&&q->bank==1&&q->program==0x11&&r202_pcm_count==pcm_before&&!memcmp(&before,&r202_next_bindings.entry.init->random,sizeof(before)));
  for(unsigned i=0;i<r202_continuous_accepted;++i){gh_se_voice_info old={0};if(!gh_se_voice_query(r202_next_voices,r202_continuous_handles[i],&old)&&old.attached_model==q->model&&old.bank==1&&old.program==0x11&&old.native_voice&&r202_pcm[old.native_voice-1].live)found=1;}C(found);++r202_continuous_suppressed;
  fprintf(stderr,"R202 continuous original duplicate AA record%zu suppressed against live EM50:11\n",q->sequence_record_index);return GH_ACTOR_MOTION_OK;
 }
 gh_se_voice_info info={0};C(!gh_se_voice_query(r202_next_voices,*handle,&info)&&info.pending&&info.attached_model==q->model&&r202_continuous_accepted<64);
 r202_continuous_handles[r202_continuous_accepted++]=*handle;
 fprintf(stderr,"R202 continuous queued src%d:%X record%zu actual%d:%X\n",proof.source_bank,proof.source_program,q->sequence_record_index,info.bank,(unsigned)(uint16_t)info.program);return GH_ACTOR_MOTION_OK;
}
static void r202_continuous_flush(void)
{
 const gh_voice_status status=gh_se_voice_update(r202_next_voices);if(status)fprintf(stderr,"R202 continuous PCM update status%u pc%X\n",status,gh_se_voice_frontier(r202_next_voices));C(!status);
 for(;r202_continuous_prepared<r202_continuous_accepted;++r202_continuous_prepared){gh_se_voice_info info={0};C(!gh_se_voice_query(r202_next_voices,r202_continuous_handles[r202_continuous_prepared],&info)&&!info.pending&&info.native_voice&&info.native_voice<=r202_pcm_count);
  const r202_pcm_record *pcm=&r202_pcm[info.native_voice-1];C(pcm->frames==info.frames&&!pcm->loop_frames);if(info.program>=0&&info.program<32)r202_continuous_programs|=1u<<info.program;
  fprintf(stderr,"R202 continuous PCM actual%d:%X frames%u hash%016llX\n",info.bank,(unsigned)(uint16_t)info.program,info.frames,(unsigned long long)pcm->hash);
 }
 C(r202_pcm_count==r202_continuous_accepted);
}

static uint32_t r202_continuous_clock(void *context){return ++*(uint32_t*)context;}
static void verify_r202_continuous(gh_enemy_actor *enemy,const gh_title_player_view *player,
 const gh_object_opacity_environment *opacity,const gh_cloth_step_bindings *cloth,
 gh_player_shared_vector *pivot,const gh_player_target_bindings *targets,
 const gh_enemy_actor_bindings *b,const void *elf,size_t elf_size)
{
 const unsigned action=r202_melee_case==4?0x16:0x15;const size_t row=action==0x16?0x19bc:0x19d0;
 gh_actor_motion *motion=&enemy->motion.motion;uint8_t *raw=enemy->entry.object.view.bytes;const uint16_t hp=(uint16_t)r202_opening_half(raw+0x54a),player_hp=(uint16_t)r202_opening_half(player->bytes+0x54a);
 put(raw+0x2f4,action<<8);raw[0x17c3]=0;float xyz[3];memcpy(xyz,enemy->entry.object.view.alias_f0,12);xyz[2]+=3;memcpy(player->alias_f0,xyz,12);memcpy(player->bytes+0x630,xyz,12);memcpy(raw+0x16a0,xyz,12);put(raw+0x104,0);
 gh_game_mt_seed_0030f2b0(&b->entry.init->random,action==0x16?0:1);motion->b.sound=r202_continuous_sound;motion->b.sound_context=NULL;
 gh_effect_create_bindings impact=*b->spawn_effect;impact.model=motion->b.model;r202_next_release_storage=impact.storage;motion->b.effect=r202_melee_next_release;motion->b.context=&r202_next_release_storage;
 r202_melee_fx_globals=(gh_effects_frame_globals){0};gh_game_scene_aux profile={0};gh_display_state display={0};uint32_t clock=0,pc=0;
 C(!gh_effects_frame_globals_from_elf(&r202_melee_fx_globals,elf,elf_size)&&!gh_display_state_from_elf(&display,elf,elf_size)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));
 const gh_camera_projection_display screen={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
 C(!gh_game_camera_project_00138740((gh_game_pl_camera*)opacity->camera,&screen,&pc)&&!gh_effect_create_bind_trail_pools(impact.storage.effects,b->entry.pools));
 const gh_effects_frame_bindings update={.storage=impact.storage,.work=b->entry.work,.init=b->entry.init,.globals=&r202_melee_fx_globals,.profile=&profile,.clock=r202_continuous_clock,.clock_context=&clock,.atan_coeff=b->atan_coeff,.actors=b->actors,.current_player=player,.camera=(gh_game_pl_camera*)opacity->camera,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE};
 unsigned frames=0,active=0,first=0,second=0,emitter_seen=0,esp_seen=0;gh_enemy202_move move={0};
 for(;frames<240;++frames){move=(gh_enemy202_move){0};
  C(!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy204_move_bind_springs(&move,cloth,pivot)&&!gh_enemy202_move_bind_targets(&move,targets)&&!gh_enemy202_move_bind_player_aux_698(&move,NULL)&&!gh_enemy202_move_bind_impact(&move,&impact));
  const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);if(status)fprintf(stderr,"R202 continuous action%X frame%u status%u pc%X stage%u mode%X\n",action,frames+1,status,move.frontier,move.substate67_stage,word(raw+0x2f4));C(!status&&move.original_returned);
  C(r202_opening_half(raw+0x54a)==hp&&r202_opening_half(player->bytes+0x54a)==player_hp&&motion->motion.offset==word(enemy->entry.resource.bytes+row));
  if((word(raw+0x2f4)&0xffffu)==action<<8){
   if(action==0x15)C(word(raw+0x1874)==60&&word(raw+0x1878)==0x3e&&word(raw+0x1888)==60);
   else C(word(raw+0x1874)==30&&word(raw+0x1878)==0x3d&&word(raw+0x1888)==40&&word(raw+0x188c)==0x3e);
   C(gh_actor_motion_bound_r202_melee(motion,action)&&motion->original_call.release_previous&&motion->original_call.blend_frames==10&&!motion->original_call.flags&&!motion->original_call.start_frame_bits);
   const unsigned flags=r202_opening_half(raw+0x3ac);if(flags&3u){const gh_hitarea_object *give=&enemy->hitareas.units[4];const unsigned power=action==0x15?60u:flags&2u?40u:30u,kind=action==0x15?0x3eu:flags&2u?0x3eu:0x3du;
    C(word(give->bytes+0x4c)==power&&r202_opening_half(give->bytes+0x46)==kind&&word(give->bytes+0x40)==1&&r202_opening_half(give->bytes+0x44)==0x28);++active;first+=(flags&1u)!=0;second+=(flags&2u)!=0;}
  }
  gh_game_effects_frame frame={0};gh_effect_status fx=gh_game_effects_frame_update_0030f228(&frame,&update);if(fx)fprintf(stderr,"R202 continuous FX age%u status%u pc%X emitter%u esp%u\n",frames,fx,frame.frontier,frame.emitter_index,frame.esp_index);C(!fx);++r202_continuous_effect_frames;
  for(unsigned slot=0;slot<256;++slot){gh_effect_emitter_view v={0};if(gh_effect_create_emitter_at(impact.storage.effects,slot,&v)||(word(v.payload+0x18c)&0xffffu)!=0xa8u)continue;
   C(gh_effect_em03_emitter_is_bound(impact.storage.effects,&v)&&v.model==motion->b.model);++emitter_seen;r202_continuous_members|=1u<<(word(v.payload+0x18c)>>16);}
  for(unsigned slot=0;slot<1024;++slot){gh_effect_esp_view v={0};if(gh_effect_create_esp_at(impact.storage.effects,slot,&v)||(word(v.payload+0x23a)&0xffffu)!=0xa8u)continue;C(gh_effect_em03_esp_is_bound(impact.storage.effects,&v));++esp_seen;}
  r202_continuous_flush();
  if((word(raw+0x2f4)&0xffffu)!=(action<<8))break;
 }
 C(frames<240&&move.state71_exit&&emitter_seen&&esp_seen&&r202_continuous_effect_frames==frames+1&&r202_continuous_accepted+r202_continuous_suppressed==r202_continuous_requests);
 if(action==0x16)C(frames==93&&active==5&&first==4&&second==1&&r202_continuous_requests==16&&r202_pcm_count==16&&r202_continuous_local4==5&&!r202_continuous_aa&&!r202_continuous_suppressed&&r202_continuous_members==((1u<<1)|(1u<<8))&&word(raw+0x2f4)==0x800);
 else C(frames==37&&active==2&&first==1&&second==1&&r202_continuous_requests==9&&r202_pcm_count==9&&r202_continuous_local4==2&&r202_continuous_aa==3&&!r202_continuous_suppressed&&r202_continuous_members==((1u<<1)|(1u<<0x1a))&&!word(raw+0x2f4));
 fprintf(stderr,"PASS R202 continuous action%X frames%u AT%u first%u second%u local4%u AA%u PCM%u suppressed%u members%X next%X\n",action,frames+1,active,first,second,r202_continuous_local4,r202_continuous_aa,r202_pcm_count,r202_continuous_suppressed,r202_continuous_members,word(raw+0x2f4));
 /* Genuine producer stop and native drain; no flag/pool clearing. */
 unsigned released=0;C(!gh_game_effect_release_00306200(&impact.storage,&enemy->entry.object.view,0,2,&pc,&released));
 unsigned drain=0;const unsigned member=action==0x16?8u:0x1au;
 for(;drain<240;++drain){unsigned refs=0;
  for(unsigned slot=0;slot<256;++slot){gh_effect_emitter_view v={0};if(!gh_effect_create_emitter_at(impact.storage.effects,slot,&v)&&word(v.payload+0x18c)==(member<<16|0xa8u))++refs;}
  for(unsigned slot=0;slot<1024;++slot){gh_effect_esp_view v={0};if(!gh_effect_create_esp_at(impact.storage.effects,slot,&v)&&word(v.payload+0x23a)==(member<<16|0xa8u))++refs;}
  if(!refs)break;
  gh_game_effects_frame frame={0};C(!gh_game_effects_frame_update_0030f228(&frame,&update));}
 C(drain<240&&!gh_actor_attached_sound_abort(&r202_next_adapter));fprintf(stderr,"PASS R202 continuous actual stop-drain%u melee refs0 (initial A8:1 retained for manager)\n",drain);
}
