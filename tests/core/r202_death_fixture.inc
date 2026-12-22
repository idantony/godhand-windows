static uint32_t r202_death_clock(void*opaque){return ++*(uint32_t*)opaque;}
static gh_effects_frame_globals r202_death_fx_globals;
static gh_game_scene_aux r202_death_fx_profile;
static uint32_t r202_death_fx_clock;
static gh_effects_frame_bindings r202_death_fx_bindings;
static gh_game_effects_frame r202_death_fx_frame;
static gh_effect_status r202_death_continue_fx(const gh_effects_frame_bindings*unused)
{(void)unused;return gh_game_effects_frame_update_0030f228(&r202_death_fx_frame,&r202_death_fx_bindings);}
#include "game_hitarea_internal.h"
#include "game_hitarea_frame.h"
static gh_actor_model*r202_death_source;
static unsigned r202_death_start_hp=1,r202_death_choice,r202_death_epoch_checked;
static unsigned r202_death_requests;static uint32_t r202_death_handles[16];
static gh_actor_motion_status r202_death_pcm_sound(void*opaque,const gh_motion_sound_request*q,uint32_t*handle,uint32_t*pc)
{
 r202_opening_audio*audio=opaque;C(audio==&r202_audio&&q&&q->model&&q->actor&&r202_death_requests<16);
 if(q->bank==1&&(q->program==0x23||q->program==8)){
  C(gh_enemy_r202_reaction_sound_request(q->model,q));gh_motion_sound_request copy=*q;
  C(!gh_enemy_r202_reaction_sound_request(q->model,&copy));uint32_t rejected=0;
  const gh_game_mt mt=*audio->random;C(gh_actor_attached_sound_motion(&audio->adapter,&copy,&rejected,pc)&&!rejected&&!memcmp(&mt,audio->random,sizeof(mt)));
 }
 C(r202_death_requests<2?(q->bank==1&&q->program==(r202_death_requests?8:0x23)):(q->bank==0&&q->program==0xb4));
 gh_actor_motion_status status=gh_actor_attached_sound_motion(&audio->adapter,q,handle,pc);
 fprintf(stderr,"R202 death cue %d:%X status%u pc%X h%u phase%u\n",q->bank,(unsigned short)q->program,status,*pc,*handle,q->actor->bytes[0x2f6]);
 if(!status&&*handle)r202_death_handles[r202_death_requests++]=*handle;
 return status;
}
static void r202_death_pcm_flush(void)
{
 const gh_game_mt mt=*r202_audio.random;
 if(!r202_death_epoch_checked&&r202_death_requests>=2){
  const gh_actor_model*model=r202_death_source;gh_enemy_entry*entry=(gh_enemy_entry*)model->enemy_entry;
  const uint64_t generation=entry->resource.source.generation;const unsigned pcm_count=r202_pcm_count;
  entry->resource.source.generation++;
  for(unsigned retry=0;retry<2;retry++)C(gh_se_voice_update(r202_audio.voices)&&r202_pcm_count==pcm_count&&!memcmp(&mt,r202_audio.random,sizeof(mt)));
  entry->resource.source.generation=generation;r202_death_epoch_checked=1;
 }
 gh_voice_status status=gh_se_voice_update(r202_audio.voices);
 if(status)fprintf(stderr,"R202 death flush status%u pc%X\n",status,gh_se_voice_frontier(r202_audio.voices));C(!status&&!memcmp(&mt,r202_audio.random,sizeof(mt)));
}
#include "r202_fallback_drop_fixture.inc"
static void verify_r202_death(gh_enemy_actor*enemy,gh_game_title_player*player,const gh_bundle*room,const void*elf,size_t elf_size,
 const gh_object_opacity_environment*opacity,const gh_cloth_step_bindings*cloth,gh_player_shared_vector*pivot,const gh_player_target_bindings*targets)
{
 gh_actor_motion*m=&enemy->motion.motion;uint8_t*p=enemy->entry.object.view.bytes;gh_game_init_state*init=enemy->entry.b.init;uint32_t pc=0;
 r202_death_source=m->b.model;C(gh_actor_motion_r202_entry_owner(&m->b)&&r202_audio.registry&&enemy->entry.b.banks==r202_audio.banks);
 /* Reproduce the real qa10601 idle C1 and exact published PL00 packet;
  * original bind/step and20A178 generate the ledger and death state. */
 put(p+0x2f4,0);gh_actor_motion_call idle={0};
 C(!gh_actor_motion_call_open_parameters_002a8578(&idle,m,&m->b,word(m->b.resource+0x18f0),word(m->b.resource+0x18f4),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&idle));
 for(unsigned i=0;i<7;i++){int ended=0;C(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);}
 fprintf(stderr,"R202 idle sample%X flags%X\n",word(p+0x430),r202_opening_half(p+0x3ac));C(word(p+0x430)==0x40e00000u&&!r202_opening_half(p+0x3ac));put(p+0x2f4,0x10000);
 {const uint16_t hp=51;memcpy(player->view.bytes+0x54a,&hp,2);}{const uint16_t kind=0x100;memcpy(player->view.bytes+0x2fe,&kind,2);}put(player->view.bytes+0x2f4,0x10b00);put(player->view.bytes+0x5fc,0);
 put(p+0x548,(word(p+0x548)&65535u)|(r202_death_start_hp<<16));put(p+0x16c4,0);put(p+0x16d0,0x04200402);put(p+0x16d4,0x08001010);
 put(p+0x54c,0);put(p+0x770,0);put(p+0x1740,0);put(p+0x1734,0);put(p+0x17cc,0);
 p[0x17b9]=p[0x17ba]=p[0x17bc]=p[0x17bd]=2;p[0x17bb]=1;
 gh_hitarea_object*body=&enemy->hitareas.units[0];gh_title_player_view**from=&init->hitarea_native->last_hit_actors[body->index];
 *from=&player->view;put(body->bytes+0x40,0);put(body->bytes+0x44,0x70064);put(body->bytes+0x4c,3);put(body->bytes+0x60,3);
 const gh_game_mt before=init->random;gh_enemy202_hit_call hit={0};gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,1,&pc);
 fprintf(stderr,"R202 death Take e%u pc%X state%X hp%u saved%u power%u\n",status,pc,word(p+0x2f4),r202_opening_half(p+0x54a),word(p+0x17ac),word(p+0x17b4));
 C(!status&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==2&&!r202_opening_half(p+0x54a)&&word(p+0x17ac)==r202_death_start_hp&&word(p+0x17b4)==3&&!memcmp(&before,&init->random,sizeof(before)));
 gh_scene_at_manager areas={0};C(!gh_scene_at_initialize_units_002c0f90(&areas,room,enemy->b.entry.room_heap,0x202,1));
 m->b.sound=r202_death_pcm_sound;m->b.sound_context=&r202_audio;r202_death_requests=0;
 /* Post-impact is a separate parent-owned component. A real manager
  * contact-reset frame removes the consumed packet before this death Move. */
 C(!gh_enemy202_hit_stun_0028ed28(enemy,&pc));
 {gh_hitarea_frame reset={0};const gh_hitarea_frame_bindings bindings={.tables=enemy->b.actors,.boot_elf=elf,.boot_elf_size=elf_size,.current_player=&player->view};
  C(!gh_hitarea_frame_resume_bound_001fdfd8(init,enemy->b.entry.work,1,GH_STATIC_BINARY32_REFERENCE,&reset,&bindings,&pc));}
 gh_effect_create_bindings impact=*enemy->b.spawn_effect;impact.model=&enemy->entry.initialize.model.model;
 r202_death_fx_globals=(gh_effects_frame_globals){0};r202_death_fx_profile=(gh_game_scene_aux){0};r202_death_fx_clock=0;
 C(!gh_effects_frame_globals_from_elf(&r202_death_fx_globals,elf,elf_size));
 r202_death_fx_bindings=(gh_effects_frame_bindings){.storage=impact.storage,.work=enemy->b.entry.work,.init=init,.globals=&r202_death_fx_globals,
  .profile=&r202_death_fx_profile,.clock=r202_death_clock,.clock_context=&r202_death_fx_clock,.atan_coeff=enemy->b.atan_coeff,.actors=enemy->b.actors,.current_player=&player->view,.policy=GH_STATIC_BINARY32_REFERENCE};
 r202_death_fx_frame=(gh_game_effects_frame){0};gh_enemy202_move move={0};
 /* Original MT initial states choose both animation leaves and naturally
  * no item spawn. The reward factory is a separate component dependency. */
 const unsigned seed=r202_death_choice?5:2;uint32_t draw=0;gh_game_mt selected;
 gh_game_mt_seed_0030f2b0(&selected,seed);C(!gh_game_mt_next_0030f348(&selected,&draw)&&(draw&1u)==r202_death_choice);
 gh_game_mt_seed_0030f2b0(&init->random,seed);const size_t expected_row=r202_death_choice?0xacc:0xad4;r202_death_epoch_checked=0;
 C(!gh_enemy202_move_bind_impact(&move,&impact)&&!gh_enemy202_move_bind_room_state(&move,r202_death_room)&&!gh_enemy202_move_bind_scene_jump(&move,&areas,room)&&!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy204_move_bind_springs(&move,cloth,pivot)&&!gh_enemy202_move_bind_targets(&move,targets));
 for(unsigned frame=0;frame<160;frame++){
  if(frame)move=(gh_enemy202_move){0};
  C(!gh_enemy202_move_bind_impact(&move,&impact)&&!gh_enemy202_move_bind_room_state(&move,r202_death_room)&&!gh_enemy202_move_bind_scene_jump(&move,&areas,room)&&!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy204_move_bind_springs(&move,cloth,pivot)&&!gh_enemy202_move_bind_targets(&move,targets));
  status=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  if(status)fprintf(stderr,"R202 death frame%u status%u pc%X stage%u dphase%u state%X row%X\n",frame,status,move.frontier,move.stage,move.death_phase,word(p+0x2f4),move.reaction_resource_offset);

  if(status)break;C(move.original_returned&&!enemy->entry.reaction_move);
  C(m->motion.offset==word(m->b.resource+expected_row)&&m->sequence_offset==word(m->b.resource+expected_row+4));r202_death_pcm_flush();
  const uint32_t workflags=word((const uint8_t*)enemy->b.entry.work+0x5e4);put((uint8_t*)enemy->b.entry.work+0x5e4,workflags|0x20000000u);
  gh_effect_status fx_status=r202_death_continue_fx(&r202_death_fx_bindings);
  put((uint8_t*)enemy->b.entry.work+0x5e4,workflags);
  if(fx_status)fprintf(stderr,"R202 death FX frame%u e%u pc%X\n",frame,fx_status,r202_death_fx_frame.frontier);C(!fx_status);
  gh_hitarea_frame reset={0};const gh_hitarea_frame_bindings bindings={.tables=enemy->b.actors,.boot_elf=elf,.boot_elf_size=elf_size,.current_player=&player->view};
  C(!gh_hitarea_frame_resume_bound_001fdfd8(init,enemy->b.entry.work,1,GH_STATIC_BINARY32_REFERENCE,&reset,&bindings,&pc));
 }
 fprintf(stderr,"R202 death final state%X requests%u pcm%u sample%X flags%X\n",word(p+0x2f4),r202_death_requests,r202_pcm_count,word(p+0x430),word(p+0x16d4));
 C(word(p+0x2f4)==0x60202u&&r202_death_requests>=3);
 for(unsigned i=0;i<2;i++){gh_se_voice_info info={0};C(!gh_se_voice_query(r202_audio.voices,r202_death_handles[i],&info));
  fprintf(stderr,"R202 death voice%u bank%d program%X pending%u native%u frames%u\n",i,info.bank,(unsigned short)info.program,info.pending,info.native_voice,info.frames);
  if(i<2)C(info.bank==1&&!info.pending&&info.native_voice&&info.frames&&(i?info.program==8||info.program==9:info.program==0x23||info.program==0x24));}
 {gh_se_voice_info gone={0};const gh_voice_status state=gh_se_voice_query(r202_audio.voices,r202_death_handles[2],&gone);C(state==GH_VOICE_BOUNDS||(state==GH_VOICE_OK&&!gone.pending));}
 C(r202_pcm_count>=2&&r202_death_epoch_checked);
 C(!gh_scene_at_units_release(&areas));C(!gh_actor_attached_sound_abort(&r202_audio.adapter));
 r202_opening_voice_close=NULL;r202_opening_voice_flush=NULL;
 check_r202_fallback_drop(enemy,&player->view,elf,elf_size);
 printf("PASS R202 death hp%u row%zX realGive07/zeroTakeMT/160fullMoves/retained60202/twoPCM/producer+pendingEpochNegatives/real58:2\n",r202_death_start_hp,expected_row);
}
