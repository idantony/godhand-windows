#ifndef GH_GAME_ACTOR_MOTION_R200_EM1A_SQUARE_H
#define GH_GAME_ACTOR_MOTION_R200_EM1A_SQUARE_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include "game_enemy_actor.h"
#include "game_actor_motion_r200_em1a_group.h"
#include "game_actor_motion_r205_em1a_shield_square.h"
#include "game_actor_motion_r205_em1a_melee.h"
#include <string.h>
static inline uint32_t gh_r200_sq_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline unsigned gh_r200_sq_half(const uint8_t *p)
{
  return p[0] | (unsigned)p[1] << 8;
}
static inline int gh_r200_em1a_square_resource(const gh_actor_motion_bindings *b)
{
  if(gh_r205_em1a_shield_square_resource(b)||gh_r205_em1a_melee_resource(b))return 1;
  /* REL0830's second group includes another genuine EM1A key carrier.
   * Its item8 shield is independent of the two hand slots. */
  if (gh_r200_em1a_group_resource(b) && b->model->root.size >= 0x1944 &&
      b->model->enemy_entry->request.entry_number == 0x10)
    return 1;
  if (!b || !b->model || !b->work || b->work->room != 0x200 || !gh_enemy_entry_model_is_r200(b->model) ||
      !gh_enemy_entry_model_has_registered_resource(b->model))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  return p && b->model->root.size >= 0x1944 && b->model == &e->initialize.model.model &&
         b->model->native_identity == b->model && b->work == e->b.work && e->request.object_kind == 0x201 &&
         e->request.dependency_kind == 0x21a && !e->request.dependency_flags && !e->request.entry_number &&
         !e->request.appearance && !e->request.flags && gh_r200_sq_half(p + 0x2fe) == 0x201 &&
         gh_r200_sq_word(p + 0x564) == 0x21a && !gh_r200_sq_half(p + 0x640) && !p[0x1650] &&
         e->resource.file_extent_known && e->resource.file_extent <= e->resource.size &&
         b->resource == e->resource.bytes && b->resource_bytes == e->resource.file_extent &&
         b->resource_bytes >= 0x1348 && !b->borrowed_resource_owner && !b->borrowed_resource_entry &&
         !b->borrowed_resource_pools && !b->borrowed_resource_handle &&
         !b->borrowed_resource_snapshot_known && !gh_r200_sq_word(p + 0x6ec) && !gh_r200_sq_word(p + 0x6f0);
}
/* Six is not sufficient evidence: only the real amplified Give07 captured
 * after20A178 can authorize its surviving1248/1250 recoil on later frames. */
