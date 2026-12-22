#include "game_actor_sequence.h"
#include "enemy_se_banks.h"
#include "sound_control.h"
#include "r400_wait_give07_fixture.inc"
#include "r400_ambient_registry_fixture.inc"
/* Original registered R400 EMS actors, real SE/PCM. Output is muted; CORE
 * footsteps also execute the original normalized request and real muted PCM. */
typedef struct {gh_audio_registry*audio;gh_audio_output*output;gh_se_voice_engine*voices;gh_enemy_se_banks*banks;
 gh_sound_control control;gh_dvd_jobs dvd;gh_enemy_actor*actor;unsigned draws,pcm,foot,local16,direct,attacks;int32_t bank;int fade_probe;} r400_wake_rig;
static gh_voice_status r400_wake_env(void*opaque,const float position[4],int update,gh_se_attached_environment*env,uint32_t*pc)
{
 r400_wake_rig*r=opaque;(void)update;*pc=0;
 *env = (gh_se_attached_environment){.output_mode = 1,
                                     .gain64_bits = r->fade_probe ? 0x3f666666 : 0x3f800000,
                                     .gain68_bits = r->fade_probe ? 0x3f666666 : 0x3f800000,
                                     .gain68_known = 1,
                                     .system_flags_5e4 = r->fade_probe ? 0x08000000u : 0,
                                     .se_level_q8 = 0x5a00,
                                     .scene_tables = r->actor->b.actors,
                                     .sound_flags_ac = &r->control.flags_ac,
                                     .sound_flags_b0 = &r->control.flags_b0,
                                     .listener_matrix_d0 = {0x3f800000, 0, 0, 0, 0, 0x3f800000, 0, 0, 0, 0,
                                                            0x3f800000, 0, 0, 0, 0, 0x3f800000}};
 float listener[4]={position[0],position[1]+0.5f,position[2],1};memcpy(env->listener_position_c0,listener,16);return GH_VOICE_OK;
}
static gh_voice_status r400_wake_draw(void*opaque,uint32_t*out,uint32_t*pc)
{r400_wake_rig*r=opaque;r->draws++;*pc=0;return gh_game_mt_next_0030f348(&r->actor->entry.b.init->random,out)?GH_VOICE_ARGUMENT:GH_VOICE_OK;}
static gh_actor_motion_status r400_wake_voice(void*opaque,const gh_motion_sound_request*request,uint32_t*handle,uint32_t*pc)
{
 r400_wake_rig*r=opaque;*pc=0;*handle=0;gh_sequence_sound_proof proof={0};
 const int direct=!request->sequence_owner;
 const int core=request->bank==0&&!direct;
 C(request->model==&r->actor->entry.initialize.model.model);
 if (core) {
   C(gh_actor_motion_sequence_sound_proof(request, &proof) && !proof.source_bank &&
     ((proof.source_program == 0xaa && gh_actor_sequence_core_footstep_base(&proof) == request->program) ||
      (proof.source_program == 0x8e && request->program == 0x8e &&
       word(r->actor->entry.object.view.bytes + 0x2f4) == 0x1014b00)));
   if (proof.source_program == 0xaa)
     r->foot++;
 } else if (direct) {
   C(request->bank == 1 && (request->program == 8 || request->program == 10 || request->program == 11));
 } else {
   C(gh_actor_motion_sequence_sound_proof(request, &proof) && proof.source_bank == 1);
   C((proof.source_program == 16 && !proof.record_index) ||
     (proof.source_program == 4 && proof.record_index <= 2) ||
     (proof.source_program == 6 && !proof.record_index));
 }
 gh_actor_motion*m=&r->actor->motion.motion;uint8_t*p=r->actor->entry.object.view.bytes;
 if(!core&&(!direct||request->program==8)){
  const gh_game_mt before=r->actor->entry.b.init->random;const unsigned old_draws=r->draws;
  gh_sound_span programs,sys,samples,afd;C(!gh_audio_bank_views(r->audio,(int16_t)r->bank,&programs,&sys,&samples,&afd));
  const size_t table=word(programs.data+4);uint8_t*age=(uint8_t*)programs.data+table+(size_t)request->program*48+34;
  const int paired=direct||request->program==4;
  uint8_t*sample=(uint8_t*)sys.data+(request->program==8?6:request->program==4?3:request->program==6?5:12)*16;
  uint8_t*alt_age=paired?age+48:age,*alt_sample=paired?sample+16:sample;
  const uint8_t old_age=*age,old_alt_age=*alt_age;const uint32_t old_rate=word(sample+4),old_alt_rate=word(alt_sample+4);
  for(unsigned bad=0;bad<4;bad++){
   if(!bad)r->actor->entry.resource.source.generation++;
   if(bad==1)m->original_call.release_previous=0;
   if (bad == 2) {
     *age = 2;
     *alt_age = 2;
   }
   if (bad == 3) {
     put(sample + 4, 11026);
     put(alt_sample + 4, 11026);
   }
   uint32_t denied = 0;
   const gh_voice_status status =
       direct ? gh_se_voice_request_attached(r->voices, r, request, request->model, -1, (int16_t)r->bank,
                                             request->program, 0, 0, r400_wake_env, r, r400_wake_draw, r,
                                             &denied)
              : gh_se_voice_request_attached_sequence_resolved(
                    r->voices, r, request, request->model, -1, (int16_t)r->bank, request->program, 0, 0,
                    r400_wake_env, r, r400_wake_draw, r, &denied, request, r->banks);
   if (direct && status == GH_VOICE_OK)
     fprintf(stderr, "R400 death voice negative accepted bad%u\n", bad);
   C(status!=GH_VOICE_OK&&!denied);C(!gh_se_voice_abort_attached_owner(r->voices,r));
   if(!bad)r->actor->entry.resource.source.generation--;
   m->original_call.release_previous=1;*age=old_age;*alt_age=old_alt_age;put(sample+4,old_rate);put(alt_sample+4,old_alt_rate);
   r->actor->entry.b.init->random=before;r->draws=old_draws;
  }
 }
 gh_voice_status status=direct?gh_se_voice_request_attached(r->voices,r,request,request->model,-1,(int16_t)r->bank,
  request->program,0,0,r400_wake_env,r,r400_wake_draw,r,handle):
  gh_se_voice_request_attached_sequence_resolved(r->voices,r,request,request->model,-1,core?0:(int16_t)r->bank,
  request->program,0,0,r400_wake_env,r,r400_wake_draw,r,handle,request,r->banks);
 if(status){*pc=gh_se_voice_frontier(r->voices);return GH_ACTOR_MOTION_UNSUPPORTED;}
 gh_se_voice_info info;C(*handle&&!gh_se_voice_query(r->voices,*handle,&info)&&info.pending&&info.frames&&info.rate);
 if(!core||request->program==0xb9){
  r->actor->entry.resource.source.generation++;
  const gh_voice_status invalidated=gh_se_voice_update(r->voices);
  if(invalidated==GH_VOICE_OK)fprintf(stderr,"R400 pending epoch accepted core%d direct%d program%d stamp%u\n",core,direct,request->program,r->actor->entry.request.entry_number);
  C(invalidated!=GH_VOICE_OK);r->actor->entry.resource.source.generation--;
 }
 const int old_fade = r->fade_probe;
 r->fade_probe = !core && (request->program == 4 || request->program == 6 || request->program == 10 ||
                           request->program == 11 || request->program == 16);
 const uint32_t state=word(p+0x2f4);put(p+0x2f4,0);
 C(!gh_se_voice_update(r->voices)&&!gh_se_voice_query(r->voices,*handle,&info)&&!info.pending&&info.native_voice&&info.attached_model==request->model);
 r->fade_probe=old_fade;
 put(p+0x2f4,state);r->pcm++;if(direct)r->direct++;else if(!core&&request->program==16)r->local16++;else if(!core)r->attacks++;
 C(!gh_se_voice_abort_attached_owner(r->voices,r));return GH_ACTOR_MOTION_OK;
}
#include "r400_core29_door_fade_fixture.inc"
#include "r400_front_hit_fixture.inc"
static void verify_r400_wake_paths(gh_disc*disc,gh_enemy_actor*a,gh_title_player_view*player,const gh_bundle*room,
 gh_scene_nearcheck*nav,gh_scene_at_manager*at,const gh_object_opacity_environment*opacity,const uint8_t*elf,size_t elf_bytes)
{
 check_r400_ambient_registry(a);
 gh_game_init_state*init=a->entry.b.init;gh_boot_work*work=a->entry.b.work;gh_actor_motion*m=&a->motion.motion;
 uint8_t*p=a->entry.object.view.bytes;gh_enemy_actor*old_actor=malloc(sizeof(*a));gh_game_init_state*old_init=malloc(sizeof(*init));
 uint8_t*old_raw=malloc(a->entry.object.view.size),*old_player=malloc(player->size);C(old_actor&&old_init&&old_raw&&old_player);
 *old_actor=*a;*old_init=*init;memcpy(old_raw,p,a->entry.object.view.size);memcpy(old_player,player->bytes,player->size);const gh_boot_work old_work=*work;
 r400_wake_rig rig={.actor=a};gh_dvd_jobs_init(&rig.dvd,disc);
 C(!gh_audio_registry_create(&rig.audio)&&!gh_audio_startup_load(rig.audio,disc)&&!gh_sound_control_from_startup(&rig.control,disc,rig.audio));
 int32_t native;gh_se_mix mix;C(!gh_audio_output_create(&rig.output,&native)&&!gh_audio_output_set_gain(rig.output,0)&&
  !gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(rig.audio,rig.output,&mix,&rig.voices)&&!gh_se_voice_bind_pitch_reference(rig.voices,disc));
 gh_enemy_se_bindings sb={.control=&rig.control,.registry=rig.audio,.disc=disc,.dvd=&rig.dvd,.default_heap=a->entry.b.room_heap,.room_heap=a->entry.b.room_heap,.voices=rig.voices};
 C(!gh_enemy_se_banks_from_startup(&sb,&rig.banks));gh_boot_work loading=*work;put((uint8_t*)&loading+0x5e4,word((uint8_t*)&loading+0x5e4)&~0x20000000u);
 int ready=0;C(!gh_enemy_se_request_002cb278(rig.banks,&loading,(int32_t)word(p+0x564),&rig.bank)&&rig.bank>0);
 for(unsigned poll=0;poll<32&&!ready;poll++)C(!gh_dvd_pump(&rig.dvd)&&!gh_enemy_se_banks_update_002cf440(rig.banks)&&!gh_enemy_se_ready_002cb778(rig.banks,rig.bank,&ready));C(ready);
 check_r400_core29_door_fade(&rig);
 for(unsigned six_c=0;six_c<2;six_c++)for(unsigned bit=0;bit<2;bit++){
  *a=*old_actor;*init=*old_init;*work=old_work;memcpy(p,old_raw,a->entry.object.view.size);memcpy(player->bytes,old_player,player->size);
  a->entry.b.banks=rig.banks;a->b.entry.banks=rig.banks;m->b.sound=r400_wake_voice;m->b.sound_context=&rig;
  put((uint8_t*)work+0x5e4,word((uint8_t*)work+0x5e4)&~0x20000000u);
  put(p+0x2f4,six_c?0x6c00:0x6b00);p[0x17c3]=0;
  unsigned seed=0;uint32_t draw=0;gh_game_mt expected={0};
  for(;seed<1000;seed++){gh_game_mt_seed_0030f2b0(&expected,seed);C(!gh_game_mt_next_0030f348(&expected,&draw));if((draw&1u)==bit)break;}C(seed<1000);
  gh_game_mt_seed_0030f2b0(&init->random,seed);const unsigned voice_draws=rig.draws;
  gh_effect_create_bindings fx={.storage={.effects=a->entry.b.effects,.esp=a->entry.b.effects->esp_storage,.esp_bytes=a->entry.b.effects->esp_storage_bytes,
   .emitters=a->entry.b.effects->emitter_storage,.emitter_bytes=a->entry.b.effects->emitter_storage_bytes,.actor_match=gh_effect_create_actor_match,.context=a->entry.b.effects},
   .work=work,.random=&init->random,.atan_coeff=a->b.atan_coeff};
  gh_enemy202_move move={0};C(!gh_enemy202_move_bind_navigation(&move,nav)&&!gh_enemy202_move_bind_scene_jump(&move,at,room)&&
   !gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy202_move_bind_impact(&move,&fx)&&!gh_enemy202_move_bind_player_aux_698(&move,NULL));
  const gh_actor_motion_status started=gh_enemy202_move_00208be0(&move,a,player,elf,elf_bytes);
  if(started)fprintf(stderr,"R400 wake stamp%u bit%u pc%X sub%u\n",a->entry.request.entry_number,bit,move.frontier,move.substate67_stage);
  const unsigned row=bit?0x13e8:0x13f0;
  C(!started&&move.original_returned&&word(p+0x2f4)==(six_c?0x16c00u:0x16b00u)&&move.reaction_resource_offset==row&&
   m->motion.offset==word(m->b.resource+row)&&m->sequence_offset==word(m->b.resource+row+4)&&
   m->original_call.complete&&m->original_call.release_previous&&m->original_call.blend_frames==10&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  /* Real first frame owns the newly sampled wait; exact old-generation
   * and wrong-call receipts must not admit a fresh phase-one Move. */
  for(unsigned bad=0;bad<3;bad++){
   const size_t candidate=m->original_call.candidate_offset;
   if(!bad)a->entry.resource.source.generation++;
   if(bad==1)m->original_call.candidate_offset+=4;
   if(bad==2)m->original_call.release_previous=0;
   gh_enemy202_move denied={.stage=10,.pending_ai_pc=six_c?0x23c620:0x23b968};const gh_game_mt mt=init->random;
   const uint64_t same=hash(p,a->entry.object.view.size);
   C(gh_enemy202_move_00208be0(&denied,a,player,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&!denied.original_returned&&
    same==hash(p,a->entry.object.view.size)&&!memcmp(&mt,&init->random,sizeof(mt)));
   if(!bad)a->entry.resource.source.generation--;m->original_call.candidate_offset=candidate;m->original_call.release_previous=1;
  }
  if (!a->entry.request.flags && !a->timers.held && !six_c) {
    const r400_wake_rig old_rig = rig;
    check_r400_wait_give07(a, player, nav, at, room, opacity, &fx, elf, elf_bytes, &rig.draws);
    rig = old_rig;
  }
  if (!a->entry.request.entry_number && !six_c && !bit)
    check_r400_square_recovery(&rig, a, player, nav, at, room, opacity, &fx, elf, elf_bytes);
  unsigned frames=0;
  for(;frames<140&&p[0x2f5]==(six_c?0x6c:0x6b);frames++){
   gh_enemy202_move next={0};C(!gh_enemy202_move_bind_navigation(&next,nav)&&!gh_enemy202_move_bind_scene_jump(&next,at,room)&&
    !gh_enemy202_move_bind_opacity(&next,opacity)&&!gh_enemy202_move_bind_impact(&next,&fx)&&!gh_enemy202_move_bind_player_aux_698(&next,NULL));
   const gh_actor_motion_status status=gh_enemy202_move_00208be0(&next,a,player,elf,elf_bytes);
   if(status)fprintf(stderr,"R400 wait stamp%u row%X frame%u pc%X sub%u\n",a->entry.request.entry_number,row,frames,next.frontier,next.substate67_stage);
   C(!status&&next.original_returned);
  }
  C(frames&&frames<140&&p[0x2f5]!=(six_c?0x6c:0x6b));
  for(unsigned i=0;i<rig.draws-voice_draws+bit;i++)C(!gh_game_mt_next_0030f348(&expected,&draw));
  C(!memcmp(&expected,&init->random,sizeof(expected)));
 }
 C(rig.local16==2&&rig.direct==2&&rig.foot>=6);C(!gh_se_voice_abort_attached_owner(rig.voices,&rig)&&!gh_enemy_se_banks_destroy(rig.banks));
 gh_se_voice_destroy(rig.voices);gh_audio_output_destroy(rig.output);gh_audio_registry_destroy(rig.audio);
 *a=*old_actor;*init=*old_init;*work=old_work;memcpy(p,old_raw,a->entry.object.view.size);memcpy(player->bytes,old_player,player->size);
 free(old_actor);free(old_init);free(old_raw);free(old_player);
 fprintf(stderr,"PASS real R400 stamp%u wake6B/6C two low-bit rows/end2705D8, registered MD/TXE/typed366/source receipts; real local16 SES/PCM mute, age+rate+pending generation negatives; native normalized CORE footstep PCM\n",a->entry.request.entry_number);
}
