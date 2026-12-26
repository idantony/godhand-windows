#ifndef GH_GAME_ACTOR_MOTION_R702_EM25_H
#define GH_GAME_ACTOR_MOTION_R702_EM25_H
#include "game_actor_motion_r702_native.h"
#include "game_enemy_row2.h"
static inline int gh_r702_em25_binding(const gh_actor_motion_bindings *b)
{
  if (!gh_r702_native_binding(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  return e->request.dependency_kind == 0x225 && e->initialize.model.occurrence == 1 &&
         b->model->part_count == 30 && !gh_r702_word(p + 0x6e4) && !gh_r702_word(p + 0x6e8) &&
         !gh_r702_word(p + 0x6ec) && !gh_r702_word(p + 0x6f0) && !gh_r702_word(p + 0x708);
}
/* R701 EM25 uses the same 21BC74 selector after its texture exchange.
 * Only unarmed attack selection shares this binding. */
static inline int gh_r701_em25_attack_binding(const gh_actor_motion_bindings *b)
{
  if (!gh_r701_em1d_binding(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  const uint32_t dep = gh_r701_word(p + 0x564);
  return e->request.dependency_kind == 0x225 && e->initialize.model.occurrence == 1 &&
         (dep == 0x225 || dep == 0x24d) && !gh_r701_word(p + 0x6e4) && !gh_r701_word(p + 0x6e8) &&
         !gh_r701_word(p + 0x6ec) && !gh_r701_word(p + 0x6f0) && !gh_r701_word(p + 0x708);
}
/*439E4C/439EEC select23547C, and43A06C/43A10C select235B88
 *for both225 and24D. Keep R701/R702's separate registered resources. */
static inline int gh_stage7_em25_paired_binding(const gh_actor_motion_bindings *b)
{
  return gh_r702_em25_binding(b) || gh_r701_em25_attack_binding(b);
}
/* Original idle/creep/walk/chase/sidestep MD1 calls can remain bound
 *after the chooser publishes an attack or rear evade. Their six genuine
 *directory pairs share start0/blend10/release1 and the issued mirror.
 *R702 retains EM1E MD1/TXE225-or24D; the already supported R701
 *attack predecessor keeps its separate registered EM1D certificate. */
static inline int gh_r702_em25_navigation_call(const gh_actor_motion *m)
{
  if (!m || !gh_stage7_em25_paired_binding(&m->b) || m->b.model->motion_owner != m || !m->bound ||
      !m->complete || !m->sequence_valid || m->step_stage || m->sequence_stage || m->sequence_pending ||
      m->blend_frames != 10 || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  static const uint16_t rows[] = {0x3c88, 0x3c90, 0x3c98, 0x3ca0, 0x3ca8, 0x3cb0};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
    if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, rows[i]))
      return 1;
  return 0;
}
static inline int gh_r702_em25_pair(const gh_actor_motion *m)
{
  if (!m || (!gh_r702_em25_binding(&m->b) && !gh_r701_em25_attack_binding(&m->b)) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) || m->blend_frames != 10)
    return 0;
  const unsigned rows[] = {0x3cc8, 0x3cd4, 0x3d10, 0x3d1c};
  for (unsigned i = 0; i < 4; i++)
    if (m->motion.offset == gh_r702_word(m->b.resource + rows[i]) &&
        (m->sequence_offset == gh_r702_word(m->b.resource + rows[i] + 4) ||
         m->sequence_offset == gh_r702_word(m->b.resource + rows[i] + 8)))
      return 1;
  return 0;
}
static inline int gh_r702_em25_parameters(const gh_actor_motion_bindings *b, size_t motion, size_t sequence,
                                          uint32_t start, unsigned blend, uint16_t flags)
{
  if (!start && gh_r702_em25_binding(b)) {
    const uint8_t *p = b->model->root.bytes;
    const unsigned mode = gh_r702_word(p + 0x2f4) & 65535u;
    if (gh_r702_word(p + 0x16c4) == 8 && p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3] <= 1 &&
        flags == 2u * p[0x17c3] && ((mode == 0x1300 && blend == 10) || (mode == 0x7300 && blend == 3)))
      return gh_r702_pair(b, motion, sequence, mode == 0x1300 ? 0x3ca0 : 0x488);
  }
  if (blend == 3 && gh_r702_em25_binding(b)) {
    const uint8_t *p = b->model->root.bytes;
    if ((gh_r702_word(p + 0x2f4) & 0xffffu) == 0xa00 && p[0x2f6] <= 1 && p[0x2f7] <= 1 && p[0x17c3] <= 1 &&
        flags == (0x40u | 2u * p[0x17c3]) && start == (p[0x2f7] ? 0u : 0x40400000u) &&
        gh_r702_pair(b, motion, sequence, 0x10dc))
      return 1;
  }
  if ((!gh_r702_em25_binding(b) && !gh_r701_em25_attack_binding(b)) || start)
    return 0;
  if (gh_r701_em25_attack_binding(b)) {
    const uint8_t *raw = b->model->root.bytes;
    const unsigned state = gh_r702_word(raw + 0x2f4) & 0xffffu;
    if (state == 0x4b00 && raw[0x2f6] <= 1 && raw[0x2f7] == 1 && blend == 10 && !flags)
      return motion == gh_r702_word(b->resource + 0x1494) &&
             (sequence == gh_r702_word(b->resource + 0x1498) ||
              sequence == gh_r702_word(b->resource + 0x149c));
    if (state == 0x5900 && raw[0x2f6] <= 3 && !raw[0x2f7] && !blend && !flags) {
      const unsigned row = raw[0x2f6] < 2 ? 0x14a0 : 0x14a8;
      return motion == gh_r702_word(b->resource + row) && sequence == gh_r702_word(b->resource + row + 4);
    }
    if (state != 0x1500)
      return 0;
  }
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r702_word(p + 0x2f4) & 0xffffu) == 0x5900 && p[0x2f6] <= 3 && !p[0x2f7] && !flags && !blend) {
    const unsigned row = p[0x2f6] < 2 ? 0x14a0 : 0x14a8;
    return motion == gh_r702_word(b->resource + row) && sequence == gh_r702_word(b->resource + row + 4);
  }
  if (blend != 10)
    return 0;
  if((gh_r702_word(p+0x2f4)&0xffffu)==0x4b00&&p[0x2f6]<=1&&p[0x2f7]==1&&!flags)
    return motion==gh_r702_word(b->resource+0x1494)&&
      (sequence==gh_r702_word(b->resource+0x1498)||sequence==gh_r702_word(b->resource+0x149c));
  if ((gh_r702_word(p + 0x2f4) & 0xffffu) != 0x1500 || p[0x2f6] > 1 || p[0x2f7] > 1 || p[0x17c3] > 1 ||
      flags != 2u * p[0x17c3])
    return 0;
  const unsigned rows[] = {0x3cc8, 0x3cd4, 0x3d10, 0x3d1c};
  for (unsigned i = 0; i < 4; i++)
    if (motion == gh_r702_word(b->resource + rows[i]) &&
        (sequence == gh_r702_word(b->resource + rows[i] + 4) ||
         sequence == gh_r702_word(b->resource + rows[i] + 8)))
      return 1;
  return 0;
}
/*11F438/23A300 selectors30/31 borrow the live225 source on PL00. */
static inline int gh_r702_em25_player16_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                                   size_t sequence, uint32_t start, unsigned blend,
                                                   uint16_t flags)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = b ? b->borrowed_resource_entry : NULL;
  void *registered = NULL;
  if (!m || m->enemy_entry || m->native_identity != m || m->work != b->work || !m->root.bytes ||
      m->root.size < GH_TITLE_PLAYER_BYTES || m->root.original_vtable214 != 0x41d220 ||
      gh_r702_word(m->root.bytes + 0x214) != 0x41d220 ||
      (gh_r702_word(m->root.bytes + 0x2fc) >> 16) != 0x100 || !e || !b->borrowed_resource_owner ||
      !b->borrowed_resource_pools || !b->borrowed_resource_handle ||
      gh_room_object_lookup(b->borrowed_resource_pools, b->borrowed_resource_handle, GH_ROOM_OBJECT_ENEMY,
                            e, &registered) ||
      registered != &e->object)
    return 0;
  const gh_actor_model *owner = b->borrowed_resource_owner;
  const gh_object_view *r = &e->resource;
  if (owner != &e->initialize.model.model || !owner->motion_owner ||
      e->handle != b->borrowed_resource_handle || e->b.work != b->work ||
      e->b.pools != b->borrowed_resource_pools || !gh_stage7_em25_paired_binding(&owner->motion_owner->b) ||
      b->resource != r->bytes || b->resource_bytes != r->size || !r->file_extent_known ||
      r->file_extent > r->size || r->file_extent < 0x14c0 || start || blend || flags)
    return 0;
  const uint8_t *p = m->root.bytes;
  const unsigned phase = p[0x2f6];
  if ((gh_r702_word(p + 0x2f4) & 0xffffu) != 0x1601 || phase > 3 || p[0x2f7])
    return 0;
  const unsigned row = phase < 2 ? 0x14b0 : 0x14b8;
  return motion == gh_r702_word(r->bytes + row) && sequence == gh_r702_word(r->bytes + row + 4);
}
#endif
