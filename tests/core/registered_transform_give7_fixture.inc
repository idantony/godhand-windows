/* Post-Take Give7 component, not a synthetic collision or room replay.
 * The issued own220 owner, MD0/IK, camera, HitAreas and Move tail are real. */
typedef struct {
 const gh_enemy_entry *entry;unsigned attempts,completed;int pending;
 gh_motion_sound_request cue;
} transform_give7_sound_probe;
static gh_actor_motion_status transform_give7_sound(void *context,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 transform_give7_sound_probe *p=context;
 TM_CHECK(cue->actor&&cue->actor->bytes==p->entry->object.view.bytes&&
   cue->model==&p->entry->initialize.model.model&&
   (cue->actor==&p->entry->object.view||cue->actor==&cue->model->root));
 ++p->attempts;*handle=0;
 if(!p->pending){p->cue=*cue;p->pending=1;*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 TM_CHECK(cue->bank==p->cue.bank&&cue->program==p->cue.program&&cue->sequence_owner==p->cue.sequence_owner);
 p->pending=0;++p->completed;*handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}
#include "game_enemy_counter_timer.h"

static void transform_give7_component(gh_enemy_entry *e,gh_actor_motion *motion,
 gh_enemy_devil_finish *finish,const gh_enemy_actor_bindings *b,const gh_effect_create_bindings *effects)
{
 if(e->request.flags)return;
 TM_CHECK(e->b.boot_elf&&e->b.boot_elf_bytes>=0x43e374-0xff000&&
    word(e->b.boot_elf+(0x43d8d0-0xff000))==0x24c028&&
    word(e->b.boot_elf+(0x43e370-0xff000))==0x24e918);
 TM_CHECK(gh_enemy_entry_has_registered_transform_resource(e)&&motion->b.model==&e->initialize.model.model&&
   motion->b.model->motion_owner==motion&&motion->b.resource==e->resource.bytes&&
   finish->hitareas.created[0]&&!finish->hitareas.units[0].fallback&&motion->b.ik_globals==b->ik);
 uint8_t *a=e->object.view.bytes,saved[GH_EM202_BYTES];memcpy(saved,a,sizeof(saved));
 const gh_actor_motion original_motion=*motion;const gh_game_mt original_random=e->b.init->random;
 uint8_t original_heat[sizeof(e->b.init->heat)];memcpy(original_heat,e->b.init->heat,sizeof(original_heat));
 const gh_core_save_view original_save=e->b.save;const int16_t original_room=e->b.work->room;
 const uint32_t work_flags=word((uint8_t*)e->b.work+0x5e4);
 const uint8_t busy=e->b.init->enemies[0x53c];e->b.init->enemies[0x53c]=1;
 uint8_t save[0x20]={0};e->b.save=(gh_core_save_view){save,sizeof(save)};e->b.work->room=0x102;
 tf_put((uint8_t*)e->b.work+0x5e4,work_flags&~0x20000000u);
 gh_effect_create_bindings active=*effects;active.storage.actor_match=gh_effect_create_actor_match;
 active.storage.context=active.storage.effects;effects=&active;
 gh_enemy_actor_bindings bindings=*b;float rate=1;bindings.canonical_rate=&rate;
 const gh_enemy_move_actor runtime={e,&bindings,&finish->nodes,&finish->hitareas,motion,&finish->timers};
 _Alignas(16) uint8_t player_bytes[0x15f8]={0};tf_put(player_bytes+0x548,0x00640064);
 gh_title_player_view player={.bytes=player_bytes,.size=sizeof(player_bytes),.alias_f0=player_bytes+0xf0};
 gh_hitarea_object *body=&finish->hitareas.units[0];
 gh_collision_solid_unit *unit=b->solids->native_units;
 while(unit&&unit->object->bytes!=a)unit=unit->next;
 TM_CHECK(unit&&unit->spheres&&unit->spheres->constructed);
 const uint32_t solid_flags=word((uint8_t*)unit->spheres->allocation.pointer+8);
 uint8_t original_body[0x64];memcpy(original_body,body->bytes,sizeof(original_body));
 gh_title_player_view *last=e->b.init->hitarea_native->last_hit_actors[body->index];
 e->b.init->hitarea_native->last_hit_actors[body->index]=&player;
 gh_game_pl_camera camera={0};gh_game_camera *prior_camera=e->b.init->active_camera;
 TM_CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&e->b.init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 e->b.init->active_camera=camera.identity;
 float eye[4];memcpy(eye,e->object.view.alias_f0,16);eye[1]+=4;eye[3]=1;
 float target[4];memcpy(target,eye,16);target[2]+=3;
 memcpy(camera.fields+0x210,eye,16);memcpy(camera.fields+0x200,target,16);
 gh_object_opacity_environment opacity={e->b.init,&camera,&player,1};
 original_motion_release_fixture release={effects,&e->object.view,0,0,0};
 transform_give7_sound_probe sound={.entry=e};unsigned frames=0,pauses=0,cases=0,timer_cases=0;uint32_t pc=0;
 for(unsigned enhanced=0;enhanced<4;enhanced++)for(unsigned heat=0;heat<(enhanced?1u:2u);heat++)for(unsigned power=0;power<2;power++)
 for(unsigned mirror=0;mirror<2;mirror++)for(unsigned parity=0;parity<(enhanced?1u:2u);parity++){
  memcpy(a,saved,sizeof(saved));
  TM_CHECK(!original_devil_previous_sequence(motion,effects)); /* Actual oldSEQ, not forgotten metadata. */
  motion->b.effect=original_motion_release;motion->b.context=&release;
  motion->b.sound=transform_give7_sound;motion->b.sound_context=&sound;
  e->b.init->heat[0x10]=(uint8_t)heat;
  /* Give2A after Heat ends enters the same C1 front reaction with positive stun. */
  const int exhaustion=enhanced==2;
  const int rear=enhanced==3;
  e->b.work->room=rear?0x105:exhaustion?0x100:0x102;
  const uint32_t received_power=exhaustion?5u:(enhanced?12u:heat?9u:6u)*(power+1);
  const uint16_t hp=death_half(a+0x54a);TM_CHECK(hp>received_power);
  tf_put(a+0x17ac,hp);memcpy(a+0x54a,&(uint16_t){(uint16_t)(hp-received_power)},2);
  tf_put(a+0x2f4,enhanced?0x0101:1);tf_put(a+0x17b4,received_power);
  memcpy(body->bytes+0x46,&(uint16_t){exhaustion?0x2a:rear?0x12:7},2);tf_put(body->bytes+0x4c,exhaustion?5u:rear?12u:6u*(power+1));
  memcpy(player_bytes+0x3ac,&(uint16_t){enhanced==1?0x100:0},2);
  a[0x622]=(uint8_t)heat;
  a[0x17c3]=(uint8_t)mirror;a[0x621]=0;tf_put(a+0x104,0);
  tf_put(a+0x16c0,0);tf_put(a+0x1734,0);tf_put(a+0x738,0);tf_put(a+0x16ec,0);
  tf_put(a+0x760,0);tf_put(a+0x768,0);tf_put(a+0x17cc,exhaustion?0x42700000u:0);tf_put(a+0x6ec,0);
  tf_put(a+0x5a8,0x3f800000);tf_put(a+0x618,0x41100000);
  memcpy(player.alias_f0,e->object.view.alias_f0,16);
  float position[3];memcpy(position,player.alias_f0,12);position[0]+=(mirror?-1.0f:1.0f)*(power?1.5f:0.0f);position[2]+=rear?-2.f:2.f;
  memcpy(player.alias_f0,position,12);
  gh_game_mt expected;uint32_t draw=0;unsigned seed=0;
  do{gh_game_mt_seed_0030f2b0(&expected,seed++);TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));}
  while(!enhanced&&(draw&1u)!=parity&&seed<1000);
  TM_CHECK(seed<1000);gh_game_mt_seed_0030f2b0(&e->b.init->random,seed-1);
  if(enhanced)expected=e->b.init->random;
  const size_t row=rear?0x540:enhanced?0x1d08:(draw&1u)?0x1cf8:0x1d00;
  const gh_game_mt initial_random=e->b.init->random;
  if(!cases){
   const gh_object_view resource=e->resource;const gh_enemy_devil_entry *owner=e->transform_owner;
   const gh_actor_motion bound=*motion;uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));
   for(unsigned bad=0;bad<4;bad++){
    if(bad==0)e->resource.source.generation++;if(bad==1)e->transform_owner=NULL;
    if(bad==2)motion->b.borrowed_resource_handle=1;if(bad==3)e->resource.file_extent=0;
    const gh_actor_motion rejected=*motion;gh_enemy202_move move={.stage=8,.impact_bindings=*effects,
      .player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
    TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
      !memcmp(before,a,sizeof(before))&&!memcmp(&rejected,motion,sizeof(rejected))&&
      !memcmp(&initial_random,&e->b.init->random,sizeof(initial_random)));
    e->resource=resource;e->transform_owner=owner;*motion=bound;
   }
  }
  TM_CHECK(!gh_collision_solid_set_enabled_001351d8(b->solids,&e->object.view,1,&pc));
  unsigned count=0;int timer_crossed=0;uint32_t wait=0;
  do{
   gh_enemy202_move move={.stage=8,.impact_bindings=*effects,.player_aux_698_known=1,
    .devil_selector=transform_reaction_unused_selector};
   gh_game_action_buttons offer={0};
   if(exhaustion&&count==1){
    gh_game_action_buttons_reset_001f72c0(&offer);move.grab_buttons=&offer;
    e->b.init->enemies[0x53c]=0;
    memcpy(player.alias_f0,e->object.view.alias_f0,12);
    float z;memcpy(&z,player.alias_f0+8,4);z-=1;memcpy(player.alias_f0+8,&z,4);
   }
   TM_CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
   gh_actor_motion_status status=gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
   while(status==GH_ACTOR_MOTION_CALLEE&&move.frontier==0x2cba48){
    const uint32_t sample=word(a+0x430),tracking=word(a+0x5f0);const gh_game_mt paused=e->b.init->random;
    if(!count&&move.state1_phase==8)TM_CHECK(!memcmp(&expected,&paused,sizeof(expected)));
    status=gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
    if(status&&move.frontier==0x2cba48)TM_CHECK(word(a+0x430)==sample&&word(a+0x5f0)==tracking);
    ++pauses;
   }
   if(status)fprintf(stderr,"TRANSFORM_GIVE7 enhanced%u power%u mirror%u parity%u frame%u status%u pc%08X phase%u state%08X\n",
    enhanced,power,mirror,parity,count,status,move.frontier,move.state1_phase,word(a+0x2f4));
   TM_CHECK(!status&&move.original_returned&&!move.enemy&&move.dispatch_pc==0x24c0f0&&
    move.pending_ai_pc==(enhanced?0x24da80u:0x24c3c8u));
   TM_CHECK(motion->motion.offset==word(e->resource.bytes+row)&&motion->sequence_offset==word(e->resource.bytes+row+4)&&
    motion->original_call.complete&&motion->original_call.release_previous&&!motion->original_call.start_frame_bits&&
    motion->original_call.blend_frames==2&&motion->original_call.flags==(mirror*2u|(rear?0x40u:0u)));
   if(rear){
    if(!count){
     for(unsigned draw_index=0;draw_index<3;draw_index++)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
    }
    TM_CHECK(word(a+0x2f4)==0x30101&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
   }
   if(!count)TM_CHECK(move.substate67_motion.complete&&move.substate67_motion.current==motion&&
     move.substate67_motion.release_previous&&move.substate67_motion.motion_offset==motion->motion.offset);
   if(!enhanced)TM_CHECK(death_half(a+0x434)&8u);
   if(!count)fprintf(stderr,"GIVE7_FADE duration%08X alpha%08X solid%08X\n",word(a+0x1704),word(a+0x24c),word((uint8_t*)unit->spheres->allocation.pointer+8));
   /* Bodyfinish also applies its real opacity update after the fade prefix. */
   if(!count)TM_CHECK(word(a+0x1704)==0x3f7ae147u&&word(a+0x24c)>0&&word(a+0x24c)<=0x3f800000u&&
     !(word((uint8_t*)unit->spheres->allocation.pointer+8)&1u));
   if(!word(a+0x5f4))timer_crossed=1;
   if(exhaustion){
    const float timer=14.0f-(float)count;uint32_t timer_bits;memcpy(&timer_bits,&timer,4);
    if(count==1){
     TM_CHECK(offer.entries[0].callback_id10==0x2dd270&&offer.entries[0].callback_argument==a&&offer.entries[0].life==0x12);
     e->b.init->enemies[0x53c]=1;memcpy(player.alias_f0,position,12);
    }
    TM_CHECK(word(a+0x16d0)&0x80u);
    if(!count){
     TM_CHECK(move.stun_effect_create.complete&&move.stun_effect_create.count==2);
     const gh_title_player_view copy=e->object.view;gh_effect_create_call denied={0};
     TM_CHECK(gh_effect_create_registered_transform_stun_part4_00306900(&denied,&copy,motion->b.model)==GH_EFFECT_UNSUPPORTED&&!denied.active);
    }
    if(!count){wait=word(a+0x5f4);TM_CHECK(wait>=59&&wait<=103);}
    TM_CHECK(count<15&&!death_half(a+0x568)&&word(a+0x600)==timer_bits&&
     wait>=count&&word(a+0x5f4)==wait-count&&word(a+0x2f4)==(count==14?0xf01u:0x10101u));
   }
   if((!cases||exhaustion||rear)&&!count){
    const gh_actor_motion bound=*motion;uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));
    const gh_game_mt after=e->b.init->random;
    for(unsigned bad=0;bad<4;bad++){
     if(bad==0)motion->original_call.release_previous=0;if(bad==1)motion->original_call.blend_frames=3;
     if(bad==2)motion->motion.offset=word(e->resource.bytes+(exhaustion?0x1cf8:0x1d08));
     if(bad==3)motion->original_call.candidate_offset++;
     const gh_actor_motion refused=*motion;gh_enemy202_move reject={.stage=8,.impact_bindings=*effects,
       .player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
     TM_CHECK(gh_enemy_devil_move_00208be0(&reject,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
      !memcmp(before,a,sizeof(before))&&!memcmp(&refused,motion,sizeof(refused))&&!memcmp(&after,&e->b.init->random,sizeof(after)));
     *motion=bound;
    }
   }
   ++count;++frames;
  }while(rear?count<3:(death_half(a+0x2f4)==(enhanced?0x0101:1))&&count<200);
  TM_CHECK(count>2&&count<200&&!sound.pending);
  if (rear) {
    /* Actual rear540; enter the bounded post-counter chooser continuation.
    * The signed grab counter returns zero before any attack draw. */
    uint8_t actor_before[GH_EM202_BYTES];
    memcpy(actor_before, a, sizeof(actor_before));
    const gh_actor_motion issued = *motion;
    const gh_game_mt next = e->b.init->random;
    const uint8_t delay = e->b.init->enemies[0x53b], evade = e->b.init->enemies[0x53d];
    const uint8_t inhibit = e->b.init->enemies[0x5b5];
    const uint8_t delays[] = {0, 60, 255};
    for (unsigned v = 0; v < sizeof(delays); v++) {
      memcpy(a, actor_before, sizeof(actor_before));
      e->b.init->enemies[0x53b] = delays[v];
      e->b.init->enemies[0x53d] = 0;
      e->b.init->enemies[0x5b5] = 0;
      gh_enemy202_move choose = {.stage = 8,
                                 .state1_phase = 26,
                                 .dispatch_pc = 0x24c0f0,
                                 .pending_ai_pc = 0x24da80,
                                 .wait_resource = e->resource.source,
                                 .impact_bindings = *effects,
                                 .player_aux_698_known = 1,
                                 .devil_selector = transform_reaction_unused_selector};
      TM_CHECK(!gh_enemy202_move_bind_opacity(&choose, &opacity));
      const gh_actor_motion_status rc =
          gh_enemy_devil_move_00208be0(&choose, &runtime, &player, e->b.boot_elf, e->b.boot_elf_bytes);
      if (rc)
        fprintf(stderr, "REAR540 chooser mirror%u delay%u pc%X phase%u\n", mirror, delays[v],
                choose.frontier, choose.state1_phase);
      TM_CHECK(!rc && choose.original_returned && !choose.substate67_motion.active &&
               motion->motion.offset == issued.motion.offset &&
               motion->sequence_offset == issued.sequence_offset &&
               motion->flags == (0x40u | 2u * mirror) && !memcmp(&next, &e->b.init->random, sizeof(next)));
    }
    memcpy(a, actor_before, sizeof(actor_before));
    motion->original_call.candidate_offset++;
    gh_enemy202_move denied = {.stage = 8,
                               .state1_phase = 26,
                               .dispatch_pc = 0x24c0f0,
                               .pending_ai_pc = 0x24da80,
                               .wait_resource = e->resource.source,
                               .impact_bindings = *effects,
                               .player_aux_698_known = 1,
                               .devil_selector = transform_reaction_unused_selector};
    TM_CHECK(!gh_enemy202_move_bind_opacity(&denied, &opacity));
    TM_CHECK(gh_enemy_devil_move_00208be0(&denied, &runtime, &player, e->b.boot_elf, e->b.boot_elf_bytes) &&
             !denied.substate67_motion.active && !memcmp(&next, &e->b.init->random, sizeof(next)));
    motion->original_call.candidate_offset--;
    /* Same real540 source, now at24ECDC's selected recovery arm.
    * It must reach the existing274238 callee, retain C1, and consume
    * exactly its timer draw; retrying the completed Move adds none. */
    memcpy(a, actor_before, sizeof(actor_before));
    gh_game_mt counter_expected = next;
    uint32_t expected_delay = word(a + 0x173c), counter_pc = 0;
    TM_CHECK(!word(save + 0x1c)); /* This fixture's ordinary rank-one save. */
    if (!(word(a + 0x16d0) & 0x2000u))
      TM_CHECK(!gh_enemy_counter_delay_00274238(
          gh_enemy_counter_profile_00274238(e->b.boot_elf, e->b.boot_elf_bytes, word(a + 0x564)), 1,
          &counter_expected, &expected_delay, &counter_pc));
    gh_enemy202_move recover = {.stage = 8,
                                .state1_phase = 36,
                                .dispatch_pc = 0x24c0f0,
                                .pending_ai_pc = 0x24da80,
                                .wait_resource = e->resource.source,
                                .impact_bindings = *effects,
                                .player_aux_698_known = 1,
                                .devil_selector = transform_reaction_unused_selector};
    TM_CHECK(!gh_enemy202_move_bind_opacity(&recover, &opacity));
    for (unsigned retry = 0; retry < 2; retry++)
      TM_CHECK(
          !gh_enemy_devil_move_00208be0(&recover, &runtime, &player, e->b.boot_elf, e->b.boot_elf_bytes) &&
          recover.original_returned && word(a + 0x2f4) == 0x6900 && word(a + 0x173c) == expected_delay &&
          motion->motion.offset == issued.motion.offset &&
          motion->sequence_offset == issued.sequence_offset && !recover.substate67_motion.active &&
          !memcmp(&counter_expected, &e->b.init->random, sizeof(counter_expected)));
    e->b.init->random = next;
    memcpy(a, actor_before, sizeof(actor_before));
    motion->original_call.release_previous = 0;
    gh_enemy202_move bad_recovery = {.stage = 8,
                                     .state1_phase = 36,
                                     .dispatch_pc = 0x24c0f0,
                                     .pending_ai_pc = 0x24da80,
                                     .wait_resource = e->resource.source,
                                     .impact_bindings = *effects,
                                     .player_aux_698_known = 1,
                                     .devil_selector = transform_reaction_unused_selector};
    TM_CHECK(!gh_enemy202_move_bind_opacity(&bad_recovery, &opacity));
    TM_CHECK(gh_enemy_devil_move_00208be0(&bad_recovery, &runtime, &player, e->b.boot_elf,
                                          e->b.boot_elf_bytes) &&
             !bad_recovery.substate67_motion.active && !memcmp(&next, &e->b.init->random, sizeof(next)));
    motion->original_call.release_previous = 1;
    e->b.init->enemies[0x53b] = delay;
    e->b.init->enemies[0x53d] = evade;
    e->b.init->enemies[0x5b5] = inhibit;
    memcpy(a, actor_before, sizeof(actor_before));
  }
  if(exhaustion){
   TM_CHECK(count==15);
   /* The outer scheduler owns +17CC. Cross zero between component calls
    * and exercise both 2580B8 bindings, effect release and the 2705D8 tail. */
   for(unsigned step=0;step<18;step++){
    if(step==2)tf_put(a+0x17cc,0);
    if(step==17)tf_put(a+0x16c0,0x42c80000);
    if(step==0||step==1||step==3||step==4){
     const gh_actor_motion saved_call=*motion;
     motion->original_call.candidate_offset++;
     gh_enemy202_move invalid={.stage=8,.impact_bindings=*effects,.player_aux_698_known=1,
       .devil_selector=transform_reaction_unused_selector};
     const gh_game_mt seed_before=e->b.init->random;
     const uint32_t packed=word(a+0x2f4),clock=word(a+0x600);
     TM_CHECK(gh_enemy_devil_move_00208be0(&invalid,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
       !invalid.substate67_motion.active&&packed==word(a+0x2f4)&&clock==word(a+0x600)&&
       !memcmp(&seed_before,&e->b.init->random,sizeof(seed_before)));
     *motion=saved_call;
    }
    gh_enemy202_move recover={.stage=8,.impact_bindings=*effects,.player_aux_698_known=1,
      .devil_selector=transform_reaction_unused_selector};
    TM_CHECK(!gh_enemy202_move_bind_opacity(&recover,&opacity));
    gh_actor_motion_status result=gh_enemy_devil_move_00208be0(&recover,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
    while(result==GH_ACTOR_MOTION_CALLEE&&recover.frontier==0x2cba48){
     ++pauses;result=gh_enemy_devil_move_00208be0(&recover,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
    }
    const size_t offset=step<3?0x5f0:0x1bc0;
    if(result)fprintf(stderr,"DEVIL_STUN step%u mirror%u result%u pc%08X phase%u sub%u state%08X\n",
      step,mirror,result,recover.frontier,recover.state1_phase,recover.substate67_stage,word(a+0x2f4));
    TM_CHECK(!result&&recover.original_returned&&!recover.enemy&&recover.pending_ai_pc==0x2580b8&&
      motion->motion.offset==word(e->resource.bytes+offset)&&motion->sequence_offset==word(e->resource.bytes+offset+4)&&
      motion->original_call.release_previous&&motion->original_call.blend_frames==(step<3?3:10)&&
      motion->flags==mirror*2&&!!(word(a+0x16d0)&0x80u)==(step<2));
    TM_CHECK(word(a+0x2f4)==(step<2?0x10f01u:step==2?0x80f01u:step<17?0x90f01u:0x1300u));
    ++frames;
   }
  }
  timer_cases+=(unsigned)timer_crossed;
  gh_actor_motion_call end={0};TM_CHECK(!gh_actor_motion_call_open_release_002a84a8(&end,motion,original_motion_release,&release)&&
    !gh_actor_motion_call_release_step_002a84a8(&end));
  ++cases;
 }
 TM_CHECK(sound.completed&&sound.attempts==2*sound.completed&&pauses==sound.completed);
 printf("PASS issued own220 post-Take: %u normal/Heat/enhanced/Give2A/rear power5/6/9/12/18/24 direction/mirror/parity cases, %u full Move frames, %u callback pauses, %u timer-zero cases, positive fade/solid disable and real camera/HitAreas/IK; resource/owner/bound-row rejects\n",cases,frames,pauses,timer_cases);
 *motion=original_motion;memcpy(a,saved,sizeof(saved));e->b.init->random=original_random;e->b.save=original_save;
 e->b.work->room=original_room;e->b.init->active_camera=prior_camera;
 memcpy(e->b.init->heat,original_heat,sizeof(original_heat));
 TM_CHECK(!gh_collision_solid_set_enabled_001351d8(b->solids,&e->object.view,(solid_flags&1u)!=0,&pc));
 e->b.init->hitarea_native->last_hit_actors[body->index]=last;e->b.init->enemies[0x53c]=busy;
 memcpy(body->bytes,original_body,sizeof(original_body));
 tf_put((uint8_t*)e->b.work+0x5e4,work_flags);
}
