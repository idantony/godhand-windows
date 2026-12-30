/* Genuine R206 initial EMS actors; only the local Move input state and
 * seed are controlled. All resource/model/manager identities are real. */
static gh_actor_motion_status r206_evade_effect(void*opaque,const gh_title_player_view*a,int32_t kind,uint32_t mode,uint32_t*pc)
{unsigned slot=0;gh_effect_status e=gh_game_effect_release_00306200(opaque,a,kind,mode,pc,&slot);return e?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;}
#include "game_actor_sequence.h"
/* Cue isolation only: require the existing exact pendingSEQ proof, including
 * original normalization/variation. No production audio domain is expanded. */
static gh_actor_motion_status r206_evade_sound(void*opaque,const gh_motion_sound_request*q,uint32_t*h,uint32_t*pc)
{
 unsigned*c=opaque;C(q&&q->model&&q->actor&&q->actor->bytes==q->model->root.bytes);
 if(q->sequence_owner){
  gh_sequence_sound_proof proof;C(gh_actor_motion_sequence_sound_proof(q,&proof)&&
   proof.model==q->model&&proof.resource==q->model->enemy_entry->resource.bytes&&
   proof.resource_bytes==5574336&&q->sequence_owner==q->model->motion_owner);
 }else{C(q->bank==1&&(q->program==10||q->program==11)&&q->actor==&q->model->enemy_entry->object.view);(*c)++;}
 *h=0;*pc=0;return GH_ACTOR_MOTION_OK;
}
#include "r206_creep_fixture.inc"
static void verify_r206_evade(gh_enemy_ems_live*live,const gh_enemy_actor_bindings*b,const gh_bundle*room,const void*elf,size_t elf_size)
{
 gh_boot_work*work=b->entry.work;gh_game_init_state*init=b->entry.init;uint32_t pc=0;unsigned vectors=0,total_frames=0,total_direct=0;
 gh_game_title_player player={0};int present=0;C(!gh_game_player_construct_00312f00(&player,b->entry.pools,work,&present)&&present);put(player.view.bytes+0x548,0x00640064);
 gh_scene_nearcheck nav={0};gh_scene_at_manager areas={0};gh_bundle_entry pfd;C(!gh_bundle_find(room,"PFD",0,&pfd)&&!gh_scene_nearcheck_bind_0031c1d0(&nav,&pfd)&&!gh_scene_at_initialize_units_002c0f90(&areas,room,b->entry.room_heap,0x206,1));
 gh_game_pl_camera camera={0};gh_game_camera*previous_camera=init->active_camera;C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=camera.identity;gh_object_opacity_environment opacity={init,&camera,&player.view,1};
 const gh_effect_release_bindings storage={b->entry.effects,b->entry.effects->esp_storage,b->entry.effects->emitter_storage,b->entry.effects->esp_storage_bytes,b->entry.effects->emitter_storage_bytes,gh_effect_create_actor_match,b->entry.effects};
 for(unsigned actor=0;actor<5;actor++){
  gh_enemy_actor*enemy=live[actor].enemy202;gh_actor_motion*m=&enemy->motion.motion;uint8_t*p=live[actor].actor->view.bytes;const size_t bytes=live[actor].actor->view.size;uint8_t*saved=malloc(bytes);C(saved);memcpy(saved,p,bytes);const gh_actor_motion original=*m;const gh_game_mt initial=init->random;
  unsigned sounds=0;m->b.effect=r206_evade_effect;m->b.context=(void*)&storage;m->b.sound=r206_evade_sound;m->b.sound_context=&sounds;
  const gh_actor_motion controlled=*m;
  const float*from=(const float*)live[actor].actor->view.alias_f0;const float to[4]={from[0],from[1],from[2]+7,1};memcpy(player.view.alias_f0,to,16);memcpy(player.view.bytes+0x630,to,12);memcpy(camera.fields+0x200,from,12);memcpy(camera.fields+0x210,to,12);
  /* Run the real appearance-zero binding on each of the initial unarmed
   * placements. Enter the shared chooser at the point after the entry draw. */
  const unsigned idle_row = actor ? 0x98 : 0x1eac;
  put(p + 0x618, 0x42440000);
  gh_enemy202_move entering = {.stage = 10, .pending_ai_pc = 0x20fbb8};
  C(!gh_enemy202_move_bind_navigation(&entering, &nav) &&
    !gh_enemy202_move_bind_scene_jump(&entering, &areas, room) &&
    !gh_enemy202_move_bind_opacity(&entering, &opacity));
  gh_actor_motion_status issued = gh_enemy202_move_00208be0(&entering, enemy, &player.view, elf, elf_size);
  if (issued)
    fprintf(stderr, "R206 initial actor%u status%d pc%X stage%u state%X\n", actor, issued,
            entering.frontier, entering.substate67_stage, word(p + 0x2f4));
  C(!issued && entering.original_returned && m->original_call.release_previous &&
    !m->original_call.blend_frames && m->motion.offset == word(m->b.resource + idle_row) &&
    m->sequence_offset == word(m->b.resource + idle_row + 4));
  put(p + 0x2f4, 0x20100);
  p[0x1864] = 0;
  const gh_actor_motion entry_clip = *m;
  const gh_game_mt on_choice = init->random;
  for (unsigned bad = 0; bad < 4; bad++) {
    if (!bad)
      m->original_call.candidate_offset++;
    if (bad == 1)
      m->original_call.blend_frames = 10;
    if (bad == 2)
      m->original_call.release_previous = 0;
    if (bad == 3)
      m->b.borrowed_resource_handle = 1;
    gh_enemy202_move reject = {.stage = 10, .pending_ai_pc = 0x20fbb8, .substate67_stage = 93};
    C(gh_enemy202_move_00208be0(&reject, enemy, &player.view, elf, elf_size) ==
          GH_ACTOR_MOTION_UNSUPPORTED &&
      reject.frontier == 0x2705d8 && word(p + 0x2f4) == 0x20100 &&
      !memcmp(&on_choice, &init->random, sizeof(on_choice)));
    *m = entry_clip;
  }
  gh_enemy202_move choice = {.stage = 10, .pending_ai_pc = 0x20fbb8, .substate67_stage = 93};
  C(!gh_enemy202_move_bind_navigation(&choice, &nav) &&
    !gh_enemy202_move_bind_scene_jump(&choice, &areas, room) &&
    !gh_enemy202_move_bind_opacity(&choice, &opacity));
  gh_actor_motion_status selected = gh_enemy202_move_00208be0(&choice, enemy, &player.view, elf, elf_size);
  if (selected)
    fprintf(stderr, "R206 choice actor%u status%d pc%X stage%u state%X\n", actor, selected, choice.frontier,
            choice.substate67_stage, word(p + 0x2f4));
  C(!selected && choice.original_returned && word(p + 0x2f4) != 0x20100 &&
    !memcmp(&on_choice, &init->random, sizeof(on_choice)));
  memcpy(p, saved, bytes);
  *m = controlled;
  init->random = initial;
  put(p+0x2f4,0x6b00);p[0x17c3]=0;put(p+0x16d0,0x04008000);put(p+0x16d4,0x08000000);const gh_game_mt before=init->random;
  for(unsigned bad=0;bad<8;bad++){
   const uint32_t flags=enemy->entry.request.flags;const uint64_t generation=enemy->entry.resource.source.generation;
   if (!bad)
     m->b.borrowed_resource_handle = 1;
   if (bad == 1)
     enemy->entry.resource.source.generation++;
   if (bad == 2)
     enemy->entry.request.flags ^= 1;
   if (bad == 3)
     p[0x2f7] = 1;
   if (bad == 4)
     p[0x17c3] = 2;
   if (bad == 5)
     put(p + 0x6ec, 1);
   if (bad == 6)
     enemy->timers.room_weapon_handle = 1;
   if (bad == 7)
     p[0x2f6] = 2;
   gh_enemy202_move reject={.stage=10,.pending_ai_pc=0x23b968};C(gh_enemy202_move_00208be0(&reject,enemy,&player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&reject.frontier==0x23b968&&!reject.substate67_motion.active&&!memcmp(&before,&init->random,sizeof(before)));
   *m=controlled;enemy->entry.request.flags=flags;enemy->entry.resource.source.generation=generation;p[0x2f7]=p[0x17c3]=p[0x2f6]=0;put(p+0x6ec,0);enemy->timers.room_weapon_handle=0;
  }
  const unsigned count=actor?5:2;static const unsigned defaults[]={0x3c4,0x3cc,0x3d4,0x3dc,0x3ec};
  for(unsigned choice=0;choice<count;choice++){
   memcpy(p,saved,bytes);*m=controlled;put(p+0x2f4,0x6b00);p[0x17c3]=0;put(p+0x16d0,0x04008000);put(p+0x16d4,0x08000000);p[0x1864]=1;
   gh_game_mt expected;uint32_t draw=0;for(unsigned seed=0;;seed++){C(seed<256);gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;C(!gh_game_mt_next_0030f348(&expected,&draw));if((actor?draw%5:draw&1)==choice)break;}
   const size_t row=actor?defaults[choice]:0x1f98+8*choice;
   /* 276468 is common to the default and two-row selectors. */
   const unsigned mirror = choice & 1u;
   p[0x17c3] = (uint8_t)mirror;
   /* Use the same owner and directory outside its scripted level. */
   gh_boot_work *host = enemy->entry.b.work;
   const int16_t prior_room = host->room;
   const uint16_t origin = enemy->entry.entry_room;
   host->room = 0x5fa;
   enemy->entry.entry_room = (uint16_t)host->room;
   const size_t mot = word(m->b.resource + row), seq = word(m->b.resource + row + 4);
   C(gh_actor_motion_parameters_supported(&m->b, mot, seq, 0, 10, 2 * mirror));
   C(!gh_actor_motion_parameters_supported(&m->b, mot, seq, 0, 10, 2 * !mirror));
   if (!actor) {
     const size_t wrong = word(m->b.resource + (choice ? 0x1f9c : 0x1fa4));
     C(wrong != seq && !gh_actor_motion_parameters_supported(&m->b, mot, wrong, 0, 10, 2 * mirror));
   }
   host->room = prior_room;
   enemy->entry.entry_room = origin;
   for(unsigned frame=0;frame<2;frame++){
    gh_enemy202_move move={.stage=10,.pending_ai_pc=0x23b968};C(!gh_enemy202_move_bind_navigation(&move,&nav)&&!gh_enemy202_move_bind_scene_jump(&move,&areas,room)&&!gh_enemy202_move_bind_opacity(&move,&opacity));
    gh_actor_motion_status e=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size);if(e)fprintf(stderr,"R206 evade stamp%u row%zX frame%u status%d pc%X stage%u state%X\n",enemy->entry.request.entry_number,row,frame,e,move.frontier,move.substate67_stage,word(p+0x2f4));
    C(!e && move.original_returned && word(p + 0x2f4) == 0x16b00 && !p[0x1864] &&
      m->motion.offset == word(m->b.resource + row) &&
      m->sequence_offset == word(m->b.resource + row + 4) &&
      !memcmp(&expected, &init->random, sizeof(expected)) && m->original_call.release_previous &&
      m->original_call.blend_frames == 10 && m->original_call.flags == 2u * mirror);
   }
   /* A stale C1 caller or a premature chooser cannot reuse the real row. */
   for(unsigned bad=0;bad<2;bad++){
    const gh_game_mt held=init->random;const uint32_t sample=word(p+0x430);
    if(!bad)m->original_call.candidate_offset++;
    gh_enemy202_move reject={.stage=10,.pending_ai_pc=0x23b968,.substate67_stage=bad?105:0};
    C(gh_enemy202_move_00208be0(&reject,enemy,&player.view,elf,elf_size)==GH_ACTOR_MOTION_UNSUPPORTED&&
     reject.frontier==(bad?0x2705d8u:0x23b968u)&&word(p+0x430)==sample&&!memcmp(&held,&init->random,sizeof(held)));
    if(!bad)m->original_call.candidate_offset--;
   }
   unsigned frame=2;
   for(;frame<160&&((word(p+0x2f4)&0xffffu)==0x6b00u);frame++){
    const unsigned previous_sounds=sounds;gh_enemy202_move move={.stage=10,.pending_ai_pc=0x23b968};
    C(!gh_enemy202_move_bind_navigation(&move,&nav)&&!gh_enemy202_move_bind_scene_jump(&move,&areas,room)&&!gh_enemy202_move_bind_opacity(&move,&opacity));
    gh_actor_motion_status e=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size);
    if(e)fprintf(stderr,"R206 evade end stamp%u row%zX frame%u pc%X stage%u state%X\n",enemy->entry.request.entry_number,row,frame,move.frontier,move.substate67_stage,word(p+0x2f4));
    for(unsigned issued=previous_sounds;issued<sounds;issued++){uint32_t word;C(!gh_game_mt_next_0030f348(&expected,&word));}
    C(!e&&move.original_returned&&!memcmp(&expected,&init->random,sizeof(expected)));
   }
   C(frame<160&&((word(p+0x2f4)&0xffffu)==0||((word(p+0x2f4)&0xffffu)==0x800u)));
   total_frames+=frame;vectors++;
  }
  total_direct+=sounds;memcpy(p,saved,bytes);*m=original;init->random=initial;free(saved);
 }
 verify_r206_creep(live,b,room,elf,elf_size,&player.view,&nav,&areas,&opacity);
 init->active_camera=previous_camera;C(!gh_scene_at_quit_002c1270(&areas,&pc));gh_scene_nearcheck_release(&nav);C(!gh_game_title_player_release(&player));
 printf("PASS R206 five real initialEMS 6B %u original row selections/%u fullMoves+chooser exits, exact1selectionMT+%u authoredcueMT, 40owner+44caller/end negatives and normal native teardown\n",vectors,total_frames,total_direct);
}
