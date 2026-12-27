#ifndef GH_GAME_ACTOR_MOTION_R500_EM0E_H
#define GH_GAME_ACTOR_MOTION_R500_EM0E_H
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include "game_actor_motion.h"
#include <string.h>
static inline uint32_t gh_r500_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline unsigned gh_r500_half(const uint8_t *p)
{
  return p[0] | (unsigned)p[1] << 8;
}
static inline int gh_r500_em0e_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const uint8_t *p = m ? m->root.bytes : NULL;
  if (!e || !p || !b->work || b->work->room != 0x500 || m->work != b->work || m->native_identity != m ||
      m != &e->initialize.model.model || e->b.work != b->work || e->object.view.bytes != p ||
      m->root.size < 0x1978 || m->root.original_vtable214 != 0x4479c8 || gh_r500_half(p + 0x2fe) != 0x20e ||
      !gh_enemy_stage5_is_cem00_entry(&e->request, 0x500) || p[0x1650] != e->request.appearance ||
      gh_r500_half(p + 0x640) != e->request.entry_number || e->resource.kind != 0x20e ||
      !e->resource.file_extent_known || e->resource.file_extent != 4921664u ||
      e->resource.file_extent > e->resource.size || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || !gh_enemy_entry_model_has_registered_resource(m) ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  unsigned selection = 0;
  uint32_t dep = e->request.dependency_kind;
  gh_enemy_texture_exchange_selection_002082c0(dep, e->request.dependency_flags, &selection, &dep);
  return gh_r500_word(p + 0x564) == dep &&
         (dep == 0x203 || dep == 0x24b || dep == 0x20a || dep == 0x216 || dep == 0x245);
}
static inline int gh_r500_em0e_turn_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r500_em0e_resource(b) || start || blend != 5)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned dep = gh_r500_word(p + 0x564);
  if (p[0x17c3] > 1 || flags != 2u * p[0x17c3])
    return 0;
  const unsigned row = (dep == 0x20a || dep == 0x245) ? 0x85c : 0x67c;
  for (unsigned i = 0; i < 2; i++)
    if (mot == gh_r500_word(b->resource + row + i * 8) &&
        seq == gh_r500_word(b->resource + row + i * 8 + 4))
      return 1;
  return 0;
}
static inline unsigned gh_r500_em0e_turn_row(const gh_actor_motion *m)
{
  if (!m || !m->bound || !m->complete || !m->sequence_valid || !m->b.model ||
      m->b.model->motion_owner != m ||
      !gh_r500_em0e_turn_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                    m->blend_frames, m->flags) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 0, 0))
    return 0;
  const unsigned dep = gh_r500_word(m->b.model->root.bytes + 0x564),
                 base = (dep == 0x20a || dep == 0x245) ? 0x85c : 0x67c;
  return m->motion.offset == gh_r500_word(m->b.resource + base) ? base : base + 8;
}
/*436690[6] ->4366E0: MD1 660/664 (24B only uses668 in
 * mode14), MD2 840/844;219EE0 returns through2112F0 home rows. */
static inline int gh_r500_em0e_home_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r500_em0e_resource(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned mode = gh_r500_half(p + 0x2f4), dep = gh_r500_word(p + 0x564);
  if (!mode && !p[0x2f7] && p[0x2f6] <= 3 && p[0x17c3] <= 1 && flags == 2u * p[0x17c3] &&
      !gh_r500_word(p + 0x6ec) && !gh_r500_word(p + 0x6f0)) {
    const unsigned row = (dep == 0x20a || dep == 0x245 ? 0x828 : 0x648) + (p[0x2f6] >= 2 ? 8u : 0u);
    return mot == gh_r500_word(b->resource + row) && seq == gh_r500_word(b->resource + row + 4);
  }
  if (gh_r500_word(p + 0x16c4) != 6 || p[0x17c3] > 1 || p[0x2f7] || flags != 2u * p[0x17c3] ||
      (mode != 0x300 && mode != 0x1300) || p[0x2f6] > (mode == 0x300 ? 3u : 1u))
    return 0;
  const unsigned md2 = dep == 0x20a || dep == 0x245;
  const unsigned row =
      mode == 0x1300 ? (md2 ? 0x840 : 0x660) : (md2 ? 0x828 : 0x648) + (p[0x2f6] >= 2 ? 8u : 0u);
  return mot == gh_r500_word(b->resource + row) && seq == gh_r500_word(b->resource + row + 4);
}
/*435500:203/216/24B ->2137A4 row660;20A/245 ->213810 row840. */
static inline int gh_r500_em0e_approach_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                   size_t seq, uint32_t start, unsigned blend,
                                                   uint16_t flags)
{
  if (!gh_r500_em0e_resource(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned dep = gh_r500_word(p + 0x564);
  if (p[0x17c3] > 1 || flags != 2u * p[0x17c3])
    return 0;
  const unsigned row = dep == 0x20a || dep == 0x245 ? 0x840 : 0x660;
  return mot == gh_r500_word(b->resource + row) && seq == gh_r500_word(b->resource + row + 4);
}
static inline unsigned gh_r500_em0e_approach_row(const gh_actor_motion *m)
{
  if (!m || !m->b.model || m->b.model->motion_owner != m ||
      !gh_r500_em0e_approach_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                        m->blend_frames, m->flags) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const unsigned dep = gh_r500_word(m->b.model->root.bytes + 0x564);
  return dep == 0x20a || dep == 0x245 ? 0x840 : 0x660;
}
#endif
