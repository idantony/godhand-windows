#include "game_actor_sequence.h"
#include "game_effects_trans.h"
#include "game_stage.h"
static unsigned r601_shield93_sounds[3];
static gh_actor_motion_status r601_shield93_test_sound(void *unused, const gh_motion_sound_request *q,
                                                       uint32_t *handle, uint32_t *pc)
{
  (void)unused;
  gh_sequence_sound_proof proof;
  C(q && q->sequence_owner && gh_actor_motion_sequence_sound_proof(q, &proof));
  const gh_actor_motion *m = q->sequence_owner;
  C(m->b.model == q->model && proof.model == q->model &&
    proof.resource == q->model->enemy_entry->resource.bytes &&
    proof.sequence_offset == word(proof.resource + 0x11b4) && proof.record_index < 3 &&
    q->model->work->room == 0x601);
  static const uint8_t rows[3][12] = {{16, 0, 37, 0, 0, 0, 0, 0, 1, 0, 0, 0},
                                      {20, 0, 235, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                                      {13, 0, 45, 0, 0, 0, 0, 0, 1, 0, 0, 0}};
  C(!memcmp(q->sequence_record, rows[proof.record_index], 12));
  r601_shield93_sounds[proof.record_index]++;
  *handle = 0;
  *pc = 0;
  return GH_ACTOR_MOTION_OK;
}
static uint32_t r601_shield93_clock(void *p)
{
  return (*(uint32_t *)p)++;
}
static gh_effect_status r601_shield93_emit(void *p, const gh_effect_trans_packet *packet)
{
  unsigned *count = p;
  C(packet && packet->original_callee);
  (*count)++;
  return GH_EFFECT_OK;
}
/* Real R601 EMS1 owns both the parent and original OM66. Sound is isolated
 * through exact SEQ proofs; timing, FX random, native camera Draw and teardown
 * all remain real. The ordinary fixture performs actual scoped actor shutdown. */
static void verify_r601_shield93(gh_enemy_actor *a, const gh_enemy_actor_bindings *b, const gh_bundle *room,
                                 const gh_room_state *room_state, const void *elf, size_t elf_bytes, int early_exit)
{
  gh_enemy_entry *e = &a->entry;
  gh_actor_motion *m = &a->motion.motion;
  gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon_runtime(&a->timers);
  C(e->b.work->room == 0x601 && e->request.entry_number == 1 && e->request.appearance == 29 && held &&
    held->weapon && held->weapon->kind == 0x366);
  uint8_t *p = e->object.view.bytes, *wp = held->weapon->object.view.bytes;
  const size_t bytes = e->object.view.size;
  uint8_t *saved = malloc(bytes), weapon_saved[GH_ENEMY_WEAPON_363_BYTES];
  C(saved);
  memcpy(saved, p, bytes);
  memcpy(weapon_saved, wp, sizeof(weapon_saved));
  const gh_actor_motion old = *m;
  const gh_enemy_weapon_init old_held = *held;
  const gh_game_mt random = e->b.init->random;
  const uint32_t tick = word((const uint8_t *)e->b.work + 0x210);
  const gh_object_view weapon_resource = held->weapon->resource;
  gh_game_title_player player = {0};
  int present = 0;
  C(!gh_game_player_construct_00312f00(&player, e->b.pools, e->b.work, &present) && present);
  put(player.view.bytes + 0x548, 0x00640064);
  float xyz[3];
  memcpy(xyz, e->object.view.alias_f0, 12);
  xyz[2] += 16;
  memcpy(player.view.alias_f0, xyz, 12);
  memcpy(player.view.bytes + 0x630, xyz, 12);
  gh_bundle_entry pfd;
  gh_scene_nearcheck nav = {0};
  gh_scene_at_manager areas = {0};
  C(!gh_bundle_find(room, "PFD", 0, &pfd) && !gh_scene_nearcheck_bind_0031c1d0(&nav, &pfd) &&
    !gh_scene_at_initialize_units_002c0f90(&areas, room, e->b.room_heap, e->b.work->room, 1));
  gh_game_pl_camera camera = {0};
  gh_game_camera *previous = e->b.init->active_camera;
  C(!gh_game_camera_construct_pl_00139bc8(&camera, &e->b.init->camera,
                                          GH_CAMERA_NATIVE_BINARY32_REFERENCE));
  e->b.init->active_camera = camera.identity;
  float eye[3], target[3];
  memcpy(target, e->object.view.alias_f0, 12);
  target[1] += 1;
  memcpy(eye, target, 12);
  eye[1] += 2;
  eye[2] += 5;
  memcpy(camera.fields + 0x200, eye, 12);
  memcpy(camera.fields + 0x210, target, 12);
  gh_display_state display = {0};
  uint32_t pc = 0;
  C(!gh_display_state_from_elf(&display, elf, elf_bytes) &&
    !gh_display_static_initialize_002a48a8(&display, 1, 0xffff));
  const gh_camera_projection_display projection = {&display.screen_width, &display.screen_height_bits,
                                                   &display.pixel_aspect_bits, &display.initialized,
                                                   GH_CAMERA_NATIVE_BINARY32_REFERENCE};
  C(!gh_game_camera_project_00138740(&camera, &projection, &pc));
  const gh_object_opacity_environment opacity = {e->b.init, &camera, &player.view, 1};
  const gh_effect_release_bindings storage = {.effects = e->b.effects,
                                              .esp = e->b.effects->esp_storage,
                                              .emitters = e->b.effects->emitter_storage,
                                              .esp_bytes = e->b.effects->esp_storage_bytes,
                                              .emitter_bytes = e->b.effects->emitter_storage_bytes,
                                              .actor_match = gh_effect_create_actor_match,
                                              .context = e->b.effects};
  const gh_effect_create_bindings impact = {.storage = storage,
                                            .work = e->b.work,
                                            .random = &e->b.init->random,
                                            .model = &e->initialize.model.model,
                                            .atan_coeff = b->atan_coeff};
  gh_effects_frame_globals globals = {0};
  C(!gh_effects_frame_globals_from_elf(&globals, elf, elf_bytes));
  gh_game_scene_aux profile = {0};
  uint32_t clock = 0;
  const gh_effects_frame_bindings fx = {.storage = storage,
                                        .work = e->b.work,
                                        .init = e->b.init,
                                        .current_player = &player.view,
                                        .globals = &globals,
                                        .profile = &profile,
                                        .clock = r601_shield93_clock,
                                        .clock_context = &clock,
                                        .atan_coeff = b->atan_coeff,
                                        .actors = b->actors,
                                        .camera = &camera,
                                        .display = &display,
                                        .policy = GH_STATIC_BINARY32_REFERENCE};
  gh_stage_textures *textures = NULL;
  C(!gh_stage_textures_create(&textures));
  unsigned packets = 0;
  const gh_effects_trans_bindings draw = {.storage = storage,
                                          .work = e->b.work,
                                          .globals = &globals,
                                          .display = &display,
                                          .policy = GH_STATIC_BINARY32_REFERENCE,
                                          .cvt_policy = GH_FRAME_CHOP_REFERENCE,
                                          .emit = r601_shield93_emit,
                                          .context = &packets,
                                          .camera = &camera,
                                          .init = e->b.init,
                                          .textures = textures,
                                          .scene_tables = b->actors};
  for (unsigned bad = 0; bad < 4; bad++) {
    if (!bad)
      m->b.borrowed_resource_handle = 1;
    if (bad == 1)
      e->request.flags ^= 1;
    if (bad == 2)
      held->weapon->resource.source.generation++;
    if (bad == 3)
      p[0x17c3] = 1;
    gh_enemy202_move refused = {.stage = 10, .pending_ai_pc = 0x247050};
    C(gh_enemy202_move_00208be0(&refused, a, &player.view, elf, elf_bytes) == GH_ACTOR_MOTION_UNSUPPORTED &&
      refused.frontier == 0x247050 && !refused.substate67_motion.active &&
      !memcmp(&random, &e->b.init->random, sizeof(random)));
    *m = old;
    e->request = a->request;
    held->weapon->resource = weapon_resource;
    p[0x17c3] = 0;
  }
  m->b.effect = stage2_release_weapon_effect;
  m->b.context = (void *)&storage;
  m->b.sound = r601_shield93_test_sound;
  m->b.sound_context = NULL;
  memset(r601_shield93_sounds, 0, sizeof(r601_shield93_sounds));
  gh_game_mt expected = random;
  uint32_t timer_draw;
  C(!gh_game_mt_next_0030f348(&expected, &timer_draw));
  unsigned swept = 0, finished = 0, saw9 = 0, saw1a = 0, frames = 0;
  for (; frames < 700; frames++) {
    put((uint8_t *)e->b.work + 0x210, tick + frames);
    if (!finished) {
      gh_enemy202_move move = {0};
      C(!gh_enemy202_move_bind_navigation(&move, &nav) &&
        !gh_enemy202_move_bind_scene_jump(&move, &areas, room) &&
        !gh_enemy202_move_bind_opacity(&move, &opacity) &&
        !gh_enemy202_move_bind_room_state(&move, room_state) &&
        !gh_enemy202_move_bind_impact(&move, &impact));
      const gh_actor_motion_status status =
          gh_enemy202_move_00208be0(&move, a, &player.view, elf, elf_bytes);
      if (status)
        fprintf(stderr, "R60193 frame%u state%X e%d pc%X stage%u\n", frames, word(p + 0x2f4), status,
                move.frontier, move.substate67_stage);
      C(!status && move.original_returned);
      if (!frames)
        C(word(p + 0x2f4) == 0x19300 && m->original_call.blend_frames == 10 &&
          m->original_call.release_previous && m->motion.offset == word(e->resource.bytes + 0x10a8) &&
          !memcmp(&expected, &e->b.init->random, sizeof(expected)));
      if (!swept)
        C(!memcmp(&expected, &e->b.init->random, sizeof(expected)));
      if (p[0x2f6] == 3) {
        swept = 1;
        C(m->motion.offset == word(e->resource.bytes + 0x11a8) &&
          m->sequence_offset == word(e->resource.bytes + 0x11b4));
      }
      if (swept && !p[0x2f6])
        finished = 1;
    }
    gh_enemy_other_move weapon_move = {0};
    const gh_actor_motion_status moved =
        gh_enemy363_move_001c9860(&weapon_move, held, stage2_release_weapon_effect, (void *)&storage);
    if (moved)
      fprintf(stderr, "R60193 shield frame%u state%X e%d pc%X stage%u\n", frames, word(wp + 0x2f4), moved,
              weapon_move.frontier, weapon_move.stage);
    C(!moved && weapon_move.original_returned);
    C(!gh_effect_create_bind_trail_pools(e->b.effects, e->b.pools));
    gh_game_effects_frame frame = {0};
    const gh_effect_status updated = gh_game_effects_frame_update_0030f228(&frame, &fx);
    C(!updated);
    for (unsigned i = 0; i < 1024; i++) {
      gh_effect_esp_view sprite;
      if (gh_effect_create_esp_at(e->b.effects, i, &sprite))
        continue;
      C(gh_effect_weapon_esp_is_bound(e->b.effects, &sprite) && sprite.actor == &held->weapon->object.view);
      saw9 |= sprite.type == 9;
      saw1a |= sprite.type == 0x1a;
      gh_effect_esp_view stale = sprite;
      stale.serial++;
      C(!gh_effect_weapon_esp_is_bound(e->b.effects, &stale));
    }
    if (early_exit && saw1a) {
      const gh_title_player_view *shield = &held->weapon->object.view;
      int borrowed = 0;
      unsigned cursor = 0;
      uint32_t frontier = 0;
      C(gh_effect_create_quiesce_actor_room_exit(e->b.effects, shield) == GH_EFFECT_ARGUMENT);
      put(wp + 0x250, word(wp + 0x250) | 0xe0000000u);
      C(gh_effect_create_quiesce_actor_room_exit(e->b.effects, shield) == GH_EFFECT_UNSUPPORTED);
      C(!gh_game_effect_sweep_003062a8(&storage, &cursor, 0, -1, 0, &frontier) && !cursor);
      held->weapon->resource.source.generation++;
      C(gh_effect_create_quiesce_actor_room_exit(e->b.effects, shield) == GH_EFFECT_UNSUPPORTED);
      C(!gh_effect_create_actor_has_live_refs(e->b.effects, shield, &borrowed) && borrowed);
      held->weapon->resource = weapon_resource;
      C(!gh_effect_create_quiesce_actor_room_exit(e->b.effects, shield));
      C(!gh_effect_create_actor_has_live_refs(e->b.effects, shield, &borrowed) && !borrowed);
      break;
    }
    const gh_game_mt before_draw = e->b.init->random;
    gh_game_effects_trans trans = {0};
    const gh_effect_status rendered = gh_game_effects_trans_002fb310(&trans, &draw);
    if (rendered)
      fprintf(stderr, "R60193 Draw frame%u e%d pc%X stage%u\n", frames, rendered, trans.frontier,
              trans.call_stage);
    C(!rendered && trans.complete && !memcmp(&before_draw, &e->b.init->random, sizeof(before_draw)));
    frame = (gh_game_effects_frame){.b = fx, .stage = 4, .bound = 1};
    frame.identity = &frame;
    C(!gh_game_effects_frame_update_0030f228(&frame, &fx));
    unsigned live = 0;
    for (unsigned i = 0; i < 8; i++)
      live |= word(storage.emitters + 0x26000 + 4 * i);
    for (unsigned i = 0; i < 32; i++)
      live |= word(storage.esp + 0x100000 + 4 * i);
    if (finished && !live)
      break;
  }
  if (early_exit) C(frames<700&&saw1a);
  else C(frames < 700 && swept && finished && saw9 && saw1a && packets && r601_shield93_sounds[0] == 1 &&
    r601_shield93_sounds[1] == 1 && r601_shield93_sounds[2] == 1);
  gh_stage_textures_destroy(textures);
  e->b.init->active_camera = previous;
  C(!gh_scene_at_units_release(&areas));
  gh_scene_nearcheck_release(&nav);
  C(!gh_game_title_player_release(&player));
  memcpy(p, saved, bytes);
  memcpy(wp, weapon_saved, sizeof(weapon_saved));
  *m = old;
  *held = old_held;
  e->b.init->random = random;
  put((uint8_t *)e->b.work + 0x210, tick);
  free(saved);
  if(early_exit)puts("PASS R601 shield93 stopped particles on room exit, generation mismatch refused");
  else puts(
      "PASS real R601 EMS1 shield93 timed one-MT rest/full sweep and OM66 phase14/15/native58:93 09+1A FX/real camera Draw/natural destruction/three original sound proofs and narrow refusals");
}
