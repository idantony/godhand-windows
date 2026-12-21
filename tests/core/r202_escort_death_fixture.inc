#include "game_actor_motion_r202_escort_death.h"
#include "game_hitarea_internal.h"
#include "game_hitarea_frame.h"
static gh_enemy_ems *r202_ed_owner;static const gh_room_state *r202_ed_room;static unsigned r202_ed_choice,r202_ed_stamp,r202_ed_cues,r202_ed_core,r202_ed_interrupt;
static gh_enemy_manager_remove r202_ed_remove;
static gh_actor_motion_status r202_ed_sound(void *context,const gh_motion_sound_request *q,uint32_t *handle,uint32_t *pc)
{
 (void)context;C(q&&q->model&&q->model->enemy_entry&&q->actor&&gh_r202_escort_model(q->model,&q->model->enemy_entry->object.view)&&q->actor->bytes==q->model->root.bytes);
 if(q->bank==1){int32_t bank=-2;C(q->program==8&&!q->sequence_owner&&gh_enemy_r202_reaction_sound_request(q->model,q)&&!gh_enemy_se_resolve_002cb418(r202_melee_banks,0x205,&bank)&&bank==-1);++r202_ed_cues;*handle=0;*pc=0;return GH_ACTOR_MOTION_OK;}
 C(!q->bank&&(q->program==0xb4||q->program==0x82)&&q->sequence_owner==q->model->motion_owner);gh_sequence_sound_proof proof={0};C(gh_actor_motion_sequence_sound_proof(q,&proof));
 float listener[4];memcpy(listener,q->actor->alias_f0,16);listener[1]+=1;listener[2]+=.25f;memcpy(r202_melee_control.listener_position_c0,listener,16);
 gh_actor_motion_status status=gh_actor_attached_sound_motion(&r202_next_adapter,q,handle,pc);if(status)return status;
 const gh_voice_status update=gh_se_voice_update(r202_next_voices);if(update)fprintf(stderr,"ED CORE update e%u pc%X\n",update,gh_se_voice_frontier(r202_next_voices));C(!update);
 gh_se_voice_info info={0};gh_voice_status queried=gh_se_voice_query(r202_next_voices,*handle,&info);fprintf(stderr,"ED voice %X h%u query%u pend%u nat%u frames%u\n",(unsigned short)q->program,*handle,queried,info.pending,info.native_voice,info.frames);C(!queried&&!info.pending&&info.native_voice&&info.frames);if(q->program==0xb4)r202_ed_core++;return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status r202_ed_release(void *context,const gh_enemy_actor *enemy,uint32_t *pc)
{
 (void)context;int removed=0;gh_actor_motion_status status=gh_enemy_ems_remove_00290770(r202_ed_owner,&r202_ed_remove,enemy->entry.handle,r202_next_voices,&removed,pc);
 if(!status)C(removed&&!enemy->entry.published);return status;
}
#ifdef GH_TEST_R202_ESCORT_RETIRE
#include "r202_escort_retire_fixture.inc"
#endif
static void verify_r202_escort_death(gh_enemy_actor *leader,const gh_title_player_view *view,const gh_object_opacity_environment *opacity,
 const gh_cloth_step_bindings *cloth,gh_player_shared_vector *pivot,const gh_player_target_bindings *targets,const gh_enemy_actor_bindings *b,const void *elf,size_t elf_size)
{
 (void)leader;gh_game_init_state *init=b->entry.init;uint32_t pc=0;
 gh_title_player_view *pl=(gh_title_player_view*)view;put(pl->bytes+0x2f4,0x10b00);{const uint16_t kind=0x100;memcpy(pl->bytes+0x2fe,&kind,2);}put(pl->bytes+0x5fc,0);
 gh_display_state display={0};C(!gh_display_state_from_elf(&display,elf,elf_size)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));
 const gh_camera_projection_display screen={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};C(!gh_game_camera_project_00138740((gh_game_pl_camera*)opacity->camera,&screen,&pc));
 r202_melee_fx_globals=(gh_effects_frame_globals){0};C(!gh_effects_frame_globals_from_elf(&r202_melee_fx_globals,elf,elf_size));gh_game_scene_aux profile={0};uint32_t clock=0;
 const gh_effects_frame_bindings update={.storage=b->spawn_effect->storage,.work=b->entry.work,.init=init,.globals=&r202_melee_fx_globals,.profile=&profile,
  .clock=r202_melee_fx_clock,.clock_context=&clock,.atan_coeff=b->atan_coeff,.actors=b->actors,.current_player=pl,.camera=(gh_game_pl_camera*)opacity->camera,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE};
 for(unsigned stamp=r202_ed_stamp;stamp<=r202_ed_stamp;stamp++){
  /* Independent contact cases use fresh genuine providers; recording has no device EOS clock. */
  r202_next_audio(b,elf,elf_size);
  gh_game_title_player *actor=NULL;uint32_t handle=0;gh_enemy_ems_live live={0};C(!gh_enemy_manager_get_00290868(init,(uint8_t)stamp,&actor)&&actor&&!gh_enemy_ems_handle_for_actor(r202_ed_owner,actor,&handle)&&!gh_enemy_ems_live_at(r202_ed_owner,handle,&live)&&live.enemy202);
  gh_enemy_actor *enemy=live.enemy202;gh_actor_motion *m=&enemy->motion.motion;uint8_t *raw=actor->view.bytes;
  C(word(raw+0x548)==0x00940094&&enemy->entry.initialize.model.occurrence==2&&word(raw+0x564)==0x205);
  r202_next_release_storage=b->spawn_effect->storage;m->b.effect=r202_melee_next_release;m->b.context=&r202_next_release_storage;
  /* The two incoming hits interrupt different attacks at the same SEQ flag.
   * Both retain a real invocation until the death call takes ownership. */
  const unsigned attack=r202_ed_interrupt;
  const size_t incoming=attack?(stamp==1?0x15f8:0x15dc):0x17f8;
  const unsigned blend=attack&&stamp==1?3:10;
  m->b.sound=r202_ed_sound;m->b.sound_context=NULL;
  put(raw+0x2f4,attack?(stamp==1?0x2b00:0x1500):0x6b00);
  gh_actor_motion_call wait={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&wait,m,&m->b,word(m->b.resource+incoming),
    word(m->b.resource+incoming+4),0,blend,0,1)&&!gh_actor_motion_call_step_002a8578(&wait)&&wait.complete);
  raw[0x2f6]=1;
  for(unsigned tick=0;tick<(attack?12u:stamp==1?18u:17u);tick++){int ended=0;gh_actor_motion_status st=gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);if(!st)st=gh_actor_motion_sequence_002c7fd0(m,1,GH_STATIC_BINARY32_REFERENCE,&pc);if(st)fprintf(stderr,"ED source stamp%u tick%u e%u pc%X\n",stamp,tick,st,pc);C(!st&&!ended);if(attack&&r202_opening_half(raw+0x3ac)==0x800)break;}
  C(r202_opening_half(raw+0x3ac)==(attack?0x800u:0u)&&m->original_call.complete&&m->original_call.blend_frames==blend&&m->original_call.release_previous);
  put(raw+0x548,0x10094);put(raw+0x16d0,attack?0x04200002:0x04008000);put(raw+0x16d4,attack?0x08000400:0x08000000);put(raw+0x54c,0);put(raw+0x770,0);put(raw+0x1740,0);put(raw+0x1734,0);put(raw+0x17cc,0);
  raw[0x17b8]=2;raw[0x17b9]=2;raw[0x17ba]=0;raw[0x17bb]=1;raw[0x17bc]=0;raw[0x17bd]=1;
  gh_hitarea_object *body=&enemy->hitareas.units[0];init->hitarea_native->last_hit_actors[body->index]=pl;put(body->bytes+0x40,0);put(body->bytes+0x44,0x70064);put(body->bytes+0x4c,3);put(body->bytes+0x60,3);
  const gh_game_mt before=init->random;gh_enemy202_hit_call hit={0};gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,pl,1,&pc);
  if(status)fprintf(stderr,"ED Take stamp%u e%u pc%X state%X hp%u own%d selectors%u/%u/%u/%u/%u/%u seqstage%u pending%u step%u plkind%X flags%X/%X\n",stamp,status,pc,word(raw+0x2f4),r202_opening_half(raw+0x54a),gh_actor_motion_matches_enemy_call(&enemy->entry,m,2,1,0),raw[0x17b8],raw[0x17b9],raw[0x17ba],raw[0x17bb],raw[0x17bc],raw[0x17bd],m->sequence_stage,m->sequence_pending,m->step_stage,r202_opening_half(pl->bytes+0x2fe),word(raw+0x16d0),word(raw+0x16d4));
  C(!status&&hit.phase==5&&hit.reacted&&word(raw+0x2f4)==2&&!r202_opening_half(raw+0x54a)&&word(raw+0x17ac)==1&&word(raw+0x17b4)==3&&!memcmp(&before,&init->random,sizeof(before)));
  C(!gh_enemy202_hit_stun_0028ed28(enemy,&pc));gh_hitarea_frame reset={0};const gh_hitarea_frame_bindings hb={.tables=b->actors,.boot_elf=elf,.boot_elf_size=elf_size,.current_player=pl};C(!gh_hitarea_frame_resume_bound_001fdfd8(init,b->entry.work,1,GH_STATIC_BINARY32_REFERENCE,&reset,&hb,&pc));
  gh_effect_create_bindings impact=*b->spawn_effect;impact.model=m->b.model;
  const gh_actor_motion saved_motion=*m;uint8_t saved[0x1980];C(actor->view.size<=sizeof(saved));memcpy(saved,raw,actor->view.size);const gh_game_mt initial=init->random;
  for(unsigned bad=0;bad<8;bad++){
   if(!bad)m->original_call.candidate_offset+=4;if(bad==1)m->original_call.release_previous=0;if(bad==2)enemy->entry.resource.source.generation--;
   if(bad==3)put(raw+0x17ac,0);if(bad==4)put(raw+0x17b4,4);if(bad==5)raw[0x2f7]=1;if(bad==6)raw[0x17c3]=1;if(bad==7)enemy->entry.initialize.model.occurrence=1;
   const uint64_t epoch=enemy->entry.resource.source.generation;gh_enemy202_move denied={0};C(!gh_enemy202_move_bind_impact(&denied,&impact)&&!gh_enemy202_move_bind_opacity(&denied,opacity));
   C(gh_enemy202_move_00208be0(&denied,enemy,pl,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&denied.frontier==0x25e600&&!denied.death_phase&&!memcmp(&initial,&init->random,sizeof(initial)));
   if(bad==2)enemy->entry.resource.source.generation=epoch+1;enemy->entry.initialize.model.occurrence=2;*m=saved_motion;memcpy(raw,saved,actor->view.size);
  }
  unsigned seed=r202_ed_choice?5:2;gh_game_mt_seed_0030f2b0(&init->random,seed);gh_game_mt selected=init->random;uint32_t draw=0;C(!gh_game_mt_next_0030f348(&selected,&draw)&&!!(draw&1u)==r202_ed_choice);
  /* Only the long waiting clip has played CORE82 before Take. Check
   * the death cue against its own baseline in either case. */
  const unsigned before_death=r202_pcm_count;
  C(attack||before_death>=1);
  const size_t row=r202_ed_choice?0x1768:0x1760;gh_enemy202_move move={0};unsigned frames=0;r202_ed_cues=r202_ed_core=0;r202_ed_remove=(gh_enemy_manager_remove){0};
  m->b.sound=NULL;
  /* Reach the real pity-success branch after Give07/3 and death C1;
   * no synthetic EMS, copied resources or successful dummy item spawn. */
  if (r202_ed_force_drop)
    put(init->enemies + 0x534, 50);
  unsigned fallback_checked = 0;
  for(;frames<180;frames++){
   if(frames)move=(gh_enemy202_move){0};C(!gh_enemy202_move_bind_impact(&move,&impact)&&!gh_enemy202_move_bind_room_state(&move,r202_ed_room)&&!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy204_move_bind_springs(&move,cloth,pivot)&&!gh_enemy202_move_bind_targets(&move,targets)&&!gh_enemy202_move_bind_death_release(&move,r202_ed_release,NULL));
   status=gh_enemy202_move_00208be0(&move,enemy,pl,elf,elf_size);
   if(status&&move.frontier==0x2cba48&&!frames){
    C(move.death_phase==4&&move.reaction_resource_offset==row&&m->original_call.complete&&m->original_call.blend_frames==5&&!memcmp(&selected,&init->random,sizeof(selected)));
    uint8_t paused[0x1980];memcpy(paused,raw,actor->view.size);C(gh_enemy202_move_00208be0(&move,enemy,pl,elf,elf_size)==status&&!memcmp(paused,raw,actor->view.size)&&!memcmp(&selected,&init->random,sizeof(selected)));
    m->b.sound=r202_ed_sound;m->b.sound_context=NULL;status=gh_enemy202_move_00208be0(&move,enemy,pl,elf,elf_size);
   }
   if (r202_ed_force_drop && status && move.frontier == 0x30fa98) {
     C(move.death_fade_phase == 13 && move.death_drop_registered && move.death_item &&
       move.death_drop.selected_kind == move.death_item &&
       gh_enemy202_move_has_selected_fallback_drop(&move, enemy, move.death_item));
     const gh_game_mt drawn = init->random;
     const uint16_t item = move.death_item;
     uint8_t frozen[0x1980];
     memcpy(frozen, raw, actor->view.size);
     C(gh_enemy202_move_00208be0(&move, enemy, pl, elf, elf_size) == status && move.frontier == 0x30fa98 &&
       item == move.death_item && !memcmp(&drawn, &init->random, sizeof(drawn)) &&
       !memcmp(frozen, raw, actor->view.size));
     const uint64_t epoch = enemy->entry.resource.source.generation;
     enemy->entry.resource.source.generation--;
     C(!gh_enemy202_move_has_selected_fallback_drop(&move, enemy, item));
     C(gh_enemy202_move_00208be0(&move, enemy, pl, elf, elf_size) == GH_ACTOR_MOTION_UNSUPPORTED &&
       move.frontier == 0x30fa98 && !memcmp(&drawn, &init->random, sizeof(drawn)));
     enemy->entry.resource.source.generation = epoch;
     const uint32_t old_item = word(raw + 0x560);
     put(raw + 0x560, 0x3c4);
     C(!gh_enemy202_move_has_selected_fallback_drop(&move, enemy, item));
     put(raw + 0x560, old_item);
     C(gh_enemy202_move_has_selected_fallback_drop(&move, enemy, item));
     fprintf(
         stderr,
         "PASS R202 EM05 stamp%u death row%zX pity50/fallback%X stable factory pause/stale-resource+authored-item refusal\n",
         stamp, row, item);
     fallback_checked = 1;
     break;
   }
   if(status)fprintf(stderr,"ED Move stamp%u choice%u frame%u e%u pc%X state%X d%u row%X ledger%d bound%d C1%u mot%zX seq%zX raw531%u 62c%X 570%X 574%X flags%X/%X end%u bound%u/%u owner%u\n",stamp,r202_ed_choice,frames,status,move.frontier,word(raw+0x2f4),move.death_phase,move.reaction_resource_offset,gh_r202_escort_death_ledger(m),gh_r202_escort_bound_death(m),m->original_call.complete,m->motion.offset,m->sequence_offset,raw[0x531],r202_opening_half(raw+0x62c),r202_opening_half(raw+0x570),word(raw+0x574),word(raw+0x16d0),word(raw+0x16d4),raw[0x436],m->bound,m->complete,m->b.model->motion_owner==m);
   C(!status&&move.original_returned);gh_game_effects_frame fx={0};gh_effect_status effect=gh_game_effects_frame_update_0030f228(&fx,&update);if(effect)fprintf(stderr,"ED FX age%u e%u pc%X\n",frames,effect,fx.frontier);C(!effect);
   if(!enemy->entry.published)break;
  }
  if (r202_ed_force_drop) {
    C(fallback_checked && frames < 180 && r202_ed_cues == 1 && r202_ed_core == 1 && enemy->entry.published);
    r202_melee_next_audio_close();
    continue;
  }
  C(frames<180&&r202_ed_cues==1&&r202_ed_core==1&&r202_ed_remove.stage==2&&word(raw+0x2f4)==0x40202u&&r202_pcm_count==before_death+1);
  fprintf(stderr,"PASS R202205 stamp%u row%zX trueGive7/3 HP1->0,8deny,soundpause/1MT/full%uMoves/COREB4PCM/root58:2/ordinaryfade/290770\n",stamp,row,frames+1);
  #ifdef GH_TEST_R202_ESCORT_RETIRE
  verify_r202_escort_retire(enemy,b,elf,elf_size,&update);
  #endif
  r202_melee_next_audio_close();
 }
}
