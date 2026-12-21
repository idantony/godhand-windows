/* State1 component starts at the independently verified Take result.
 * Actual registered EMS/MD/HitArea/PL00 and real native idle C1 remain live;
 * the separate full replay covers 20A178 and impact 2A. */
static unsigned r202_live_seed;static int r202_live_enabled;
typedef struct{unsigned calls,prepared,allow;uint32_t handles[2];}r202_live_probe;
static r202_live_probe r202_live;
static gh_actor_motion_status r202_live_sound(void *opaque,const gh_motion_sound_request *q,uint32_t *handle,uint32_t *pc)
{
 r202_live_probe *probe=opaque;C(probe==&r202_live&&probe->calls<2&&q&&q->model&&
  gh_enemy_r202_reaction_sound_request(q->model,q));
 gh_motion_sound_request copied=*q;C(!gh_enemy_r202_reaction_sound_request(q->model,&copied));
 const gh_enemy202_move *move=q->model->enemy_entry->reaction_move;
 C(move&&q==&move->reaction_sound&&q->bank==1&&q->program==(probe->calls?0:0x23)&&
  move->state1_phase==(probe->calls?8u:29u));
 if(!probe->allow){*handle=0;*pc=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;}
 const gh_actor_motion_status status=gh_actor_attached_sound_motion(&r202_audio.adapter,q,handle,pc);
 if(status){fprintf(stderr,"R202 live sound%u program%X status%u pc%X\n",probe->calls,(unsigned)(uint16_t)q->program,status,*pc);return status;}
 C(*handle);probe->handles[probe->calls++]=*handle;return GH_ACTOR_MOTION_OK;
}
static void r202_live_flush(void)
{
 gh_voice_status status=gh_se_voice_update(r202_audio.voices);if(status)fprintf(stderr,"R202 live PCM status%u pc%X\n",status,gh_se_voice_frontier(r202_audio.voices));C(!status);
 for(;r202_live.prepared<r202_live.calls;++r202_live.prepared){gh_se_voice_info info={0};C(!gh_se_voice_query(r202_audio.voices,r202_live.handles[r202_live.prepared],&info)&&
   !info.pending&&info.native_voice&&info.native_voice<=r202_pcm_count&&info.frames&&info.rate);
  const r202_pcm_record *record=r202_pcm+info.native_voice-1;C(record->hash&&record->frames==info.frames);
  fprintf(stderr,"R202 live PCM seed%u cue%u selected%d:%X frames%u pitch%u hash%016llX\n",r202_live_seed,r202_live.prepared,info.bank,(unsigned)(uint16_t)info.program,info.frames,info.pitch_q12,(unsigned long long)record->hash);
 }
}
static void r202_live_close(void)
{
 C(r202_live.calls==2&&r202_live.prepared==2&&r202_pcm_count==2&&!gh_actor_attached_sound_abort(&r202_audio.adapter));
 for(unsigned i=0;i<r202_pcm_count;++i)C(!r202_pcm[i].live);
}
static void verify_r202_live_reaction(gh_enemy_actor *enemy,const gh_title_player_view *player,
 const gh_object_opacity_environment *opacity,const gh_cloth_step_bindings *cloth,
 gh_player_shared_vector *pivot,const gh_player_target_bindings *targets,
 const gh_enemy_actor_bindings *b,const void *elf,size_t elf_size)
{
 gh_actor_motion *motion=&enemy->motion.motion;uint8_t *raw=enemy->entry.object.view.bytes;uint32_t pc=0;
 const uint8_t *resource=enemy->entry.resource.bytes;put(raw+0x2f4,0);raw[0x17c3]=0;
 gh_actor_motion_call idle={0};C(!gh_actor_motion_call_open_parameters_002a8578(&idle,motion,&motion->b,
  word(resource+0x18f0),word(resource+0x18f4),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&idle));
 for(unsigned i=0;i<7;++i){int ended=0;C(!gh_actor_motion_step_00157c18(motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);}
 C(motion->sequence_time==6&&word(raw+0x3ac)==0);
 const unsigned hp=r202_opening_half(raw+0x54a);C(hp>3);put(raw+0x17ac,hp);put(raw+0x17b4,3);
 const uint16_t remaining=(uint16_t)(hp-3);memcpy(raw+0x54a,&remaining,2);put(raw+0x2f4,1);put(raw+0x17cc,0);
 put(raw+0x104,0);float target[3];memcpy(target,enemy->entry.object.view.alias_f0,12);target[2]+=3;
 memcpy(player->alias_f0,target,12);memcpy(player->bytes+0x630,target,12);
 /* Valid retained planner target for the ordinary idle branch of2705D8. */
 memcpy(raw+0x16a0,target,12);
 gh_title_player_view **source=&b->entry.init->hitarea_native->last_hit_actors[enemy->hitareas.units[0].index],*prior_source=*source;
 *source=(gh_title_player_view*)player;
 gh_game_mt_seed_0030f2b0(&b->entry.init->random,r202_live_seed);gh_game_mt after_selection=b->entry.init->random;uint32_t selected=0;
 C(!gh_game_mt_next_0030f348(&after_selection,&selected));const size_t expected_row=0x9b0+8*(selected%3u);
 r202_live=(r202_live_probe){0};gh_enemy202_move pending={0};
 C(!gh_enemy202_move_bind_opacity(&pending,opacity)&&!gh_enemy204_move_bind_springs(&pending,cloth,pivot)&&!gh_enemy202_move_bind_targets(&pending,targets)&&!gh_enemy202_move_bind_player_aux_698(&pending,NULL));
 gh_actor_motion_status status=gh_enemy202_move_00208be0(&pending,enemy,player,elf,elf_size);
 if(status!=GH_ACTOR_MOTION_UNSUPPORTED||pending.frontier!=0x2cba48)fprintf(stderr,"R202 live first seed%u status%u pc%X stage%u phase%u row%X\n",r202_live_seed,status,pending.frontier,pending.stage,pending.state1_phase,pending.reaction_resource_offset);
 C(status==GH_ACTOR_MOTION_UNSUPPORTED&&pending.frontier==0x2cba48&&pending.state1_phase==29&&
  pending.reaction_resource_offset==expected_row&&!memcmp(&after_selection,&b->entry.init->random,sizeof(after_selection))&&!enemy->entry.reaction_move);
 const gh_game_mt paused_mt=b->entry.init->random;uint8_t *snapshot=malloc(enemy->entry.object.view.size);C(snapshot);memcpy(snapshot,raw,enemy->entry.object.view.size);
 for(unsigned retry=0;retry<2;++retry)C(gh_enemy202_move_00208be0(&pending,enemy,player,elf,elf_size)==status&&pending.frontier==0x2cba48&&
  !memcmp(snapshot,raw,enemy->entry.object.view.size)&&!memcmp(&paused_mt,&b->entry.init->random,sizeof(paused_mt))&&!enemy->entry.reaction_move);
 free(snapshot);r202_live.allow=1;
 unsigned frames=0;
 for(;frames<120;++frames){
  gh_enemy202_move move=frames?(gh_enemy202_move){0}:pending;
  C(!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy204_move_bind_springs(&move,cloth,pivot)&&!gh_enemy202_move_bind_targets(&move,targets)&&(move.player_aux_698_known||!gh_enemy202_move_bind_player_aux_698(&move,NULL)));
  status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
  if(status)fprintf(stderr,"R202 live Move seed%u frame%u state%X phase%u status%u pc%X ctl%u sample%X row%X\n",r202_live_seed,frames,word(raw+0x2f4),raw[0x2f6],status,move.frontier,move.state1_phase,word(raw+0x430),move.reaction_resource_offset);
  C(!status&&move.original_returned&&!enemy->entry.reaction_move&&r202_opening_half(raw+0x54a)==hp-3);r202_live_flush();
  C(motion->motion.offset==word(resource+expected_row)&&motion->sequence_offset==word(resource+expected_row+4)&&
   motion->original_call.complete&&motion->original_call.release_previous&&motion->original_call.blend_frames==2&&!motion->original_call.start_frame_bits&&!motion->original_call.flags);
  if(r202_opening_half(raw+0x2f4)!=1)break;
 }
 C(frames<120&&!word(raw+0x2f4)&&r202_live.calls==2&&r202_live.prepared==2);
 *source=prior_source;
 r202_jump_fx_globals=(gh_effects_frame_globals){0};C(!gh_effects_frame_globals_from_elf(&r202_jump_fx_globals,elf,elf_size));r202_jump_fx_profile=(gh_game_scene_aux){0};r202_jump_fx_clock=0;
 fprintf(stderr,"PASS R202 live state1 seed%u row%zX %uMoves next%X unchangedHP%u real23/0PCM sameCursor-noRedraw\n",r202_live_seed,expected_row,frames+1,word(raw+0x2f4),hp-3);
}
