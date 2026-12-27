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
/* Original EM52 MD1/MD2 landings10C/1114 each carry the same sole
 * frame-zero root58:2 literal. The jump66-frame clips carry no FX. */
static inline const uint8_t *gh_r302_reinforcement_landing_record(const gh_actor_motion *m)
{
  if (!m || !m->bound || !m->complete || !m->sequence_valid || !gh_r302_reinforcement_resource(&m->b))
    return NULL;
  const uint8_t *p = m->b.model->root.bytes, *r = m->b.resource;
  const unsigned row = gh_r302_reinforcement_jump_row(m);
  const unsigned expected = m->b.model->enemy_entry->request.entry_number == 2 ? 0x1114 : 0x10c;
  const size_t se = m->sequence_offset, n = m->b.resource_bytes;
  static const uint8_t literal[12] = {255, 255, 255, 255, 0, 0, 0, 0x58, 2, 0, 1, 0};
  if (row != expected || gh_r302_square_word(p + 0x2f4) != 0x37500u || m->sequence_stage ||
      !m->sequence_effect_gate || m->sequence_time != 0 || !(p[0x410] & 0x80) ||
      gh_r302_square_half(p + 0x3ae) != 1 || gh_r302_square_word(p + 0x3b0) != 0x258 ||
      gh_r302_square_word(p + 0x3b4) != UINT32_MAX || gh_r302_square_word(p + 0x3b8) != 0x100 ||
      memcmp(p + 0x41c, &m->sequence_time, 4) || se > n || n - se < 0x38 || memcmp(r + se, "SEQ", 4) ||
      r[se + 0x1c] != 1 || gh_r302_square_half(r + se + 0x14) != 0x2c ||
      gh_r302_square_half(r + se + 0x16) != 1 || memcmp(r + se + 0x2c, literal, 12))
    return NULL;
  return r + se + 0x2c;
}
/*434C70/434E70/435070 select98/B0 for22B and10A8/10B0 for22F.
 * The latter owns only the left366: +6EC must remain zero in both. */
