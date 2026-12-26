#ifndef GH_ACTOR_MOTION_R701_MELEE_H
#define GH_ACTOR_MOTION_R701_MELEE_H
#include "game_actor_motion_r702_native.h"
/* The two witnessed R701 cEm1D rows keep the same own MD/resource
 * selected at construction; runtime22A is an original TXE, not an EM03 cast. */
static inline int gh_r701_melee_resource(const gh_actor_motion_bindings *b, unsigned dep)
{
  /*437150[224-202] ->21C2A4 is keyed by runtime224, including
   * R700's four original EM76/MD1 tower EMS rows. Keep their native
   * publication/epoch/parts certificate rather than casting to R701. */
  if (dep == 0x224 && gh_r700_em24_recovery_binding(b))
    return 1;
  if (!gh_r701_em1d_binding(b) || gh_r701_word(b->model->root.bytes + 0x564) != dep)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  return (dep == 0x216 && e->request.dependency_kind == 0x216) ||
         (dep == 0x22a && e->request.dependency_kind == 0x203 && e->request.dependency_flags == 1) ||
         /* All original EM24 EMS2/3/12/19 use the same21C2A4 selector.
          * gh_r701_em1d_binding already verifies each complete authored EMS
          * row, TXE/MD selection, live registration and own resource epoch. */
         (dep == 0x224 && e->request.dependency_kind == 0x224);
}
static inline int gh_r701_melee_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                           uint32_t start, unsigned blend, uint16_t flags)
{
  if (b && b->model && !start && blend == 3 && gh_r701_melee_resource(b, 0x22a)) {
    const uint8_t *root = b->model->root.bytes;
    if (gh_r701_word(root + 0x2f4) == 0x01000a00u && root[0x17c3] <= 1 &&
        flags == (0x40u | (root[0x17c3] ? 2u : 0u)) && mot == gh_r701_word(b->resource + 0xec) &&
        seq == gh_r701_word(b->resource + 0xf0))
      return 1;
  }
  if (start || blend != 10 || !b || !b->model)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned dep = gh_r702_word(p + 0x564);
  /*234DE0/235670: exact original50C MOT and normal/rank5 SEQ.
   *The shared grab backend retains the same registered release1 call. */
  if (dep == 0x224 && gh_r701_melee_resource(b, dep) && (gh_r702_word(p + 0x2f4) & 65535u) == 0x4b00 &&
      p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3] <= 1 && flags == 2u * p[0x17c3])
    return mot == gh_r702_word(b->resource + 0x50c) &&
           (seq == gh_r702_word(b->resource + 0x510) || seq == gh_r702_word(b->resource + 0x514));
  if (!gh_r701_melee_resource(b, dep) || (gh_r702_word(p + 0x2f4) & 65535u) != 0x1500 || p[0x2f6] > 1 ||
      p[0x2f7] > 1 || p[0x17c3] > 1 || flags != 2u * p[0x17c3])
    return 0;
  if (dep == 0x22a || dep == 0x216) {
    if (p[0x2f7])
      return 0;
    const unsigned rows[] = {0x6f4, 0x69c, 0x6dc, 0x6a4, 0x6b0, 0x6d0};
    for (unsigned i = 0; i < (dep == 0x22a ? 3u : 6u); i++)
      if (mot == gh_r702_word(b->resource + rows[i]) &&
          (seq == gh_r702_word(b->resource + rows[i] + 4) ||
           (rows[i] != 0x6b0 && rows[i] != 0x69c && seq == gh_r702_word(b->resource + rows[i] + 8))))
        return 1;
    return 0;
  }
  const unsigned rows[3] = {0x1610, 0x18c4, 0x18d0};
  for (unsigned i = 0; i < 3; i++)
    if (mot == gh_r702_word(b->resource + rows[i]) &&
        (seq == gh_r702_word(b->resource + rows[i] + 4) || seq == gh_r702_word(b->resource + rows[i] + 8)))
      return 1;
  return 0;
}
#endif
