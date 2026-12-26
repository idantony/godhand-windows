#include "game_actor_motion_r202_escort.h"
#ifndef GH_TEST_R202_OPENING_PCM
static gh_effects_frame_globals r202_escort_evade_fx_globals;
static int r202_escort_evade_fx_ran;
static uint32_t r202_escort_evade_clock(void*opaque){return ++*(uint32_t*)opaque;}
/* Enter0A:1 only through265808 in the genuine idle caller. */
static gh_actor_motion_status r202_escort_evade_sound(void*context,const gh_motion_sound_request*q,uint32_t*handle,uint32_t*pc)
{
 const gh_actor_motion*m=q?q->sequence_owner:NULL;(void)context;
 C(q&&m&&m==q->model->motion_owner&&m->motion.offset==word(m->b.resource+0x15a4)&&m->sequence_offset==word(m->b.resource+0x15a8));
 fprintf(stderr,"ESCORT EVADE CUE %d:%X\n",q->bank,(unsigned short)q->program);
 C(!q->bank&&(q->program==0x8d||q->program==0xaa));*handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
}
/* Independent original215460 plus265808/2672B0 draw order for this
 * fixture's Heat1, no auxiliary, no focus and ordinary facing inputs. */
static uint32_t r202_evade_reference_draw(gh_game_mt*m){uint32_t v;C(!gh_game_mt_next_0030f348(m,&v));return v;}
static void r202_evade_reference_tail(gh_game_mt*m,float distance,unsigned paired,unsigned behavior)
{
 if(distance<9&&(r202_evade_reference_draw(m)&1))return;
 if(distance>12.25f&&!paired){paired=90;(void)r202_evade_reference_draw(m);}
 if(distance<6.25f&&(r202_evade_reference_draw(m)&1))return;
 if(!(r202_evade_reference_draw(m)&1))return;
 /* The odd arm invokes262AA8 with16DC/16E0 already zero. */
 if(distance<4){if(r202_evade_reference_draw(m)&3)(void)r202_evade_reference_draw(m);return;}
 if(distance>6.25f&&distance<225){
  if((r202_evade_reference_draw(m)&1)&&!(behavior&0x800))return;
  if((r202_evade_reference_draw(m)&3)&&distance>16&&!paired)(void)r202_evade_reference_draw(m);
 }
}
static void check_r202_escort_evade(gh_enemy_actor*a,gh_game_title_player*player,gh_room_state*room,
 const gh_object_opacity_environment*opacity,const void*elf,size_t elf_size)
{
 uint8_t*p=a->entry.object.view.bytes;gh_game_init_state*init=a->entry.b.init;gh_boot_work*work=a->entry.b.work;
 C(word(p+0x2f4)==0x01000a00u);const size_t bytes=a->entry.object.view.size;
 uint8_t*saved=malloc(bytes);gh_game_init_state*original=malloc(sizeof(*init));C(saved&&original);memcpy(saved,p,bytes);*original=*init;
 const gh_actor_motion old=a->motion.motion;const gh_enemy_timers old_timers=a->timers;uint8_t player_saved[GH_TITLE_PLAYER_BYTES];memcpy(player_saved,player->view.bytes,sizeof(player_saved));const uint32_t tick=word((const uint8_t*)work+0x210);
 gh_scene_at_manager areas={0};C(!gh_scene_at_initialize_units_002c0f90(&areas,r202_escort_motion_scene,a->entry.b.room_heap,0x202,1));
 const gh_effect_create_bindings impact=*a->b.spawn_effect;
 gh_game_scene_aux profile={0};uint32_t clock=0;if(a->entry.request.entry_number==1){r202_escort_evade_fx_globals=(gh_effects_frame_globals){0};C(!gh_effects_frame_globals_from_elf(&r202_escort_evade_fx_globals,elf,elf_size));r202_escort_evade_fx_ran=1;}C(r202_escort_evade_fx_ran);
 const gh_effects_frame_bindings fx={.storage=impact.storage,.work=work,.init=init,.globals=&r202_escort_evade_fx_globals,.profile=&profile,.clock=r202_escort_evade_clock,.clock_context=&clock,.atan_coeff=a->b.atan_coeff,.actors=a->b.actors,.current_player=&player->view,.policy=GH_STATIC_BINARY32_REFERENCE};
 for(unsigned test=0;test<6;test++){
  memcpy(p,saved,bytes);*init=*original;a->motion.motion=old;a->timers=old_timers;memcpy(player->view.bytes,player_saved,sizeof(player_saved));a->motion.motion.b.sound=r202_escort_evade_sound;
  float target[4];memcpy(target,a->entry.object.view.alias_f0,16);const float yaw=field(p+0x104),reach=test==1?5.0f:1.0f;target[0]+=reach*sinf(yaw);target[2]+=reach*cosf(yaw);memcpy(player->view.alias_f0,target,16);memcpy(player->view.bytes+0x630,target,12);
  gh_game_mt_seed_0030f2b0(&init->random,test+1);unsigned moves=0,paused=0;
  for(unsigned frame=0;frame<100;frame++){
   if(test>=2){float follow[4];memcpy(follow,a->entry.object.view.alias_f0,16);const float y=field(p+0x104);follow[0]+=sinf(y);follow[2]+=cosf(y);memcpy(player->view.alias_f0,follow,16);memcpy(player->view.bytes+0x630,follow,12);}
   put((uint8_t*)work+0x210,tick+frame+1);gh_enemy202_move move={0};const gh_player_target_bindings targets={.pools=a->entry.b.pools,.actors=a->b.actors,.player=&player->view,.resolve=r202_opening_resolve,.context=a->entry.b.pools,.elf=elf,.elf_bytes=elf_size,.init=init};
   C(!gh_enemy202_move_bind_room_state(&move,room)&&!gh_enemy202_move_bind_opacity(&move,opacity)&&!gh_enemy202_move_bind_player_aux_698(&move,NULL)&&!gh_enemy202_move_bind_targets(&move,&targets)&&!gh_enemy202_move_bind_scene_jump(&move,&areas,r202_escort_motion_scene)&&!gh_enemy202_move_bind_impact(&move,&impact));
   const gh_game_mt tail_before=init->random;const unsigned paired_before=init->enemies[0x541],behavior_before=word(p+0x16d0);
   gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,a,&player->view,elf,elf_size);
   if (frame == 14) {
     gh_game_mt expected = tail_before;
     r202_evade_reference_tail(&expected, field(p + 0x618), paired_before, behavior_before);
     C(!memcmp(&expected, &init->random, sizeof(expected)));
     if (a->entry.request.entry_number == 2 && test == 4)
       C(init->random.index == 1);
   }
   fprintf(stderr,"ESCORT EVADE stamp%u test%u frame%u e%u pc%X state%X sub%u row%zX/%zX sample%g scale%g timer%g distance%g RNG%u\n",r202_opening_half(p+0x640),test,frame,status,move.frontier,word(p+0x2f4),move.substate67_stage,a->motion.motion.motion.offset,a->motion.motion.sequence_offset,field(p+0x430),field(p+0x604),field(p+0x600),field(p+0x618),init->random.index);
   if(status){
    C(move.frontier==0x273960);const gh_game_mt random=init->random;uint8_t*copy=malloc(bytes);C(copy);memcpy(copy,p,bytes);
    for(unsigned retry=0;retry<2;retry++)C(gh_enemy202_move_00208be0(&move,a,&player->view,elf,elf_size)==status&&move.frontier==0x273960&&!memcmp(copy,p,bytes)&&!memcmp(&random,&init->random,sizeof(random)));
    free(copy);paused++;break;
   }
   C(move.original_returned);moves++;
   if(frame==13){
    C(gh_r202_escort_evade_root(a->motion.motion.b.model,&a->entry.object.view));
    const gh_actor_motion bound=a->motion.motion;const uint32_t queue=word(p+0x3b8),mode=word(p+0x3b4),gate=p[0x410];
    for(unsigned bad=0;bad<8;bad++){
     if(!bad)a->motion.motion.original_call.candidate_offset++;if(bad==1)a->motion.motion.original_call.release_previous=0;
     if(bad==2)put(p+0x3b8,0x101);if(bad==3)put(p+0x3b4,0);if(bad==4)p[0x410]&=0x7f;
     if(bad==5)a->motion.motion.sequence_window=0;if(bad==6)a->motion.motion.sequence_time=0;if(bad==7)a->motion.motion.flags=0;
     C(!gh_r202_escort_evade_root(a->motion.motion.b.model,&a->entry.object.view));a->motion.motion=bound;put(p+0x3b8,queue);put(p+0x3b4,mode);p[0x410]=(uint8_t)gate;
    }
   }
   if(frame==13){unsigned found=0;for(unsigned slot=0;slot<256;slot++){gh_effect_emitter_view v={0};if(gh_effect_create_emitter_at(init==a->entry.b.init?a->entry.b.effects:NULL,slot,&v)||v.actor!=&a->entry.object.view||word(v.payload+0x18c)!=0x20058)continue;C(gh_effect_stamp19_death_part_is_bound(&v)&&v.part==a->entry.initialize.model.model.parts&&v.selector==v.actor);
     const uint64_t generation=a->entry.resource.source.generation;a->entry.resource.source.generation++;C(!gh_effect_stamp19_death_part_is_bound(&v));a->entry.resource.source.generation=generation;
     gh_effect_emitter_view copied=v;copied.serial++;C(!gh_effect_stamp19_death_part_is_bound(&copied));
     const gh_actor_motion_invocation original_call=a->motion.motion.original_call;a->motion.motion.original_call.candidate_offset++;C(gh_effect_stamp19_death_part_is_bound(&v));a->motion.motion.original_call=original_call;found++;}C(found==1);}
   if(frame>=13){gh_game_effects_frame step={0};gh_effect_status e=gh_game_effects_frame_update_0030f228(&step,&fx);if(e)fprintf(stderr,"EVADE FX frame%u e%u pc%X emitter%u esp%u\n",frame,e,step.frontier,step.emitter_index,step.esp_index);C(!e);}

   if(frame==0)C(word(p+0x2f4)==0x01010a00u&&a->motion.motion.motion.offset==word(a->entry.resource.bytes+0x15a4)&&a->motion.motion.sequence_offset==word(a->entry.resource.bytes+0x15a8)&&word(p+0x604)==0x3f800000&&word(p+0x600)==0x40400000&&a->motion.motion.original_call.flags==0x40&&a->motion.motion.original_call.blend_frames==3&&a->motion.motion.original_call.release_previous);
   if(frame==1){
    const gh_actor_motion bound=a->motion.motion;const gh_object_view resource=a->entry.resource;const gh_enemy_request request=a->entry.request;const unsigned occurrence=a->entry.initialize.model.occurrence;
    const uint32_t sample=word(p+0x430);const gh_game_mt random=init->random;
    for(unsigned bad=0;bad<10;bad++){
     if(bad==0)a->motion.motion.original_call.candidate_offset++;if(bad==1)a->motion.motion.original_call.release_previous=0;
     if(bad==2)a->motion.motion.original_call.flags=0;if(bad==3)a->motion.motion.original_call.blend_frames=10;
     if(bad==4)a->motion.motion.original_call.start_frame_bits=0x40a00000;if(bad==5)a->entry.resource.source.generation++;
     if(bad==6)a->entry.request.flags^=1;if(bad==7)a->entry.initialize.model.occurrence=1;if(bad==8)put(p+0x6f0,1);if(bad==9)p[0x17c3]=1;
     gh_enemy202_move rejected={0};C(!gh_enemy202_move_bind_room_state(&rejected,room)&&!gh_enemy202_move_bind_opacity(&rejected,opacity));
     for(unsigned retry=0;retry<2;retry++){gh_actor_motion_status e=gh_enemy202_move_00208be0(&rejected,a,&player->view,elf,elf_size);C(e&&rejected.frontier==0x214de0&&!rejected.original_returned&&word(p+0x430)==sample&&!memcmp(&random,&init->random,sizeof(random)));}
     a->motion.motion=bound;a->entry.resource=resource;a->entry.request=request;a->entry.initialize.model.occurrence=occurrence;put(p+0x6f0,0);p[0x17c3]=0;
    }
   }
   if(frame&&word(p+0x2f4)!=0x01010a00u)break;
  }
  for(unsigned drain=0;drain<100;drain++){int live=0;C(!gh_effect_create_actor_has_live_refs(a->entry.b.effects,&a->entry.object.view,&live));if(!live)break;gh_game_effects_frame step={0};gh_effect_status e=gh_game_effects_frame_update_0030f228(&step,&fx);if(e)fprintf(stderr,"EVADE FX drain%u e%u pc%X\n",drain,e,step.frontier);C(!e);if(drain==99)C(0);}
  /* Original 21549C now follows the successful 273960 ray. The second
   * escort with seed 5 takes the unobstructed escape and retains action 13. */
  C(moves == 15 && !paused);
  if (a->entry.request.entry_number == 2 && test == 4) {
    C(word(p + 0x2f4) == 0x1300 && word(p + 0x16c0) == 0x42f00000 && word(p + 0x16c4) == 14);
    C((word(p + 0x16d4) & 0x800) && !word(p + 0x16e0));
    C(isfinite(field(p + 0x16b0)) && isfinite(field(p + 0x16b4)) && isfinite(field(p + 0x16b8)));
  } else
    C(!word(p + 0x2f4));
  fprintf(stderr, "ESCORT EVADE END stamp%u test%u moves%u paused%u state%X\n",
          r202_opening_half(p + 0x640), test, moves, paused, word(p + 0x2f4));
 }
 memcpy(p,saved,bytes);*init=*original;a->motion.motion=old;a->timers=old_timers;memcpy(player->view.bytes,player_saved,sizeof(player_saved));put((uint8_t*)work+0x210,tick);free(saved);free(original);C(!gh_scene_at_units_release(&areas));
 printf("PASS R202205 stamp%u native265808to0A1/15A4root/real58:2/nativeESP1A/drain/original215460exit/ray273960escape\n",r202_opening_half(p+0x640));
}
#endif
