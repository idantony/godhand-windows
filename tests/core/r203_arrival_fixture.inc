#include "se_voice.h"
#include "audio_events.h"
#include "linked_voice_test.inc"
#include "em08_em60_melee_fixture.inc"
static void verify_r203_em08_15(gh_enemy_actor*,const gh_enemy_actor_bindings*,const gh_bundle*,
 gh_scene_nearcheck*,gh_scene_at_manager*,const gh_object_opacity_environment*,gh_title_player_view*,const void*,size_t);

#include "r203_em08_windup_fixture.inc"
#include "r203_shield_grab_fixture.inc"
#include "r203_pair_death_fixture.inc"
typedef struct{gh_game_mt*mt;unsigned calls;} r203_arrival_voice_random;
static gh_voice_status r203_arrival_voice_draw(void*opaque,uint32_t*raw,uint32_t*pc)
{r203_arrival_voice_random*r=opaque;++r->calls;*pc=0;return gh_game_mt_next_0030f348(r->mt,raw)?GH_VOICE_ARGUMENT:GH_VOICE_OK;}
typedef struct{gh_enemy_se_banks*banks;unsigned calls,core_calls;gh_se_voice_engine*voices;linked_voice_environment env;r203_arrival_voice_random random;} r203_arrival_no_bank;
/* The actual NoSE room suppresses dynamic-bank preloading. Its bank1
 * no-match is faithful; CORE8E still decodes and queues native PCM muted. */
