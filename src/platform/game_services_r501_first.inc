/* R501 REL0770..0880 first-visit task registration. The callback
 * contexts retain the canonical work allocation through gh_game_services.
 * This entry follows the requested convention: nonzero means success. */
#include "../core/game_player_node_cache.h"
static gh_game_pl_camera *enemy_scene_camera(gh_game_services *s);
/* Stable identities stand for task controllers, never cModel handles. */
#define R501_FIRST_SHIP_TOKEN UINT32_C(0xf5010001)
#define R501_FIRST_UFO_TOKEN UINT32_C(0xf5010002)
static float room_r501_first_float(uint32_t bits)
{
  float f;
  memcpy(&f, &bits, 4);
  return f;
}
static float room_r501_first_add(float a, float b)
{
  volatile float f = a + b;
  return f;
}
static float room_r501_first_mul(float a, float b)
{
  volatile float f = a * b;
  return f;
}
static int room_r501_first_range(gh_game_services *s, float lo, float hi, float *out, uint32_t *pc)
{
  uint32_t word;
  if (!s->b.init || gh_game_mt_next_0030f348(&s->b.init->random, &word)) {
    *pc = 0x31d020;
    return 1;
  }
  /* Actual31D050: midpoint + half-range *31D020, in this order. */
  float half = room_r501_first_mul(hi - lo, .5f);
  float unit = room_r501_first_float(gh_frame_jitter_bits_0031d020_word(word));
  *out = room_r501_first_add(room_r501_first_mul(half, unit), room_r501_first_add(lo, half));
  return 0;
}
static int room_r501_set_wave(gh_game_services *s, float value, uint32_t *pc)
{
  if (!s || !pc || !s->r501_work.pointer ||
      u32((uint8_t *)s->r501_work.pointer + 0x380) != R501_FIRST_SHIP_TOKEN ||
      !s->r501_first_ship.published) {
    if (pc)
      *pc = 0x29f4;
    return 1;
  }
  s->r501_first_ship.vertical_wave = value;
  *pc = 0;
  return 0;
}
/* REL A84 reads controller+68 before any game write. Its first PS2 stack
 * value is not established; Win native deliberately starts this retained
 * slot at zero. Preserve the full word: REL6868..6878 increments it before
 * testing parity. Later movement writes this slot, never an injected bit. */
static void room_r501_first_ship_target_a84(gh_game_services *s)
{
  gh_r501_first_ship_state *ship = &s->r501_first_ship;
  ship->initial_bit = (uint8_t)(s->r501_ship_task_slot68 & 1u);
  ship->target_offset[0] = ship->initial_bit ? -17 : 17;
  ship->target_offset[2] = ship->offset[2];
}
/* Original2750 counts only living kinds2A0..2FF in the SAME live list.
 * This deliberately differs from room_live_enemy_count (200..29F). */
static int room_r501_first_special_alive_2750(gh_game_services *s, unsigned *count, uint32_t *pc)
{
  const gh_game_init_state *init = s->b.init;
  *count = 0;
  if (!init) {
    *pc = 0x2754;
    return 1;
  }
  if (!init->enemy_top)
    return 0;
  unsigned index = 0;
  while (index < 64 && init->enemy_top != init->enemies + index * 20)
    ++index;
  uint64_t visited = 0;
  while (index != UINT8_MAX) {
    if (index >= 64 || (visited & (UINT64_C(1) << index))) {
      *pc = 0x2760;
      return 1;
    }
    visited |= UINT64_C(1) << index;
    const gh_game_title_player *actor = init->enemy_actors[index];
    index = init->enemy_next[index];
    if (!actor)
      continue;
    if (!actor->view.bytes || actor->view.size < 0x300) {
      *pc = 0x2780;
      return 1;
    }
    const uint8_t *p = actor->view.bytes;
    unsigned kind = p[0x2fe] | (unsigned)p[0x2ff] << 8;
    if (kind < 0x2a0 || kind >= 0x300)
      continue;
    int dead;
    if (gh_r100_enemy_dead_0028fb38(&s->room_state, actor, &dead)) {
      *pc = 0x28fb38;
      return 1;
    }
    *count += !dead;
  }
  return 0;
}
static int room_r501_first_success_2378(gh_game_services *s, uint32_t *pc)
{
  unsigned alive;
  if (room_r501_first_special_alive_2750(s, &alive, pc))
    return 1;
  if (!s->b.save.bytes || s->b.save.size < 0x18 || !s->room_state.active || s->room_state.size < 8) {
    *pc = 0x238c;
    return 1;
  }
  uint8_t *save = s->b.save.bytes, *work = s->r501_work.pointer;
  uint32_t flags = u32(save + 0x14);
  flags = alive ? flags & ~0x20000000u : flags | 0x20000000u;
  w32(save + 0x14, flags);
  w32(work + 0x340, 1);
  w32(s->room_state.active + 4, u32(s->room_state.active + 4) | 0x40000000u);
  /* Original static constructor2C50 supplies7900/7910. True/full
  * checkpoint changes retry pose only; never teleport the live player. */
  const uint32_t position[3] = {0xc005c28f, 0x3fbeb852, 0x401ae148};
  const uint32_t rotation[3] = {0, 0x3e20d97c, 0};
  return room_script_full_checkpoint(s, position, rotation, pc);
}
/* Original7778 is five sentinel-terminated groups. A shot ship consumes
 * exactly one entry, preserving the authored nonnumeric spawn order. */
static const uint8_t r501_failure_waves[] = {1,   2,  0,  255, 4,   5,  3,  255, 7,   8,  6,
                                             255, 10, 11, 9,   255, 13, 14, 12,  255, 254};