static inline int gh_r200_em1a_amplified_square_receipt_phase(const gh_actor_motion_bindings *b,int debit_ready)
{
  if (!gh_r200_em1a_square_resource(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(e);
  if (!a)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const gh_object_source_witness *r = &a->r200_square.resource, *now = &e->resource.source;
  const gh_title_player_view *from = a->r200_square.source;
  return a->stage == 13 && b->model->motion_owner == &a->motion.motion && a->r200_square.valid &&
         a->r200_square.handle == e->handle && a->r200_square.paid == 6 &&
         (debit_ready ? (gh_r200_sq_word(p + 0x17ac) == gh_r200_sq_half(p + 0x54a) &&
                         a->r200_square.before == gh_r200_sq_half(p + 0x54a) + 6u &&
                         a->r200_square.before <= gh_r200_sq_half(p + 0x548))
                      : a->r200_square.before == gh_r200_sq_word(p + 0x17ac)) &&
         a->r200_square.after == gh_r200_sq_half(p + 0x54a) && from && from->bytes &&
         from->bytes == a->r200_square.source_bytes && from->size >= 0x1684 &&
         from->original_vtable214 == 0x41d220 && gh_r200_sq_half(from->bytes + 0x2fe) == 0x100 &&
         r->owner == now->owner && r->owner_identity == now->owner_identity && r->kind == now->kind &&
         r->generation == now->generation;
}
static inline int gh_r200_em1a_amplified_square_receipt(const gh_actor_motion_bindings *b)
{
  return gh_r200_em1a_amplified_square_receipt_phase(b, 0);
}
/* The actual paid3 receipt owns native24C3C8/24DA80 after idle/wait/turn. */
static inline int gh_r200_em1a_square_live(const gh_actor_motion_bindings *b)
{
  if (!gh_r200_em1a_square_resource(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned hp = gh_r200_sq_half(p + 0x54a), before = gh_r200_sq_word(p + 0x17ac);
  return hp && hp < 0x8000u && (gh_r200_sq_half(p + 0x2f4) == 1 || gh_r200_sq_half(p + 0x2f4) == 0x101) &&
         p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3] <= 1 &&
         (gh_r200_sq_word(p + 0x17b4) == 3 ||
          (gh_r200_sq_word(p + 0x17b4) == 6 && gh_r200_em1a_amplified_square_receipt(b))) &&
         before == hp + gh_r200_sq_word(p + 0x17b4) && before <= gh_r200_sq_half(p + 0x548);
}
static inline int gh_r200_em1a_square_front_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                                       size_t sequence, uint32_t start, uint32_t blend,
                                                       uint16_t flags)
{
  if (!gh_r200_em1a_square_live(b) || start || blend != 2 || flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const size_t row = gh_r200_sq_half(b->model->root.bytes + 0x2f4) == 1 ? 0x1238u : 0x1248u;
  return (motion == gh_r200_sq_word(b->resource + row) &&
          sequence == gh_r200_sq_word(b->resource + row + 4)) ||
         (motion == gh_r200_sq_word(b->resource + row + 8) &&
          sequence == gh_r200_sq_word(b->resource + row + 12));
}
static inline int gh_r200_em1a_square_front_bound(const gh_actor_motion *m)
{
  return m && m->b.model && m->b.model->motion_owner == m && m->bound && m->complete && m->sequence_valid &&
         gh_r200_em1a_square_front_parameters(&m->b, m->motion.offset, m->sequence_offset,
                                              m->start_frame_bits, m->blend_frames, m->flags) &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0);
}
static inline int gh_r200_em1a_square_dead(const gh_actor_motion_bindings *b)
{
  if (!gh_r200_em1a_square_resource(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned before = gh_r200_sq_word(p + 0x17ac);
  const unsigned paid = gh_r200_sq_word(p + 0x17b4);
  /* SEQ100 doubles the real Take3 before28FB88 saturates HP. Only
   * R205's unshielded stamped source with the captured paid6 receipt
   * admits this additional lethal result; an arbitrary six is invalid. */
  return !gh_r200_sq_half(p + 0x54a) &&
         (paid == 3 ||
          (paid == 6 && gh_r205_em1a_melee_resource(b) && gh_r200_em1a_amplified_square_receipt(b))) &&
         before && before <= paid && before <= gh_r200_sq_half(p + 0x548) && p[0x17c3] <= 1;
}
static inline int gh_r200_em1a_square_death_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                                       size_t sequence, uint32_t start, uint32_t blend,
                                                       uint16_t flags)
{
  if (!gh_r200_em1a_square_dead(b) || start || blend != 5 || flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if (gh_r200_sq_half(p + 0x2f4) != 2 || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  return (motion == gh_r200_sq_word(b->resource + 0x1338) &&
          sequence == gh_r200_sq_word(b->resource + 0x133c)) ||
         (motion == gh_r200_sq_word(b->resource + 0x1340) &&
          sequence == gh_r200_sq_word(b->resource + 0x1344));
}
static inline int gh_r200_em1a_square_death_bound(const gh_actor_motion *m)
{
  return m && m->b.model && m->b.model->motion_owner == m && m->bound && m->complete && m->sequence_valid &&
         gh_r200_em1a_square_death_parameters(&m->b, m->motion.offset, m->sequence_offset,
                                              m->start_frame_bits, m->blend_frames, m->flags) &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0);
}
#endif
