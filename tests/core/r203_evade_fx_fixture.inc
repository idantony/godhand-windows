#include "game_effects_frame.h"
static gh_effects_frame_globals r203_test_fx_globals;
#include "r203_attack_fx_support.inc"
#include "esp02_move_fixture.inc"
static uint32_t r203_evade_clock(void*opaque){return ++*(uint32_t*)opaque;}
static gh_actor_motion_status r203_evade_missing_bank(void*context,const gh_motion_sound_request*q,uint32_t*h,uint32_t*pc)
{gh_enemy_se_banks*banks=context;int32_t bank;C(q&&q->bank==1&&q->model&&q->actor==&q->model->enemy_entry->object.view&&word(q->actor->bytes+0x564)==0x20b&&!gh_enemy_se_resolve_002cb418(banks,0x20b,&bank)&&bank==-1);*h=0;*pc=0;return GH_ACTOR_MOTION_OK;}
/* Device-free cue isolation for this FX component. COREB4 is observed in
 * qa9774/9776; this callback verifies the real death owner/clip and records the
 * request, without claiming PCM or replacing any production sound domain. */
static gh_actor_motion_status r203_death_fx_sound(void*context,const gh_motion_sound_request*q,uint32_t*handle,uint32_t*pc)
{
 if(q&&q->bank==0){
  C(q->model&&q->actor&&q->actor->bytes==q->model->enemy_entry->object.view.bytes&&q->actor->size==q->model->enemy_entry->object.view.size&&gh_actor_motion_r203_em0b_binding(&q->model->motion_owner->b));
  const uint8_t*bytes=q->actor->bytes;const gh_actor_motion*motion=q->model->motion_owner;
  if(q->program!=0xb4)fprintf(stderr,"R203 death isolatedCORE unexpected%X\n",(unsigned)q->program);
  C(q->program==0xb4&&!bytes[0x54a]&&!bytes[0x54b]&&bytes[0x2f4]==2&&
    (motion->motion.offset==word(motion->b.resource+0xacc)||motion->motion.offset==word(motion->b.resource+0xad4)));
  *handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
 }
 return r203_evade_missing_bank(context,q,handle,pc);
}
static gh_actor_motion_status r203_evade_release(void*opaque,const gh_title_player_view*a,int32_t kind,uint32_t mode,uint32_t*pc)
{unsigned slot=0;gh_effect_status e=gh_game_effect_release_00306200(opaque,a,kind,mode,pc,&slot);return e?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;}
static void verify_r203_evade_fx(gh_disc*disc,gh_enemy_ems*owner,const gh_enemy_actor_bindings*b,const gh_bundle*room,const void*elf,size_t elf_size)
{
 gh_game_init_state*init=b->entry.init;gh_boot_work*work=b->entry.work;gh_game_effects*effects=b->entry.effects;uint32_t pc=0;
 gh_enemy_ems_live live={0};gh_game_title_player*boss=NULL;uint32_t handle=0;C(!gh_enemy_manager_get_00290868(init,0,&boss)&&boss&&!gh_enemy_ems_handle_for_actor(owner,boss,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor*a=live.enemy202;gh_actor_motion*m=&a->motion.motion;uint8_t*p=boss->view.bytes;gh_actor_model*model=&a->entry.initialize.model.model;
 gh_audio_registry*audio=NULL;gh_sound_control control={0};gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);C(!gh_audio_registry_create(&audio)&&!gh_audio_startup_load(audio,disc)&&!gh_sound_control_from_startup(&control,disc,audio));gh_enemy_se_banks*banks=NULL;const gh_enemy_se_bindings sb={.control=&control,.registry=audio,.disc=disc,.dvd=&dvd,.default_heap=b->entry.room_heap,.room_heap=b->entry.room_heap};C(!gh_enemy_se_banks_from_startup(&sb,&banks));
 gh_motion_sound_consumer prior_sound=m->b.sound;void*prior_context=m->b.sound_context;gh_frame_random*prior_random=m->b.sequence_random;gh_frame_random sequence_random={.policy=GH_FRAME_CHOP_REFERENCE,.auxiliary_word=99};m->b.sound=r203_evade_missing_bank;m->b.sound_context=banks;m->b.sequence_random=&sequence_random;
 gh_game_title_player player={0};int present;C(!gh_game_player_construct_00312f00(&player,b->entry.pools,work,&present)&&present);const int16_t hp=100;memcpy(player.view.bytes+0x54a,&hp,2);const float xyz[]={20,0,-20};memcpy(player.view.alias_f0,xyz,12);memcpy(player.view.bytes+0x630,xyz,12);
 gh_scene_nearcheck nav={0};gh_bundle_entry pfd;gh_scene_at_manager areas={0};C(!gh_bundle_find(room,"PFD",0,&pfd)&&!gh_scene_nearcheck_bind_0031c1d0(&nav,&pfd)&&!gh_scene_at_initialize_units_002c0f90(&areas,room,b->entry.room_heap,0x203,1));
 gh_game_pl_camera camera={0};gh_game_camera*prior=init->active_camera;C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=camera.identity;memcpy(camera.fields+0x200,boss->view.alias_f0,12);memcpy(camera.fields+0x210,xyz,12);gh_object_opacity_environment opacity={init,&camera,&player.view,1};
 gh_effects_frame_globals*fg=&r203_test_fx_globals;gh_display_state display={0};gh_game_scene_aux profile={0};uint32_t clock=0;C(!gh_effects_frame_globals_from_elf(fg,elf,elf_size)&&!gh_display_state_from_elf(&display,elf,elf_size)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));const gh_camera_projection_display screen={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};C(!gh_game_camera_project_00138740(&camera,&screen,&pc));
 const gh_effect_create_bindings impact={.storage={effects,effects->esp_storage,effects->emitter_storage,effects->esp_storage_bytes,effects->emitter_storage_bytes,gh_effect_create_actor_match,effects},.work=work,.random=&init->random,.model=model,.atan_coeff=b->atan_coeff};
 gh_effects_frame_bindings update={.storage=impact.storage,.work=work,.init=init,.current_player=&player.view,.globals=fg,.profile=&profile,.clock=r203_evade_clock,.clock_context=&clock,.atan_coeff=b->atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.actors=b->actors,.camera=&camera,.display=&display};
 gh_motion_effect_consumer prior_effect=m->b.effect;void*prior_effect_context=m->b.context;m->b.effect=r203_evade_release;m->b.context=(void*)&impact.storage;unsigned observed=0;
 for(unsigned action=0;action<2;action++)for(unsigned seed=0;seed<2;seed++){
  gh_game_mt_seed_0030f2b0(&init->random,seed);put(p+0x2f4,action?0x6c00:0x6b00);put(p+0x6ec,0);p[0x17c3]=0;
  gh_enemy202_move move={0};C(!gh_enemy202_move_bind_navigation(&move,&nav)&&!gh_enemy202_move_bind_scene_jump(&move,&areas,room)&&!gh_enemy202_move_bind_opacity(&move,&opacity)&&!gh_enemy202_move_bind_impact(&move,&impact));
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,a,&player.view,elf,elf_size);if(status)fprintf(stderr,"R203 evade move seed%u status%d pc%X stage%u sample%X\n",seed,status,move.frontier,move.stage,word(p+0x440));C(!status&&move.original_returned);
  unsigned member=move.reaction_resource_offset==0x1e4c?5:6;C(move.reaction_resource_offset==0x1e4c||move.reaction_resource_offset==0x1e54);observed|=1u<<(2*action+member-5);
  unsigned count=0;gh_effect_emitter_view first={0};for(unsigned i=0;i<256;i++){gh_effect_emitter_view v;if(!gh_effect_create_emitter_at(effects,i,&v)&&v.actor==&boss->view){C(gh_effect_em00_attack_emitter_is_bound(&v)&&word(v.payload+0x18c)==(member<<16|0x63)&&v.part==model->parts);if(!count)first=v;count++;}}fprintf(stderr,"R203 created seed%u member%u count%u queued%u p410%x gate%u time%g window%g call%u/%u/%u sample%x state%x\n",seed,member,count,(unsigned)(p[0x3ae]|p[0x3af]<<8),p[0x410],m->sequence_effect_gate,m->sequence_time,m->sequence_window,move.death_effect_create.active,move.death_effect_create.count,move.death_effect_create.complete,word(p+0x440),word(p+0x2f4));C(count==10&&!gh_effect_create_bind_trail_pools(effects,b->entry.pools));
  const gh_game_mt before=init->random;for(unsigned bad=0;bad<4;bad++){gh_effect_emitter_view changed=first;if(!bad)changed.serial++;if(bad==1)changed.part++;if(bad==2)a->entry.resource.source.generation++;if(bad==3)changed.record.bytes++;C(!gh_effect_em00_attack_emitter_is_bound(&changed));if(bad==2)a->entry.resource.source.generation--;C(!memcmp(&before,&init->random,sizeof(before)));}
  if(!action&&!seed)verify_r203_esp02_move(&update,model);
  /* Following actor state is not an issuance certificate. Already-created
   * particles keep their captured resource/registry until original retirement. */
  put(p+0x2f4,0);gh_game_effects_frame fx={0};unsigned children=0,types=0;unsigned age=0,query_frames=0;uint64_t prior_queries=b->actors->ray.native_queries;gh_game_mt expected=before;uint32_t serials[1024]={0};
  for(;age<200;age++){
   gh_effect_status e=gh_game_effects_frame_update_0030f228(&fx,&update);
   if(b->actors->ray.native_queries!=prior_queries){C(b->actors->ray.mask174==3&&b->actors->ray.flags178==0x24);query_frames++;prior_queries=b->actors->ray.native_queries;}
   if(e)fprintf(stderr,"R203 evade FX member%u age%u status%d pc%X emitter%u/%u esp%u/%u\n",member,age,e,fx.frontier,fx.emitter_index,fx.emitter_stage,fx.esp_index,fx.esp_stage);C(!e);
   for(unsigned i=0;i<1024;i++){gh_effect_esp_view v;if(!gh_effect_create_esp_at(effects,i,&v)&&v.actor==&boss->view){C(gh_effect_attack_esp_is_bound(effects,&v));children++;types|=1u<<v.type;if(serials[i]!=v.serial){serials[i]=v.serial;if(!v.record.bytes[0x28e]){uint32_t raw;C(!gh_game_mt_next_0030f348(&expected,&raw));}}}}
   C(!memcmp(&expected,&init->random,sizeof(expected)));int refs=0;C(!gh_effect_create_actor_has_live_refs(effects,&boss->view,&refs));if(!refs){C(age>1);break;}
  }
  C(query_frames&&age<200&&children&&(types&((1u<<0)|(1u<<2)|(1u<<9)))==((1u<<0)|(1u<<2)|(1u<<9)));fprintf(stderr,"R203 evade63:%u ten emitters all00/02/09 realInit/ESP02nativeMove natural lifetime complete%u\n",member,age);
 }
#include "r203_attack_fx_cases.inc"
#include "r203_death_fx_cases.inc"
 C(observed==15);m->b.effect=prior_effect;m->b.context=prior_effect_context;m->b.sound=prior_sound;m->b.sound_context=prior_context;m->b.sequence_random=prior_random;
 C(!gh_enemy_se_banks_destroy(banks));gh_audio_registry_destroy(audio);init->active_camera=prior;C(!gh_scene_at_quit_002c1270(&areas,&pc));gh_scene_nearcheck_release(&nav);C(!gh_game_title_player_release(&player));
 puts("PASS R203 actualEM06 6B/6C SEQ63:5/6 tenemitters/ESP00+02+09/ESP02mode2/nohit-hit/fullnativeFXretirement/ownernegatives");
}
