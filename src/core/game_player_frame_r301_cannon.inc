/* Original PL06 table3BD0E8 ->0010B9C0. Raw2F6 and half568 are original
 * persistent state; this byte cursor only resumes the current native call. */
#include "game_player_r301_cannon.h"
enum {
  C301_IDLE_OPEN = 1,
  C301_IDLE_STEP,
  C301_SHAKE_OPEN,
  C301_SHAKE_STEP,
  C301_HURT_DRAW,
  C301_HURT_OPEN,
  C301_HURT_VOICE,
  C301_HURT_VIBRATE,
  C301_EFFECT,
  C301_EFFECT_VOICE,
  C301_HURT_STEP,
  C301_DONE
};
/* The existing hurt_sound callback publishes this frame synchronously.
 * No extra damage ledger or persistent current-phase permission is needed. */
int gh_player_r301_cannon_sound_request(const gh_actor_model *model, const gh_motion_sound_request *q)
{
  const gh_game_player_frame *s = r700_projectile_sound_frame;
  if (!s || !s->bound || s->state_entry != 0x10b9c0 || !model || !q || s->b.model != model ||
      !s->b.player || !model->motion_owner || q != &s->damage_sound_request || q->model != model ||
      q->actor != &s->b.player->view || q->bank || q->other_actor || q->part || q->argument7 ||
      q->argument8 || q->sequence_owner || q->sequence_record_index || q->sequence_surface ||
      memcmp(q->sequence_record, (uint8_t[12]){0}, 12))
    return 0;
  const gh_actor_motion *m = model->motion_owner;
  const uint8_t *p = s->b.player->view.bytes;
  if (!gh_r301_cannon_binding(&m->b) || m->b.resource != s->b.resource ||
      m->b.resource_bytes != s->b.resource_bytes || !m->bound || !m->complete || !m->sequence_valid ||
      m->start_frame_bits || m->flags || p[0x2f4] != 6 || p[0x2f5])
    return 0;
  const gh_actor_motion_invocation *c = &m->original_call;
  if (!c->complete || !c->release_previous || c->model != model || c->work != s->b.work ||
      c->resource != s->b.resource || c->resource_bytes != s->b.resource_bytes ||
      c->motion_offset != m->motion.offset || c->candidate_offset != m->sequence_offset ||
      c->start_frame_bits || c->flags || c->blend_frames != m->blend_frames)
    return 0;
  if (q->program == 0x111)
    return s->script_wait_phase == C301_EFFECT_VOICE && (p[0x2f6] == 0 || p[0x2f6] == 3) &&
           !half(p + 0x568) && m->blend_frames == 3 && m->motion.offset == w(s->b.resource + 0x94c) &&
           m->sequence_offset == w(s->b.resource + 0x950);
  if (q->program != 0xce || s->script_wait_phase != C301_HURT_VOICE || p[0x2f6] != 4 ||
      m->blend_frames != 1)
    return 0;
  static const unsigned rows[] = {0x140, 0x4dc, 0x4e4};
  for (unsigned i = 0; i < 3; i++)
    if (m->motion.offset == w(s->b.resource + rows[i]) &&
        m->sequence_offset == w(s->b.resource + rows[i] + 4))
      return 1;
  return 0;
}
int gh_player_r301_cannon_effect_request(const gh_game_player_frame *s, const uint32_t position[3])
{
  if (!s || !position || !s->bound || s->state_entry != 0x10b9c0 || s->script_wait_phase != C301_EFFECT ||
      position != s->damage_position || !s->b.model || !s->b.model->motion_owner ||
      !gh_r301_cannon_binding(&s->b.model->motion_owner->b))
    return 0;
  const gh_actor_motion *m = s->b.model->motion_owner;
  const uint8_t *p = s->b.player->view.bytes;
  return p[0x2f4] == 6 && !p[0x2f5] && !half(p + 0x568) && (p[0x2f6] == 0 || p[0x2f6] == 3) && m->bound &&
         m->complete && m->sequence_valid && !m->start_frame_bits && m->blend_frames == 3 && !m->flags &&
         m->motion.offset == w(s->b.resource + 0x94c) && m->sequence_offset == w(s->b.resource + 0x950) &&
         m->original_call.complete && m->original_call.release_previous &&
         m->original_call.model == s->b.model && m->original_call.resource == s->b.resource &&
         m->original_call.resource_bytes == s->b.resource_bytes &&
         m->original_call.motion_offset == m->motion.offset &&
         m->original_call.candidate_offset == m->sequence_offset && !m->original_call.start_frame_bits &&
         m->original_call.blend_frames == 3 && !m->original_call.flags;
}
static gh_player_frame_status cannon_0010b9c0(gh_game_player_frame *s)
{
  const gh_player_frame_bindings *b = &s->b;
  uint8_t *p = b->player->view.bytes;
  uint32_t pc = 0;
  if (!b->model || !b->model->motion_owner || !gh_r301_cannon_binding(&b->model->motion_owner->b) ||
      p[0x2f4] != 6 || p[0x2f5])
    return fail(s, 0x10b9c0, GH_PLAYER_FRAME_UNSUPPORTED);
  if (!s->script_wait_phase) {
    put(p + 0x54c, 0x40a00000u);
    if (!b->solids)
      return fail(s, 0x1351d8, GH_PLAYER_FRAME_UNSUPPORTED);
    if (gh_collision_solid_set_enabled_001351d8(b->solids, &b->player->view, 0, &pc))
      return fail(s, pc ? pc : 0x1351d8, GH_PLAYER_FRAME_CALLEE);
    put(p + 0x15f4, w(p + 0x15f4) | 0x2000u);
    put(p + 0x5a8, 0x3f800000u);
    put(p + 0x444, (half(p + 0x434) & 4u) ? 0xbf800000u : 0x3f800000u);
    static const uint8_t phases[] = {C301_IDLE_OPEN,  C301_IDLE_STEP, C301_SHAKE_OPEN,
                                     C301_SHAKE_STEP, C301_HURT_DRAW, C301_HURT_STEP};
    s->script_wait_phase = p[0x2f6] < 6 ? phases[p[0x2f6]] : C301_DONE;
  }
  if (s->script_wait_phase == C301_HURT_DRAW) {
    uint32_t draw;
    if (gh_game_mt_next_0030f348(&b->init->random, &draw))
      return fail(s, 0x31cfe0, GH_PLAYER_FRAME_UNSUPPORTED);
    static const uint16_t rows[] = {0x140, 0x4dc, 0x4e4};
    s->idle_motion_word = rows[draw % 3u];
    s->script_wait_phase = C301_HURT_OPEN;
  }
  if (s->script_wait_phase == C301_IDLE_OPEN || s->script_wait_phase == C301_SHAKE_OPEN ||
      s->script_wait_phase == C301_HURT_OPEN) {
    const unsigned stage = s->script_wait_phase;
    const unsigned row = stage == C301_IDLE_OPEN    ? 0x28u
                         : stage == C301_SHAKE_OPEN ? 0x94cu
                                                    : (unsigned)s->idle_motion_word;
    const unsigned blend = stage == C301_IDLE_OPEN ? 5u : stage == C301_SHAKE_OPEN ? 3u : 1u;
    if (!b->initialize_motion || !b->rate)
      return fail(s, 0x2a8578, GH_PLAYER_FRAME_UNSUPPORTED);
    if (!s->pending_motion.player)
      s->pending_motion = (gh_player_motion_request){.player = b->player,
                                                     .model = b->model,
                                                     .work = b->work,
                                                     .resource = b->resource,
                                                     .resource_bytes = b->resource_bytes,
                                                     .motion_offset = w(b->resource + row),
                                                     .sequence_candidate_offset = w(b->resource + row + 4),
                                                     .blend_frames = blend,
                                                     .release_previous_sequence = 1,
                                                     .rate = b->rate};
    const gh_player_init_status status = b->initialize_motion(b->motion_context, &s->pending_motion, &pc);
    if (status)
      return fail(s, pc ? pc : 0x2a8578,
                  status == GH_PLAYER_INIT_UNSUPPORTED ? GH_PLAYER_FRAME_UNSUPPORTED
                                                       : GH_PLAYER_FRAME_CALLEE);
    if (stage == C301_HURT_OPEN)
      s->script_wait_phase = C301_HURT_VOICE;
    else {
      if (stage == C301_SHAKE_OPEN)
        sh(p + 0x568, 1);
      ++p[0x2f6];
      s->script_wait_phase = stage == C301_IDLE_OPEN ? C301_IDLE_STEP : C301_SHAKE_STEP;
    }
  }
  if (s->script_wait_phase == C301_HURT_VOICE) {
    const gh_player_frame_status status = hurt_sound(s, 0xce);
    if (status)
      return status;
    s->script_wait_phase = C301_HURT_VIBRATE;
  }
  if (s->script_wait_phase == C301_HURT_VIBRATE) {
    const gh_player_frame_status status = hurt_vibration_0012c348(s, 0);
    if (status)
      return status;
    ++p[0x2f6];
    s->script_wait_phase = C301_HURT_STEP;
  }
  if (s->script_wait_phase == C301_IDLE_STEP || s->script_wait_phase == C301_SHAKE_STEP ||
      s->script_wait_phase == C301_HURT_STEP) {
    if (!b->advance_motion || !b->rate)
      return fail(s, 0x157c18, GH_PLAYER_FRAME_UNSUPPORTED);
    const unsigned stage = s->script_wait_phase;
    int ended;
    const gh_player_motion_request request = {.player = b->player,
                                              .model = b->model,
                                              .work = b->work,
                                              .resource = b->resource,
                                              .resource_bytes = b->resource_bytes,
                                              .rate = b->rate};
    const gh_player_frame_status status = b->advance_motion(b->motion_context, &request, &ended, &pc);
    if (status)
      return fail(s, pc ? pc : 0x157c18, status);
    if (stage != C301_IDLE_STEP && ended)
      p[0x2f6] = 0;
    if (stage == C301_SHAKE_STEP && (half(p + 0x3ac) & 3u) && (int16_t)half(p + 0x568)) {
      float local[3], world[4], basis[16];
      static const uint32_t offsets[] = {0xbe4ccccdu, 0x3fc00000u, 0x3f000000u};
      for (unsigned i = 0; i < 3; i++) {
        uint32_t draw;
        if (gh_game_mt_next_0030f348(&b->init->random, &draw))
          return fail(s, 0x31d020, GH_PLAYER_FRAME_UNSUPPORTED);
        volatile float product = number(gh_frame_jitter_bits_0031d020_word(draw)) * number(0x3dcccccdu);
        volatile float value = product + number(offsets[i]);
        local[i] = value;
      }
      memcpy(basis, p + 0x80, sizeof basis);
      if (gh_scene_at_apply_world_001508d8(basis, local, world))
        return fail(s, 0x30a2b0, GH_PLAYER_FRAME_NUMERIC);
      memcpy(s->damage_position, world, 12);
      sh(p + 0x568, 0);
      s->script_wait_phase = C301_EFFECT;
    } else
      s->script_wait_phase = C301_DONE;
  }
  if (s->script_wait_phase == C301_EFFECT) {
    if (!b->cannon_effect)
      return fail(s, 0x306838, GH_PLAYER_FRAME_UNSUPPORTED);
    const gh_player_frame_status status = b->cannon_effect(b->damage_context, s->damage_position, &pc);
    if (status)
      return fail(s, pc ? pc : 0x306838, status);
    s->script_wait_phase = C301_EFFECT_VOICE;
  }
  if (s->script_wait_phase == C301_EFFECT_VOICE) {
    const gh_player_frame_status status = hurt_sound(s, 0x111);
    if (status)
      return status;
    s->script_wait_phase = C301_DONE;
  }
  return GH_PLAYER_FRAME_OK;
}
