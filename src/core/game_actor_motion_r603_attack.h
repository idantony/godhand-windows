#ifndef GH_R603_NATIVE_ATTACK_H
#define GH_R603_NATIVE_ATTACK_H
#include "game_actor_motion_r607_lighter.h"
#include "game_actor_motion_r701_em26.h"
#include "game_enemy_row2.h"
#include "game_actor_motion_r201_solo_attack.h"
static inline int gh_r603_attack_owner_mode(const gh_actor_motion_bindings *b, int retained)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || (b->work->room != 0x603 && b->work->room != 0x301) || e->b.work != b->work || m != &e->initialize.model.model ||
      !(gh_enemy_entry_model_has_registered_resource(m) ||
        (retained && gh_enemy_entry_model_has_marked_resource(m))) ||
      m->root.bytes != e->object.view.bytes ||
      m->root.size < 0x1978 || m->part_count != 37 ||
      e->initialize.model.occurrence != (e->request.dependency_kind == 0x274 ? 1u : 0u) ||
      e->resource.file_extent != 5085312 || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_handle || b->borrowed_resource_pools ||
      b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  unsigned dep = gh_r607_light_word(p + 0x564);
  return dep >= 0x270 && dep <= 0x274 && gh_enemy_mixed_matches_runtime(&e->request, e->b.work->room, dep) &&
         !gh_r607_light_word(p + 0x1644) && gh_r607_light_word(p + 0x1648) == e->request.dependency_kind &&
         gh_r607_light_word(p + 0x164c) == e->request.dependency_flags && p[0x17c3] <= 1;
}
static inline int gh_r603_attack_owner(const gh_actor_motion_bindings *b)
{
  return gh_r603_attack_owner_mode(b, 0);
}
static inline int gh_r603_attack_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                            uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r603_attack_owner(b) || start)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  unsigned state = gh_r607_light_word(p + 0x2f4) & 65535;
  /*22E99C selects38 variant1 after R301's genuine215C dash.
   *22BA88/22BB2C suppress tracking, not the2200/2208/2210 calls. */
  const int dash_return = state == 0x3800 && p[0x2f7] == 1 && b->work->room == 0x301 &&
                          b->model->enemy_entry->request.entry_number <= 4;
  if (flags != 2u * p[0x17c3] || (p[0x2f7] && !dash_return))
    return 0;
  unsigned row = 0;
  if (state == 0x3700 && p[0x2f6] <= 1 && blend == 5)
    row = 0x21f4;
  if (state == 0x3800 && p[0x2f6] <= 5 && blend == 3)
    row = p[0x2f6] < 2 ? 0x2200 : p[0x2f6] < 4 ? 0x2208 : 0x2210;
  if (!row)
    return 0;
  const uint8_t *r = b->resource + row;
  return mot == gh_r607_light_word(r) &&
         (seq == gh_r607_light_word(r + 4) || (row == 0x21f4 && seq == gh_r607_light_word(r + 8)));
}
/* The completed37 clip issues C8:A/B, and38 phase3 issues C8:4.
 * Match the original queued frame-zero record, including heat selection. */
static inline const uint8_t *gh_r603_attack_effect_record(const gh_actor_model *model,
                                                          const gh_title_player_view *actor)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || m->b.model != model || !model->enemy_entry || actor != &model->enemy_entry->object.view ||
      !gh_r603_attack_owner(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      !gh_actor_motion_matches_enemy_call(model->enemy_entry, m, 2, 1, 0) ||
      !gh_r603_attack_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                 m->blend_frames, m->flags))
    return NULL;
  const uint8_t *p = actor->bytes, *r = m->b.resource;
  const size_t at = m->sequence_offset, n = m->b.resource_bytes;
  const unsigned action = gh_r607_light_word(p + 0x2f4) & 65535u;
  if ((action != 0x3700 || p[0x2f6] != 1) && (action != 0x3800 || p[0x2f6] != 3))
    return NULL;
  if (at > n || n - at < 32)
    return NULL;
  const uint8_t *seq = r + at;
  const unsigned off = seq[20] + 256u * seq[21];
  if (memcmp(seq, "SEQ", 4) || seq[22] != 1 || seq[23] || seq[28] != 1 || off > n - at || n - at - off < 12)
    return NULL;
  const uint8_t *fx = seq + off;
  const unsigned index = action == 0x3800                                       ? 4u
                         : m->sequence_offset == gh_r607_light_word(r + 0x21fc) ? 11u
                                                                                : 10u;
  static const uint8_t prefix[] = {0, 0, 0, 0, 0, 0, 0, 0xc8};
  if (memcmp(fx, prefix, 8) || fx[8] != index || fx[9] != 255 || fx[10] != (action == 0x3700 ? 7 : 1) ||
      fx[11])
    return NULL;
  return fx;
}
/* Original EM70 DB0 short strike: the single frame-zero CORE58:5C
 * record is authenticated before the shared attached-emitter factory. */
static inline const uint8_t *gh_r603_short_strike_record(const gh_actor_model *model,
                                                         const gh_title_player_view *actor)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const int r700 = m && (gh_r700_wave_walk_binding(&m->b)||gh_r201_solo_attack_pair(m)) &&
                   model->enemy_entry->request.dependency_kind == 0x20f;
  if (!m || m->b.model != model || (!gh_r603_attack_owner(&m->b) && !r700) ||
      actor != &model->enemy_entry->object.view || !m->bound || !m->complete || !m->sequence_valid ||
      !gh_actor_motion_matches_enemy_call(model->enemy_entry, m, 2, 1, 0) ||
      gh_r607_light_word(actor->bytes + 0x2f4) != 0x00011500u || m->start_frame_bits ||
      m->blend_frames != 10 || m->flags != 2u * actor->bytes[0x17c3] ||
      m->motion.offset != gh_r607_light_word(m->b.resource + 0xdb0) ||
      (m->sequence_offset != gh_r607_light_word(m->b.resource + 0xdb4) &&
       !(r700 && m->sequence_offset == gh_r607_light_word(m->b.resource + 0xdb8))))
    return NULL;
  const size_t at = m->sequence_offset, n = m->b.resource_bytes;
  if (at > n || n - at < 32)
    return NULL;
  const uint8_t *s = m->b.resource + at;
  const unsigned off = s[20] + 256u * s[21];
  if (memcmp(s, "SEQ", 4) || s[22] != 1 || s[23] || s[28] != 1 || off > n - at || n - at - off < 12)
    return NULL;
  static const uint8_t fx[] = {0, 0, 0, 0, 0, 0, 0, 0x58, 0x5c, 255, 7, 0};
  return memcmp(s + off, fx, sizeof(fx)) ? NULL : s + off;
}
#endif
