#include "game_actor_motion_r603_pair3e.h"
/*22E53C/217C's sole frame-zero C8:09. Only its birth depends on
 *phase7; captured native C8 children keep the original immutable epoch.*/
static const uint8_t *r603_pair3e_effect_record(const gh_actor_model *model,
                                                const gh_title_player_view *actor)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || actor != &e->object.view || gh_r603_pair3e_row(m) != 0x217c || !m->bound ||
      !m->complete || !m->sequence_valid || !m->sequence_effect_gate ||
      w(actor->bytes + 0x2f4) != 0x00073e00u || h(actor->bytes + 0x3ae) != 1 ||
      !(actor->bytes[0x410] & 0x80))
    return NULL;
  const size_t at = m->sequence_offset, n = m->b.resource_bytes;
  static const uint8_t literal[12] = {0, 0, 0, 0, 0, 0, 0, 0xc8, 9, 255, 7, 0};
  if (at > n || n - at < 0x2c || memcmp(m->b.resource + at, "SEQ", 4) ||
      h(m->b.resource + at + 0x14) != 0x20 || h(m->b.resource + at + 0x16) != 1 ||
      m->b.resource[at + 0x1c] != 1 || memcmp(m->b.resource + at + 0x20, literal, 12))
    return NULL;
  const uint8_t *q = actor->bytes + 0x3b0;
  return q[0] == 0xc8 && q[1] == 9 && !q[2] && !q[3] && !w(q + 4) && q[8] == 255 && q[9] == 7 && !q[10] &&
                 !q[11]
             ? m->b.resource + at + 0x20
             : NULL;
}
