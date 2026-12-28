#ifndef GH_R301_EM71_TURN_H
#define GH_R301_EM71_TURN_H
#include "game_actor_motion_r603_attack.h"
/* The published deck guard owns its emitted effects even after a
 * successful escape changes HP independently of the previous Take. */
static inline int gh_r301_em71_body_resource(const gh_actor_motion_bindings *b)
{
  if (!b || !gh_r603_attack_owner(b) || b->work->room != 0x301)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  return e->request.entry_number == 2 && e->request.object_kind == 0x270 && !e->request.flags &&
         !e->request.appearance && gh_r607_light_word(p + 0x564) == 0x271 &&
         (p[0x640] + 256u * p[0x641]) == 2 && p[0x1651] == 2;
}
/* Starting a turn still requires the original paid three-point Take. */
static inline int gh_r301_em71_turn_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_r301_em71_body_resource(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned hp = p[0x54a] + 256u * p[0x54b];
  return hp && hp < 0x8000 && hp <= (p[0x548] + 256u * p[0x549]) && p[0x17c3] <= 1 &&
         gh_r607_light_word(p + 0x17b4) == 3 && gh_r607_light_word(p + 0x17ac) == hp + 3u &&
         gh_r607_light_word(p + 0x17ac) <= (p[0x548] + 256u * p[0x549]) && !gh_r607_light_word(p + 0x6ec) &&
         !gh_r607_light_word(p + 0x6f0) && !gh_r607_light_word(p + 0x700) && !gh_r607_light_word(p + 0x704);
}
static inline unsigned gh_r301_em71_turn_pair(const gh_actor_motion_bindings *b, size_t mot, size_t seq)
{
  if (!gh_r301_em71_turn_resource(b))
    return 0;
  const unsigned rows[] = {0xd40, 0xd48};
  for (unsigned i = 0; i < 2; i++)
    if (mot == gh_r607_light_word(b->resource + rows[i]) &&
        seq == gh_r607_light_word(b->resource + rows[i] + 4))
      return rows[i];
  return 0;
}
static inline int gh_r301_em71_turn_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if (start || blend != 5 || !gh_r301_em71_turn_pair(b, mot, seq))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return flags == 2u * p[0x17c3] && (p[0x2f4] + 256u * p[0x2f5]) == 0x800 && p[0x2f6] <= 1 && p[0x2f7] <= 1;
}
static inline unsigned gh_r301_em71_turn_row(const gh_actor_motion *m)
{
  if (!m || !m->bound || !m->complete || !m->sequence_valid || m->step_stage || m->sequence_stage ||
      m->sequence_pending || m->start_frame_bits || m->blend_frames != 5 ||
      !gh_r301_em71_turn_resource(&m->b) || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, m->flags, 1, 0))
    return 0;
  return gh_r301_em71_turn_pair(&m->b, m->motion.offset, m->sequence_offset);
}
#endif
