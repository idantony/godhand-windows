#ifndef GH_GAME_ACTOR_MOTION_R700_EM0F_GRENADE_AIR_H
#define GH_GAME_ACTOR_MOTION_R700_EM0F_GRENADE_AIR_H
#include "game_actor_motion_r701_em26.h"
#include "game_enemy_damage.h"
/* The native MD3 entry keeps the original physical EM76 source epoch.
 *Captured effects use the pure marked resource certificate after C1 changes. */
static inline int gh_r700_em0f_grenade_resource(const gh_actor_motion_bindings *b, int marked)
{
  return gh_r700_wave_owner(b, marked) && b->model->enemy_entry->request.dependency_kind == 0x20f &&
         !b->model->enemy_entry->request.dependency_flags;
}
/*4408C0[20F-205]->2547DC/440AA0[2]->254814 EAC;440CE0->254D48 EBC;
 *440EC0->254FFC A78/A7C. All three are complete release1/blend3 calls. */
static inline unsigned gh_r700_em0f_grenade_air_row(const gh_actor_motion *m)
{
  if (!m || !gh_r700_em0f_grenade_resource(&m->b, 0))
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  if (p[0x17c3] > 1 || m->start_frame_bits || m->blend_frames != 3 || m->flags != 2u * p[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const unsigned rows[3] = {0xeac, 0xebc, 0xa78};
  for (unsigned i = 0; i < 3; i++)
    if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, rows[i]))
      return rows[i];
  return 0;
}
static inline int gh_r700_em0f_grenade_air_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                      size_t seq, uint32_t start, unsigned blend,
                                                      uint16_t flags)
{
  if (start || !gh_r700_em0f_grenade_resource(b, 0) || !gh_r700_wave_walk_binding(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (p[0x17c3] > 1 || flags != 2u * p[0x17c3] ||
      !gh_enemy_r700_grenade_retained((const gh_enemy_actor *)(const void *)b->model->enemy_entry))
    return 0;
  const unsigned state = gh_r702_word(p + 0x2f4) & 65535u;
  if (state == 0x801 && p[0x2f7] == 2 && p[0x2f6] <= 5 && blend == 3) {
    const unsigned rows[3] = {0xeac, 0xebc, 0xa78};
    return gh_r702_pair(b, mot, seq, rows[p[0x2f6] / 2u]);
  }
  /* The completed EBC is the same genuine257C8C get-up predecessor
  *as the ten-point body collision, with its own paid fifty-point ledger. */
  return state == 0xd01 && !p[0x2f7] && p[0x2f6] <= 1 && blend == 10 &&
         (int16_t)(gh_r702_word(p + 0x548) >> 16) > 0 &&
         gh_r702_pair(b, mot, seq, (gh_r702_word(p + 0x3ac) & 0x200u) ? 0xf34 : 0xf3c);
}
#endif
