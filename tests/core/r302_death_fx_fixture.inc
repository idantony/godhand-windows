/* Reuse the actual recording transport/startup banks, never a successful
 * empty sound/effect callback. Only local bank absence takes original0. */
static unsigned r302_fx_locals,r302_fx_cores,r302_fx_duplicates,r302_fx_fallback;
#include "r302_death_currency_fixture.inc"
static void r302_fx_observe(gh_game_effects *effects,unsigned emitter_seen[256],unsigned esp_seen[1024],unsigned *roots,unsigned *dust,unsigned *denials)
{
 for(unsigned i=0;i<256;i++){gh_effect_emitter_view v;if(gh_effect_create_emitter_at(effects,i,&v)||!v.payload||word(v.payload+0x18c)!=0x20058)continue;
  C(gh_effect_stamp19_death_part_is_bound(&v));if(emitter_seen[i]==v.serial)continue;emitter_seen[i]=v.serial;(*roots)++;
  gh_effect_emitter_view wrong=v;gh_title_player_view copied=*v.actor;wrong.actor=&copied;C(!gh_effect_stamp19_death_part_is_bound(&wrong));(*denials)++;
  uint8_t *payload=(uint8_t*)v.payload;const uint32_t mode=word(payload+0x110);put(payload+0x110,0);C(!gh_effect_stamp19_death_part_is_bound(&v));put(payload+0x110,mode);(*denials)++;
  payload[0x18c]^=1;C(!gh_effect_stamp19_death_part_is_bound(&v));payload[0x18c]^=1;(*denials)++;
  gh_enemy_entry *entry=(gh_enemy_entry*)v.model->enemy_entry;entry->resource.source.generation++;C(!gh_effect_stamp19_death_part_is_bound(&v));entry->resource.source.generation--;(*denials)++;
 }
 for(unsigned i=0;i<1024;i++){gh_effect_esp_view v;if(gh_effect_create_esp_at(effects,i,&v)||v.type!=0x1a||word(v.payload+0x23a)!=0x20058)continue;
  if(esp_seen[i]!=v.serial){esp_seen[i]=v.serial;(*dust)++;}
 }
}

static gh_voice_status r302_fx_probe(void *opaque,const float position[4],int update,gh_se_attached_environment *env,uint32_t *pc)
{
 const gh_voice_status status=em52_probe(opaque,position,update,env,pc);float near_pos[4]={position[0],position[1]+0.5f,position[2],1};
 memcpy(env->listener_position_c0,near_pos,sizeof(near_pos));return status;
}

