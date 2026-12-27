#include "game_actor_motion_r603_chase.h"
static const uint8_t *r603_chase_root_record(const gh_actor_model *model, const gh_title_player_view *actor)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !m || !gh_r603_chase_row(m) || actor != &e->object.view || model->root.bytes != actor->bytes ||
      m->b.model != model)
    return NULL;
  const uint8_t *p = actor->bytes, *r = m->b.resource;
  const size_t se = m->sequence_offset, n = m->b.resource_bytes;
  if (h(p + 0x2f4) != 0x700 || p[0x2f6] != 1 || p[0x2f7] > 1 || m->sequence_stage ||
      !m->sequence_effect_gate || !(p[0x410] & 0x80u) || h(p + 0x3ae) != 1 || w(p + 0x3b0) != 0x258 ||
      w(p + 0x3b4) != UINT32_MAX || w(p + 0x3b8) != 0x100 || !isfinite(m->sequence_time) ||
      !isfinite(m->sequence_window) || m->sequence_window <= 0 || m->sequence_time < 21 ||
      m->sequence_time >= 21 + m->sequence_window || memcmp(p + 0x41c, &m->sequence_time, 4) || se > n ||
      n - se < 32)
    return NULL;
  const uint8_t *seq = r + se;
  const unsigned off = h(seq + 0x14);
  static const uint8_t literal[12] = {255, 255, 255, 255, 21, 0, 0, 0x58, 2, 0, 1, 0};
  return !memcmp(seq, "SEQ\0", 4) && seq[0x1c] == 1 && h(seq + 0x16) == 1 && off >= 32 && off <= n - se &&
                 n - se - off >= 12 && !memcmp(seq + off, literal, 12)
             ? seq + off
             : NULL;
}
