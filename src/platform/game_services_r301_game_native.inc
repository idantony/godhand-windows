/* Original R3014C00: mode0=2AE0,1=2AE8,2=2EC0,3=32D8,4=3480.
 * Include after the five native ball APIs. phase/cursor are host transaction
 * receipts only; step/flags/round counters retain the authored controller. */
#include "game_services_r301_cannon_victory_native.inc"

static int room_r301_cannon_ball_live(gh_game_services *s, unsigned slot)
{
  if (!s || slot >= 5 || !s->b.work || s->b.work->room != 0x301 || !s->r301_cannon.constructed)
    return 0;
  gh_om_object *o = s->r301_cannon.ball[slot].object;
  gh_actor_model *m = NULL;
  gh_title_player_view v;
  if (!o || !o->registered || !o->acquired || !o->runtime_created || o->runtime_kind != 0x3b2 ||
      !o->initialization || !o->handle || gh_om_factory_object_view(&s->om_factory, o->handle, &v) ||
      v.bytes != o->view.bytes || v.alias_f0 != o->view.alias_f0 ||
      gh_om_factory_model_at(&s->om_factory, o->handle, &m) || !m || !m->ready || !m->parts_ready ||
      m->native_identity != m || m->root.bytes != o->view.bytes || m->work != s->b.work ||
      m->pools != &s->pools || !o->resource.file_extent_known || o->resource.kind != 0x3b2 ||
      o->resource.bytes != s->r301_ball_resource.bytes ||
      o->resource.file_extent != s->r301_ball_resource.file_extent ||
      o->resource.file_extent > o->resource.size || !o->resource.source.owner)
    return 0;
  return !gh_game_objects_validate_source(o->resource.source.owner, &o->resource.source, o->resource.bytes,
                                          o->resource.file_extent);
}
static int room_r301_game_position(gh_game_services *s, unsigned slot, float xyz[3], uint32_t *pc)
{
  if (slot >= 5) {
    *pc = 0x3930;
    return 1;
  }
  gh_om_object *o = s->r301_cannon.ball[slot].object;
  if (!o) {
    xyz[0] = xyz[1] = xyz[2] = 0;
    return 0;
  } /* Original NULL-object VF0 position. */
  if (!room_r301_cannon_ball_live(s, slot) || !o->view.alias_f0) {
    *pc = 0x3930;
    return 1;
  }
  memcpy(xyz, o->view.alias_f0, 12);
  for (unsigned i = 0; i < 3; i++)
    if (!isfinite(xyz[i])) {
      *pc = 0x3930;
      return 1;
    }
  return 0;
}
static int room_r301_game_distance(const float a[3], const float b[3], float *out, uint32_t *pc)
{
  fenv_t saved;
  if (feholdexcept(&saved)) {
    *pc = 0x3a10;
    return 1;
  }
  if (fesetround(FE_TOWARDZERO)) {
    (void)fesetenv(&saved);
    *pc = 0x3a10;
    return 1;
  }
  const volatile float x = a[0] - b[0], z = a[2] - b[2], xx = x * x, zz = z * z, sum = xx + zz;
  const float result = sqrtf(sum);
  if (fesetenv(&saved) || !isfinite(result)) {
    *pc = 0x3a10;
    return 1;
  }
  *out = result;
  return 0;
}
static int room_r301_game_color(gh_game_services *s, unsigned slot, int red, uint32_t *pc)
{
  if (slot >= 5) {
    *pc = 0x1b71a0;
    return 1;
  }
  gh_om_object *o = s->r301_cannon.ball[slot].object;
  if (!o)
    return 0;
  gh_actor_model *model = NULL;
  if (!room_r301_cannon_ball_live(s, slot) || gh_om_factory_model_at(&s->om_factory, o->handle, &model) ||
      !model) {
    *pc = 0x1b71a0;
    return 1;
  }
  const uint32_t rgb[3] = {0x3f800000u, red ? 0 : 0x3f800000u, red ? 0 : 0x3f800000u};
  for (unsigned i = 0; i < model->root.bytes[0x2b1]; i++) {
    const uint8_t *node = NULL;
    size_t mesh;
    if (gh_actor_model_node_at(model, i, &node, &mesh) || !node) {
      *pc = 0x14b6f8;
      return 1;
    }
    if (!node[0x40c] && gh_actor_model_node_set_rgb(model, i, rgb)) {
      *pc = 0x1b71a0;
      return 1;
    }
  }
  return 0;
}
/* Original3930: outside6 no cue, inside1.5 too late, otherwise exactly one
 * authored high-word button and no competing direction is required. */
