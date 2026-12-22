#include "game_actor_attached_sound.h"
#include "game_om300_retire.h"
typedef struct{gh_actor_attached_sound adapter;gh_se_voice_engine*voices;unsigned local6,ground,fall,shot;uint32_t last6,last_shot;} r203_tail_audio;
#include "r203_take_voice_fixture.inc"
#include "r203_3be4_move_fixture.inc"
static gh_actor_motion_status r203_tail_sound(void*opaque,const gh_motion_sound_request*q,uint32_t*handle,uint32_t*pc)
{
 r203_tail_audio*a=opaque;gh_actor_motion_status e=gh_actor_attached_sound_motion(&a->adapter,q,handle,pc);
 if(e){fprintf(stderr,"tail sound %d/%d e%d pc%X\n",q->bank,q->program,e,*pc);return e;}
 if(q->bank==1&&q->program==6){a->local6++;a->last6=*handle;}
 if(!q->bank&&q->program==0x11c)a->ground++;
 if(!q->bank&&q->program==0x123)a->fall++;
 if(q->bank==1&&q->program==0x23){C(q->other_actor&&q->actor!=q->other_actor);a->shot++;a->last_shot=*handle;}
 return GH_ACTOR_MOTION_OK;
}
#include "r203_combat_local_fixture.inc"
#include "r203_shield_action_audio_s208_fixture.inc"
#include "r203_shield_receiver_pcm_s230_fixture.inc"
#include "r203_shield_wait_s236_fixture.inc"
#include "r203_shield48_fixture.inc"
#include "r203_shield15_fixture.inc"
#include "r203_shield_step_fixture.inc"
#include "r203_shield_take_s334_fixture.inc"
#include "r203_shield_guard_s273_fixture.inc"
#include "r203_shield_combo_s273_fixture.inc"
static void verify_r203_far_tail(gh_disc*disc,gh_enemy_ems*owner,const gh_enemy_actor_bindings*b,
 const gh_bundle*room,const gh_room_state*room_state,const void*elf,size_t elf_bytes)
{
 gh_game_init_state*init=b->entry.init;gh_boot_work*work=b->entry.work;gh_enemy_ems_live live={0};gh_game_title_player*object;uint32_t handle,pc=0;
 C(!gh_enemy_manager_get_00290868(init,0,&object)&&object&&!gh_enemy_ems_handle_for_actor(owner,object,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor*e=live.enemy202;gh_actor_motion*m=&e->motion.motion;uint8_t*p=object->view.bytes;
 gh_game_title_player player={0};int present;C(!gh_game_player_construct_00312f00(&player,b->entry.pools,work,&present)&&present);
 put(player.view.bytes+0x548,0x00640064);const float xyz[]={20,0,-20};memcpy(player.view.alias_f0,xyz,12);memcpy(player.view.bytes+0x630,xyz,12);
 gh_scene_nearcheck nav={0};gh_bundle_entry pfd;gh_scene_at_manager areas={0};C(!gh_bundle_find(room,"PFD",0,&pfd)&&!gh_scene_nearcheck_bind_0031c1d0(&nav,&pfd)&&!gh_scene_at_initialize_units_002c0f90(&areas,room,b->entry.room_heap,0x203,1));
 gh_game_pl_camera camera={0};gh_game_camera*prior=init->active_camera;C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=camera.identity;
 memcpy(camera.fields+0x200,xyz,12);memcpy(camera.fields+0x210,xyz,12);const gh_object_opacity_environment opacity={init,&camera,&player.view,1};
 gh_game_effects*effects=b->entry.effects;gh_effect_release_bindings release={.effects=effects,.esp=effects->esp_storage,.esp_bytes=effects->esp_storage_bytes,.emitters=effects->emitter_storage,.emitter_bytes=effects->emitter_storage_bytes};
 const gh_motion_effect_consumer old_effect=m->b.effect;void*old_effect_context=m->b.context;const gh_motion_sound_consumer old_sound=m->b.sound;void*old_sound_context=m->b.sound_context;
 m->b.effect=stage2_release_weapon_effect;m->b.context=&release;
 gh_audio_registry*registry;gh_audio_output*output;int32_t native;gh_sound_control control={0};gh_se_mix mix;gh_se_voice_engine*voices;gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);
 C(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc)&&!gh_sound_control_from_startup(&control,disc,registry)&&!gh_audio_output_create(&output,&native)&&!gh_audio_output_set_gain(output,0)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(registry,output,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc)&&!gh_se_voice_bind_external_adx(voices,disc,&control,elf,elf_bytes));
 gh_enemy_se_bindings sb={.control=&control,.registry=registry,.disc=disc,.dvd=&dvd,.default_heap=b->entry.room_heap,.room_heap=b->entry.room_heap,.voices=voices};gh_enemy_se_banks*banks;C(!gh_enemy_se_banks_from_startup(&sb,&banks));
 const uint32_t work_flags=word((uint8_t*)work+0x5e4);put((uint8_t*)work+0x5e4,work_flags&~0x20000000u);int32_t bank;int ready=0;
 C(!gh_enemy_se_request_002cb278(banks,work,0x20b,&bank)&&bank==1);
 for(unsigned i=0;i<100&&!ready;i++)C(!gh_dvd_pump(&dvd)&&!gh_enemy_se_banks_update_002cf440(banks)&&!gh_enemy_se_ready_002cb778(banks,bank,&ready));C(ready);
 gh_sound_scene scene={0};C(!gh_sound_scene_from_startup(&scene,&control,registry));C(!gh_bundle_find(room,"SEH",0,&scene.seh));
 r203_tail_audio audio={.voices=voices};const gh_actor_attached_sound_bindings ab={voices,&control,&scene,work,&init->random};C(!gh_actor_attached_sound_bind(&audio.adapter,&ab)&&!gh_actor_attached_sound_bind_scene_tables(&audio.adapter,b->actors));
 gh_enemy_se_banks*old_banks=e->entry.b.banks;e->entry.b.banks=banks;m->b.sound=r203_tail_sound;m->b.sound_context=&audio;
 verify_r203_combat_local_voice(owner,b,&dvd,banks,&audio,&scene);
 verify_r203_shield_action_audio(owner,b,&dvd,banks,&audio,&scene);
 verify_r203_shield_receiver_pcm(disc,owner,b,&audio,&scene);
 verify_r203_shield_wait(owner,b,room,&nav,&areas,&opacity,&player.view,elf,elf_bytes,&audio,&scene,banks);
 verify_r203_shield48(disc,owner,b,room,&nav,&areas,&opacity,&player.view,elf,elf_bytes,&audio,&scene,banks);
 verify_r203_shield15(disc,owner,b,room,&nav,&areas,&opacity,&player.view,elf,elf_bytes,&audio,&scene,banks);
 verify_r203_shield_step(disc,owner,b,room,&nav,&areas,&opacity,&player.view,elf,elf_bytes,&audio,&scene,banks);
 verify_r203_shield_take(owner,b,&player,elf,elf_bytes);
 verify_r203_shield_guard(owner,b,room,&nav,&areas,&opacity,&player.view,elf,elf_bytes,&audio,&scene,banks);
 verify_r203_shield_combo(owner,b,room,&nav,&areas,&opacity,&player.view,elf,elf_bytes,&audio,&scene,banks);
 verify_r203_take_voice(e,&audio,&scene);
 size_t be_bytes;uint8_t*be=load(disc,"om/ombe.dat",&be_bytes);gh_stage_slots slots={0};gh_game_objects*shot_objects;int added;
 C(be_bytes==992&&!gh_game_objects_create(&slots,0,&shot_objects)&&!gh_stage_slots_reset(&slots,b->entry.room_heap)&&!gh_game_objects_add_pinned_001fece0(shot_objects,0x3be,be,be_bytes,&added)&&added&&!gh_game_objects_set_file_extent(shot_objects,0x3be,be,be_bytes));
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,b->actors,b->entry.room_heap));
 const gh_object_resource_bindings resources={.dvd=&dvd,.heap=b->entry.room_heap};
 const gh_game_mt saved_mt=init->random;const uint16_t old_heat=(uint16_t)(word(b->entry.save.bytes+0x1c)&0xffffu);const gh_frame_random*old_seq_random=m->b.sequence_random;gh_frame_random seq_random={.policy=GH_FRAME_CHOP_REFERENCE,.auxiliary_word=99};m->b.sequence_random=&seq_random;
 /* Four complete original attack cases plus an independent pending-PCM
  * replacement case. FX alone is explicitly isolated in this fixture. */
 static const unsigned heats[]={0,0,1000,3000,4000},odd[]={0,0,1,0,1},mirrors[]={0,0,1,255,1};
 for(unsigned test=0;test<5;test++){
  unsigned seed=0;uint32_t draw=0;gh_game_mt expected;do{gh_game_mt_seed_0030f2b0(&expected,++seed);C(!gh_game_mt_next_0030f348(&expected,&draw));}while((draw&1u)!=odd[test]);
  gh_game_mt_seed_0030f2b0(&init->random,seed);if(!heats[test])expected=init->random;
  b->entry.save.bytes[0x1c]=(uint8_t)heats[test];b->entry.save.bytes[0x1d]=(uint8_t)(heats[test]>>8);put(p+0x2f4,0x1f00);p[0x17c3]=(uint8_t)mirrors[test];put(p+0x16d0,word(p+0x16d0)&~0x20000000u);
  uint8_t serial=1;gh_om_initializer_bindings ib={.work=work,.packet_heap=b->entry.packet_heap,.fog_rgb=b->entry.fog_rgb,.init=init,.shapes=&b->shapes,.dynamic=&dynamic,.player=&player.view,.elf=elf,.elf_bytes=elf_bytes};
  gh_om_factory factory={0};const gh_om_factory_bindings fb={.pools=b->entry.pools,.work=work,.room_state=room_state,.objects=shot_objects,.room_objects=shot_objects,.factory_serial=&serial,.resources=&resources,.initializer=&ib};
  C(!gh_om_factory_bind(&factory,&fb,4));
  const unsigned old6=audio.local6,old_ground=audio.ground,old_fall=audio.fall,old_shot=audio.shot;unsigned observed_shots=0,fx_isolated=0;int ended=0;
  for(unsigned frame=0;frame<190;frame++){
   gh_enemy202_move move={0};C(!gh_enemy202_move_bind_navigation(&move,&nav)&&!gh_enemy202_move_bind_scene_jump(&move,&areas,room)&&!gh_enemy202_move_bind_opacity(&move,&opacity));move.projectile_factory=&factory;
   const int pause_shot=test==1&&frame==43;if(pause_shot)m->b.sound=NULL;
   gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,e,&player.view,elf,elf_bytes);
   if(status&&(move.frontier==0x14fb48||move.frontier==0x306528)){
    C(!frame&&!fx_isolated&&(word(p+0x3ae)&0xffffu)==1&&p[0x3b0]==0x63);
    /* Authorized empty-effects component: retain the authentic first stop,
     * discard only this queued particle in the fixture, then resume tail. */
    p[0x3ae]=p[0x3af]=0;fx_isolated=1;status=gh_enemy202_move_00208be0(&move,e,&player.view,elf,elf_bytes);
   }
   if(pause_shot){
    C(status==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2cba48&&factory.count==1&&serial==2);
    while(observed_shots<factory.count){C(!gh_game_mt_next_0030f348(&expected,&draw));observed_shots++;}
    gh_om_object*shot_object=factory.objects;gh_om3be_state*shot=(gh_om3be_state*)shot_object->initialization;
    C(shot->stage==7&&gh_om3be_em0b_launch_source(&e->entry)&&gh_om3be_em0b_sound_request(&shot->common.model,&shot->em0b_sound));
    uint8_t*before=malloc(object->view.size);C(before);memcpy(before,p,object->view.size);
    C(gh_enemy202_move_00208be0(&move,e,&player.view,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x2cba48&&
      serial==2&&factory.count==1&&!memcmp(&expected,&init->random,sizeof(expected))&&!memcmp(before,p,object->view.size));
    const size_t candidate=m->original_call.candidate_offset;m->original_call.candidate_offset^=4;
    C(gh_enemy202_move_00208be0(&move,e,&player.view,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x26bef0&&
      serial==2&&!memcmp(before,p,object->view.size));m->original_call.candidate_offset=candidate;
    const uint8_t*source=shot_object->resource.bytes;shot_object->resource.bytes=source+16;
    C(gh_enemy202_move_00208be0(&move,e,&player.view,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x1bb7c8&&
      serial==2&&!memcmp(before,p,object->view.size));shot_object->resource.bytes=source;
    const gh_title_player_view*shooter=shot->em0b_sound.other_actor;shot->em0b_sound.other_actor=&player.view;
    C(gh_enemy202_move_00208be0(&move,e,&player.view,elf,elf_bytes)==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x1bb548&&
      serial==2&&!memcmp(before,p,object->view.size));shot->em0b_sound.other_actor=shooter;
    C(!memcmp(&expected,&init->random,sizeof(expected)));free(before);
    m->b.sound=r203_tail_sound;status=gh_enemy202_move_00208be0(&move,e,&player.view,elf,elf_bytes);
   }
   if(status)fprintf(stderr,"tail t%u f%u e%d pc%X mode%X sub%u shot%zu sample%X\n",test,frame,status,move.frontier,word(p+0x2f4),move.substate67_stage,factory.count,word(p+0x41c));
   C(!status&&move.original_returned);
   while(observed_shots<factory.count){C(!gh_game_mt_next_0030f348(&expected,&draw));observed_shots++;}
   C(!memcmp(&expected,&init->random,sizeof(expected)));
   if(!test&&audio.local6>old6){
    gh_se_voice_info info;C(audio.last6&&!gh_se_voice_query(voices,audio.last6,&info)&&info.pending);
    put(p+0x2f4,0x1b00);gh_actor_motion_call call={0};C(!gh_actor_motion_call_open_parameters_002a8578(&call,m,&m->b,word(m->b.resource+0x1e14),word(m->b.resource+0x1e18),0,3,0,1)&&!gh_actor_motion_call_step_002a8578(&call));p[0x2f6]=1;
    /* Original R203 SEH is wet here. Keep its real refusal as a
     * negative; dry-input submission below is a separate audio component. */
    uint8_t wet=0;C(!gh_actor_sound_reverb_002cae10(&scene.seh,info.source_position,&wet)&&wet);
    C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x2ce588&&
      !gh_se_voice_query(voices,audio.last6,&info)&&info.pending&&!info.native_voice);
    C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x2ce588&&
      !memcmp(&expected,&init->random,sizeof(expected)));
    scene.seh=(gh_bundle_entry){0};
    const gh_voice_status pending_update=gh_se_voice_update(voices);const gh_voice_status query=gh_se_voice_query(voices,audio.last6,&info);
    fprintf(stderr,"tail dry-reference replaced6 update%d pc%X pending%d native%u rate%u frames%u\n",pending_update,gh_se_voice_frontier(voices),info.pending,info.native_voice,info.rate,info.frames);
    C(!pending_update&&!query&&!info.pending&&info.native_voice);ended=1;break;
   }
   if(pause_shot){
    gh_om_object*shot_object=factory.objects;gh_se_voice_info info;
    C(audio.last_shot&&!gh_se_voice_query(voices,audio.last_shot,&info)&&info.pending&&!info.native_voice);
    const uint8_t*source=shot_object->resource.bytes;shot_object->resource.bytes=source+16;
    C(gh_se_voice_update(voices)==GH_VOICE_UNSUPPORTED&&gh_se_voice_frontier(voices)==0x2ce588&&
      !gh_se_voice_query(voices,audio.last_shot,&info)&&info.pending&&!info.native_voice);
    shot_object->resource.bytes=source;
    /* Use the actual chamber SEH, not the fixture's earlier dry override.
     * Both original AFD rows must name the same exact member before2CE618
     * selects row1. The pending voice still undergoes real actor detach. */
    const gh_bundle_entry dry_seh = scene.seh;
    C(!gh_bundle_find(room, "SEH", 0, &scene.seh));
    uint8_t shot_wet = 0;
    C(!gh_actor_sound_reverb_002cae10(&scene.seh, info.source_position, &shot_wet) && shot_wet);
    gh_sound_span afd0, afd1;
    uint64_t offset0, offset1, bytes0, bytes1;
    C(!gh_audio_external_sample(registry, bank, 0, &afd0, &offset0, &bytes0) &&
      !gh_audio_external_sample(registry, bank, 1, &afd1, &offset1, &bytes1) && afd0.size == 32 &&
      afd1.size == 32 && !memcmp(afd0.data + 2, afd1.data + 2, 30) && offset0 == offset1 &&
      bytes0 == bytes1);
    const gh_om300_retire_bindings retire={.factory=&factory,.tables=b->actors,.scroll=b->weapon_scroll,.solids=b->solids,.effects=release};gh_om300_full_retirement full={0};
    gh_room_pool_status marked=gh_om_retire_mark_00312708(&factory,shot_object->handle,voices,&pc);
    C(!marked&&gh_om_retire_0030f8b0(&full,&retire,shot_object->handle)==GH_POOL_ARGUMENT&&!full.stage);
    /* The mode3 component receives the original manager destroy request;
     * 312708 alone is intentionally insufficient for30F8B0. */
    put(shot_object->view.bytes+0x250,word(shot_object->view.bytes+0x250)|0x20000000u);
    gh_room_pool_status retired=gh_om_retire_0030f8b0(&full,&retire,shot_object->handle);
    if(marked||retired)fprintf(stderr,"shot pending retire mark%d pc%X retire%d frontier%X stage%u prefix%u flags%X\n",marked,pc,retired,full.frontier,full.stage,full.prefix.stage,word(shot_object->view.bytes+0x250));
    C(!marked&&!retired&&!shot_object->registered&&!shot_object->initialization);
    C(!gh_se_voice_update(voices) && !gh_se_voice_query(voices, audio.last_shot, &info) && !info.pending &&
      info.native_voice && info.frames == 116013 && info.rate == 48000 && info.sample_slot == 1 &&
      !info.attached_model && !memcmp(&expected, &init->random, sizeof(expected)));
    const uint32_t native = info.native_voice;
    C(!gh_se_voice_update(voices) && !gh_se_voice_query(voices, audio.last_shot, &info) &&
      info.native_voice == native && info.sample_slot == 1 &&
      !memcmp(&expected, &init->random, sizeof(expected)));
    scene.seh = dry_seh;
   }
   const gh_voice_status update=gh_se_voice_update(voices);if(update)fprintf(stderr,"tail update t%u f%u e%d pc%X\n",test,frame,update,gh_se_voice_frontier(voices));C(!update);
   if((word(p+0x2f4)&0xffffu)!=0x1f00){ended=1;break;}
  }
  C(ended&&fx_isolated&&audio.local6==old6+1);
  if(test){const unsigned shots=odd[test]?3:1;C(factory.count==shots&&observed_shots==shots&&audio.shot==old_shot+shots&&audio.ground==old_ground+shots&&audio.fall==old_fall+shots);
   for(size_t i=0;i<factory.count;i++){
    gh_om_object*o=factory.objects+i;if(!o->stage){C(test==1&&!o->registered&&!o->initialization);continue;}gh_om3be_state*s=(gh_om3be_state*)o->initialization;const uint8_t*q=o->view.bytes;
    C(s->stage==9&&s->em0b_issued&&s->shooter==&e->entry.object.view&&word(q+0x610)==4&&word(q+0x618)==0x40400000&&word(q+0x61c)==10&&s->attack_created&&s->contact_created&&!s->launch_effect.active);
   }
  }
  if(test==2)verify_r203_3be4_move(&factory,factory.objects,b,&opacity,elf,elf_bytes,disc,room);
  for(size_t i=0;i<factory.count;i++)if(factory.objects[i].stage){
   gh_om_object*o=factory.objects+i;const gh_om300_retire_bindings retire={.factory=&factory,.tables=b->actors,.scroll=b->weapon_scroll,.solids=b->solids,.effects=release};gh_om300_full_retirement full={0};
   C(!gh_om_retire_mark_00312708(&factory,o->handle,voices,&pc));put(o->view.bytes+0x250,word(o->view.bytes+0x250)|0x20000000u);
   C(!gh_om_retire_0030f8b0(&full,&retire,o->handle)&&!o->registered&&!o->initialization);
  }
  C(!gh_se_voice_update(voices)&&!gh_se_voice_abort_attached_owner(voices,&audio.adapter)&&!gh_om_factory_release_retired(&factory));
  /* Original two-frame pair retirement; no pool reset or synthetic clear. */
  C(!gh_collision_pairs_sweep_002ba250(b->shapes.pairs,&pc)&&!gh_collision_pairs_sweep_002ba250(b->shapes.pairs,&pc));
 }
 b->entry.save.bytes[0x1c]=(uint8_t)old_heat;b->entry.save.bytes[0x1d]=(uint8_t)(old_heat>>8);init->random=saved_mt;put((uint8_t*)work+0x5e4,work_flags);
 m->b.sequence_random=(gh_frame_random*)old_seq_random;m->b.sound=old_sound;m->b.sound_context=old_sound_context;m->b.effect=old_effect;m->b.context=old_effect_context;e->entry.b.banks=old_banks;
 C(!gh_actor_attached_sound_abort(&audio.adapter)&&!gh_enemy_se_banks_destroy(banks));gh_se_voice_destroy(voices);gh_audio_output_destroy(output);gh_audio_registry_destroy(registry);gh_game_objects_destroy(shot_objects);free(be);C(!gh_scene_dynamic_release(&dynamic));
 init->active_camera=prior;C(!gh_scene_at_quit_002c1270(&areas,&pc));gh_scene_nearcheck_release(&nav);C(!gh_game_title_player_release(&player));
 puts("PASS R203 actual1F tail with fixture-only emptyFX, realEM0B/CORE PCM+ADX, pending/replacedC1, 4heat/mirror/MT/1or3shot/end/cleanup");
}
