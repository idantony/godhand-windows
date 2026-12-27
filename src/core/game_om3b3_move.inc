#include "game_om3b3.h"
/* This callback witness exists only during the original synchronous SeCall. */
int gh_om3b3_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_om_object *o = gh_om3b3_registered_owner(m, NULL);
  if (!o || !q)
    return 0;
  const gh_om3b3_state *t = (const gh_om3b3_state *)o->initialization;
  const gh_om_frame_state *s = t->pending_frame;
  if (!s || s->object != o || !s->runtime_bound || s->entry != 0x1b4068 || q != &s->break_sound ||
      q->model != m || q->actor != &o->view || q->other_actor || q->part || q->argument7 || q->argument8 ||
      q->sequence_owner || q->sequence_record_index || q->sequence_surface ||
      memcmp(q->sequence_record, (const uint8_t[12]){0}, 12))
    return 0;
  const uint8_t *p = o->view.bytes;
  if (t->sound_stage == 1)
    return q->bank == 2 && q->program == ((int16_t)half(p + 0x54a) <= 0 ? 0x89 : 0x8e);
  if (t->sound_stage == 2)
    return !q->bank && q->program == 0xa;
  return t->sound_stage == 3 && p[0x2f4] == 2 && p[0x2f5] == 1 && t->move_sound_pending && q->bank == 2 &&
         q->program == 0xab;
}
static gh_object_step_status om3b3_stop_loop_001b4ad0(gh_om_frame_state *s, uint32_t *f)
{
  gh_om3b3_state *t = (gh_om3b3_state *)s->object->initialization;
  if (!t->loop_sound_handle)
    return GH_OBJSTEP_OK;
  if (!s->runtime.stop_sound)
    return fail(s, 0x2cbba0, f, GH_OBJSTEP_UNSUPPORTED);
  uint32_t pc = 0;
  gh_object_step_status status = s->runtime.stop_sound(s->runtime.context, t->loop_sound_handle, &pc);
  if (status)
    return fail(s, pc ? pc : 0x2cbba0, f, status);
  t->loop_sound_handle = 0;
  put(s->object->view.bytes + 0x648, 0);
  return GH_OBJSTEP_OK;
}
#include "game_om3b3_break.inc"
static gh_object_step_status om3b3_part(gh_om_frame_state *s, unsigned i, const gh_actor_part **out,
                                        uint32_t *f)
{
  gh_om3b3_state *t = (gh_om3b3_state *)s->object->initialization;
  if (gh_actor_model_part_at(&t->common.model, i, out) || !*out || !(*out)->bytes)
    return fail(s, 0x14bfe0, f, GH_OBJSTEP_UNSUPPORTED);
  return GH_OBJSTEP_OK;
}
static gh_object_step_status om3b3_path_001b51b0(gh_om_frame_state *s, float rate, uint32_t *f)
{
  gh_om3b3_state *t = (gh_om3b3_state *)s->object->initialization;
  uint8_t *p = s->object->view.bytes, *pos = s->object->view.alias_f0;
  if (!t->points)
    return GH_OBJSTEP_OK;
  const unsigned next = half(p + 0x60a), count = half(p + 0x608);
  if (count != t->point_count || next >= count || !count)
    return fail(s, 0x1b51dc, f, GH_OBJSTEP_UNSUPPORTED);
  float delta[3], length;
  for (unsigned i = 0; i < 3; i++)
    delta[i] = add(t->points[next][i], -number(pos + 4 * i));
  length = sqrtf(add(add(mul(delta[0], delta[0]), mul(delta[1], delta[1])), mul(delta[2], delta[2])));
  if (!isfinite(length))
    return fail(s, 0x101e28, f, GH_OBJSTEP_UNSUPPORTED);
  const float amount = mul(number(p + 0x610), rate);
  for (unsigned i = 0; i < 3; i++) {
    const float n = length > 0 ? delta[i] / length : delta[i];
    const float v = add(number(pos + 4 * i), mul(n, amount));
    memcpy(pos + 4 * i, &v, 4);
  }
  const float dx = add(t->points[next][0], -number(pos)), dz = add(t->points[next][2], -number(pos + 8));
  if (add(mul(dx, dx), mul(dz, dz)) <= mul(mul(number(p + 0x60c), number(p + 0x60c)), 1.5f)) {
    memcpy(pos, t->points[next], 12);
    uint32_t flags = word(p + 0x600);
    unsigned target = next;
    if (flags & 2u) {
      if (flags & 1u) {
        if (next)
          target = next - 1;
        else {
          target = 1;
          flags &= ~1u;
        }
      } else {
        if (next == count - 1) {
          target = count - 2;
          flags |= 1u;
        } else
          target = next + 1;
      }
    } else if (flags & 1u) {
      if (next)
        target = next - 1;
    } else if (next < count - 1)
      target = next + 1;
    sh(p + 0x60a, (uint16_t)target);
    put(p + 0x600, flags);
  }
  return GH_OBJSTEP_OK;
}
static gh_object_step_status om3b3_state_001b43c8(gh_om_frame_state *s, const gh_boot_work *work,
                                                  float rate, uint32_t *f)
{
  (void)work;
  gh_om3b3_state *t = (gh_om3b3_state *)s->object->initialization;
  uint8_t *p = s->object->view.bytes;
  const gh_actor_part *part = NULL;
  gh_object_step_status status;
  uint32_t pc = 0;
  if (p[0x2f4] == 0) {
    if (!p[0x2f5]) {
      memcpy(p + 0x630, p + 0x62c, 4);
      p[0x2f5] = 1;
    }
    if (p[0x2f5] != 1)
      return fail(s, 0x1b43c8, f, GH_OBJSTEP_UNSUPPORTED);
    const float wait = number(p + 0x630);
    if (wait <= 0) {
      p[0x2f4] = 1;
      p[0x2f5] = 0;
    } else {
      const float v = add(wait, -rate);
      memcpy(p + 0x630, &v, 4);
    }
  } else if (p[0x2f4] == 1) {
    if (!p[0x2f5]) {
      put(p + 0x63c, 30);
      memcpy(p + 0x640, p + 0x104, 4);
      p[0x2f5] = 1;
    }
    if (p[0x2f5] == 1) {
      unsigned count = word(p + 0x63c);
      if (count) {
        const uint32_t bits = 0x3d8efa35;
        float angle;
        memcpy(&angle, &bits, 4);
        angle = add(number(p + 0x640), mul((float)(count & 1u), angle));
        memcpy(p + 0x104, &angle, 4);
        put(p + 0x63c, count - 1);
      } else
        p[0x2f5] = 2;
    } else if (p[0x2f5] == 2) {
      p[0x2f4] = 2;
      p[0x2f5] = 0;
      memcpy(p + 0x104, p + 0x640, 4);
    } else
      return fail(s, 0x1b4460, f, GH_OBJSTEP_UNSUPPORTED);
  } else if (p[0x2f4] == 2) {
    if (!p[0x2f5]) {
      uint8_t random;
      if (!s->runtime.frame_random || gh_frame_random_byte_0031cef8(s->runtime.frame_random, &random))
        return fail(s, 0x31cef8, f, GH_OBJSTEP_UNSUPPORTED);
      const unsigned v = random > 6 ? 6 : random;
      const float wait = add(number(p + 0x634), (float)(v * 10));
      memcpy(p + 0x638, &wait, 4);
      put(p + 0x610, 0);
      p[0x2f6] = 2;
      p[0x2f5] = 1;
      t->move_sound_pending = 1;
      s->break_sound = (gh_motion_sound_request){
          .model = &t->common.model, .actor = &s->object->view, .bank = 2, .program = 0xab};
    }
    if (t->move_sound_pending) {
      if (!s->runtime.break_sound)
        return fail(s, 0x2cba48, f, GH_OBJSTEP_UNSUPPORTED);
      t->pending_frame = s;
      t->sound_stage = 3;
      uint32_t handle = 0;
      gh_actor_motion_status sound =
          s->runtime.break_sound(s->runtime.context, &s->break_sound, &handle, &pc);
      t->pending_frame = NULL;
      t->sound_stage = 0;
      if (sound)
        return fail(s, pc ? pc : 0x2cba48, f, GH_OBJSTEP_UNSUPPORTED);
      t->loop_sound_handle = handle;
      put(p + 0x648, handle);
      t->move_sound_pending = 0;
    }
    if (p[0x2f5] == 1) {
      float speed = add(number(p + 0x610), mul(number(p + 0x614), rate));
      memcpy(p + 0x610, &speed, 4);
      if (speed >= number(p + 0x60c)) {
        status = om3b3_part(s, 8, &part, f);
        if (status)
          return status;
        float scale = add(number(part->bytes + 0x110), mul(.1f, rate));
        if (scale > 1)
          scale = 1;
        memcpy(part->bytes + 0x110, &scale, 4);
        if (scale >= 1) {
          if (t->created[1] == 1 && gh_hitarea_object_set_active_001fd668(&t->attack, 1, &pc))
            return fail(s, pc, f, GH_OBJSTEP_UNSUPPORTED);
          if (t->created[2] == 1 && gh_hitarea_object_set_active_001fd668(&t->contact, 1, &pc))
            return fail(s, pc, f, GH_OBJSTEP_UNSUPPORTED);
          p[0x2f5] = 2;
        }
        memcpy(p + 0x610, p + 0x60c, 4);
      }
    } else if (p[0x2f5] == 2) {
      float wait = number(p + 0x638);
      if (wait <= 0) {
        p[0x2f5] = 3;
        p[0x2f6] = 3;
      } else {
        wait = add(wait, -rate);
        memcpy(p + 0x638, &wait, 4);
      }
    } else if (p[0x2f5] == 3) {
      status = om3b3_part(s, 8, &part, f);
      if (status)
        return status;
      float scale = add(number(part->bytes + 0x110), -.1f);
      if (scale < .2f)
        scale = .2f;
      memcpy(part->bytes + 0x110, &scale, 4);
      if (scale <= .2f) {
        if (t->created[1] == 1 && gh_hitarea_object_set_active_001fd668(&t->attack, 0, &pc))
          return fail(s, pc, f, GH_OBJSTEP_UNSUPPORTED);
        if (t->created[2] == 1 && gh_hitarea_object_set_active_001fd668(&t->contact, 0, &pc))
          return fail(s, pc, f, GH_OBJSTEP_UNSUPPORTED);
      }
      float speed = add(number(p + 0x610), -number(p + 0x618));
      memcpy(p + 0x610, &speed, 4);
      if (speed <= 0) {
        status = om3b3_stop_loop_001b4ad0(s, f);
        if (status)
          return status;
        put(p + 0x610, 0);
        memset(p + 0x2f4, 0, 3);
      }
    } else
      return fail(s, 0x1b4528, f, GH_OBJSTEP_UNSUPPORTED);
    return om3b3_path_001b51b0(s, rate, f);
  } else if (p[0x2f4] == 3)
    return om3b3_break_001b4a18(s, work, f);
  else if (p[0x2f4] == 4)
    return remove_object(s, f);
  else
    return fail(s, 0x1b4068, f, GH_OBJSTEP_UNSUPPORTED);
  return GH_OBJSTEP_OK;
}
static gh_object_step_status om3b3_move_001b4068(gh_om_frame_state *s, const gh_boot_work *work,
                                                 uint32_t *f)
{
  gh_om3b3_state *t = (gh_om3b3_state *)s->object->initialization;
  uint8_t *p = s->object->view.bytes;
  if (gh_om3b3_registered_owner(&t->common.model, NULL) != s->object || !s->runtime_bound ||
      !s->runtime.init || !s->runtime.canonical_rate)
    return fail(s, 0x1b4068, f, GH_OBJSTEP_ARGUMENT);
  const float rate = mul(number(s->runtime.init->enemies + 0x548), *s->runtime.canonical_rate);
  const float global_rate = mul(rate, *s->runtime.canonical_rate);
  if (!isfinite(global_rate) || global_rate < 0)
    return fail(s, 0x292f50, f, GH_OBJSTEP_UNSUPPORTED);
  gh_object_step_status status;
  const gh_actor_part *part = NULL;
  if (!s->r300_3b3_move_stage) {
    status = om3b3_contact_001b4088(s, work, f);
    if (status)
      return status;
    s->r300_3b3_move_stage = 1;
  }
  if (s->r300_3b3_move_stage == 1) {
    status = om3b3_state_001b43c8(s, work, global_rate, f);
    if (status)
      return status;
    s->r300_3b3_move_stage = 2;
  }
  if (s->r300_3b3_move_stage == 2) {
    unsigned phase = p[0x2f6];
    float velocity = number(p + 0x620);
    if (!phase) {
      p[0x2f6] = 1;
      velocity = 0;
    } else if (phase == 2) {
      velocity = add(velocity, mul(number(p + 0x624), global_rate));
      if (velocity >= number(p + 0x61c))
        velocity = number(p + 0x61c);
    } else if (phase == 3) {
      velocity = add(velocity, -mul(number(p + 0x628), global_rate));
      if (velocity <= 0)
        velocity = 0;
    }
    memcpy(p + 0x620, &velocity, 4);
    status = om3b3_part(s, 0, &part, f);
    if (status)
      return status;
    const float yaw = add(number(part->bytes + 0x104), mul(velocity, global_rate));
    memcpy(part->bytes + 0x104, &yaw, 4);
    s->r300_3b3_move_stage = 3;
  }
  if (s->r300_3b3_move_stage == 3) {
    if (word(p + 0x600) & 0x10u) {
      const int16_t count = (int16_t)half(p + 0x644);
      if (!count) {
        for (unsigned i = 0; i < t->common.model.script.mesh_count; i++) {
          const gh_actor_node_packets *n;
          if (gh_actor_model_packet_at(&t->common.model, i, &n))
            return fail(s, 0x1b71a0, f, GH_OBJSTEP_UNSUPPORTED);
          if (!n->node[0x40c])
            for (unsigned k = 0; k < 3; k++)
              put(n->node + 0x3a0 + 4 * k, 0x3f800000);
        }
        put(p + 0x600, word(p + 0x600) & ~0x10u);
      } else {
        status = om3b3_part(s, 0, &part, f);
        if (status)
          return status;
        const uint32_t bits = 0x3dd67750;
        float step;
        memcpy(&step, &bits, 4);
        if (count & 1)
          step = -step;
        step = add(number(part->bytes + 0x104), step);
        memcpy(part->bytes + 0x104, &step, 4);
        sh(p + 0x644, (uint16_t)(count - 1));
      }
    }
    s->r300_3b3_move_stage = 4;
  }
  if (s->r300_3b3_move_stage == 4) {
    float angle = number(p + 0x964);
    if (p[0x2f4] != 0 && p[0x2f4] != 1) {
      put(p + 0x964, 0);
      angle = 0;
    } else if (angle > 0) {
      if (p[0x2f4] == 1) {
        angle = add(angle, -.05f);
        if (angle < 0)
          angle = 0;
        memcpy(p + 0x964, &angle, 4);
      }
      for (unsigned i = 9; i <= 10; i++) {
        status = om3b3_part(s, i, &part, f);
        if (status)
          return status;
        if (!part->alias_d0)
          return fail(s, 0x1b4228, f, GH_OBJSTEP_UNSUPPORTED);
        memcpy(part->alias_d0, &angle, 4);
      }
    }
    s->r300_3b3_move_stage = 5;
  }
  if (s->r300_3b3_move_stage == 5) {
    const gh_player_terrain_bindings terrain = {.tables = s->runtime.scene_tables,
                                                .actor = &s->object->view};
    int hit = 0;
    uint32_t pc = 0;
    if (gh_player_terrain_floor_001329c0(&s->om35e.floor, &terrain, 10, s->om35e.floor_position, NULL, NULL,
                                         &hit, &pc))
      return fail(s, pc ? pc : 0x1329c0, f, GH_OBJSTEP_UNSUPPORTED);
    if (hit)
      memcpy(s->object->view.alias_f0 + 4, s->om35e.floor_position + 1, 4);
    s->r300_3b3_move_stage = 6;
  }
  s->phase = 4;
  return GH_OBJSTEP_OK;
}