static int room_r301_game_3930(gh_game_services *s, unsigned slot, unsigned *selector, uint32_t *pc)
{
  float xyz[3], player[3], distance;
  *selector = 0;
  if (slot >= 5 || s->r301_cannon.ball[slot].source > 3) {
    *pc = 0x3930;
    return 1;
  }
  if (!s->title_player.view.alias_f0) {
    *pc = 0x3930;
    return 1;
  }
  if (room_r301_game_position(s, slot, xyz, pc))
    return 1;
  memcpy(player, s->title_player.view.alias_f0, 12);
  if (room_r301_game_distance(xyz, player, &distance, pc))
    return 1;
  if (distance > 6)
    return 0;
  if (distance < 1.5f) {
    *selector = 2;
    return 0;
  }
  uint64_t pressed;
  memcpy(&pressed, (const uint8_t *)s->b.work + 0x1a0, 8);
  static const uint64_t forbidden[4] = {UINT64_C(0xe00000000), UINT64_C(0xd00000000), UINT64_C(0x700000000),
                                        UINT64_C(0xb00000000)};
  static const uint64_t correct[4] = {UINT64_C(0x100000000), UINT64_C(0x200000000), UINT64_C(0x800000000),
                                      UINT64_C(0x400000000)};
  const unsigned source = s->r301_cannon.ball[slot].source;
  *selector = (pressed & forbidden[source]) ? 4 : (pressed & correct[source]) ? 3 : 1;
  return 0;
}
static int room_r301_game_b2(gh_game_services *s, uint32_t *pc)
{
  if (!s->r301_cannon_id.sound) {
    *pc = 0x2cb968;
    return 1;
  }
  s->r301_game.sound_call_pc = 0x31b4;
  s->r301_game.sound_selector = 4;
  s->r301_game.sound_ball_index = s->r301_game.pool;
  int result = s->r301_cannon_id.sound(s, 0xb2, pc);
  s->r301_game.sound_call_pc = 0;
  s->r301_game.sound_selector = 0;
  s->r301_game.sound_ball_index = UINT_MAX;
  return result;
}
/* Exact side-effect frontiers. Subsequent issuer layers replace these two
 * real calls; no hit accounting/deletion is committed ahead of their effects. */
