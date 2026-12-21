/* Same authentic three-EMS component, immediately after original StartAction-to75. */
static float r202_jump_number(uint32_t bits){float value;memcpy(&value,&bits,4);return value;}
static gh_effects_frame_globals r202_jump_fx_globals;
static gh_game_scene_aux r202_jump_fx_profile;static uint32_t r202_jump_fx_clock;
static uint32_t r202_jump_clock(void *opaque){uint32_t *tick=opaque;return ++*tick;}
static void verify_r202_boss_jump(gh_enemy_actor *enemy,const gh_title_player_view *player,
 const gh_object_opacity_environment *opacity,const gh_cloth_step_bindings *cloth,
 gh_player_shared_vector *pivot,const gh_player_target_bindings *targets,
 const gh_enemy_actor_bindings *b,const void *elf,size_t elf_size)
{
 gh_actor_motion *motion=&enemy->motion.motion;uint8_t *raw=enemy->entry.object.view.bytes;
 C(word(raw+0x2f4)==0x7500&&r202_audio.requests==4&&r202_audio.prepared==4);
 gh_effect_create_bindings impact=*b->spawn_effect;impact.model=&enemy->entry.initialize.model.model;
 r202_jump_fx_globals=(gh_effects_frame_globals){0};r202_jump_fx_profile=(gh_game_scene_aux){0};r202_jump_fx_clock=0;
 C(!gh_effects_frame_globals_from_elf(&r202_jump_fx_globals,elf,elf_size));
 const gh_effects_frame_bindings fx={.storage=impact.storage,.work=b->entry.work,.init=b->entry.init,
  .globals=&r202_jump_fx_globals,.profile=&r202_jump_fx_profile,.clock=r202_jump_clock,.clock_context=&r202_jump_fx_clock,
  .atan_coeff=b->atan_coeff,.actors=b->actors,.current_player=player,.policy=GH_STATIC_BINARY32_REFERENCE};
 const uint8_t *resource=enemy->entry.resource.bytes;const size_t land_sequence=word(resource+0x1970);
 const uint8_t *land_record=resource+land_sequence+r202_opening_half(resource+land_sequence+0x14);
 C(!memcmp(land_record,(const uint8_t[]){255,255,255,255,1,0,0,0x58,2,0,1,0},12));
 unsigned phases=0,frames=0,landing_seen=0;uint32_t landing_tick=0;
 const size_t original_candidate=motion->original_call.candidate_offset;
 motion->original_call.candidate_offset+=4;
 gh_enemy202_move denied={0};C(!gh_enemy202_move_bind_opacity(&denied,opacity)&&
  !gh_enemy204_move_bind_springs(&denied,cloth,pivot)&&!gh_enemy202_move_bind_targets(&denied,targets)&&!gh_enemy202_move_bind_impact(&denied,&impact));
 C(gh_enemy202_move_00208be0(&denied,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&denied.frontier==0x240548);
 const gh_game_mt mt=b->entry.init->random;uint8_t *snapshot=malloc(enemy->entry.object.view.size);C(snapshot);
 memcpy(snapshot,raw,enemy->entry.object.view.size);
 for(unsigned retry=0;retry<2;++retry)C(gh_enemy202_move_00208be0(&denied,enemy,player,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
  denied.frontier==0x240548&&!memcmp(snapshot,raw,enemy->entry.object.view.size)&&!memcmp(&mt,&b->entry.init->random,sizeof(mt)));
 free(snapshot);motion->original_call.candidate_offset=original_candidate;
 for(;frames<300;++frames){
  gh_enemy202_move move=frames?(gh_enemy202_move){0}:denied;C(!gh_enemy202_move_bind_opacity(&move,opacity)&&
   !gh_enemy204_move_bind_springs(&move,cloth,pivot)&&!gh_enemy202_move_bind_targets(&move,targets)&&!gh_enemy202_move_bind_impact(&move,&impact));
  phases|=1u<<raw[0x2f6];const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
  if(status)fprintf(stderr,"R202 JUMP frame%u state%X phase%u status%u pc%X stage%u sub%u XYZ%g/%g/%g sample%X row%zX/%zX flags%X queued%u\n",frames,word(raw+0x2f4),raw[0x2f6],status,move.frontier,move.stage,move.substate67_stage,r202_jump_number(word(enemy->entry.object.view.alias_f0)),r202_jump_number(word(enemy->entry.object.view.alias_f0+4)),r202_jump_number(word(enemy->entry.object.view.alias_f0+8)),word(raw+0x430),motion->motion.offset,motion->sequence_offset,word(raw+0x3ac),r202_opening_half(raw+0x3ae));
  C(!status&&move.original_returned);r202_opening_pcm_flush();
  for(unsigned slot=0;slot<256;++slot){gh_effect_emitter_view emitter={0};if(gh_effect_create_emitter_at(b->entry.effects,slot,&emitter)||emitter.actor!=&enemy->entry.object.view||word(emitter.payload+0x18c)!=0x00020058u)continue;
   C(gh_effect_stamp19_death_part_is_bound(&emitter)&&emitter.model==motion->b.model&&emitter.part==motion->b.model->parts&&emitter.selector==emitter.actor);
   if(!landing_seen){landing_tick=frames;C(raw[0x2f6]==3&&word(raw+0x2f4)==0x37500&&motion->motion.offset==word(resource+0x196c)&&motion->sequence_offset==land_sequence&&motion->sequence_time==1);}
   ++landing_seen;
  }
  gh_game_effects_frame step={0};const gh_effect_status effect_status=gh_game_effects_frame_update_0030f228(&step,&fx);
  if(effect_status)fprintf(stderr,"R202 jump FX frame%u status%u pc%X emitter%u esp%u\n",frames,effect_status,step.frontier,step.emitter_index,step.esp_index);
  C(!effect_status);
  if(raw[0x2f5]!=0x75)break;
 }
 C(frames<300&&(phases&15)==15&&landing_seen&&r202_audio.requests==7&&r202_audio.prepared==7&&
  r202_jump_number(word(raw+0x16e4))>=150&&r202_jump_number(word(raw+0x16e4))<300);
 fprintf(stderr,"PASS R202 same-prefix jump phases%X frames%u landing58:2 frame1 atMove%u next%X timer%g actual sevenPCM\n",phases,frames,landing_tick,word(raw+0x2f4),r202_jump_number(word(raw+0x16e4)));
}
