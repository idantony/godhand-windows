#ifndef GH_GAME_EFFECT_R806_COUNTER70_H
#define GH_GAME_EFFECT_R806_COUNTER70_H
#include "game_actor_motion_r806_counter70.h"
static inline const uint8_t *gh_em56_counter70_effect_record(const gh_actor_model *model,
                                                             const gh_title_player_view *actor)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const unsigned row = gh_em56_counter70_clip(m);
  if (!row || row == 0x2ac8 || !actor || actor != &model->enemy_entry->object.view ||
      actor->bytes != model->root.bytes)
    return NULL;
  const uint8_t *p = actor->bytes, *r = m->b.resource;
  if (gh_late_take_word(p + 0x2f4) != 0x01017000u && gh_late_take_word(p + 0x2f4) != 0x00017000u)
    return NULL;
  const size_t n = m->b.resource_bytes, s = m->sequence_offset;
  if (s > n || n - s < 32 || memcmp(r + s, "SEQ\0", 4) || r[s + 0x1c] != 1 ||
      gh_late_take_half(r + s + 0x16) != 1)
    return NULL;
  const unsigned o = gh_late_take_half(r + s + 0x14), i = (row - 0x27d8) / 8;
  if (o < 32 || o > n - s || n - s - o < 12)
    return NULL;
  const uint8_t *fx = r + s + o;
  const uint8_t expected[12] = {0, 0, 0, 0, 2, 0, i == 1 ? 0x80 : 0, 0, (uint8_t)(0x29 + i), 255, 7, 0};
  if (memcmp(fx, expected, 12) || m->sequence_stage || !m->sequence_effect_gate || !(p[0x410] & 0x80) ||
      gh_late_take_half(p + 0x3ae) != 1 || memcmp(p + 0x41c, &m->sequence_time, 4) ||
      !isfinite(m->sequence_time) || !isfinite(m->sequence_window) || m->sequence_window <= 0 ||
      m->sequence_time < 2 || m->sequence_time >= 2 + m->sequence_window || p[0x3b0] ||
      p[0x3b1] != 0x29 + i || gh_late_take_word(p + 0x3b4) || p[0x3b8] != 255 || p[0x3b9] != 7)
    return NULL;
  return fx;
}
#endif