static inline int gh_r302_reinforcement_home_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                        size_t seq, uint32_t start, unsigned blend,
                                                        uint16_t flags)
{
  if (!gh_r302_reinforcement_resource(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (gh_r302_square_half(p + 0x2f4) || p[0x2f6] > 3 || p[0x2f7] || flags != 2u * p[0x17c3] ||
      gh_r302_square_word(p + 0x6ec))
    return 0;
  const unsigned row =
      (b->model->enemy_entry->request.entry_number == 2 ? 0x10a8 : 0x98) + (p[0x2f6] >= 2 ? 8 : 0);
  return mot == gh_r302_square_word(b->resource + row) && seq == gh_r302_square_word(b->resource + row + 4);
}
static inline unsigned gh_r302_reinforcement_home_row(const gh_actor_motion *m)
{
  if (!m || !gh_r302_reinforcement_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->blend_frames != 10 || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const unsigned base = m->b.model->enemy_entry->request.entry_number == 2 ? 0x10a8 : 0x98;
  for (unsigned i = 0; i < 2; i++) {
    const unsigned row = base + 8 * i;
    if (m->motion.offset == gh_r302_square_word(m->b.resource + row) &&
        m->sequence_offset == gh_r302_square_word(m->b.resource + row + 4))
      return row;
  }
  return 0;
}
/*435500[22B/22F-202] selectsC0/10C0;213A58 tests right6EC,
 * independently of the real left366 held by the second reinforcement. */
/*4352E0[22B/22F-202] ->213198/2131D8: native slow walk
 *B0/B4 or10B0/10B4; left366 never selects the right6EC override. */
/*435D60[22B/22F-202] ->21487C/2148F4: CC/D4 or10E4/10EC. */
static inline unsigned gh_r302_reinforcement_step_row(const gh_actor_motion *m)
{
  if (!m || !gh_r302_reinforcement_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->blend_frames != 10 || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const unsigned base = m->b.model->enemy_entry->request.entry_number == 2 ? 0x10e4 : 0xcc;
  for (unsigned i = 0; i < 2; i++) {
    const unsigned row = base + 8 * i;
    if (m->motion.offset == gh_r302_square_word(m->b.resource + row) &&
        m->sequence_offset == gh_r302_square_word(m->b.resource + row + 4) &&
        m->motion.frames == (base == 0xcc ? 83u : 26u))
      return row;
  }
  return 0;
}
static inline int gh_r302_reinforcement_step_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                        size_t seq, uint32_t start, unsigned blend,
                                                        uint16_t flags)
{
  if (!gh_r302_reinforcement_resource(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (gh_r302_square_half(p + 0x2f4) != 0x900 || p[0x2f6] > 1 || p[0x2f7] > 2 || flags != 2u * p[0x17c3] ||
      gh_r302_square_word(p + 0x6ec))
    return 0;
  const unsigned base = b->model->enemy_entry->request.entry_number == 2 ? 0x10e4 : 0xcc;
  for (unsigned side = 0; side < 2; side++) {
    const unsigned row = base + 8 * side;
    if ((p[0x2f7] == 2 || side == (unsigned)(p[0x2f7] ^ p[0x17c3])) &&
        mot == gh_r302_square_word(b->resource + row) && seq == gh_r302_square_word(b->resource + row + 4))
      return 1;
  }
  return 0;
}
static inline unsigned gh_r302_reinforcement_creep_row(const gh_actor_motion *m)
{
  if (!m || !gh_r302_reinforcement_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->blend_frames != 10 || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const unsigned row = m->b.model->enemy_entry->request.entry_number == 2 ? 0x10b0 : 0xb0;
  return m->motion.offset == gh_r302_square_word(m->b.resource + row) &&
                 m->sequence_offset == gh_r302_square_word(m->b.resource + row + 4) &&
                 m->motion.frames == 61
             ? row
             : 0;
}
static inline int gh_r302_reinforcement_creep_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                         size_t seq, uint32_t start, unsigned blend,
                                                         uint16_t flags)
{
  if (!gh_r302_reinforcement_resource(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (gh_r302_square_half(p + 0x2f4) != 0x500 || p[0x2f6] > 1 || p[0x2f7] || flags != 2u * p[0x17c3] ||
      gh_r302_square_word(p + 0x6ec))
    return 0;
  const unsigned row = b->model->enemy_entry->request.entry_number == 2 ? 0x10b0 : 0xb0;
  return mot == gh_r302_square_word(b->resource + row) && seq == gh_r302_square_word(b->resource + row + 4);
}
static inline int gh_r302_reinforcement_approach_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                            size_t seq, uint32_t start, unsigned blend,
                                                            uint16_t flags)
{
  if (!gh_r302_reinforcement_resource(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (gh_r302_square_half(p + 0x2f4) != 0x600 || p[0x2f6] > 1 || p[0x2f7] || flags != 2u * p[0x17c3] ||
      gh_r302_square_word(p + 0x6ec))
    return 0;
  const unsigned row = b->model->enemy_entry->request.entry_number == 2 ? 0x10c0 : 0xc0;
  return mot == gh_r302_square_word(b->resource + row) && seq == gh_r302_square_word(b->resource + row + 4);
}
static inline unsigned gh_r302_reinforcement_approach_row(const gh_actor_motion *m)
{
  if (!m || !gh_r302_reinforcement_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->blend_frames != 10 || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const unsigned row = m->b.model->enemy_entry->request.entry_number == 2 ? 0x10c0 : 0xc0;
  return m->motion.offset == gh_r302_square_word(m->b.resource + row) &&
                 m->sequence_offset == gh_r302_square_word(m->b.resource + row + 4)
             ? row
             : 0;
}
#endif
