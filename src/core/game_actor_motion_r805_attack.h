#ifndef GH_ACTOR_MOTION_R805_ATTACK_H
#define GH_ACTOR_MOTION_R805_ATTACK_H
#include "game_actor_motion_r702_native.h"
static inline int gh_r805_em4f_attack_binding(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x805 || e->b.work != b->work || m->work != b->work ||
      m != &e->initialize.model.model || m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 ||
      m->part_count != 33 || !gh_enemy_stage8_is_cem00_entry(&e->request, 0x805) ||
      !gh_enemy_entry_model_has_registered_resource(m) || e->resource.kind != 0x24f ||
      !e->resource.file_extent_known || e->resource.file_extent != 5173952u ||
      e->resource.file_extent > e->resource.size || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  const unsigned dep = gh_r702_word(p + 0x564);
  return dep == e->request.dependency_kind && (dep == 0x20c || dep == 0x24f) &&
         e->initialize.model.occurrence == (dep == 0x24f ? 1u : 0u) &&
         (gh_r702_word(p + 0x2fc) >> 16) == 0x24f && gh_r702_word(p + 0x1644) == e->request.flags &&
         gh_r702_word(p + 0x1648) == dep && !gh_r702_word(p + 0x164c) && p[0x1650] == e->request.appearance &&
         p[0x1651] == e->request.entry_number && p[0x640] == e->request.entry_number && !p[0x641];
}
static inline int gh_r805_em4f_attack_pair(const gh_actor_motion *m)
{
  if (!m || !gh_r805_em4f_attack_binding(&m->b) || m->blend_frames != 10 ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const unsigned rows[] = {0x1ef0, 0x1f00, 0x1f4c};
  const unsigned count = gh_r702_word(m->b.model->root.bytes + 0x564) == 0x24f ? 3u : 2u;
  for (unsigned i = 0; i < count; i++)
    if (m->motion.offset == gh_r702_word(m->b.resource + rows[i]) &&
        (m->sequence_offset == gh_r702_word(m->b.resource + rows[i] + 4) ||
         m->sequence_offset == gh_r702_word(m->b.resource + rows[i] + 8)))
      return 1;
  return 0;
}
static inline int gh_r805_em4f_attack_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                 uint32_t start, unsigned blend, uint16_t flags)
{
  if (gh_r805_em4f_attack_binding(b)) {
    const uint8_t *p = b->model->root.bytes;
    if ((gh_r702_word(p + 0x2f4) & 0xffffu) == 0xa00 && p[0x2f6] <= 1 && p[0x2f7] <= 1 && p[0x17c3] <= 1 &&
        blend == 3 && flags == (0x40u | 2u * p[0x17c3]) && start == (p[0x2f7] ? 0u : 0x40e00000u))
      return gh_r702_pair(b, mot, seq, 0x1ebc);
  }
  if (gh_r805_em4f_attack_binding(b) && !start && b->model->enemy_entry->request.appearance == 0) {
    const uint8_t *p = b->model->root.bytes;
    if ((gh_r702_word(p + 0x2f4) & 65535u) == 0x100 && p[0x2f6] <= 3 && !p[0x2f7] && p[0x17c3] <= 1 &&
        flags == 2u * p[0x17c3]) {
      const unsigned row = p[0x2f6] < 2 ? 0x1eac : 0x414;
      return blend == (p[0x2f6] < 2 ? 0u : 10u) && gh_r702_pair(b, mot, seq, row);
    }
  }
  if (gh_r805_em4f_attack_binding(b) && !start && !flags) {
    const uint8_t *p = b->model->root.bytes;
    const unsigned phase = p[0x2f6];
    if ((gh_r702_word(p + 0x2f4) & 0xffffu) == 0x4c00 && phase <= 5 && !p[0x2f7] && !p[0x17c3]) {
      const unsigned row = 0xc68u + 8u * (phase / 2u);
      return blend == (phase < 2 ? 0u : 3u) && gh_r702_pair(b, mot, seq, row);
    }
  }
  if (!gh_r805_em4f_attack_binding(b) || start)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r702_word(p + 0x2f4) & 65535u;
  if (p[0x2f6] > 1 || p[0x17c3] > 1 || flags != 2u * p[0x17c3])
    return 0;
  if (state == 0x800 && p[0x2f7] <= 1)
    return blend == 5 && (gh_r702_pair(b, mot, seq, 0x85c) || gh_r702_pair(b, mot, seq, 0x864));
  if (blend != 10)
    return 0;
  if (state == 0x900 && p[0x2f7] <= 2) {
    const unsigned dep = gh_r702_word(p + 0x564);
    return (p[0x2f7] != 1 && gh_r702_pair(b, mot, seq, gh_enemy_sidestep_row(dep, p[0x17c3], 0))) ||
           (p[0x2f7] != 0 && gh_r702_pair(b, mot, seq, gh_enemy_sidestep_row(dep, !p[0x17c3], 0)));
  }
  if (p[0x2f7])
    return 0;
  /*435500 selects the own1EC4 approach for both R805 roles. */
  if(state==0x600)return gh_r702_pair(b,mot,seq,0x1ec4);
  if (state == 0x6b00 || state == 0x6c00)
    return gh_r702_pair(b, mot, seq, 0x1f98) || gh_r702_pair(b, mot, seq, 0x1fa0);
  /*Both registered EM4F aliases use234EF0 C5C. */
  if(state==0x4b00)
    return mot==gh_r702_word(b->resource+0xc5c)&&
      (seq==gh_r702_word(b->resource+0xc60)||seq==gh_r702_word(b->resource+0xc64));
  if (state != 0x1500)
    return 0;
  const unsigned rows[] = {0x1ef0, 0x1f00, 0x1f4c};
  for (unsigned i = 0; i < (gh_r702_word(p + 0x564) == 0x24f ? 3u : 2u); i++)
    if (mot == gh_r702_word(b->resource + rows[i]) &&
        (seq == gh_r702_word(b->resource + rows[i] + 4) || seq == gh_r702_word(b->resource + rows[i] + 8)))
      return 1;
  return 0;
}
#endif