static int room_r301_mast_impact_3510(gh_game_services *s, uint32_t *pc)
{
  if (!s || !pc)
    return 1;
  *pc = 0x3510;
  unsigned slot = s->r301_game.pool;
  gh_om_object *mast = NULL;
  if (s->r301_cannon.mode != 2 || s->r301_game.phase != 14 || slot >= 5 || s->r301_game.cursor >= 5 ||
      s->r301_cannon.round_ball[s->r301_game.cursor] != slot ||
      !(s->r301_cannon.ball[slot].flags & 0x10u) || !room_r301_cannon_ball_live(s, slot) ||
      !room_r301_victory_mast_live(s, &mast))
    return 1;
  if (!s->r301_game.mast_impact_stage) {
    gh_effect_create_call *c = &s->r301_game.mast_impact_effect;
    if (!c->active) {
      const gh_effect_create_request request = {.bank = 1, .index = 5, .mode = -1, .selector = -1};
      if (gh_effect_create_begin(c, &request))
        return 1;
      memcpy(c->configuration_positioned_position, s->r301_game.impact_position, 12);
      c->configuration_positioned = 1;
      c->configuration_scale_explicit = 1;
      c->configuration_nested_scale = 0x3f800000u;
    }
    const gh_effect_create_bindings b = {
        .storage = player_effect_storage(s), .work = s->b.work, .random = &s->b.init->random,
        .atan_coeff = s->b.camera_envelope ? s->b.camera_envelope->atan_coeff : NULL};
    gh_effect_status e = gh_game_effect_create_00306528(c, &b);
    if (e || !c->complete) {
      *pc = c->frontier ? c->frontier : 0x306838;
      return 1;
    }
    s->r301_game.mast_impact_stage = 1;
  }
  if (s->r301_game.mast_impact_stage == 1) {
    s->r301_game.sound_call_pc = 0x35b4;
    int e = room_r301_cannon_mast_impact_sound(s, pc);
    s->r301_game.sound_call_pc = 0;
    if (e)
      return 1;
    s->r301_game.mast_impact_stage = 2;
  }
  if (s->r301_game.mast_impact_stage == 2) {
    ++s->r301_cannon.mast_hits;
    s->r301_cannon.hit_cooldown = 10;
    ++s->r301_cannon.round_hits;
    s->r301_game.mast_impact_stage = 3;
  }
  if (room_r301_ball_2220(s, slot, pc))
    return 1;
  s->r301_cannon.round_ball[s->r301_game.cursor] = UINT_MAX;
  s->r301_game.mast_impact_stage = 0;
  s->r301_game.mast_impact_effect = (gh_effect_create_call){0};
  *pc = 0;
  return 0;
}
static int room_r301_player_damage_10bd28(gh_game_services *s, uint32_t *pc)
{
  if (!s || !pc)
    return 1;
  *pc = 0x10bd28;
  unsigned pool = s->r301_game.pool;
  if (s->r301_game.phase != 15 || s->r301_cannon.mode != 2 || pool >= 5 || s->r301_game.cursor >= 5 ||
      s->r301_cannon.round_ball[s->r301_game.cursor] != pool || !(s->r301_cannon.ball[pool].flags & 4) ||
      !room_r301_cannon_ball_live(s, pool))
    return 1;
  uint8_t *p = s->title_player.view.bytes;
  uint16_t hp = 0;
  if (!p || p != s->player_model.root.bytes || s->title_player.view.size < 0x54c)
    return 1;
  memcpy(&hp, p + 0x54a, 2);
  if (!s->r301_game.damage_receipt.player) {
    if ((int16_t)hp <= 0) {
      *pc = 0;
      return 0;
    }
    s->r301_game.damage_stage = 0;
    s->r301_game.damage_hp = hp;
    s->r301_game.damage_effect = (gh_effect_create_call){0};
    s->r301_game.damage_sound = (gh_motion_sound_request){
        .model = &s->player_model, .actor = &s->title_player.view, .bank = 0, .program = 0x123};
    s->r301_game.damage_receipt = (gh_r301_cannon_contact){.player = &s->player_model,
                                                           .view = &s->title_player.view,
                                                           .factory = &s->om_factory,
                                                           .ball = s->r301_cannon.ball[pool].object,
                                                           .mode = &s->r301_cannon.mode,
                                                           .flags = &s->r301_cannon.ball[pool].flags,
                                                           .phase = &s->r301_game.phase,
                                                           .cursor = &s->r301_game.cursor,
                                                           .pool = &s->r301_game.pool,
                                                           .round_ball = s->r301_cannon.round_ball,
                                                           .stage = &s->r301_game.damage_stage,
                                                           .effect = &s->r301_game.damage_effect,
                                                           .sound = &s->r301_game.damage_sound,
                                                           .hp = hp};
  }
  if (s->r301_game.damage_stage == 3) {
    *pc = 0;
    return 0;
  }
  if (hp != s->r301_game.damage_hp)
    return 1;
  const gh_r301_cannon_contact *prior = s->player_model.r301_cannon_contact;
  s->player_model.r301_cannon_contact = &s->r301_game.damage_receipt;
  if (!gh_r301_cannon_contact_source(&s->player_model)) {
    s->player_model.r301_cannon_contact = prior;
    return 1;
  }
  if (!s->r301_game.damage_stage) {
    if (s->player_model.part_count > 4) {
      const gh_actor_part *part = NULL;
      if (gh_actor_model_part_at(&s->player_model, 4, &part) || !part->alias_f0) {
        s->player_model.r301_cannon_contact = prior;
        return 1;
      }
      gh_effect_create_call *c = &s->r301_game.damage_effect;
      if (!c->active) {
        const gh_effect_create_request request = {.bank = 0, .index = 3, .mode = -1, .selector = -1};
        if (gh_effect_create_begin(c, &request)) {
          s->player_model.r301_cannon_contact = prior;
          return 1;
        }
        memcpy(c->configuration_positioned_position, part->alias_f0, 12);
        c->configuration_positioned = 1;
        c->configuration_model = &s->player_model;
        c->configuration_scale_explicit = 1;
        c->configuration_nested_scale = 0x3f800000u;
      }
      const gh_effect_create_bindings b = {.storage = player_effect_storage(s),
                                           .work = s->b.work,
                                           .random = &s->b.init->random,
                                           .model = &s->player_model,
                                           .atan_coeff = s->b.camera_envelope ? s->b.camera_envelope->atan_coeff : NULL};
      gh_effect_status e = gh_game_effect_create_00306528(c, &b);
      if (e || !c->complete) {
        *pc = c->frontier ? c->frontier : 0x306838;
        s->player_model.r301_cannon_contact = prior;
        return 1;
      }
    }
    s->r301_game.damage_stage = 1;
  }
  if (s->r301_game.damage_stage == 1) {
    uint32_t handle = 0;
    gh_actor_motion_status e =
        gh_actor_attached_sound_motion(&s->player_sound, &s->r301_game.damage_sound, &handle, pc);
    if (e) {
      if (!*pc)
        *pc = 0x2cba48;
      s->player_model.r301_cannon_contact = prior;
      return 1;
    }
    s->r301_game.damage_stage = 2;
  }
  s->player_model.r301_cannon_contact = prior;
  /* Original10BD98 debit follows both real callees, once. */
  if (s->r301_game.damage_stage == 2) {
    hp = (int16_t)hp > 10 ? (uint16_t)(hp - 10) : 0;
    memcpy(p + 0x54a, &hp, 2);
    const uint8_t dead[4] = {2, 1, 0, 1}, live[4] = {6, 0, 4, 0};
    memcpy(p + 0x2f4, hp ? live : dead, 4);
    s->r301_game.damage_stage = 3;
  }
  *pc = 0;
  return 0;
}
int room_r301_game_2ec0(gh_game_services *s, uint32_t *pc)
{
  if (!s || !pc || !s->b.work || s->b.work->room != 0x301 || !s->module.bound || s->module.room != 0x301 ||
      s->r301_init_stage != 12 || !s->r301_cannon.constructed || s->r301_cannon.mode != 2) {
    if (pc)
      *pc = 0x2ec0;
    return 1;
  }
  *pc = 0;
  if (!s->title_player.ready || !s->title_player.view.bytes)
    return 0;
  if (s->title_player.view.size < 0x6a4 || !s->title_player.view.alias_f0) {
    *pc = 0x2ec0;
    return 1;
  }
  if (!s->r301_game.phase) {
    s->r301_cannon.flags &= ~8u;
    s->r301_game.phase = 1;
  }
  if (s->r301_game.phase == 1) {
    switch (s->r301_cannon.step) {
    case 0:
      s->r301_cannon.step = 1;
      s->r301_game.ui450 = 0;
      break;
    case 1:
      if (s->r301_cannon.round_timer) {
        --s->r301_cannon.round_timer;
        break;
      }
      if (s->r301_cannon.round_index >= 5) {
        *pc = 0x2fac;
        return 1;
      }
      for (unsigned i = 0; i < 5; i++)
        s->r301_cannon.round_ball[i] = UINT_MAX;
      s->r301_cannon.shots_fired = s->r301_cannon.round_hits = 0;
      s->r301_cannon.round_size = 1u + s->r301_cannon.round_index;
      ++s->r301_cannon.step;
      break;
    case 2:
      if ((int32_t)s->r301_cannon.shots_fired >= (int32_t)s->r301_cannon.round_size)
        break;
      if (s->r301_cannon.shot_timer) {
        --s->r301_cannon.shot_timer;
        break;
      }
      if (s->r301_cannon.shots_fired < 5) {
        uint32_t draw;
        if (gh_game_mt_next_0030f348(&s->b.init->random, &draw)) {
          *pc = 0x31cfe0;
          return 1;
        }
        s->r301_game.source = draw & 3u;
        s->r301_game.phase = 2;
      }
      break;
    case 3: {
      int active = 0;
      for (unsigned i = 0; i < 5; i++)
        active |= (s->r301_cannon.ball[i].flags & 1u) != 0;
      if (active)
        break;
      if ((int)s->r301_cannon.round_index < (int)s->r301_cannon.round_limit - 1 &&
          s->r301_cannon.round_hits == s->r301_cannon.round_size)
        ++s->r301_cannon.round_index;
      s->r301_cannon.step = 0;
      s->r301_cannon.round_timer = 75;
      break;
    }
    default:
      break;
    }
    if (s->r301_game.phase == 1) {
      s->r301_game.phase = 3;
      s->r301_game.cursor = 0;
    }
  }
  if (s->r301_game.phase == 2) {
    unsigned slot = UINT_MAX;
    if (room_r301_ball_3760(s, s->r301_game.source, &slot, pc))
      return 1;
    if (slot != UINT_MAX && slot >= 5) {
      *pc = 0x3760;
      return 1;
    }
    const unsigned n = s->r301_cannon.shots_fired;
    if (n >= 5) {
      *pc = 0x3024;
      return 1;
    }
    s->r301_cannon.round_ball[n] = slot;
    s->r301_cannon.shot_timer = s->r301_cannon.shot_interval;
    ++s->r301_cannon.shots_fired;
    if ((int32_t)s->r301_cannon.shots_fired >= (int32_t)s->r301_cannon.round_size)
      ++s->r301_cannon.step;
    s->r301_game.phase = 3;
    s->r301_game.cursor = 0;
  }
  if (s->r301_game.phase == 3) {
    for (; s->r301_game.cursor < 5; ++s->r301_game.cursor) {
      unsigned slot = s->r301_cannon.round_ball[s->r301_game.cursor];
      if (slot == UINT_MAX)
        continue;
      if (slot >= 5) {
        *pc = 0x30e4;
        return 1;
      }
      if (s->r301_cannon.ball[slot].flags & 6u)
        continue;
      s->r301_game.pool = slot;
      if (room_r301_game_3930(s, slot, &s->r301_game.selector, pc))
        return 1;
      if (s->r301_game.selector == 4) {
        s->r301_game.phase = 4;
        break;
      }
      if (s->r301_game.selector == 3)
        s->r301_cannon.ball[slot].flags |= 2u;
      else if (s->r301_game.selector == 2)
        s->r301_cannon.ball[slot].flags |= 4u;
      s->r301_game.phase = 12;
      break;
    }
    if (s->r301_game.phase == 3) {
      s->r301_game.phase = 5;
      s->r301_game.cursor = 0;
    }
  }
  if (s->r301_game.phase == 4) {
    if (room_r301_game_b2(s, pc))
      return 1;
    s->r301_cannon.ball[s->r301_game.pool].flags |= 4u;
    s->r301_game.phase = 12;
  }
  if (s->r301_game.phase == 12) {
    if (room_r301_game_color(s, s->r301_game.pool, s->r301_game.selector == 1, pc))
      return 1;
    s->r301_game.phase = 5;
    s->r301_game.cursor = 0;
  }
  if (s->r301_game.phase == 5) {
    if ((int16_t)(u32(s->title_player.view.bytes + 0x548) >> 16) <= 0) {
      s->r301_game.phase = 0;
      return 0;
    }
    float player[3];
    memcpy(player, s->title_player.view.alias_f0, 12);
    for (unsigned i = 0; i < 5; i++) {
      unsigned slot = s->r301_cannon.round_ball[i];
      if (slot == UINT_MAX)
        continue;
      if (slot >= 5) {
        *pc = 0x3d58;
        return 1;
      }
      uint32_t flags = s->r301_cannon.ball[slot].flags;
      if (!(flags & 2u) || (flags & 8u))
        continue;
      float xyz[3], distance;
      if (room_r301_game_position(s, slot, xyz, pc) || room_r301_game_distance(xyz, player, &distance, pc))
        return 1;
      if (distance <= 2) {
        static const uint8_t action[] = {1, 2, 3, 0};
        unsigned source = s->r301_cannon.ball[slot].source;
        if (source > 3) {
          *pc = 0x3e7c;
          return 1;
        }
        uint8_t *p = s->title_player.view.bytes;
        p[0x2f4] = 6;
        p[0x2f5] = 0;
        p[0x2f6] = 2;
        p[0x2f7] = action[source];
        s->r301_cannon.ball[slot].flags |= 8u;
        break;
      }
    }
    s->r301_game.phase = 6;
    s->r301_game.cursor = 0;
  }
  if (s->r301_game.phase == 6) {
    float player[3];
    memcpy(player, s->title_player.view.alias_f0, 12);
    for (; s->r301_game.cursor < 5; ++s->r301_game.cursor) {
      unsigned slot = s->r301_cannon.round_ball[s->r301_game.cursor];
      if (slot == UINT_MAX)
        continue;
      if (slot >= 5) {
        *pc = 0x3ed0;
        return 1;
      }
      uint32_t flags = s->r301_cannon.ball[slot].flags;
      if (!(flags & 8u) || (flags & 0x10u))
        continue;
      float xyz[3], distance;
      if (room_r301_game_position(s, slot, xyz, pc) || room_r301_game_distance(xyz, player, &distance, pc))
        return 1;
      if (distance <= 1.5f) {
        if (room_r301_ball_23a8(s, slot, pc))
          return 1;
        break;
      }
    }
    s->r301_game.phase = 7;
    s->r301_game.cursor = 0;
  }
  if (s->r301_game.phase == 7) {
    for (; s->r301_game.cursor < 5; ++s->r301_game.cursor) {
      unsigned slot = s->r301_cannon.round_ball[s->r301_game.cursor];
      if (slot == UINT_MAX)
        continue;
      if (slot >= 5) {
        *pc = 0x3228;
        return 1;
      }
      if (room_r301_ball_22a0(s, slot, pc))
        return 1;
    }
    s->r301_game.phase = 8;
    s->r301_game.cursor = 0;
  }
  if (s->r301_game.phase == 8) {
    gh_om_object *mast = NULL;
    if (s->r301_cannon.mast) {
      if (room_r206_resolve(s, s->r301_cannon.mast, 0x416, &mast, pc))
        return 1;
    }
    if (mast) {
      if (s->r301_cannon.hit_cooldown)
        --s->r301_cannon.hit_cooldown;
      else {
        if (!mast->view.alias_f0) {
          *pc = 0x363c;
          return 1;
        }
        float target[3];
        memcpy(target, mast->view.alias_f0, 12);
        for (; s->r301_game.cursor < 5; ++s->r301_game.cursor) {
          unsigned slot = s->r301_cannon.round_ball[s->r301_game.cursor];
          if (slot == UINT_MAX)
            continue;
          if (slot >= 5) {
            *pc = 0x3618;
            return 1;
          }
          if (!(s->r301_cannon.ball[slot].flags & 0x10u))
            continue;
          float xyz[3], distance;
          if (room_r301_game_position(s, slot, xyz, pc) ||
              room_r301_game_distance(xyz, target, &distance, pc))
            return 1;
          if (distance <= 5) {
            s->r301_game.pool = slot;
            s->r301_game.impact_position[0] = target[0];
            s->r301_game.impact_position[1] = xyz[1];
            s->r301_game.impact_position[2] = target[2];
            s->r301_game.phase = 14;
            break;
          }
        }
      }
    }
    if (s->r301_game.phase == 8)
      s->r301_game.phase = 9;
  }
  if (s->r301_game.phase == 14) {
    if (room_r301_mast_impact_3510(s, pc))
      return 1;
    s->r301_game.phase = 9;
  }
  if (s->r301_game.phase == 9) {
    if ((int32_t)s->r301_cannon.mast_hits >= (int32_t)s->r301_cannon.goal_hits) {
      s->r301_cannon.flags &= ~0x40u;
      s->r301_game.phase = 10;
      s->r301_game.cursor = 0;
    } else {
      s->r301_game.phase = 11;
      s->r301_game.cursor = 0;
    }
  }
  if (s->r301_game.phase == 10) {
    for (; s->r301_game.cursor < 5; ++s->r301_game.cursor)
      if (room_r301_ball_38f8(s, s->r301_game.cursor, pc))
        return 1;
    s->b.sound_control->bgm_state_13c = 3;
    s->r301_cannon.flags = 0;
    s->r301_cannon.mode = 3;
    s->r301_cannon.step = 0;
    s->r301_game.phase = 0;
    return 0;
  }
  if (s->r301_game.phase == 11) {
    float player[3];
    memcpy(player, s->title_player.view.alias_f0, 12);
    for (; s->r301_game.cursor < 5; ++s->r301_game.cursor) {
      unsigned slot = s->r301_cannon.round_ball[s->r301_game.cursor];
      if (slot == UINT_MAX)
        continue;
      if (slot >= 5) {
        *pc = 0x3bc8;
        return 1;
      }
      if (!(s->r301_cannon.ball[slot].flags & 4u))
        continue;
      float xyz[3], distance;
      if (room_r301_game_position(s, slot, xyz, pc) || room_r301_game_distance(xyz, player, &distance, pc))
        return 1;
      if (distance <= 1.5f) {
        s->r301_game.pool = slot;
        s->r301_game.phase = 15;
        break;
      }
    }
    if (s->r301_game.phase == 11) {
      s->r301_game.phase = 0;
      return 0;
    }
  }
  if (s->r301_game.phase == 15) {
    if (room_r301_player_damage_10bd28(s, pc))
      return 1;
    if (room_r301_ball_2220(s, s->r301_game.pool, pc))
      return 1;
    s->r301_game.damage_receipt = (gh_r301_cannon_contact){0};
    s->r301_game.damage_stage = 0;
    s->r301_cannon.round_ball[s->r301_game.cursor] = UINT_MAX;
    s->r301_cannon.flags |= 8u;
    s->r301_game.phase = 0;
  }
  return 0;
}
