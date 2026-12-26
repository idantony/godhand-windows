#ifndef GH_ACTOR_MOTION_R103_MD2_JUMP_AIR_H
#define GH_ACTOR_MOTION_R103_MD2_JUMP_AIR_H
#include "game_enemy_actor.h"
#include "game_hitarea_frame.h"
#include "game_effect_create.h"
#include <string.h>
static inline uint32_t gh_r103_jump_air_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline unsigned gh_r103_jump_air_half(const uint8_t *p)
{
  return p[0] | (unsigned)p[1] << 8;
}
/* C1 replaces original_call during release. Resource/source and the paid
 * native Take certify capability here; the finished invocation is checked
 * separately by the sampler, never by requiring the expired998 receipt. */
static inline int gh_r103_jump_air_binding(const gh_actor_motion_bindings *b)
{
  if (!b || !b->model || !b->work || b->work->room != 0x103 || b->model->work != b->work ||
      !b->model->enemy_entry || b->model->root.size < 0x1944 || b->resource_bytes != 5274560u ||
      !gh_enemy_entry_model_has_registered_resource(b->model) || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  if (!p || b->model != &e->initialize.model.model || e->object.view.bytes != p ||
      e->request.object_kind != 0x204 || e->request.dependency_kind != 0x20a ||
      e->request.dependency_flags || e->initialize.model.occurrence != 2 ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      !gh_effect_registered_em0a_charge_owner(b->model, &e->object.view) ||
      gh_r103_jump_air_half(p + 0x2fe) != 0x204 || gh_r103_jump_air_word(p + 0x564) != 0x20a ||
      gh_r103_jump_air_half(p + 0x2f4) != 0x0801 || p[0x2f7] != 1 || p[0x2f6] > 5 || p[0x17c3] > 1)
    return 0;
  /* 1FDFD8 consumes body+60 and last_hit_actors after the successful
  * callback frame. Later C1/Step owns the original ledger and resource,
  * not another fresh Take. Keep phase0's full source proof below. */
  if (p[0x2f6]) {
    if (((const gh_enemy_actor *)(const void *)e)->stage != 13)
      return 0;
    const unsigned paid = gh_r103_jump_air_word(p + 0x17b4), saved = gh_r103_jump_air_word(p + 0x17ac);
    return (paid == 6 || paid == 8 || paid == 12) && saved && saved <= gh_r103_jump_air_half(p + 0x548) &&
           gh_r103_jump_air_half(p + 0x54a) == (saved > paid ? saved - paid : 0u);
  }
  const gh_enemy_actor *enemy = (const gh_enemy_actor *)(const void *)e;
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  gh_title_player_view *owner = NULL;
  const gh_title_player_view *source = NULL;
  if (enemy->stage != 13 || !enemy->hitareas.created[0] || !body->bytes || body->size < 0x64 ||
      body->fallback || body->group != 2 || body->state != e->b.init ||
      gh_hitarea_object_actor(body, &owner) || owner != &e->object.view ||
      gh_hitarea_object_last_hit_actor(body, &source) || !source || !source->bytes ||
      source->size < 0x15f8 || source->original_vtable214 != 0x41d220 ||
      gh_r103_jump_air_word(source->bytes + 0x214) != 0x41d220 ||
      gh_r103_jump_air_half(source->bytes + 0x2fe) != 0x100 || gh_r103_jump_air_word(body->bytes + 0x40) ||
      gh_r103_jump_air_half(body->bytes + 0x46) != 7 || gh_r103_jump_air_word(body->bytes + 0x60) != 3)
    return 0;
  const unsigned power = gh_r103_jump_air_word(body->bytes + 0x4c),
                 program = gh_r103_jump_air_half(body->bytes + 0x44);
  const unsigned debit = gh_r103_jump_air_word(p + 0x17b4), before = gh_r103_jump_air_word(p + 0x17ac);
  return (((power == 3 || power == 4) && program == 100) || (power == 6 && program == 10)) &&
         debit == 2u * power && before && before <= gh_r103_jump_air_half(p + 0x548) &&
         gh_r103_jump_air_half(p + 0x54a) == (before > debit ? before - debit : 0u);
}
static inline unsigned gh_r103_jump_air_pair(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                             unsigned phase)
{
  const unsigned rows[3] = {0xa68, 0xa70, 0xa78};
  for (unsigned i = 0; i < 3; ++i)
    if ((i == 0   ? phase <= 2
         : i == 1 ? (phase == 2 || phase == 3)
                  : (phase == 4 || phase == 5)) &&
        mot == gh_r103_jump_air_word(b->resource + rows[i]) &&
        seq == gh_r103_jump_air_word(b->resource + rows[i] + 4))
      return rows[i];
  return 0;
}
static inline int gh_r103_jump_air_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                              uint32_t start, unsigned blend, uint16_t flags)
{
  return !start && blend == 3 && gh_r103_jump_air_binding(b) &&
         flags == 2u * b->model->root.bytes[0x17c3] &&
         gh_r103_jump_air_pair(b, mot, seq, b->model->root.bytes[0x2f6]);
}
static inline unsigned gh_r103_jump_air_bound(const gh_actor_motion *m)
{
  if (!m ||
      !gh_r103_jump_air_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                   m->blend_frames, m->flags) ||
      !m->bound || !m->complete || !m->sequence_valid || m->b.model->motion_owner != m ||
      m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const unsigned row =
      gh_r103_jump_air_pair(&m->b, m->motion.offset, m->sequence_offset, m->b.model->root.bytes[0x2f6]);
  const uint8_t *seq = m->b.resource + m->sequence_offset;
  return m->motion.frames == (row == 0xa68   ? 46u
                              : row == 0xa70 ? 38u
                                             : 52u) &&
                 gh_r103_jump_air_half(seq + 0x12) == (row == 0xa70 ? 2u : 1u)
             ? row
             : 0;
}
/* 254F54 can select0D/14, and255014 can choose ordinaryAI, before
 * the final26EB20/SEQ tail returns. Only the completed original landing
 * call survives that handoff; it cannot create a new airborne Take. */
