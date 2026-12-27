#ifndef GH_GAME_ACTOR_MOTION_R403_EM06_H
#define GH_GAME_ACTOR_MOTION_R403_EM06_H
#include "game_actor_motion_r702_native.h"
static inline unsigned gh_r403_em06_half(const uint8_t *p)
{
  return p[0] | (unsigned)p[1] << 8;
}
/* The three real REL3BC EM06 actors keep MD2/1/0 and their original
 * dependency identities; this certificate is independent of action/HP. */
static inline int gh_r403_em06_resource(const gh_actor_motion_bindings *b, unsigned dependency)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x403 || e->b.work != b->work || m->work != b->work ||
      m != &e->initialize.model.model || m->native_identity != m || !m->ready || !m->parts_ready ||
      !m->root.bytes || m->root.size < 0x1978 || m->root.bytes != e->object.view.bytes ||
      !gh_enemy_stage4_is_cem00_entry(&e->request, 0x403) || e->request.object_kind != 0x206 ||
      e->request.dependency_flags || !gh_enemy_entry_model_has_registered_resource(m) ||
      e->resource.kind != 0x206 || !e->resource.file_extent_known || e->resource.file_extent != 3746112u ||
      e->resource.file_extent > e->resource.size || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known)
    return 0;
  const unsigned i = e->request.entry_number;
  const uint8_t *p = m->root.bytes;
  static const unsigned deps[] = {0x20b, 0x208, 0x21c};
  if (i >= 3 || e->request.dependency_kind != deps[i] || (dependency && dependency != deps[i]) ||
      e->request.appearance != (i == 2 ? 16 : 6) ||
      e->request.flags != (i == 2 ? 0x40100008u : 0x50100000u) || e->initialize.model.occurrence != 2 - i)
    return 0;
  return gh_r403_em06_half(p + 0x2fe) == 0x206 && gh_r702_word(p + 0x564) == deps[i] &&
         gh_r702_word(p + 0x1648) == deps[i] && !gh_r702_word(p + 0x164c) &&
         gh_r702_word(p + 0x1644) == e->request.flags && p[0x1650] == e->request.appearance &&
         p[0x1651] == i && gh_r403_em06_half(p + 0x640) == i && p[0x17c3] <= 1;
}
static inline unsigned gh_r403_em06_jump_base(const gh_actor_motion_bindings *b)
{
  if (!gh_r403_em06_resource(b, 0))
    return 0;
  const unsigned dep = b->model->enemy_entry->request.dependency_kind;
  return dep == 0x20b ? 0x884 : dep == 0x208 ? 0x15bc : 0x110c;
}
static inline int gh_r403_em06_entry_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r403_em06_resource(b, 0) || start)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned mode = gh_r403_em06_half(p + 0x2f4);
  if (p[0x2f7] || flags != 2u * p[0x17c3])
    return 0;
  const unsigned dep = b->model->enemy_entry->request.dependency_kind;
  unsigned row = 0;
  if (mode == 0x200 && p[0x2f6] <= 1 && dep != 0x21c && !blend)
    row = dep == 0x20b ? 0x828 : 0x1560;
  if (mode == 0x7500 && p[0x2f6] <= 3 && blend == 3)
    row = gh_r403_em06_jump_base(b) + (p[0x2f6] >= 2 ? 8 : 0);
  if (mode == 0x7900 && dep == 0x21c && p[0x2f6] <= 3 && blend == 10)
    row = 0x10a8;
  return row && gh_r702_pair(b, mot, seq, row);
}
/* EM06 MD2 landing88C publishes atframe5;15C4/1114 atframe0. */
static inline const uint8_t *gh_r403_em06_landing_record(const gh_actor_motion *m)
{
  if (!m || !gh_r403_em06_resource(&m->b, 0) || !m->bound || !m->complete || !m->sequence_valid ||
      m->blend_frames != 3 || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return NULL;
  const uint8_t *p = m->b.model->root.bytes, *r = m->b.resource;
  const unsigned dep = m->b.model->enemy_entry->request.dependency_kind;
  const unsigned row = gh_r403_em06_jump_base(&m->b) + 8, frame = dep == 0x20b ? 5 : 0;
  const size_t se = m->sequence_offset, n = m->b.resource_bytes;
  if (gh_r702_word(p + 0x2f4) != 0x37500u || m->motion.offset != gh_r702_word(r + row) ||
      se != gh_r702_word(r + row + 4) ||
      m->motion.frames != (dep == 0x20b   ? 75u
                           : dep == 0x208 ? 16u
                                          : 34u) ||
      m->sequence_stage || !m->sequence_effect_gate || m->sequence_time != (float)frame ||
      !(p[0x410] & 0x80) || gh_r403_em06_half(p + 0x3ae) != 1 || gh_r702_word(p + 0x3b0) != 0x258 ||
      gh_r702_word(p + 0x3b4) != UINT32_MAX || gh_r702_word(p + 0x3b8) != 0x100 ||
      memcmp(p + 0x41c, &m->sequence_time, 4) || se > n || n - se < 0x20 || memcmp(r + se, "SEQ", 4) ||
      r[se + 0x1c] != 1 || gh_r403_em06_half(r + se + 0x16) != 1)
    return NULL;
  const unsigned off = dep == 0x20b ? 0x70 : 0x2c;
  const uint8_t literal[12] = {255, 255, 255, 255, (uint8_t)frame, 0, 0, 0x58, 2, 0, 1, 0};
  if (gh_r403_em06_half(r + se + 0x14) != off || off > n - se || n - se - off < 12 ||
      memcmp(r + se + off, literal, 12))
    return NULL;
  return r + se + off;
}
/*434C70/434E70/435070 use the same idle/slow-walk pairs. */
static inline unsigned gh_r403_em06_home_base(const gh_actor_motion_bindings *b)
{
  if (!gh_r403_em06_resource(b, 0))
    return 0;
  const unsigned d = b->model->enemy_entry->request.dependency_kind;
  return d == 0x20b ? 0x828 : d == 0x208 ? 0x1560 : 0x10a8;
}
static inline int gh_r403_em06_home_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, unsigned blend, uint16_t flags)
{
  const unsigned row = gh_r403_em06_home_base(b);
  if (!row || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (gh_r403_em06_half(p + 0x2f4) || p[0x2f6] > 3 || p[0x2f7] || flags != 2u * p[0x17c3] ||
      gh_r702_word(p + 0x6ec))
    return 0;
  return gh_r702_pair(b, mot, seq, row + (p[0x2f6] >= 2 ? 8u : 0u));
}
/*436690[3]->218FC4;4368E0[20B/208/21C-202] supplies830/1568/10B0.*/
static inline unsigned gh_r403_em06_follow_directory(const gh_actor_motion_bindings *b)
{
  if (!gh_r403_em06_resource(b, 0))
    return 0;
  const unsigned d = b->model->enemy_entry->request.dependency_kind;
  return d == 0x20b ? 0x830 : d == 0x208 ? 0x1568 : 0x10b0;
}
static inline int gh_r403_em06_follow_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                 uint32_t start, unsigned blend, uint16_t flags)
{
  const unsigned row = gh_r403_em06_follow_directory(b);
  if (!row || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return gh_r702_word(p + 0x16c4) == 3 && gh_r403_em06_half(p + 0x2f4) == 0x1300 && p[0x2f6] <= 1 &&
         !p[0x2f7] && flags == 2u * p[0x17c3] && !gh_r702_word(p + 0x6ec) && gh_r702_pair(b, mot, seq, row);
}
static inline unsigned gh_r403_em06_follow_row(const gh_actor_motion *m)
{
  const unsigned row = m ? gh_r403_em06_follow_directory(&m->b) : 0;
  return row && m->bound && m->complete && m->sequence_valid && m->blend_frames == 10 &&
                 m->flags == 2u * m->b.model->root.bytes[0x17c3] &&
                 gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, row) &&
                 gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0)
             ? row
             : 0;
}
/*442A60[208-205]->258F44/25909C: original live collateral recoil. */
static inline int gh_r403_em08_contact_recoil_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                         size_t seq, uint32_t start, unsigned blend,
                                                         uint16_t flags)
{
  if (!gh_r403_em06_resource(b, 0x208) || start || blend != 3)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned hp = gh_r702_word(p + 0x548) >> 16;
  if (!hp || gh_r702_word(p + 0x17ac) != hp + 20 || gh_r702_word(p + 0x17b4) != 20 ||
      (gh_r702_word(p + 0x2f4) & 0xff00ffffu) != 0x1101u || p[0x2f6] > 1 || flags != 2u * p[0x17c3] ||
      p[0x17c3] > 1)
    return 0;
  for (unsigned i = 0; i < 2; i++) {
    const unsigned row = i ? 0x1780 : 0x1778;
    if (mot == gh_r702_word(b->resource + row) && seq == gh_r702_word(b->resource + row + 4))
      return 1;
  }
  return 0;
}

#endif
