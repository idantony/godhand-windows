/* Original278940..278C2C shared cEm31/cEm32 flight: R401232 and
 * the actual five R600231 outer guards. Keep each owned MD0 and exact
 * row24. Height/turn are selected by the original constructor byte2FC,
 * without another random draw. Step/root and model/solid tail stay shared. */
#include "id_layout_rotation.h"
static void r401_em32_flight_begin(gh_enemy3031 *s)
{
  uint8_t *p = s->entry.object.view.bytes;
  static const uint32_t height[8] = {0x41800000u, 0x41400000u, 0x41900000u, 0x41600000u,
                                     0x41300000u, 0x41500000u, 0x41880000u, 0x41700000u};
  static const uint32_t turn[3] = {0x3c490fdbu, 0x3c834e46u, 0x3cab92a6u};
  put(p + 0x580, 0);
  put(p + 0x584, 0x3dcccccdu);
  put(p + 0x588, 0x3dcccccdu);
  put(p + 0x600, 0x3f800000u);
  put(p + 0x604, height[p[0x2fc] & 7]);
  put(p + 0x608, turn[p[0x2fc] % 3]);
}
static gh_actor_motion_status r401_em32_flight_step(gh_enemy3031 *s, const gh_enemy_actor_bindings *b,
                                                    const gh_title_player_view *player)
{
  gh_enemy_entry *e = &s->entry;
  uint8_t *p = e->object.view.bytes;
  const int native_flight =
      (e->b.work->room == 0x401 && e->request.object_kind == 0x232 && word(p + 0x564) == 0x232) ||
      (e->b.work->room == 0x600 && e->request.object_kind == 0x231 && word(p + 0x564) == 0x231 &&
       e->request.entry_number >= 0x3b && e->request.entry_number <= 0x3f && !e->request.flags &&
       !e->request.appearance && !e->request.dependency_flags && e->resource.file_extent_known &&
       e->resource.file_extent == 58816u);
  if (!gh_enemy3031_model_owner(&s->model.model) || !native_flight || word(p + 0x2f4) != 0x10200u ||
      !player || !player->alias_f0 || !e->object.view.alias_f0 || !b->canonical_rate ||
      !s->motion.original_call.complete || s->motion.original_call.start_frame_bits ||
      s->motion.original_call.blend_frames || s->motion.original_call.flags ||
      !s->motion.original_call.release_previous ||
      s->motion.motion.offset != word(e->resource.bytes + 0x24) ||
      s->motion.sequence_offset != word(e->resource.bytes + 0x28))
    return move_stop(s, 0x278940);
  uint32_t pc = 0;
  float from[3], to[3];
  memcpy(from, e->object.view.alias_f0, 12);
  memcpy(to, player->alias_f0, 12);
  for (unsigned i = 0; i < 3; i++)
    if (!isfinite(from[i]) || !isfinite(to[i]))
      return move_stop(s, 0x2a7498);
  const float rate = number(p + 0x5a8), gain = number(p + 0x600), height = number(p + 0x604),
              turn = number(p + 0x608);
  if (!isfinite(rate) || !isfinite(gain) || !isfinite(height) || !isfinite(turn) ||
      !isfinite(number(p + 0x618)))
    return move_stop(s, 0x278b00);
  fenv_t env;
  if (!arithmetic_begin(&env))
    return move_stop(s, 0x278b00);
  volatile float speed = rate * gain;
  if (fesetenv(&env) || !isfinite(speed))
    return move_stop(s, 0x158288);
  if (number(p + 0x618) > 900.0f) {
    if (!arithmetic_begin(&env))
      return move_stop(s, 0x2a7498);
    volatile float cap = rate * turn;
    cap = cap * number((const uint8_t *)e->b.work + 0x55c);
    float angle;
    gh_player_target_status z = gh_player_target_angle_002da038(e->b.boot_elf, e->b.boot_elf_bytes, from,
                                                                to, number(p + 0x104), cap, &angle, &pc);
    volatile float yaw = z ? 0 : number(p + 0x104) + angle;
    if (fesetenv(&env) || z)
      return move_stop(s, pc ? pc : 0x2da038);
    float wrapped;
    if (gh_id_angle_reference_001f7d48(yaw, &wrapped))
      return move_stop(s, 0x1f7d48);
    put_number(p + 0x104, wrapped);
  }
  /* 158288 reverses only when original434 bit4 is set. */
  put_number(p + 0x444, (word(p + 0x434) & 4u) ? -speed : speed);
  int ended;
  gh_actor_motion_status status =
      gh_actor_motion_step_00157c18(&s->motion, *b->canonical_rate, e->b.policy, &ended, &pc);
  if (status) {
    s->frontier = pc ? pc : 0x157c18;
    return status;
  }
  if (!arithmetic_begin(&env))
    return move_stop(s, 0x278b68);
  volatile float dy = from[1] - to[1];
  const float rise = dy > height ? 0.0f : number((const uint32_t[]){0x3dcccccdu});
  float velocity[3];
  volatile float vx = number(p + 0x580) * speed, vy = rise * speed, vz = number(p + 0x588) * speed;
  velocity[0] = vx;
  velocity[1] = vy;
  velocity[2] = vz;
  if (fesetenv(&env) || !isfinite(vx) || !isfinite(vy) || !isfinite(vz))
    return move_stop(s, 0x278bcc);
  put_number(p + 0x584, rise);
  memcpy(p + 0x330, velocity, 12);
  return GH_ACTOR_MOTION_OK;
}
