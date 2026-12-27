#include "game_actor_motion_r603_pair_getup.h"
/* Original257C8C own getup. Byte6=80 is the bank gate, part9=0. */
static const uint8_t *r603_pair_getup_root_record(const gh_actor_model *model,const gh_title_player_view *actor)
{
 const uint8_t *chase=r603_chase_root_record(model,actor);if(chase)return chase;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const unsigned row = m ? gh_r603_pair_getup_row(m) : 0;
  if (!e || !m || (row != 0xf34 && row != 0xf3c) || actor != &e->object.view ||
      model->root.bytes != actor->bytes || m->b.model != model)
    return NULL;
  const uint8_t *p = actor->bytes, *r = m->b.resource;
  const size_t se = m->sequence_offset, n = m->b.resource_bytes;
  const unsigned frame = row == 0xf34 ? 30u : 13u;
  if (m->sequence_stage || !m->sequence_effect_gate || !(p[0x410] & 0x80u) || h(p + 0x3ae) != 1 ||
      w(p + 0x3b0) != 0x258 || w(p + 0x3b4) != UINT32_MAX || w(p + 0x3b8) != 0x100 ||
      !isfinite(m->sequence_time) || !isfinite(m->sequence_window) || m->sequence_window <= 0 ||
      m->sequence_time < frame || m->sequence_time >= frame + m->sequence_window ||
      memcmp(p + 0x41c, &m->sequence_time, 4) || se > n || n - se < 32)
    return NULL;
  const uint8_t *seq = r + se;
  const unsigned off = h(seq + 0x14);
  const uint8_t literal[12] = {255, 255, 255, 255, (uint8_t)frame, 0, 128, 0x58, 2, 0, 1, 0};
  return !memcmp(seq, "SEQ\x00", 4) && seq[0x1c] == 1 && h(seq + 0x16) == 1 && off >= 32 && off <= n - se &&
                 n - se - off >= 12 && !memcmp(seq + off, literal, 12)
             ? seq + off
             : NULL;
}
static int r603_pair_getup_ground_source(const gh_actor_model *model, const gh_title_player_view *actor,
                                         int issuing)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || !model->work ||
      (model->work->room != 0x603 && model->work->room != 0x301) || m->b.model != model ||
      actor != &e->object.view || model->root.bytes != actor->bytes ||
      !gh_r603_attack_owner_mode(&m->b, !issuing))
    return 0;
  return !issuing || r603_pair_getup_root_record(model, actor) != NULL;
}