static int room_r501_failure_effect_1d78(gh_game_services *s, uint32_t *pc)
{
  gh_r501_first_ship_state *ship = &s->r501_first_ship;
  const gh_scene_mesh_object *mesh = NULL;
  if (!ship->published || !ship->count ||
      gh_scene_meshes_registered_root(&s->meshes, ship->scrolls[0], &mesh, &s->r501_failure_actor) ||
      !mesh || !s->r501_failure_actor.bytes || s->r501_failure_actor.bytes[0x2fd] != 80) {
    *pc = 0x1d40;
    return 1;
  }
  gh_effect_create_call *call = &s->r501_failure_effect;
  if (!call->active) {
    const gh_effect_create_request request = {
        .bank = 1, .index = 1, .actor = &s->r501_failure_actor, .mode = -1, .selector = -1};
    if (gh_effect_create_begin(call, &request)) {
      *pc = 0x306900;
      return 1;
    }
    /* Raw config part FE (-2) is the actor root, not part254. The current
   * strict306900 gate owns admission of this original SetEffectParts call.
   * Keep its exact local translation and explicit1.0 scale for that consumer. */
    call->configuration_sequence_part_plus_one = 255;
    call->configuration_scale_explicit = 1;
    call->configuration_nested_scale = 0x3f800000u;
    for (unsigned i = 0; i < 3; i++) {
      uint32_t bits;
      memcpy(&bits, ship->initial_position + i, 4);
      call->configuration_positioned_position[i] = bits ^ 0x80000000u;
    }
  }
  const gh_effect_create_bindings bindings = {
      .storage = player_effect_storage(s),
      .work = s->b.work,
      .random = &s->b.init->random,
      .atan_coeff = s->b.camera_envelope ? s->b.camera_envelope->atan_coeff : NULL};
  if (gh_game_effect_create_00306528(call, &bindings) || !call->complete) {
    *pc = call->frontier ? call->frontier : 0x306900;
    return 1;
  }
  return 0;
}
static int room_r501_failure_kill_2024(gh_game_services *s, uint32_t *pc)
{
  const gh_effect_release_bindings b = player_effect_storage(s);
  const gh_effect_create_call *call = &s->r501_failure_effect;
  if (!call->complete || !call->est.bytes || !call->count) {
    *pc = 0x306168;
    return 1;
  }
  for (unsigned i = 0; i < 1024; i++) {
    const uint32_t bit = 0x80000000u >> (i & 31);
    uint8_t *p = b.esp + i * 0x400u;
    if (!(u32(b.esp + 0x100000 + (i >> 5) * 4) & bit) || u32(p + 0x23a) != 0x00010001u)
      continue;
    gh_effect_esp_view v;
    if (gh_effect_create_esp_at(b.effects, i, &v) || v.actor != &s->r501_failure_actor ||
        v.selector != v.actor) {
      *pc = 0x306168;
      return 1;
    }
    unsigned row = 0;
    for (; row < call->count; row++)
      if (v.record.bytes == call->est.bytes + 16 + row * 0x2f0u)
        break;
    if (row == call->count || gh_effect_create_esp_pause_002fbe50(b.effects, i, v.serial, pc))
      return 1;
  }
  for (unsigned i = 0; i < 256; i++) {
    const uint32_t bit = 0x80000000u >> (i & 31);
    uint8_t *p = b.emitters + i * 0x260u;
    if (!(u32(b.emitters + 0x26000 + (i >> 5) * 4) & bit) || u32(p + 0x18c) != 0x00010001u)
      continue;
    gh_effect_emitter_view v;
    if (gh_effect_create_emitter_at(b.effects, i, &v) || v.actor != &s->r501_failure_actor ||
        v.selector != v.actor) {
      *pc = 0x306168;
      return 1;
    }
    unsigned row = 0;
    for (; row < call->count; row++)
      if (v.record.bytes == call->est.bytes + 16 + row * 0x2f0u)
        break;
    if (row == call->count) {
      *pc = 0x306168;
      return 1;
    }
    w32(p + 0x114, u32(p + 0x114) | 0x40000000u);
  }
  return 0;
}
static int room_r501_failure_preview_release_2144(gh_game_services *s, uint8_t stamp, uint32_t *pc)
{
  gh_game_title_player *actor = NULL;
  if (gh_enemy_manager_get_00290868(s->b.init, stamp, &actor)) {
    *pc = 0x295978;
    return 1;
  }
  if (!actor)
    return 0;
  uint32_t handle;
  int removed;
  if (gh_enemy_ems_handle_for_actor(s->enemies, actor, &handle) || !handle) {
    *pc = 0x295b38;
    return 1;
  }
  /* Original release() removes this preview instance, retaining its vitality
  * in the EMS row. The same stamp is genuinely recreated for the next wave. */
  gh_enemy_manager_remove call = {.r200_release_all = 1};
  return gh_enemy_ems_remove_00290770(s->enemies, &call, handle, s->b.voices, &removed, pc) !=
         GH_ACTOR_MOTION_OK;
}
static int room_r501_first_failure_1d0c(gh_game_services *s, uint32_t *pc)
{
  gh_r501_first_ship_state *ship = &s->r501_first_ship;
  if (!s->b.sound_control || !ship->published || !s->r501_work.pointer ||
      u32((uint8_t *)s->r501_work.pointer + 0x380) != R501_FIRST_SHIP_TOKEN) {
    *pc = 0x1d0c;
    return 1;
  }
  s->b.sound_control->bgm_state_13c = 2;
  gh_soft_event_start first = {0};
  gh_room_camera_start camera1 = {0};
  if (room_r100_start_soft(s, &first, 0, pc) || room_r100_set_camera(s, &camera1, "A01", pc) ||
      room_r501_failure_effect_1d78(s, pc))
    return 1;
  const gh_r020_move_callbacks *callbacks = &s->b.title_callbacks;
  if (!callbacks->program_se || callbacks->program_se(callbacks->context, 2, 0x32, pc)) {
    if (!*pc)
      *pc = 0x2cb8a0;
    return 1;
  }
  if (room_script_sleep(s, 30, pc) || room_script_wait_camera(s, pc))
    return 1;
  gh_soft_event_end end1 = {0};
  if (room_r100_end_live_soft(s, &end1, pc))
    return 1;
  int destroyed = ship->destroyed94;
  if (destroyed < 0 || destroyed >= 15 || ship->dead9a) {
    *pc = 0x1dd8;
    return 1;
  }
  unsigned selected = (unsigned)(destroyed / 3) * 4 + (unsigned)(destroyed % 3);
  memcpy(ship->target_offset, ship->initial_position, 12);
  memcpy(ship->offset, ship->initial_position, 12);
  ship->offset[2] = 20;
  memset(ship->rotation, 0, 12);
  ship->speed = room_r501_first_float(0x3db851ec);
  ship->state = 5;
  ship->scale = 1;
  ship->opacity = 1;
  gh_soft_event_start preview = {0};
  if (room_r100_start_soft(s, &preview, 0, pc))
    return 1;
  float positions[3][3] = {{0}};
  unsigned count = 0;
  while (selected + count < 20 && r501_failure_waves[selected + count] != 255) {
    uint8_t stamp = r501_failure_waves[selected + count];
    if (count >= 3 || room_script_spawn_stamp(s, stamp, pc))
      return 1;
    gh_game_title_player *actor = NULL;
    if (gh_enemy_manager_get_00290868(s->b.init, stamp, &actor) || !actor || !actor->view.alias_f0) {
      *pc = 0x295978;
      return 1;
    }
    memcpy(positions[count], actor->view.alias_f0, 12);
    count++;
  }
  gh_room_camera_start camera2 = {0};
  if (room_r100_set_camera(s, &camera2, "A02", pc) || room_r501_failure_kill_2024(s, pc))
    return 1;
  for (;;) {
    int ended;
    if (room_r100_camera_ended(s, &ended, pc))
      return 1;
    if (ended)
      break;
    for (unsigned i = 0; i < count; i++) {
      gh_game_title_player *actor = NULL;
      if (gh_enemy_manager_get_00290868(s->b.init, r501_failure_waves[selected + i], &actor)) {
        *pc = 0x290868;
        return 1;
      }
      if (actor) {
        if (!actor->view.alias_f0) {
          *pc = 0x2080;
          return 1;
        }
        float position[3];
        memcpy(position, positions[i], 12);
        position[2] = room_r501_first_add(position[2], ship->offset[2]);
        memcpy(actor->view.alias_f0, position, 12);
      }
    }
    if (room_script_sleep(s, 1, pc))
      return 1;
  }
  gh_soft_event_end end2 = {0};
  if (room_r100_end_live_soft(s, &end2, pc))
    return 1;
  for (unsigned i = 0; i < count; i++)
    if (room_r501_failure_preview_release_2144(s, r501_failure_waves[selected + i], pc))
      return 1;
  memcpy(ship->offset, ship->target_offset, 12);
  ship->finished99 = 1;
  ship->state = 6;
  unsigned wave = selected;
  while (wave < 21 && r501_failure_waves[wave] != 254) {
    if (room_wait_event_start_ok_002c3e88(s, pc) || room_r100_collision(s, "EmShWAL2", 0, pc))
      return 1;
    gh_soft_event_start start = {0};
    if (room_r100_start_soft(s, &start, 0, pc))
      return 1;
    unsigned end = wave;
    while (end < 20 && r501_failure_waves[end] != 255) {
      const uint8_t stamp = r501_failure_waves[end++];
      const float target[3] = {0, 1.5f, 0};
      if (room_script_spawn_stamp(s, stamp, pc) ||
          gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies, s->b.init, stamp, target, 2, 0, 0x497423fe,
                                                     pc))
        return 1;
    }
    if (end >= 20) {
      *pc = 0x21f0;
      return 1;
    }
    gh_room_camera_start camera = {0};
    if (room_r100_set_camera(s, &camera, "A00", pc) || room_script_wait_camera(s, pc))
      return 1;
    gh_soft_event_end end_soft = {0};
    if (room_r100_end_live_soft(s, &end_soft, pc))
      return 1;
    for (unsigned i = wave; i < end; i++) {
      if (!s->title_player.view.alias_f0 ||
          gh_enemy_ems_set_stamp_goto_timed_00295f80(s->enemies, s->b.init, r501_failure_waves[i],
                                                     (const float *)s->title_player.view.alias_f0, 2, 0,
                                                     0x497423fe, pc))
        return 1;
    }
    if (room_r100_collision(s, "EmShWAL2", 1, pc))
      return 1;
    for (;;) {
      uint32_t alive;
      if (room_live_enemy_count(s, &alive)) {
        *pc = 0x26a8;
        return 1;
      }
      if (!alive)
        break;
      if (room_script_sleep(s, 1, pc))
        return 1;
    }
    wave = end + 1;
  }
  if (wave >= 21) {
    *pc = 0x2354;
    return 1;
  }
  return room_script_sleep(s, 30, pc);
}