static gh_actor_motion_status r203_arrival_no_bank_sound(void*context,const gh_motion_sound_request*q,uint32_t*handle,uint32_t*pc)
{
 r203_arrival_no_bank*probe=context;C(q&&q->model&&q->actor&&q->actor->bytes==q->model->root.bytes&&gh_enemy_entry_model_has_registered_resource(q->model));
 const uint32_t dependency=word(q->actor->bytes+0x564);C(dependency==0x208||dependency==0x21c);
 if(q->bank==0){
  C(q->program==0x8e);const gh_voice_status status=gh_se_voice_request_attached_sequence(probe->voices,probe,q,q->model,-1,0,q->program,0,0,linked_voice_probe,&probe->env,r203_arrival_voice_draw,&probe->random,handle,q);
  if(status)fprintf(stderr,"R203 CORE8E status%d pc%X\n",status,gh_se_voice_frontier(probe->voices));C(!status&&*handle);
  gh_se_voice_info info;C(!gh_se_voice_query(probe->voices,*handle,&info)&&info.pending&&info.attached_model==q->model&&info.frames&&info.rate);
  C(!gh_se_voice_update(probe->voices)&&!gh_se_voice_query(probe->voices,*handle,&info)&&!info.pending&&info.native_voice);
  ++probe->core_calls;C(!gh_se_voice_abort_attached_owner(probe->voices,probe));*pc=0;return GH_ACTOR_MOTION_OK;
 }
 int32_t bank;C(q->bank==1&&!gh_enemy_se_resolve_002cb418(probe->banks,(int32_t)dependency,&bank)&&bank==-1);
 ++probe->calls;*handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
}
static void verify_r203_arrivals(gh_disc*disc,gh_enemy_ems*owner,const gh_enemy_actor_bindings*b,const gh_bundle*room,const void*elf,size_t elf_size)
{
 gh_game_init_state*init=b->entry.init;gh_room_pools*pools=b->entry.pools;gh_boot_work*work=b->entry.work;uint32_t pc=0;
 gh_game_title_player player={0};int present;C(!gh_game_player_construct_00312f00(&player,pools,work,&present)&&present);
 const int16_t player_hp=100;memcpy(player.view.bytes+0x54a,&player_hp,2);const float xyz[]={20,0,-20};memcpy(player.view.alias_f0,xyz,12);memcpy(player.view.bytes+0x630,xyz,12);
 gh_scene_nearcheck nav={0};gh_bundle_entry pfd;gh_scene_at_manager areas={0};C(!gh_bundle_find(room,"PFD",0,&pfd)&&!gh_scene_nearcheck_bind_0031c1d0(&nav,&pfd)&&!gh_scene_at_initialize_units_002c0f90(&areas,room,b->entry.room_heap,0x203,1));
 gh_game_pl_camera camera={0};gh_game_camera*prior=init->active_camera;C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=camera.identity;
 memcpy(camera.fields+0x200,xyz,12);memcpy(camera.fields+0x210,xyz,12);gh_object_opacity_environment opacity={init,&camera,&player.view,1};
 gh_enemy_ems_live live[2];unsigned seen[2]={0},arrived[2]={0};
 for(unsigned i=0;i<2;i++){gh_game_title_player*a=NULL;uint32_t h;C(!gh_enemy_manager_get_00290868(init,(uint8_t)(i+1),&a)&&a&&!gh_enemy_ems_handle_for_actor(owner,a,&h)&&h&&!gh_enemy_ems_live_at(owner,h,live+i)&&live[i].enemy202&&word(a->view.bytes+0x2f4)==0x01007400);}
 gh_cloth_templates templates={0};gh_cloth_runtime_globals globals={0};gh_player_shared_vector pivot={0};
 C(!gh_cloth_templates_from_elf(&templates,elf,elf_size)&&!gh_cloth_templates_initialize_00100fb8(&templates,1,0xffff)&&!gh_cloth_runtime_from_elf(&globals,elf,elf_size)&&!gh_cloth_runtime_initialize_00107de0(&globals,1,0xffff)&&!gh_player_shared_vector_from_elf(&pivot,elf,elf_size));
 gh_audio_registry*audio;gh_sound_control control={0};gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);C(!gh_audio_registry_create(&audio)&&!gh_audio_startup_load(audio,disc)&&!gh_sound_control_from_startup(&control,disc,audio));
 gh_enemy_se_bindings se_bindings={.control=&control,.registry=audio,.disc=disc,.dvd=&dvd,.default_heap=b->entry.room_heap,.room_heap=b->entry.room_heap};gh_enemy_se_banks*banks;C(!gh_enemy_se_banks_from_startup(&se_bindings,&banks));gh_audio_output*output;int32_t native;gh_se_mix mix;gh_se_voice_engine*voices;C(!gh_audio_output_create(&output,&native)&&!gh_audio_output_set_gain(output,0)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(audio,output,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));r203_arrival_no_bank sounds={.banks=banks,.voices=voices,.random={&init->random,0}};gh_frame_random sequence_random={.policy=GH_FRAME_CHOP_REFERENCE,.auxiliary_word=99};
 gh_motion_sound_consumer old_sound[2];void*old_context[2];gh_frame_random*old_random[2];for(unsigned i=0;i<2;i++){gh_actor_motion*m=&live[i].enemy202->motion.motion;old_sound[i]=m->b.sound;old_context[i]=m->b.sound_context;old_random[i]=m->b.sequence_random;m->b.sound=r203_arrival_no_bank_sound;m->b.sound_context=&sounds;m->b.sequence_random=&sequence_random;}
 const gh_cloth_step_bindings cloth={.templates=&templates,.globals=&globals,.random=&init->random,.actors=b->actors,.matrix_policy=GH_STATIC_BINARY32_REFERENCE,.random_policy=GH_FRAME_CHOP_REFERENCE};
 C(!live[0].enemy202->tail.springs_ready&&live[1].enemy202->tail.springs_ready&&live[1].enemy202->tail.spring_records.pointer&&live[1].enemy202->tail.spring_profile.count==10&&live[1].enemy202->tail.spring_profile.original_scratch==0x61aac0&&word(live[1].actor->view.bytes+0x17e0)==10&&word(live[1].actor->view.bytes+0x1818)==5);
 uint8_t initial_springs[0x1b80];memcpy(initial_springs,live[1].enemy202->tail.spring_records.pointer,sizeof(initial_springs));
 gh_game_mt before=init->random;
 for(unsigned frame=0;frame<240;frame++)for(unsigned i=0;i<2;i++){
  uint8_t*p=live[i].actor->view.bytes;
  if(p[0x2f5]==0x74)seen[i]|=1u<<p[0x2f6];else{C(p[0x2f5]==0x78);arrived[i]++;}
  gh_enemy202_move move={0};C(!gh_enemy202_move_bind_navigation(&move,&nav)&&!gh_enemy202_move_bind_scene_jump(&move,&areas,room)&&!gh_enemy202_move_bind_opacity(&move,&opacity));
  if(i==1&&frame==0){
   C(gh_enemy202_move_00208be0(&move,live[i].enemy202,&player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2714e8&&!memcmp(&before,&init->random,sizeof(before)));
   const uint32_t sample=word(p+0x440);const uint8_t phase=p[0x2f6];
   C(gh_enemy202_move_00208be0(&move,live[i].enemy202,&player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2714e8&&word(p+0x440)==sample&&p[0x2f6]==phase&&!memcmp(&before,&init->random,sizeof(before)));
  }
  if(i==1)C(!gh_enemy204_move_bind_springs(&move,&cloth,&pivot));
  const unsigned voice_draws=sounds.random.calls;gh_actor_motion_status e=gh_enemy202_move_00208be0(&move,live[i].enemy202,&player.view,elf,elf_size);
  for(unsigned draw=voice_draws;draw<sounds.random.calls+(i==1);draw++){uint32_t raw;C(!gh_game_mt_next_0030f348(&before,&raw));}
  if(e||!move.original_returned||memcmp(&before,&init->random,sizeof(before)))fprintf(stderr,"R203 arrive stamp%u frame%u status%d pc%x state%x sample%x stage%u sub%u\n",i+1,frame,e,move.frontier,word(p+0x2f4),word(p+0x440),move.stage,move.substate67_stage);
  C(!e&&move.original_returned&&!memcmp(&before,&init->random,sizeof(before)));
  const gh_actor_motion*m=&live[i].enemy202->motion.motion;
  if(p[0x2f5]==0x74&&(p[0x2f6]==3||p[0x2f6]==5))C(!m->sequence_valid&&m->original_call.complete&&m->original_call.candidate_offset==SIZE_MAX&&m->original_call.blend_frames==3);
 }
 C(memcmp(initial_springs,live[1].enemy202->tail.spring_records.pointer,sizeof(initial_springs)));
 for(unsigned i=0;i<2;i++)C(seen[i]==0x3f&&arrived[i]>100&&word(live[i].actor->view.bytes+0x2f4)==0x00017800);
 /* Real script StartAction releases only the first waiter. Original60-tick
  * delay then reaches 7500. A foreign wait clip must not start the jump. */
 C(!gh_enemy_ems_start_stamp_action_00295ce8(owner,init,1,&pc));
 for(unsigned frame=0;frame<100&&live[0].actor->view.bytes[0x2f5]==0x78;frame++){
  gh_enemy202_move move={0};C(!gh_enemy202_move_bind_navigation(&move,&nav)&&!gh_enemy202_move_bind_scene_jump(&move,&areas,room)&&!gh_enemy202_move_bind_opacity(&move,&opacity));
  const unsigned voice_draws=sounds.random.calls;C(!gh_enemy202_move_00208be0(&move,live[0].enemy202,&player.view,elf,elf_size)&&move.original_returned);for(unsigned draw=voice_draws;draw<sounds.random.calls;draw++){uint32_t raw;C(!gh_game_mt_next_0030f348(&before,&raw));}C(!memcmp(&before,&init->random,sizeof(before)));
 }
 C(word(live[0].actor->view.bytes+0x2f4)==0x7500&&word(live[1].actor->view.bytes+0x2f4)==0x17800);
 gh_enemy202_move pending={0};C(!gh_enemy202_move_bind_navigation(&pending,&nav)&&!gh_enemy202_move_bind_scene_jump(&pending,&areas,room)&&!gh_enemy202_move_bind_opacity(&pending,&opacity));
 gh_actor_motion *jump=&live[0].enemy202->motion.motion;
 const size_t wait_candidate=jump->original_call.candidate_offset;
 jump->original_call.candidate_offset+=4;
 C(gh_enemy202_move_00208be0(&pending,live[0].enemy202,&player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&pending.frontier==0x240548);
 uint8_t*snapshot=malloc(live[0].actor->view.size);C(snapshot);memcpy(snapshot,live[0].actor->view.bytes,live[0].actor->view.size);
 C(gh_enemy202_move_00208be0(&pending,live[0].enemy202,&player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&pending.frontier==0x240548&&!memcmp(snapshot,live[0].actor->view.bytes,live[0].actor->view.size)&&!memcmp(&before,&init->random,sizeof(before)));free(snapshot);
 jump->original_call.candidate_offset=wait_candidate;
 for(unsigned frame=0;frame<25;frame++){
  if(frame){
   pending=(gh_enemy202_move){0};
   C(!gh_enemy202_move_bind_navigation(&pending,&nav)&&!gh_enemy202_move_bind_scene_jump(&pending,&areas,room)&&
     !gh_enemy202_move_bind_opacity(&pending,&opacity));
  }
  const gh_actor_motion_status e=gh_enemy202_move_00208be0(&pending,live[0].enemy202,&player.view,elf,elf_size);
  if(e)fprintf(stderr,"R203 jump %u pc%X stage%u sub%u\n",frame,pending.frontier,pending.stage,pending.substate67_stage);
  C(!e&&pending.original_returned&&word(live[0].actor->view.bytes+0x2f4)==0x17500&&
     jump->original_call.motion_offset==word(jump->b.resource+0x15bc)&&
     jump->original_call.candidate_offset==word(jump->b.resource+0x15c0)&&
     jump->original_call.blend_frames==3&&jump->original_call.release_previous&&
     !memcmp(&before,&init->random,sizeof(before)));
 }
 fprintf(stderr, "R203 sound bank1NoMatch%u CORE8EnativePCM%u mainMT%u\n", sounds.calls, sounds.core_calls,
         sounds.random.calls);
 C(sounds.calls == 3 && sounds.core_calls == 3 && !sounds.random.calls);
 check_em08_em60_melee(live[0].enemy202, &player.view, elf, elf_size);
 verify_r203_em08_15(live[0].enemy202,b,room,&nav,&areas,&opacity,&player.view,elf,elf_size);
 verify_r203_pair_death(live, &player.view);
 verify_r203_partner_windup(live, b, room, &nav, &areas, &opacity, &player.view, elf, elf_size);
 verify_r203_shield_grab_prefix(live, b, room, &nav, &areas, &opacity, &player.view, elf, elf_size, &cloth,
                                &pivot);
 for (unsigned i = 0; i < 2; i++) {
   gh_actor_motion *m = &live[i].enemy202->motion.motion;
   m->b.sound = old_sound[i];
   m->b.sound_context = old_context[i];
   m->b.sequence_random = old_random[i];
 }
 C(!gh_enemy_se_banks_destroy(banks));
 gh_se_voice_destroy(voices);
 gh_audio_output_destroy(output);
 gh_audio_registry_destroy(audio);
 init->active_camera=prior;C(!gh_scene_at_quit_002c1270(&areas,&pc));gh_scene_nearcheck_release(&nav);C(!gh_game_title_player_release(&player));
 puts("PASS R203 true2EM06 app12/ownC1-to-NULLSEQ/parabola/landing/peerwait/StartAction60/wait ownership/25 jump frames/MTstable");
}
