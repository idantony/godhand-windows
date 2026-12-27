#ifndef GH_GAME_ACTOR_MOTION_R302_REINFORCEMENT_H
#define GH_GAME_ACTOR_MOTION_R302_REINFORCEMENT_H
#include "game_actor_motion_r302_square.h"
#include "game_enemy_row2.h"
/* REL688's two DF1 EM52 models retain their authored request while
 * TXE4/TXE9 selects runtime22B/22F. This is not the MD0 boss owner. */
static inline int gh_r302_reinforcement_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || e->b.work != b->work || m->work != b->work ||
      !gh_enemy252_is_r302_reinforcement(&e->request, b->work->room) || !e->published ||
      m != &e->initialize.model.model || m->native_identity != m || !m->ready || !m->parts_ready ||
      !m->root.bytes || m->root.bytes != e->object.view.bytes || m->root.size < 0x186c ||
      !gh_enemy_entry_model_has_registered_resource(m) || e->resource.kind != 0x252 ||
      !e->resource.file_extent_known || e->resource.file_extent != 3859904u ||
      e->resource.size < e->resource.file_extent || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  const unsigned second = e->request.entry_number == 2;
  return e->initialize.model.occurrence == 1u + second &&
         gh_r302_square_word(p + 0x1644) == e->request.flags &&
         gh_r302_square_word(p + 0x1648) == e->request.dependency_kind &&
         gh_r302_square_word(p + 0x164c) == 1 && p[0x1650] == 6 && p[0x1651] == e->request.entry_number &&
         gh_r302_square_half(p + 0x640) == e->request.entry_number &&
         gh_r302_square_half(p + 0x2fe) == 0x252 &&
         gh_r302_square_word(p + 0x564) == (second ? 0x22fu : 0x22bu) && p[0x17c3] <= 1;
}
static inline int gh_r302_reinforcement_wait_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                        size_t seq, uint32_t start, unsigned blend,
                                                        uint16_t flags)
{
  if (!gh_r302_reinforcement_resource(b) || start || blend)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned row = b->model->enemy_entry->request.entry_number == 2 ? 0x10a8 : 0x98;
  return gh_r302_square_half(p + 0x2f4) == 0x200 && p[0x2f6] <= 1 && !p[0x2f7] && flags == 2u * p[0x17c3] &&
         !gh_r302_square_word(p + 0x6ec) && mot == gh_r302_square_word(b->resource + row) &&
         seq == gh_r302_square_word(b->resource + row + 4);
}
/*43C240/43C420 are indexed by runtime-205, independently of the
 * airborne-wait table:22B uses104/10C;22F uses110C/1114. */
static inline unsigned gh_r302_reinforcement_jump_row(const gh_actor_motion *m)
{
  if (!m || !gh_r302_reinforcement_resource(&m->b) || m->blend_frames != 3 ||
      m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const unsigned base = m->b.model->enemy_entry->request.entry_number == 2 ? 0x110c : 0x104;
  for (unsigned i = 0; i < 2; i++) {
    const unsigned row = base + 8 * i;
    if (m->motion.offset == gh_r302_square_word(m->b.resource + row) &&
        m->sequence_offset == gh_r302_square_word(m->b.resource + row + 4) &&
        m->motion.frames == (i ? (base == 0x104 ? 16u : 34u) : 66u))
      return row;
  }
  return 0;
}
static inline int gh_r302_reinforcement_jump_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                        size_t seq, uint32_t start, unsigned blend,
                                                        uint16_t flags)
{
  if (!gh_r302_reinforcement_resource(b) || start || blend != 3)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned row =
      (b->model->enemy_entry->request.entry_number == 2 ? 0x110c : 0x104) + (p[0x2f6] >= 2 ? 8 : 0);
  return gh_r302_square_half(p + 0x2f4) == 0x7500 && p[0x2f6] <= 3 && !p[0x2f7] &&
         flags == 2u * p[0x17c3] && !gh_r302_square_word(p + 0x6ec) &&
         mot == gh_r302_square_word(b->resource + row) && seq == gh_r302_square_word(b->resource + row + 4);
}
#endif
