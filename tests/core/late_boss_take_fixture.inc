#include "game_actor_motion_late_take.h"
#include "game_hitarea_internal.h"
#include "game_hitarea_frame.h"
#include "late_boss_death_fixture.inc"
#include "game_actor_motion_r602_em64_hurt.h"
#include "game_enemy_r602_em64_hurt.h"
static unsigned late_take_profiles;
static unsigned r602_short_paused, r602_short_cues;
static gh_actor_motion_status r602_short_observe(void *ctx, const gh_motion_sound_request *q,
                                                 uint32_t *handle, uint32_t *pc)
{
  (void)ctx;
  C(q && !q->sequence_owner && gh_enemy_r602_em64_hurt_sound_request(q->model, q));
  gh_motion_sound_request copy = *q;
  C(!gh_enemy_r602_em64_hurt_sound_request(q->model, &copy));
  gh_motion_sound_request *pending = (gh_motion_sound_request *)q;
  const gh_motion_sound_request saved = *q;
  pending->program = 1;
  C(!gh_enemy_r602_em64_hurt_sound_request(q->model, q));
  *pending = saved;
  pending->bank = 0;
  C(!gh_enemy_r602_em64_hurt_sound_request(q->model, q));
  *pending = saved;
  gh_enemy_entry *entry = (gh_enemy_entry *)q->model->enemy_entry;
  const uint64_t generation = entry->resource.source.generation;
  entry->resource.source.generation++;
  C(!gh_enemy_r602_em64_hurt_sound_request(q->model, q));
  entry->resource.source.generation = generation;
  C(gh_enemy_r602_em64_hurt_sound_request(q->model, q));
  *handle = 0;
  *pc = 0;
  if (!r602_short_paused) {
    r602_short_paused = 1;
    *pc = 0x2cbf78;
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  ++r602_short_cues;
  return GH_ACTOR_MOTION_OK;
}
/* Start from the actual paid Take, then let24C7BC choose and bind its
 * own short C1. A paused real sound callback proves the stable issuer;
 * resume reaches24CCD4 ->157C18 ->158328 with original root bit8. */
static void check_r602_paid_short_prefix(gh_enemy_actor *a, gh_game_title_player *player)
{
  uint8_t *p = a->entry.object.view.bytes;
  gh_actor_motion *m = &a->motion.motion;
  gh_game_init_state *init = a->entry.b.init;
  C(gh_r602_em64_hurt_paid(&m->b));
  gh_camera_envelope ref = {0};
  uint32_t pc = 0;
  C(!gh_game_camera_envelope_from_elf(&ref, a->entry.b.boot_elf, a->entry.b.boot_elf_bytes, &pc));
  gh_game_pl_camera camera = {0};
  gh_game_camera *previous = init->active_camera;
  C(!gh_game_camera_construct_pl_00139bc8(&camera, &init->camera, GH_CAMERA_NATIVE_BINARY32_REFERENCE));
  init->active_camera = camera.identity;
  memcpy(camera.fields + 0x200, p + 0xf0, 12);
  memcpy(camera.fields + 0x210, player->view.alias_f0, 12);
  gh_object_opacity_environment opacity = {init, &camera, &player->view, 1};
  gh_scene_nearcheck nav = {0};
  C(!gh_scene_nearcheck_bind_0031c1d0(&nav, NULL));
  gh_enemy202_move move = {0};
  C(!gh_enemy202_move_bind_navigation(&move, &nav));
  C(!gh_enemy202_move_bind_opacity(&move, &opacity));
  if (a->b.spawn_effect) {
    gh_effect_create_bindings fx = *a->b.spawn_effect;
    fx.atan_coeff = ref.atan_coeff;
    C(!gh_enemy202_move_bind_impact(&move, &fx));
  }
  gh_game_mt expected = init->random;
  uint32_t draw;
  C(!gh_game_mt_next_0030f348(&expected, &draw));
  const unsigned row = 0x3300 + 8 * (draw % 3);
  m->b.sound = r602_short_observe;
  r602_short_paused = r602_short_cues = 0;
  gh_actor_motion_status status =
      gh_enemy202_move_00208be0(&move, a, &player->view, a->entry.b.boot_elf, a->entry.b.boot_elf_bytes);
  C(status == GH_ACTOR_MOTION_UNSUPPORTED && move.frontier == 0x2cbf78 && r602_short_paused &&
    !r602_short_cues);
  C(move.pending_ai_pc == 0x24c3c8 && move.state1_phase == 8 && move.reaction_resource_offset == row);
  /* The sound observer deliberately pauses the bind before phase 1 is published. */
  C(late_word(p + 0x2f4) == 1u && gh_late_take_half(p + 0x54a) == 1 && late_word(p + 0x17ac) == 4 &&
    late_word(p + 0x17b4) == 3 && !a->entry.reaction_move);
  C(!memcmp(&expected, &init->random, sizeof(expected)) && gh_r602_em64_hurt_row(m) == row &&
    m->motion.frames == 21 && m->motion.offset == late_word(a->entry.resource.bytes + row) &&
    m->sequence_offset == late_word(a->entry.resource.bytes + row + 4) &&
    !m->original_call.start_frame_bits && m->original_call.blend_frames == 2 && !m->original_call.flags &&
    m->original_call.release_previous);
  const gh_actor_motion_invocation call = m->original_call;
  m->original_call.release_previous = 0;
  C(!gh_r602_em64_hurt_row(m));
  m->original_call = call;
  m->original_call.candidate_offset++;
  C(!gh_r602_em64_hurt_row(m));
  m->original_call = call;
  gh_actor_motion_bindings wrong = m->b;
  wrong.resource++;
  C(!gh_r602_em64_hurt_paid(&wrong));
  C(!gh_r602_em64_hurt_parameters(&m->b, m->motion.offset, m->sequence_offset, 1, 2, 0));
  C(!gh_r602_em64_hurt_parameters(&m->b, m->motion.offset, m->sequence_offset, 0, 3, 0));
  C(!gh_r602_em64_hurt_parameters(&m->b, m->motion.offset, m->sequence_offset, 0, 2, 2));
  late_put(p + 0x17b4, 4);
  C(!gh_r602_em64_hurt_paid(&m->b));
  late_put(p + 0x17b4, 3);
  status =
      gh_enemy202_move_00208be0(&move, a, &player->view, a->entry.b.boot_elf, a->entry.b.boot_elf_bytes);
  C(!status && r602_short_cues == 1 && !a->entry.reaction_move && gh_r602_em64_hurt_row(m) == row);
  C(gh_late_take_half(p + 0x54a) == 1 && late_word(p + 0x17ac) == 4 && late_word(p + 0x17b4) == 3 &&
    (gh_late_take_half(p + 0x434) & 8u) && !m->step_stage && !m->sequence_stage && !m->sequence_pending);
  float sampled;
  uint32_t sampled_bits = late_word(p + 0x430);
  memcpy(&sampled, &sampled_bits, 4);
  C(sampled > 0 && sampled <= 20);
  init->active_camera = previous;
}

static void check_late_take(gh_enemy_actor*a,gh_game_title_player*player)
{
 gh_actor_motion*m=&a->motion.motion;uint8_t*p=a->entry.object.view.bytes;
 gh_hitarea_object*body=&a->hitareas.units[0];gh_game_init_state*init=a->entry.b.init;
 for(unsigned reset=0;reset<600&&late_word(p+0x54c);reset++){
  gh_hitarea_frame frame={0};uint32_t pc=0;const gh_hitarea_frame_bindings bind={.tables=a->b.actors,.boot_elf=a->entry.b.boot_elf,.boot_elf_size=a->entry.b.boot_elf_bytes,.current_player=&player->view};
  C(!gh_hitarea_frame_resume_bound_001fdfd8(init,a->entry.b.work,1,GH_STATIC_BINARY32_REFERENCE,&frame,&bind,&pc));
 }
 fprintf(stderr,"TAKE input dep%X state%X mode%u row%zx blend%u call%d sample%g/%g flags%X\n",late_word(p+0x564),late_word(p+0x2f4),late_word(p+0x16c4),m->motion.offset,m->original_call.blend_frames,gh_late_square_call(m),m->sequence_time,m->sequence_window,late_word(p+0x3ac)&65535u);
 C(gh_late_square_call(m)&&body->bytes&&body->state==init&&body->index<512);
 const unsigned dep=late_word(p+0x564);
 if(dep==0x260||dep==0x264){
  const unsigned first=dep==0x260?0x31c4:0x33b8,end=dep==0x260?0x31e4:0x33c0;
  C(m->b.resource_bytes>=end);
  for(unsigned i=first;i<end;i+=8){
   gh_actor_motion wait=*m;
   wait.motion.offset=late_word(m->b.resource+i);wait.sequence_offset=late_word(m->b.resource+i+4);
   C(gh_late_wait_pair(&wait,dep)==i);
   wait.sequence_offset^=1;C(!gh_late_wait_pair(&wait,dep));wait.sequence_offset^=1;
   wait.b.resource_bytes=end-1;C(!gh_late_wait_pair(&wait,dep));
  }
 }
 const gh_enemy_actor saved_actor=*a;gh_game_init_state*saved_init=malloc(sizeof(*init));
 uint8_t*saved_raw=malloc(a->entry.object.view.size),*saved_body=malloc(body->size),*saved_save=malloc(a->entry.b.save.size);
 uint8_t*saved_player=malloc(player->view.size);C(saved_init&&saved_raw&&saved_body&&saved_save&&saved_player);
 *saved_init=*init;memcpy(saved_raw,p,a->entry.object.view.size);memcpy(saved_body,body->bytes,body->size);memcpy(saved_save,a->entry.b.save.bytes,a->entry.b.save.size);memcpy(saved_player,player->view.bytes,player->view.size);
 gh_title_player_view*old_source=init->hitarea_native->last_hit_actors[body->index];const size_t used=gh_heap_used(a->entry.b.room_heap);
 for(unsigned rank=1;rank<=2;rank++)for(unsigned hp=1;hp<=4;hp++){
  uint16_t life=(uint16_t)hp;memcpy(p+0x54a,&life,2);late_put(player->view.bytes+0x2f4,0x10b00);late_put(player->view.bytes+0x5fc,0);
  const uint16_t player_kind=0x100;memcpy(player->view.bytes+0x2fe,&player_kind,2);const uint16_t player_hp=51;memcpy(player->view.bytes+0x54a,&player_hp,2);
  init->hitarea_native->last_hit_actors[body->index]=&player->view;
  late_put(body->bytes+0x40,0);late_put(body->bytes+0x44,0x70064);late_put(body->bytes+0x4c,3);late_put(body->bytes+0x60,3);
  gh_enemy202_hit_call hit={0};uint32_t pc=0;const gh_game_mt before=init->random;
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,a,&player->view,rank,&pc);
  fprintf(stderr,"TAKE dep%X HP%u status%d pc%X phase%u state%X hp%u saved%u power%u\n",late_word(p+0x564),hp,status,pc,hit.phase,late_word(p+0x2f4),gh_late_take_half(p+0x54a),late_word(p+0x17ac),late_word(p+0x17b4));
  C(gh_late_take_half(p+0x54a)==(hp>3?hp-3:0)&&late_word(p+0x17ac)==hp&&late_word(p+0x17b4)==3&&!memcmp(&before,&init->random,sizeof(before)));
  const uint32_t pressure=late_word(saved_raw+0x16e8)+((rank==2&&(int32_t)late_word(saved_raw+0x16ec)<1)?5:0);
  C(late_word(p+0x16e8)==pressure);
  if(hp<=3){
   C(!status&&hit.phase==5&&hit.reacted&&late_word(p+0x2f4)==2&&gh_late_square_post(m));
   C(!gh_enemy202_hit_0020a178(&hit,a,&player->view,rank,&pc)&&!memcmp(&before,&init->random,sizeof(before)));
   const uint32_t stun=late_word(p+0x5b4);C(!gh_enemy202_hit_stun_0028ed28(a,&pc)&&late_word(p+0x5b4)==stun+5&&!memcmp(&before,&init->random,sizeof(before)));
   hit.phase=9;gh_game_mt expected=init->random;uint32_t draw;for(unsigned i=0;i<3;i++)C(!gh_game_mt_next_0030f348(&expected,&draw));
   C(!gh_enemy202_impact_00271810(&hit,a,&player->view,&pc)&&hit.phase==10&&hit.impact.bank==0x58&&hit.impact.index==0x10&&hit.impact.mode==-1&&!memcmp(&expected,&init->random,sizeof(expected)));
   check_late_death_prefix(a,player);
  } else if (dep == 0x264) {
    C(!status && hit.phase == 5 && hit.reacted && late_word(p + 0x2f4) == 1 && gh_late_square_post(m));
    C(!gh_enemy202_hit_0020a178(&hit, a, &player->view, rank, &pc) && gh_late_take_half(p + 0x54a) == 1 &&
      late_word(p + 0x17ac) == 4 && late_word(p + 0x17b4) == 3 &&
      !memcmp(&before, &init->random, sizeof(before)));
    const uint32_t stun = late_word(p + 0x5b4);
    C(!gh_enemy202_hit_stun_0028ed28(a, &pc) && late_word(p + 0x5b4) == stun + 5 &&
      !memcmp(&before, &init->random, sizeof(before)));
    hit.phase = 9;
    gh_game_mt expected = init->random;
    uint32_t draw;
    for (unsigned i = 0; i < 3; i++)
      C(!gh_game_mt_next_0030f348(&expected, &draw));
    C(!gh_enemy202_impact_00271810(&hit, a, &player->view, &pc) && hit.phase == 10 &&
      hit.impact.bank == 0x58 && hit.impact.index == 0x10 && hit.impact.mode == -1 &&
      !memcmp(&expected, &init->random, sizeof(expected)));
    check_r602_paid_short_prefix(a, player);
  } else {
    C(status && pc == 0x20bce8 && hit.phase == 3 && !hit.reacted);
    for (unsigned retry = 0; retry < 2; retry++)
      C(gh_enemy202_hit_0020a178(&hit, a, &player->view, rank, &pc) && pc == 0x20bce8 &&
        gh_late_take_half(p + 0x54a) == 1 && !memcmp(&before, &init->random, sizeof(before)));
  }
  C(late_word(p+0x16e8)==pressure);
  C(gh_heap_used(a->entry.b.room_heap)==used);*a=saved_actor;*init=*saved_init;memcpy(p,saved_raw,a->entry.object.view.size);memcpy(body->bytes,saved_body,body->size);memcpy(a->entry.b.save.bytes,saved_save,a->entry.b.save.size);memcpy(player->view.bytes,saved_player,player->view.size);init->hitarea_native->last_hit_actors[body->index]=old_source;
 }
 late_take_profiles++;free(saved_init);free(saved_raw);free(saved_body);free(saved_save);free(saved_player);
}
