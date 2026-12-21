#ifndef GH_TEST_R202_OPENING_PCM
#include "game_actor_motion_r202_escort.h"
/* Genuine265808 punch destination, never a fabricated accepted state. */
static gh_actor_motion_status r202_escort_attack_sound(void*context,const gh_motion_sound_request*q,uint32_t*handle,uint32_t*pc)
{
 (void)context;const gh_actor_motion*m=q?q->sequence_owner:NULL;C(q&&m&&m==q->model->motion_owner);unsigned own=0;const size_t rows[]={0x15dc,0x1644,0x164c,0x1658,0x15c4};for(unsigned i=0;i<5;i++)own|=m->motion.offset==word(m->b.resource+rows[i])&&m->sequence_offset==word(m->b.resource+rows[i]+4);C(own);
 const uint8_t*seq=m->b.resource+m->sequence_offset;const size_t count=r202_opening_half(seq+14),off=r202_opening_half(seq+12);C(seq[0x1a]==1&&q->sequence_record_index<count&&off>=0x20&&m->sequence_offset+off+count*12<=m->b.resource_bytes);
 const uint8_t*r=seq+off+q->sequence_record_index*12;C(!memcmp(q->sequence_record,r,12)&&q->bank==r[8]&&(unsigned short)q->program==r202_opening_half(r+2)+(r[8]&0x30)*16);fprintf(stderr,"ESCORT ATTACK CUE %d:%X frame%u\n",q->bank,(unsigned short)q->program,r202_opening_half(r));*handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
}
static void check_r202_escort_attack(gh_enemy_actor*a,gh_game_title_player*player,gh_room_state*room,const gh_object_opacity_environment*opacity,const void*elf,size_t elf_size)
{
 uint8_t*p=a->entry.object.view.bytes;gh_game_init_state*init=a->entry.b.init;gh_boot_work*work=a->entry.b.work;C(word(p+0x2f4)==0x1500);
 const size_t bytes=a->entry.object.view.size;uint8_t*saved=malloc(bytes);gh_game_init_state*original=malloc(sizeof(*init));C(saved&&original);memcpy(saved,p,bytes);*original=*init;
 const gh_actor_motion old=a->motion.motion;const gh_enemy_timers timers=a->timers;uint8_t player_saved[GH_TITLE_PLAYER_BYTES];memcpy(player_saved,player->view.bytes,sizeof(player_saved));const uint32_t tick=word((const uint8_t*)work+0x210);a->motion.motion.b.sound=r202_escort_attack_sound;
 gh_scene_at_manager areas={0};C(!gh_scene_at_initialize_units_002c0f90(&areas,r202_escort_motion_scene,a->entry.b.room_heap,0x202,1));const gh_effect_create_bindings impact=*a->b.spawn_effect;
 gh_game_scene_aux profile={0};gh_display_state display={0};uint32_t clock=0,pc=0;C(!gh_display_state_from_elf(&display,elf,elf_size)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));
 const gh_camera_projection_display screen={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};C(!gh_game_camera_project_00138740((gh_game_pl_camera*)opacity->camera,&screen,&pc)&&!gh_effect_create_bind_trail_pools(impact.storage.effects,a->entry.b.pools));
 const gh_effects_frame_bindings fx={.storage=impact.storage,.work=work,.init=init,.globals=&r202_escort_evade_fx_globals,.profile=&profile,.clock=r202_escort_evade_clock,.clock_context=&clock,.atan_coeff=a->b.atan_coeff,.actors=a->b.actors,.current_player=&player->view,.camera=(gh_game_pl_camera*)opacity->camera,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE};
 unsigned moves=0,gives=0,types=0;for(unsigned frame=0;frame<120;frame++){
  put((uint8_t*)work+0x210,tick+frame+1);gh_enemy202_move move={0};const gh_player_target_bindings targets={.pools=a->entry.b.pools,.actors=a->b.actors,.player=&player->view,.resolve=r202_opening_resolve,.context=a->entry.b.pools,.elf=elf,.elf_bytes=elf_size,.init=init};
  C(!gh_enemy202_move_bind_room_state(&move,room)&&!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy202_move_bind_player_aux_698(&move,NULL)&&!gh_enemy202_move_bind_targets(&move,&targets)&&!gh_enemy202_move_bind_scene_jump(&move,&areas,r202_escort_motion_scene)&&!gh_enemy202_move_bind_impact(&move,&impact));
  if(frame==0){
   move.impact_bindings.storage.effects=NULL;const gh_game_mt held=init->random;gh_actor_motion_status missing=gh_enemy202_move_00208be0(&move,a,&player->view,elf,elf_size);C(missing==GH_ACTOR_MOTION_UNSUPPORTED&&move.frontier==0x306528&&!memcmp(&held,&init->random,sizeof(held)));
   uint8_t*copy=malloc(bytes);C(copy);memcpy(copy,p,bytes);for(unsigned retry=0;retry<2;retry++)C(gh_enemy202_move_00208be0(&move,a,&player->view,elf,elf_size)==missing&&move.frontier==0x306528&&!memcmp(copy,p,bytes)&&!memcmp(&held,&init->random,sizeof(held)));free(copy);
   C(gh_effect_registered_r203_evade_record(a->motion.motion.b.model,&a->entry.object.view));const gh_actor_motion bound=a->motion.motion;const uint64_t generation=a->entry.resource.source.generation;const uint32_t queued=word(p+0x3b8);
   for(unsigned bad=0;bad<6;bad++){if(!bad)a->motion.motion.original_call.candidate_offset++;if(bad==1)a->motion.motion.original_call.release_previous=0;if(bad==2)a->entry.resource.source.generation++;if(bad==3)put(p+0x3b8,0x5ff);if(bad==4)a->motion.motion.sequence_time=4;if(bad==5)a->motion.motion.sequence_window=0;C(!gh_effect_registered_r203_evade_record(a->motion.motion.b.model,&a->entry.object.view));a->motion.motion=bound;a->entry.resource.source.generation=generation;put(p+0x3b8,queued);}
   C(!gh_enemy202_move_bind_impact(&move,&impact));
  }
  const gh_game_mt before=init->random;gh_actor_motion_status e=gh_enemy202_move_00208be0(&move,a,&player->view,elf,elf_size);fprintf(stderr,"ESCORT ATTACK stamp%u frame%u e%u pc%X state%X sub%u row%zX/%zX sample%g mask%X RNG%u q%X/%X/%X\n",r202_opening_half(p+0x640),frame,e,move.frontier,word(p+0x2f4),move.substate67_stage,a->motion.motion.motion.offset,a->motion.motion.sequence_offset,field(p+0x430),r202_opening_half(p+0x3ac),init->random.index,word(p+0x3b0),word(p+0x3b4),word(p+0x3b8));C(!e&&move.original_returned);moves++;
  C(!memcmp(&before,&init->random,sizeof(init->random)));
  if(frame==0){
   const gh_actor_model*model=&a->entry.initialize.model.model;
   C(gh_r202_escort_strike(model,&a->entry.object.view));
   const uint16_t old_blend=a->motion.motion.blend_frames;
   a->motion.motion.blend_frames=3;
   C(!gh_r202_escort_strike(model,&a->entry.object.view));
   a->motion.motion.blend_frames=old_blend;
   unsigned found=0;for(unsigned slot=0;slot<256;slot++){gh_effect_emitter_view v={0};if(gh_effect_create_emitter_at(impact.storage.effects,slot,&v)||v.actor!=&a->entry.object.view||word(v.payload+0x18c)!=0x6e0058)continue;C(gh_effect_em00_attack_emitter_is_bound(&v)&&v.part==a->entry.initialize.model.model.parts+16);if(!found){gh_effect_emitter_view changed=v;changed.serial++;C(!gh_effect_em00_attack_emitter_is_bound(&changed));changed=v;changed.part=NULL;C(!gh_effect_em00_attack_emitter_is_bound(&changed));const uint64_t generation=a->entry.resource.source.generation;a->entry.resource.source.generation++;C(!gh_effect_em00_attack_emitter_is_bound(&v));a->entry.resource.source.generation=generation;const size_t old_candidate=a->motion.motion.original_call.candidate_offset;a->motion.motion.original_call.candidate_offset++;C(gh_effect_em00_attack_emitter_is_bound(&v));a->motion.motion.original_call.candidate_offset=old_candidate;}found++;}C(found==4);}
  if(frame==0)C(a->motion.motion.motion.offset==word(a->entry.resource.bytes+0x15dc)&&a->motion.motion.sequence_offset==word(a->entry.resource.bytes+0x15e0)&&word(p+0x5f0)==10&&a->motion.motion.original_call.blend_frames==10&&a->motion.motion.original_call.release_previous);
  if(frame==1){const gh_actor_motion bound=a->motion.motion;const uint64_t generation=a->entry.resource.source.generation;const uint32_t power=word(p+0x1874),cue=word(p+0x1880);const gh_game_mt random=init->random;const uint32_t sample=word(p+0x430);
   for(unsigned bad=0;bad<8;bad++){if(!bad)a->motion.motion.original_call.candidate_offset++;if(bad==1)a->motion.motion.original_call.release_previous=0;if(bad==2)a->entry.resource.source.generation++;if(bad==3)put(p+0x1874,21);if(bad==4)put(p+0x1880,0);if(bad==5)p[0x17c3]=1;if(bad==6)a->motion.motion.original_call.blend_frames=3;if(bad==7)a->motion.motion.original_call.start_frame_bits=0x3f800000;
    gh_enemy202_move denied={0};C(!gh_enemy202_move_bind_opacity(&denied,opacity)&&!gh_enemy202_move_bind_room_state(&denied,room));for(unsigned retry=0;retry<2;retry++){gh_actor_motion_status rejected=gh_enemy202_move_00208be0(&denied,a,&player->view,elf,elf_size);C(rejected&&denied.frontier==0x21a538&&word(p+0x430)==sample&&!memcmp(&random,&init->random,sizeof(random)));}
    a->motion.motion=bound;a->entry.resource.source.generation=generation;put(p+0x1874,power);put(p+0x1880,cue);p[0x17c3]=0;
   }
  }
  if(r202_opening_half(p+0x3ac)&3){const gh_hitarea_object*give=&a->hitareas.units[1];for(unsigned i=0;i<4;i++){C(!word(give[i].bytes+0x40)&&r202_opening_half(give[i].bytes+0x44)==0xff&&(i!=3||(r202_opening_half(give[i].bytes+0x46)==0x37&&word(give[i].bytes+0x4c)==24)));}gives++;}
  gh_game_effects_frame step={0};gh_effect_status status=gh_game_effects_frame_update_0030f228(&step,&fx);if(status)fprintf(stderr,"ATTACK6E FX frame%u e%u pc%X emitter%u esp%u\n",frame,status,step.frontier,step.emitter_index,step.esp_index);C(!status);for(unsigned slot=0;slot<1024;slot++){gh_effect_esp_view v={0};if(gh_effect_create_esp_at(impact.storage.effects,slot,&v)||v.actor!=&a->entry.object.view)continue;C(gh_effect_attack_esp_is_bound(impact.storage.effects,&v));types|=1u<<v.type;}
  if(word(p+0x2f4)!=0x11500)break;
 }
 for(unsigned age=0;age<200;age++){int live;C(!gh_effect_create_actor_has_live_refs(impact.storage.effects,&a->entry.object.view,&live));if(!live)break;gh_game_effects_frame step={0};gh_effect_status status=gh_game_effects_frame_update_0030f228(&step,&fx);if(status)fprintf(stderr,"ATTACK6E drain%u e%u pc%X\n",age,status,step.frontier);C(!status);if(age==199)C(0);}
 C(moves<120&&gives&&!word(p+0x2f4)&&(types&((1u<<0)|(1u<<9)|(1u<<0x12)))==((1u<<0)|(1u<<9)|(1u<<0x12)));memcpy(p,saved,bytes);*init=*original;a->motion.motion=old;a->timers=timers;memcpy(player->view.bytes,player_saved,sizeof(player_saved));put((uint8_t*)work+0x210,tick);free(saved);free(original);C(!gh_scene_at_units_release(&areas));printf("PASS R202205 stamp%u real265808to15/fixed15DC/zeroMT/nativeGive37/idle moves%u gives%u\n",r202_opening_half(p+0x640),moves,gives);
}
#endif