static inline int gh_r103_jump_air_landing_tail(const gh_actor_motion *m)
{
  const unsigned bound = gh_r103_jump_air_bound(m);
  if (bound == 0xa70 || bound == 0xa78)
    return 1;
  if (!m || !m->b.model || !m->b.work || m->b.work->room != 0x103 || !m->b.model->enemy_entry ||
      !m->bound || !m->complete || !m->sequence_valid || m->start_frame_bits || m->blend_frames != 3 ||
      m->b.model->motion_owner != m || m->b.resource_bytes != 5274560u)
    return 0;
  const gh_enemy_entry *e = m->b.model->enemy_entry;
  const uint8_t *p = m->b.model->root.bytes;
  if (!p || m->b.model->root.size < 0x1944 || ((const gh_enemy_actor *)(const void *)e)->stage != 13 ||
      e->request.object_kind != 0x204 || e->request.dependency_kind != 0x20a ||
      e->request.dependency_flags || e->initialize.model.occurrence != 2 ||
      m->b.resource != e->resource.bytes || m->b.resource_bytes != e->resource.file_extent ||
      m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes ||
      !gh_enemy_entry_model_has_registered_resource(m->b.model) ||
      !gh_effect_registered_em0a_charge_owner(m->b.model, &e->object.view) || p[0x17c3] > 1 ||
      m->flags != 2u * p[0x17c3] || !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || !p[0x436] ||
      !(m->sequence_time >= (float)(m->motion.frames - 1u)))
    return 0;
  const unsigned state = gh_r103_jump_air_half(p + 0x2f4), paid = gh_r103_jump_air_word(p + 0x17b4),
                 saved = gh_r103_jump_air_word(p + 0x17ac);
  if (p[0x2f6] || !(state == 0x0d01 || state == 0x1401 || !(state & 0xffu)) ||
      (paid != 6 && paid != 8 && paid != 12) || !saved || saved > gh_r103_jump_air_half(p + 0x548) ||
      gh_r103_jump_air_half(p + 0x54a) != (saved > paid ? saved - paid : 0u))
    return 0;
  for (unsigned i = 0; i < 2; ++i) {
    const unsigned row = i ? 0xa78 : 0xa70;
    if (m->motion.frames == (i ? 52u : 38u) &&
        m->motion.offset == gh_r103_jump_air_word(m->b.resource + row) &&
        m->sequence_offset == gh_r103_jump_air_word(m->b.resource + row + 4))
      return 1;
  }
  return 0;
}
#endif