static gh_actor_motion_status r302_death_fx_sound(void *opaque,const gh_motion_sound_request *q,uint32_t *handle,uint32_t *pc)
{
 em52_voice_rig *r=opaque;*handle=0;*pc=0;
 fprintf(stderr,"R302 sound bank%u p%X state%X ledger%d bound%d pair%zX/%zX flags%X hp%X saved%u pow%u\n",q->bank,q->program,word(q->actor->bytes+0x2f4),gh_r302_death_ledger(q->model->motion_owner),gh_r302_bound_death(q->model->motion_owner),q->model->motion_owner->motion.offset,q->model->motion_owner->sequence_offset,word(q->actor->bytes+0x16d4),word(q->actor->bytes+0x548),word(q->actor->bytes+0x17ac),word(q->actor->bytes+0x17b4));
 C(q->model&&gh_r302_bound_death(q->model->motion_owner)&&q->actor&&q->actor->bytes==q->model->root.bytes);
 if(q->bank==1){int32_t bank=-2;C(q->program==8&&!q->sequence_owner&&!gh_enemy_se_resolve_002cb418(r->banks,0x252,&bank)&&bank==-1);r302_fx_locals++;return GH_ACTOR_MOTION_OK;}
 gh_sequence_sound_proof proof;C(!q->bank&&q->program==0xb4&&q->sequence_owner==q->model->motion_owner&&gh_actor_motion_sequence_sound_proof(q,&proof));
 gh_voice_status status=gh_se_voice_request_attached_sequence_resolved(r->voices,r,q,q->model,-1,0,0xb4,0,0,r302_fx_probe,r,em52_random,r,handle,q,r->banks);
 if(status){*pc=gh_se_voice_frontier(r->voices);return GH_ACTOR_MOTION_UNSUPPORTED;}
 r->handle=*handle;r302_fx_cores++;if(!*handle)r302_fx_duplicates++;return GH_ACTOR_MOTION_OK;
}
static gh_player_target_status r302_fx_resolve(void *context,uint32_t handle,gh_title_player_view *out,uint32_t *pc)
{
 const gh_enemy_actor *enemy=context;*pc=0;
 if(handle!=enemy->entry.handle||!gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model))return GH_PLAYER_TARGET_UNSUPPORTED;
 *out=enemy->entry.object.view;return GH_PLAYER_TARGET_OK;
}
static uint32_t r302_fx_clock(void *opaque){uint32_t *clock=opaque;return ++*clock;}
static void verify_r302_death_fx(gh_disc *disc,gh_enemy_actor *enemy,const gh_title_player_view *player,const uint8_t *elf,size_t elf_bytes,
 const gh_room_state *room,const gh_object_opacity_environment *opacity,const gh_cloth_step_bindings *cloth,gh_player_shared_vector *pivot,
 gh_effect_release_bindings *release,gh_enemy202_move *paused)
{
 em52_voice_rig rig={.tables=enemy->b.actors,.random=&enemy->entry.b.init->random};gh_dvd_jobs_init(&rig.dvd,disc);memset(&em52_pcm,0,sizeof(em52_pcm));
 C(!gh_audio_registry_create(&rig.registry)&&!gh_audio_startup_load(rig.registry,disc)&&!gh_sound_control_from_startup(&rig.control,disc,rig.registry));
 gh_se_mix mix;C(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(rig.registry,(gh_audio_output*)&em52_audio_identity,&mix,&rig.voices)&&!gh_se_voice_bind_pitch_reference(rig.voices,disc));
 const gh_enemy_se_bindings sb={.control=&rig.control,.registry=rig.registry,.disc=disc,.dvd=&rig.dvd,.default_heap=enemy->b.default_heap,.room_heap=enemy->entry.b.room_heap,.voices=rig.voices};
 C(!gh_enemy_se_banks_from_startup(&sb,&rig.banks));
 gh_display_state display={0};uint32_t pc=0;C(!gh_display_state_from_elf(&display,elf,elf_bytes)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));
 gh_game_pl_camera *camera=(gh_game_pl_camera*)opacity->camera;const gh_camera_projection_display screen={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};C(!gh_game_camera_project_00138740(camera,&screen,&pc));
 gh_effects_frame_globals globals={0};C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_bytes));gh_game_scene_aux profile={0};uint32_t clock=0;
 gh_effects_frame_bindings fx={.storage=*release,.work=enemy->entry.b.work,.init=enemy->entry.b.init,.current_player=player,.globals=&globals,.profile=&profile,.clock=r302_fx_clock,.clock_context=&clock,.atan_coeff=enemy->b.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=camera,.display=&display,.actors=enemy->b.actors};
 gh_effect_create_bindings impact={.storage=*release,.work=enemy->entry.b.work,.random=rig.random,.model=&enemy->entry.initialize.model.model,.atan_coeff=enemy->b.atan_coeff};
 gh_actor_motion *m=&enemy->motion.motion;uint8_t *raw=enemy->entry.object.view.bytes;m->b.sound=r302_death_fx_sound;m->b.sound_context=&rig;r302_fx_locals=r302_fx_cores=r302_fx_duplicates=0;
 const uint32_t old_pity=word(enemy->entry.b.init->enemies+0x534);if(r302_fx_fallback)put(enemy->entry.b.init->enemies+0x534,50);
 const gh_player_target_bindings targets={.pools=enemy->entry.b.pools,.actors=enemy->b.actors,.player=player,.resolve=r302_fx_resolve,.context=enemy,.elf=elf,.elf_bytes=elf_bytes,.init=enemy->entry.b.init};
 unsigned emitter_seen[256]={0},esp_seen[1024]={0},roots=0,dust=0,denials=0;gh_enemy202_move move=*paused;unsigned frames=0,retained=0;
 for(;frames<180;frames++){
  if(frames)move=(gh_enemy202_move){0};
  C(!gh_enemy202_move_bind_targets(&move,&targets)&&!gh_enemy202_move_bind_room_state(&move,room)&&!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy204_move_bind_springs(&move,cloth,pivot)&&!gh_enemy202_move_bind_impact(&move,&impact));
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes);
  if(status)fprintf(stderr,"R302 death full frame%u status%u pc%X state%X d%u sub%u sample%X row%X root%d count%u\n",frames,status,move.frontier,word(raw+0x2f4),move.death_phase,move.substate67_stage,word(raw+0x430),move.reaction_resource_offset,gh_r302_death_root(m->b.model,&enemy->entry.object.view),word(raw+0x3ac)>>16);
  if(rig.handle){gh_se_voice_info info={0};const gh_voice_status query=gh_se_voice_query(rig.voices,rig.handle,&info);fprintf(stderr,"R302 PCM deferred h%u q%u pending%u\n",rig.handle,query,info.pending);C(!query&&info.pending);
   const gh_voice_status voiced=gh_se_voice_update(rig.voices);if(voiced)fprintf(stderr,"R302 PCM update%u pc%X\n",voiced,gh_se_voice_frontier(rig.voices));C(!voiced&&em52_pcm.plays==r302_fx_cores);
   fprintf(stderr,"R302 death COREB4 truePCM %u frames%zu hash%016llX\n",r302_fx_cores,em52_pcm.frames,(unsigned long long)em52_pcm.hash);rig.handle=0;
  }
  if(r302_fx_fallback&&status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x30fa98){
   C(move.death_fade_phase==13&&move.death_drop_registered&&move.death_item&&move.death_drop.selected_kind==move.death_item&&
     word(raw+0x2f4)==0x50202u&&gh_enemy202_move_has_selected_fallback_drop(&move,enemy,move.death_item));
   const gh_actor_motion issued=*m;const uint64_t epoch=enemy->entry.resource.source.generation;const uint32_t saved=word(raw+0x17ac);const gh_game_mt stable=*rig.random;
   for(unsigned bad=0;bad<5;bad++){
    if(!bad)m->original_call.candidate_offset+=4;if(bad==1)m->original_call.release_previous=0;if(bad==2)enemy->entry.resource.source.generation++;
    if(bad==3)put(raw+0x17ac,0);if(bad==4)put(raw+0x2f4,0x60202);
    C(!gh_enemy202_move_has_selected_fallback_drop(&move,enemy,move.death_item)&&!memcmp(&stable,rig.random,sizeof(stable)));
    *m=issued;enemy->entry.resource.source.generation=epoch;put(raw+0x17ac,saved);put(raw+0x2f4,0x50202);
   }
   const uint64_t hash_before=hash(raw,enemy->entry.object.view.size);C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)==status&&move.frontier==0x30fa98&&
     hash_before==hash(raw,enemy->entry.object.view.size)&&!memcmp(&stable,rig.random,sizeof(stable)));
   fprintf(stderr,"PASS R302 original pity50 -> fallback%X/5producerRefusals/stable samecursor real factory boundary30FA98\n",move.death_item);retained=2;break;
  }
  C(!status&&move.original_returned);r302_fx_observe(release->effects,emitter_seen,esp_seen,&roots,&dust,&denials);gh_game_effects_frame step={0};gh_effect_status effect=gh_game_effects_frame_update_0030f228(&step,&fx);
  if(effect)fprintf(stderr,"R302 death FX frame%u status%u pc%X emitter%u esp%u\n",frames,effect,step.frontier,step.emitter_index,step.esp_index);C(!effect);r302_fx_observe(release->effects,emitter_seen,esp_seen,&roots,&dust,&denials);
  if(word(raw+0x2f4)==0x60202u){retained=1;break;}
 }
 fprintf(stderr,"R302 end retained%u locals%u coreRequests%u pcm%u state%X frame%u ledger%u bound%u\n",retained,r302_fx_locals,r302_fx_cores,em52_pcm.plays,word(raw+0x2f4),frames,gh_r302_death_ledger(m),gh_r302_bound_death(m));
 C(retained&&r302_fx_locals==1&&r302_fx_cores==(r302_death_choice?1u:2u)&&em52_pcm.plays==1&&r302_fx_duplicates==r302_fx_cores-em52_pcm.plays&&enemy->entry.published&&gh_r302_bound_death(m));
 C(roots==(r302_death_choice?1u:2u)&&dust==roots*7&&denials==roots*4);fprintf(stderr,"R302 FX authentic roots%u ESP1A%u ownerRefusals%u\n",roots,dust,denials);
 const unsigned used_frames=frames+1;const uint64_t tally=hash(room->active,room->size);for(unsigned i=0;i<90;i++){
  if(retained==2){gh_game_effects_frame step={0};C(!gh_game_effects_frame_update_0030f228(&step,&fx));continue;}
  move=(gh_enemy202_move){0};C(!gh_enemy202_move_bind_targets(&move,&targets)&&!gh_enemy202_move_bind_room_state(&move,room)&&!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy204_move_bind_springs(&move,cloth,pivot)&&!gh_enemy202_move_bind_impact(&move,&impact));
  C(!gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.original_returned&&word(raw+0x2f4)==0x60202u&&hash(room->active,room->size)==tally);
  gh_game_effects_frame step={0};C(!gh_game_effects_frame_update_0030f228(&step,&fx));
 }
 put(enemy->entry.b.init->enemies+0x534,old_pity);check_r302_currency(disc,enemy,room,opacity,elf,elf_bytes);
 C(!gh_se_voice_abort_attached_owner(rig.voices,&rig)&&!gh_enemy_se_banks_destroy(rig.banks));gh_se_voice_destroy(rig.voices);gh_audio_registry_destroy(rig.registry);m->b.sound=NULL;m->b.sound_context=NULL;
 fprintf(stderr,"PASS R302 death row%X %uactualMoves/COREB4requests%u PCM%u originalDuplicate0handles%u/root58:2/%s\n",paused->reaction_resource_offset,used_frames,r302_fx_cores,em52_pcm.plays,r302_fx_duplicates,retained==1?"retainedphase6+90Moves/roomTallyOnce":"real-fallback-factory-pause+90FXframes");
}