static void room_r501_first_em_control_1c70(void *context, int32_t argument)
{
  gh_game_services *s = context;
  uint32_t pc = 0;
  if (argument != -1 || !s->r501_work.pointer) {
    pc = 0x1c70;
    goto stopped;
  }
  uint8_t *work = s->r501_work.pointer;
  for (;;) {
    if (u32(work + 0x380) && work[0x38c] == 1) {
      if (u32(work + 0x380) != R501_FIRST_SHIP_TOKEN || !s->r501_first_ship.published) {
        pc = 0x1cdc;
        goto stopped;
      }
      /* Original1CE0 tests controller+9B, then+99. Both false returns
    * to the actual1CB0 sleep; do not report a synthetic frontier. */
      if (s->r501_first_ship.complete9b || s->r501_first_ship.finished99) {
        work[0x398] = 0;
        if (s->r501_first_ship.dead9a) {
          if (room_r501_first_success_2378(s, &pc))
            goto stopped;
          return;
        }
        if(room_r501_first_failure_1d0c(s,&pc)||room_r501_first_success_2378(s,&pc))goto stopped;
        return;
      }
    }
    if (room_script_sleep(s, 1, &pc))
      goto stopped;
  }
stopped:
  if (pc && !s->r501_frontier)
    s->r501_frontier = pc;
}
/* Original7270 effect/voice continuation, defined by shot_hit.inc. */
static int room_r501_ufo_ground_7270(gh_game_services *, const float[3], uint32_t *);
static float r501_ufo_sub(float a, float b)
{
  volatile float f = a - b;
  return f;
}
static float r501_ufo_fraction(float f)
{
  volatile float t = f - truncf(f);
  return t;
}
static void r501_ufo_drift(gh_r501_first_ufo_state *u, const float v[3])
{
  for (unsigned i = 0; i < 3; i++)
    u->offset[i] = room_r501_first_add(u->offset[i], v[i]);
}
/* Original6D20 dispatch.1/4/6 fall through to2/5/7 in the same frame. */
static int room_r501_ufo_move(gh_game_services *s, gh_r501_first_ufo_state *u, uint32_t *pc)
{
  int old = fegetround();
  if (old < 0 || fesetround(FE_TONEAREST)) {
    *pc = 0x6d20;
    return 1;
  }
  int failed = 0;
  unsigned state = u->state;
  if (!state) {
    u->opacity = 0;
    goto done;
  }
  if (state == 1) {
    uint32_t draw;
    if (gh_game_mt_next_0030f348(&s->b.init->random, &draw)) {
      *pc = 0x31cfe0;
      failed = 1;
      goto done;
    }
    u->random90 = room_r501_first_float(gh_frame_unit_bits_0030f518_word(draw)) < .5f;
    if (u->random90) {
      if (room_r501_first_range(s, -35, 35, &u->offset[2], pc)) {
        failed = 1;
        goto done;
      }
    } else
      u->offset[2] = u->ship_depth10;
    if (room_r501_first_range(s, 20, 30, &u->offset[1], pc) ||
        room_r501_first_range(s, -25, 25, &u->offset[0], pc)) {
      failed = 1;
      goto done;
    }
    if (u->random90) {
      /* Read SAME mutable V0001 (3BD880), never synthesize zero. */
      if (!s->b.player_shared_vector || !s->b.player_shared_vector->initialized) {
        *pc = 0x6de4;
        failed = 1;
        goto done;
      }
      memcpy(u->velocity, s->b.player_shared_vector->bytes, 12);
    } else {
      float speed;
      if (room_r501_first_range(s, room_r501_first_float(0x3d4ccccd), room_r501_first_float(0x3dcccccd),
                                &speed, pc)) {
        failed = 1;
        goto done;
      }
      u->velocity[0] = u->offset[0] < 0 ? speed : -speed;
      u->velocity[1] = u->velocity[2] = 0;
    }
    u->state = 2;
    u->mesh_cursor = 0;
    u->roll_phase = 0;
    u->mesh_sequence = u->random90 ? 0 : 1;
    u->opacity = 0;
    u->timer70 = u->random90 ? 8 : 30;
    if (room_r100_program_se(s, 0xf0, pc)) {
      failed = 1;
      goto done;
    }
    state = 2;
  }
  if (state == 2) {
    u->timer70 = r501_ufo_sub(u->timer70, 1);
    u->offset[1] = r501_ufo_sub(u->offset[1], .125f);
    u->opacity = room_r501_first_add(
        u->opacity, room_r501_first_mul(r501_ufo_sub(1, u->opacity), room_r501_first_float(0x3e99999a)));
    if (u->timer70 <= 0) {
      float wait;
      u->opacity = 1;
      if (room_r501_first_range(s, u->random90 ? 1 : 90, u->random90 ? 8 : 120, &wait, pc)) {
        failed = 1;
        goto done;
      }
      u->timer70 = truncf(wait);
      u->state = 3;
    }
  } else if (state == 3) {
    if (!u->random90)
      u->roll_phase =
          r501_ufo_fraction(room_r501_first_add(u->roll_phase, room_r501_first_float(0x3da3d70a)));
    u->bob_phase = r501_ufo_fraction(room_r501_first_add(u->bob_phase, room_r501_first_float(0x3c83126f)));
    r501_ufo_drift(u, u->velocity);
    u->timer70 = r501_ufo_sub(u->timer70, 1);
    if (u->timer70 <= 0)
      u->state = 4;
  } else {
    if (state == 4) {
      u->mesh_cursor = 0;
      u->mesh_sequence = 2;
      u->timer70 = 8;
      for (unsigned i = 0; i < 3; i++)
        if (room_r501_first_range(s, -room_r501_first_float(0x3dcccccd), room_r501_first_float(0x3dcccccd),
                                  &u->escape_velocity[i], pc)) {
          failed = 1;
          goto done;
        }
      u->state = 5;
      state = 5;
    }
    if (state == 5) {
      r501_ufo_drift(u, u->escape_velocity);
      u->opacity = room_r501_first_add(u->opacity,
                                       room_r501_first_mul(-u->opacity, room_r501_first_float(0x3e99999a)));
      u->timer70 = r501_ufo_sub(u->timer70, 1);
      u->offset[1] = room_r501_first_add(u->offset[1], .125f);
      if (u->timer70 <= 0) {
        u->opacity = 0;
        u->state = u->stop91 ? 0 : 1;
      }
    } else {
      if (state == 6) {
        u->state = 7;
        u->timer70 = 30;
        u->mesh_sequence = 2;
        u->mesh_cursor = 0;
        state = 7;
      }
      if (state == 7) {
        u->timer70 = r501_ufo_sub(u->timer70, 1);
        if (u->timer70 <= 0)
          u->state = 1;
      } else if (state == 8) {
        u->offset[1] = r501_ufo_sub(u->offset[1], room_r501_first_float(0x3ecccccd));
        u->yaw_phase =
            r501_ufo_fraction(room_r501_first_add(u->yaw_phase, room_r501_first_float(0x3db2b8c2)));
        if (u->offset[1] <= 0) {
          float angle = r501_ufo_sub(room_r501_first_mul(u->bob_phase, room_r501_first_float(0x40c90fdb)),
                                     room_r501_first_float(0x40490fdb));
          float sn, cs;
          if (gh_sdk_rotation_sincos_reference_0030a5d0(angle, &sn, &cs, GH_STATIC_BINARY32_REFERENCE,
                                                        pc)) {
            failed = 1;
            goto done;
          }
          float position[3];
          for (unsigned i = 0; i < 3; i++)
            position[i] = room_r501_first_add(u->base_position[i], u->offset[i]);
          position[1] = room_r501_first_add(position[1], sn);
          if (room_r501_ufo_ground_7270(s, position, pc)) {
            failed = 1;
            goto done;
          }
          u->opacity = 0;
          u->dead92 = 1;
          u->state = 0;
        }
      } else {
        *pc = 0x6d20;
        failed = 1;
      }
    }
  }
done:
  if (fesetround(old)) {
    *pc = 0x6d20;
    failed = 1;
  }
  return failed;
}
static void room_r501_first_ufo_0de8(void *context, int32_t argument)
{
  gh_game_services *s = context;
  uint32_t pc = 0;
  if (argument != -1 || !s->r501_work.pointer) {
    pc = 0xde8;
    goto stopped;
  }
  uint8_t *work = s->r501_work.pointer;
  gh_actor_model *model = NULL;
  gh_r501_first_ufo_state *u = &s->r501_first_ufo;
  memset(u, 0, sizeof(*u));
  u->model = u32(work + 0x388);
  if (!u->model || gh_om_factory_model_at(&s->om_factory, u->model, &model) || !model ||
      !model->root.bytes || model->root.size < 0x5bc || !model->root.alias_f0) {
    pc = 0xe20;
    goto stopped;
  }
  static const uint8_t names[4][8] = {
      {'u', 'f', 'o', '1'}, {'u', 'f', 'o', '2'}, {'u', 'f', 'o', '3'}, {'u', 'f', 'o', '4'}};
  for (unsigned i = 0; i < 4; i++) {
    int found;
    if (gh_actor_model_set_mesh_visible_0014a338(model, names[i], 8, i == 0, &found)) {
      pc = 0x14a338;
      goto stopped;
    }
  }
  w32(model->root.bytes + 0x5b8, u32(model->root.bytes + 0x5b8) & ~8u);
  u->base_position[0] = room_r501_first_float(0x408a8f5c);
  u->base_position[2] = room_r501_first_float(0x43488000);
  u->scale = 1;
  u->published = 1;
  w32(work + 0x384, R501_FIRST_UFO_TOKEN);
  for (;;) {
    if (room_r501_ufo_move(s, u, &pc))
      goto stopped;
    /* Original6D48 state0 writes opacity0. Original72D8 sums the
   * base and local offsets, then adds sin(phase*2pi-pi) vertically. */
    float sn, cs,
        angle = room_r501_first_add(room_r501_first_mul(u->bob_phase, room_r501_first_float(0x40c90fdb)),
                                    -room_r501_first_float(0x40490fdb));
    if (gh_id_sincos_reference(angle, &sn, &cs)) {
      pc = 0x1f7ef0;
      goto stopped;
    }
    float position[3];
    for (unsigned i = 0; i < 3; i++)
      position[i] = room_r501_first_add(u->base_position[i], u->offset[i]);
    position[1] = room_r501_first_add(position[1], sn);
    memcpy(model->root.alias_f0, position, 12);
    w32(model->root.bytes + 0x250, u32(model->root.bytes + 0x250) & ~2u);
    /* OriginalFB8 phase-fraction sine andFF4 Adjust_theta, preserving
   * the same active camera's224 yaw field (not player yaw). */
    float fraction = u->roll_phase - (float)(int32_t)u->roll_phase;
    angle = room_r501_first_add(room_r501_first_mul(fraction, room_r501_first_float(0x40c90fdb)),
                                -room_r501_first_float(0x40490fdb));
    if (gh_id_sincos_reference(angle, &sn, &cs)) {
      pc = 0x1f7ef0;
      goto stopped;
    }
    float wobble = room_r501_first_mul(room_r501_first_mul(sn, 20), room_r501_first_float(0x3c8efa35));
    angle = room_r501_first_add(
        room_r501_first_mul(room_r501_first_add(u->yaw_phase, .5f), room_r501_first_float(0x40c90fdb)),
        -room_r501_first_float(0x40490fdb));
    if (gh_id_angle_reference_001f7d48(room_r501_first_add(angle, wobble), &angle)) {
      pc = 0x1f7d48;
      goto stopped;
    }
    gh_game_pl_camera *camera = enemy_scene_camera(s);
    if (!camera || !camera->constructed) {
      pc = 0xf98;
      goto stopped;
    }
    float rotation[3] = {0, room_r501_first_float(u32(camera->fields + 0x224)), angle};
    memcpy(model->root.bytes + 0x100, rotation, 12);
    model->root.bytes[0x140] = 4;
    memcpy(model->root.bytes + 0x24c, &u->opacity, 4);
    float scale = room_r501_first_mul(room_r501_first_float(0x3e570a3d), u->scale);
    for (unsigned i = 0; i < 3; i++)
      memcpy(model->root.bytes + 0x110 + i * 4, &scale, 4);
    if (gh_actor_model_update_hierarchy_00149eb8(model, GH_STATIC_BINARY32_REFERENCE)) {
      pc = 0x149eb8;
      goto stopped;
    }
    if (u->mesh_cursor < 0) {
      if (room_script_sleep(s, 1, &pc))
        goto stopped;
      continue;
    }
    /* Cursor0 is the actual initial presentation, selecting ufo4. The
   * authored selector0 animation table starts with two3 entries; later
   * state transitions remain at the original controller dispatch above. */
    /* Original7510 table, with the authored FF sentinels. */
    static const uint8_t seq0[] = {3, 3, 2, 2, 1, 1, 0, 0, 255};
    static const uint8_t seq1[] = {3, 3, 3, 2, 3, 3, 2, 3, 2, 3, 2, 2, 2,  1,
                                   2, 1, 1, 2, 1, 1, 0, 1, 0, 0, 1, 0, 255};
    static const uint8_t seq2[] = {0, 0, 1, 1, 2, 2, 3, 3, 255};
    static const uint8_t *const sequences[] = {seq0, seq1, seq2};
    static const unsigned lengths[] = {8, 26, 8};
    if (u->mesh_sequence >= 3 || (unsigned)u->mesh_cursor >= lengths[u->mesh_sequence]) {
      pc = 0x10d4;
      goto stopped;
    }
    const uint8_t *sequence = sequences[u->mesh_sequence];
    unsigned current = sequence[u->mesh_cursor];
    int found;
    if (u->mesh_cursor && gh_actor_model_set_mesh_visible_0014a338(
                              model, names[sequence[u->mesh_cursor - 1]], 8, 0, &found)) {
      pc = 0x14a338;
      goto stopped;
    }
    if (gh_actor_model_set_mesh_visible_0014a338(model, names[current], 8, 1, &found)) {
      pc = 0x14a338;
      goto stopped;
    }
    u->mesh_cursor++;
    if (sequence[u->mesh_cursor] == 255)
      u->mesh_cursor = -1;
    if (room_script_sleep(s, 1, &pc))
      goto stopped;
  }
stopped:
  if (pc && !s->r501_frontier)
    s->r501_frontier = pc;
}
#include "../core/game_actor_two_bone.h"
static float room_r501_ship_sub(float a, float b)
{
  volatile float f = a - b;
  return f;
}
static float room_r501_ship_div(float a, float b)
{
  volatile float f = a / b;
  return f;
}
static int32_t room_r501_ship_timer_down(int32_t n)
{
  uint32_t v = (uint32_t)n - 1;
  return v <= INT32_MAX ? (int32_t)v : (int32_t)((int64_t)v - 4294967296LL);
}
static int room_r501_ship_delta(gh_r501_first_ship_state *ship, float delta[3], float *length, uint32_t *pc)
{
  float square = 0;
  for (unsigned i = 0; i < 3; i++) {
    delta[i] = room_r501_ship_sub(ship->target_offset[i], ship->offset[i]);
    if (!isfinite(delta[i])) {
      *pc = 0x6a40;
      return 1;
    }
  }
  square = room_r501_first_add(
      room_r501_first_add(room_r501_first_mul(delta[0], delta[0]), room_r501_first_mul(delta[1], delta[1])),
      room_r501_first_mul(delta[2], delta[2]));
  *length = sqrtf(square);
  if (!isfinite(*length)) {
    *pc = 0x6a74;
    return 1;
  }
  return 0;
}
static void room_r501_ship_advance(gh_r501_first_ship_state *ship, const float delta[3], float length)
{
  float direction[3] = {0};
  if (length > 0) {
    float inverse = room_r501_ship_div(1, length);
    for (unsigned i = 0; i < 3; i++)
      direction[i] = room_r501_first_mul(delta[i], inverse);
  }
  for (unsigned i = 0; i < 3; i++)
    ship->offset[i] = room_r501_first_add(ship->offset[i], room_r501_first_mul(direction[i], ship->speed));
}
/* Full original ShipMove dispatch6CF0/6CD0/6A08/6A00/6840/66A8/66A0/6600. */
static int room_r501_ship_move(gh_game_services *s, gh_r501_first_ship_state *ship, uint32_t *pc)
{
  if (ship->state == 0) {
    ship->opacity = 0;
    return 0;
  }
  if (ship->state == 1) {
    ship->timer = room_r501_ship_timer_down(ship->timer);
    if (ship->timer <= 0)
      ship->state = 2;
    ship->opacity = 0;
    return 0;
  }
  if (ship->state == 3 || ship->state == 6)
    return 0;
  int old = fegetround();
  if (old < 0 || fesetround(FE_TONEAREST)) {
    *pc = 0x6a08;
    return 1;
  }
  int failed = 0;
  float delta[3], length;
  if (ship->state == 2) {
    if (ship->timer > 0) {
      ship->timer = room_r501_ship_timer_down(ship->timer);
      goto done;
    }
    if (room_r501_ship_delta(ship, delta, &length, pc)) {
      failed = 1;
      goto done;
    }
    if (length < 5) {
      s->r501_first_ufo.stop91 = 1;
      ship->cannon_enabled_a0 = 0;
      float alpha = room_r501_ship_div(length, 5);
      if (alpha < 0)
        alpha = 0;
      if (alpha > 1)
        alpha = 1;
      ship->opacity = alpha;
      if (length < room_r501_first_float(0x3e4ccccd)) {
        float wait;
        ship->state = 4;
        ship->opacity = 0;
        if (room_r501_first_range(s, 45, 90, &wait, pc)) {
          failed = 1;
          goto done;
        }
        ship->timer = (int32_t)truncf(wait);
      }
    } else
      ship->opacity =
          room_r501_first_add(ship->opacity, room_r501_first_mul(room_r501_ship_sub(1, ship->opacity),
                                                                 room_r501_first_float(0x3dcccccd)));
    if (!s->b.motion_ik_globals || !s->b.motion_ik_globals->initialized || !s->b.camera_envelope) {
      *pc = 0x6bf4;
      failed = 1;
      goto done;
    }
    float direction[3] = {0};
    if (length > 0) {
      float inv = room_r501_ship_div(1, length);
      for (unsigned i = 0; i < 3; i++)
        direction[i] = room_r501_first_mul(delta[i], inv);
    }
    if (gh_actor_vector_rotation_euler_0015a878(s->b.motion_ik_globals->default_axis, direction,
                                                s->b.camera_envelope->atan_coeff, ship->rotation,
                                                GH_STATIC_BINARY32_REFERENCE, pc)) {
      failed = 1;
      goto done;
    }
    ship->rotation[1] = -ship->rotation[1];
    room_r501_ship_advance(ship, delta, length);
  } else if (ship->state == 4) {
    ship->timer = room_r501_ship_timer_down(ship->timer);
    if (ship->timer > 0)
      goto done;
    s->r501_ship_task_slot68++;
    if ((int32_t)s->r501_ship_task_slot68 >= 6) {
      ship->state = 6;
      ship->battle_ended98 = 1;
      goto done;
    }
    float depth;
    if (room_r501_first_range(s, -35, 35, &depth, pc)) {
      failed = 1;
      goto done;
    }
    ship->offset[2] = ship->target_offset[2] = depth;
    ship->target_offset[1] = 0;
    ship->target_offset[0] = (s->r501_ship_task_slot68 & 1u) ? -17 : 17;
    unsigned level;
    if (gh_core_save_game_level_001fa010(s->b.save, s->b.boot_elf, s->b.boot_elf_bytes, &level)) {
      *pc = 0x1fa010;
      failed = 1;
      goto done;
    }
    float lo = level >= 3   ? room_r501_first_float(0x3e428f5c)
               : level == 2 ? room_r501_first_float(0x3e19999a)
                            : room_r501_first_float(0x3df5c28f);
    float hi = level >= 3   ? .25f
               : level == 2 ? room_r501_first_float(0x3e4ccccd)
                            : room_r501_first_float(0x3e23d70a);
    if (room_r501_first_range(s, lo, hi, &ship->speed, pc)) {
      failed = 1;
      goto done;
    }
    ship->state = 2;
    ship->timer = 30;
    ship->cannon_enabled_a0 = 1;
    ship->opacity = 0;
    s->r501_first_ufo.ship_depth10 = depth;
    if ((s->r501_ship_task_slot68 == 3 || s->r501_ship_task_slot68 == 5) &&
        !(u32(s->b.save.bytes + 0x14) & 0x10000000u)) {
      s->r501_first_ufo.opacity = 0;
      s->r501_first_ufo.state = 1;
      s->r501_first_ufo.yaw_phase = 0;
      s->r501_first_ufo.stop91 = 0;
    }
  } else if (ship->state == 5) {
    if (room_r501_ship_delta(ship, delta, &length, pc)) {
      failed = 1;
      goto done;
    }
    ship->opacity =
        room_r501_first_add(ship->opacity, room_r501_first_mul(room_r501_ship_sub(1, ship->opacity),
                                                               room_r501_first_float(0x3dcccccd)));
    if (length < .5f) {
      memcpy(ship->offset, ship->target_offset, 12);
      ship->state = 6;
    }
    room_r501_ship_advance(ship, delta, length);
  } else if (ship->state == 7) {
    float alpha = room_r501_ship_sub(ship->opacity, room_r501_first_float(0x3c75c28f));
    ship->opacity = alpha < 0 ? 0 : alpha;
    ship->offset[0] = room_r501_first_add(ship->offset[0], ((uint32_t)ship->timer & 1u) ? -1 : 1);
    ship->offset[1] = room_r501_ship_sub(ship->offset[1], room_r501_first_float(0x3d4ccccd));
    ship->timer = room_r501_ship_timer_down(ship->timer);
    if (ship->timer <= 0) {
      ship->finished99 = 1;
      ship->state = 6;
      ship->battle_ended98 = 1;
    }
  } else {
    *pc = 0xbfc;
    failed = 1;
  }
done:
  if (fesetround(old)) {
    *pc = 0x6a08;
    failed = 1;
  }
  return failed;
}
static void room_r501_first_enemy_ship_08b8(void *context, int32_t argument)
{
  gh_game_services *s = context;
  uint32_t pc = 0;
  if (argument != -1 || !s->r501_work.pointer) {
    pc = 0x8b8;
    goto stopped;
  }
  gh_r501_first_ship_state *ship = &s->r501_first_ship;
  memset(ship, 0, sizeof(*ship));
  ship->model = u32((uint8_t *)s->r501_work.pointer + 0x384);
  ship->base_position[0] = room_r501_first_float(0x408a8f5c);
  ship->base_position[2] = room_r501_first_float(0x43488000);
  ship->offset[0] = -17;
  ship->opacity = 1;
  ship->scale = room_r501_first_float(0x3eb33333);
  for (size_t index = 0; index < s->meshes.constructed_count && ship->count < 8; index++) {
    const gh_scene_mesh_object *o;
    if (gh_scene_meshes_object_at(&s->meshes, index, &o)) {
      pc = 0x9c4;
      goto stopped;
    }
    if (!o->allocation.pointer) {
      pc = 0x9ec;
      goto stopped;
    }
    if (((uint8_t *)o->allocation.pointer)[0x2fd] == 80)
      ship->scrolls[ship->count++] = o->handle;
  }
  if (!ship->count) {
    pc = 0xa40;
    goto stopped;
  }
  const gh_scene_mesh_object *first;
  gh_title_player_view view;
  if (gh_scene_meshes_registered_root(&s->meshes, ship->scrolls[0], &first, &view) || !view.alias_f0) {
    pc = 0xa48;
    goto stopped;
  }
  memcpy(ship->initial_position, view.alias_f0, 12);
  if (room_r501_first_range(s, -35, 35, &ship->offset[2], &pc))
    goto stopped;
  room_r501_first_ship_target_a84(s);
  unsigned level;
  if (gh_core_save_game_level_001fa010(s->b.save, s->b.boot_elf, s->b.boot_elf_bytes, &level)) {
    pc = 0x1fa010;
    goto stopped;
  }
  if (level >= 3) {
    if (room_r501_first_range(s, room_r501_first_float(0x3e428f5c), .25f, &ship->speed, &pc))
      goto stopped;
  } else if (level == 2) {
    if (room_r501_first_range(s, room_r501_first_float(0x3e19999a), room_r501_first_float(0x3e4ccccd),
                              &ship->speed, &pc))
      goto stopped;
  } else if (level == 1) {
    if (room_r501_first_range(s, room_r501_first_float(0x3df5c28f), room_r501_first_float(0x3e23d70a),
                              &ship->speed, &pc))
      goto stopped;
  }
  ship->timer = 30;
  ship->published = 1;
  w32((uint8_t *)s->r501_work.pointer + 0x380, R501_FIRST_SHIP_TOKEN);
  for (;;) {
    /* Actual BFC dispatch table; states0/1 are idle/start delay. State2
   * is the first active ShipMove6A08 and retains its real frontier. */
    if (room_r501_ship_move(s, ship, &pc))
      goto stopped;
    /* C78..CC8 is VADD.xyz(base,offset), then VADD.xyz(verticalwave).
   * Same pose/alpha/scale is applied to each actual layer80 member. */
    float position[3];
    for (unsigned i = 0; i < 3; i++)
      position[i] = room_r501_first_add(ship->base_position[i], ship->offset[i]);
    position[1] = room_r501_first_add(position[1], ship->vertical_wave);
    for (unsigned i = 0; i < ship->count; i++) {
      const gh_scene_mesh_object *o;
      gh_title_player_view object;
      if (gh_scene_meshes_registered_root(&s->meshes, ship->scrolls[i], &o, &object) || !object.bytes ||
          !object.alias_f0) {
        pc = 0xc50;
        goto stopped;
      }
      w32(object.bytes + 0x250, u32(object.bytes + 0x250) & ~2u);
      memcpy(object.alias_f0, position, 12);
      memcpy(object.bytes + 0x100, ship->rotation, 12);
      memcpy(object.bytes + 0x24c, &ship->opacity, 4);
      for (unsigned axis = 0; axis < 3; axis++)
        memcpy(object.bytes + 0x110 + axis * 4, &ship->scale, 4);
      if (gh_scene_meshes_root_refresh_00149eb8(&s->meshes, ship->scrolls[i], &pc))
        goto stopped;
    }
    if (ship->finished99)
      return;
    if (room_script_sleep(s, 1, &pc))
      goto stopped;
  }
stopped:
  if (pc && !s->r501_frontier)
    s->r501_frontier = pc;
}
static void room_r501_first_villager_27f8(void *context, int32_t argument)
{
  gh_game_services *s = context;
  uint32_t pc = 0;
  gh_at_native_unit area = {0};
  gh_r207_allocation memory = {0};
  if (argument != -1 || !s->r501_work.pointer) {
    pc = 0x27f8;
    goto stopped;
  }
  float position[3];
  if (room_stamp_pose(s, 15, position, NULL, &pc))
    goto stopped;
  if (gh_heap_allocate(s->b.assets->heap, 0x9c, 16, &memory)) {
    pc = 0x2c2f90;
    goto stopped;
  }
  /* Original2844 AtInit(id4,hit1,trigger8,act14),2868 AreaSet(2,2,
  * rectangle1),2878 message1005,2888 priority1 unattached registration. */
  if (gh_scene_at_add_r501_villager_002c2f90(&s->scene_at, memory, position, &area)) {
    (void)gh_heap_release(s->b.assets->heap, memory);
    pc = 0x2c2f90;
    goto stopped;
  }
  for (;;) {
    gh_game_title_player *actor = NULL;
    int dead = 1;
    if (gh_enemy_manager_get_00290868(s->b.init, 15, &actor)) {
      pc = 0x295978;
      goto stopped;
    }
    if (actor && gh_r100_enemy_dead_0028fb38(&s->room_state, actor, &dead)) {
      pc = 0x28fb38;
      goto stopped;
    }
    if (dead || !((uint8_t *)s->r501_work.pointer)[0x398])
      break;
    if (room_stamp_pose(s, 15, position, NULL, &pc))
      goto stopped;
    if (gh_scene_at_move_r501_villager_002c0da8(&s->scene_at, area, position)) {
      pc = 0x2c0da8;
      goto stopped;
    }
    if (room_script_sleep(s, 1, &pc))
      goto stopped;
  }
  if (gh_scene_at_unlink_r501_villager_002c2fd8(&s->scene_at, area)) {
    pc = 0x2c2fd8;
    goto stopped;
  }
  return;
stopped:
  if (pc && !s->r501_frontier)
    s->r501_frontier = pc;
}
static int room_r501_first_schedule(gh_game_services *s, gh_native_task_entry entry, int protected_task,
                                    uint32_t *pc)
{
  const gh_scene_scenario_view scene = {s->scenario_scalar, sizeof(s->scenario_scalar), &s->scenario};
  int32_t slot;
  if (gh_scenario_exec_002c3890(scene, s->scenario_threads, -1, entry, s, -1, &slot, pc))
    return 0;
  if (protected_task && slot >= 0) {
    if ((unsigned)slot >= s->scenario.count || !s->scenario.records) {
      *pc = 0x2d5890;
      return 0;
    }
    s->scenario.records[slot].attributes |= 1;
  }
  return 1;
}
static int room_r501_first(gh_game_services *s, uint32_t *pc)
{
  if (!s || !pc || !s->r501_work.pointer) {
    if (pc)
      *pc = 0x770;
    return 0;
  }
  uint8_t *work = s->r501_work.pointer;
  if (!room_r501_first_schedule(s, room_r501_first_em_control_1c70, 1, pc) ||
      !room_r501_first_schedule(s, room_r501_first_ufo_0de8, 1, pc) ||
      !room_r501_first_schedule(s, room_r501_first_enemy_ship_08b8, 1, pc))
    return 0;
  work[0x398] = 1;
  if (!room_r501_first_schedule(s, room_r501_first_villager_27f8, 0, pc))
    return 0;
  work[0x399] = 0;
  *pc = 0;
  return 1;
}
