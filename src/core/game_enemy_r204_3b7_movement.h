#ifndef GH_GAME_ENEMY_R204_3B7_MOVEMENT_H
#define GH_GAME_ENEMY_R204_3B7_MOVEMENT_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include <string.h>
int gh_enemy_r204_3b7_movement_model(const gh_actor_model *);
int gh_enemy_r204_3b7_group_model(const gh_actor_model *);
struct gh_enemy_actor;
int gh_enemy_r204_rest_square_death_take(const struct gh_enemy_actor*,const gh_title_player_view*);
struct gh_enemy_actor;
int gh_enemy_r204_3b7_square_critical(const struct gh_enemy_actor*,const gh_title_player_view*);
int gh_enemy_r204_3b7_approach_sound_request(const gh_actor_model *, const gh_motion_sound_request *);
static inline int gh_r204_3b7_approach_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                  uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!b || !gh_enemy_r204_3b7_group_model(b->model) || start || blend != 10 ||
      flags!=2u*b->model->root.bytes[0x17c3])
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  if (!b->resource || b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent)
    return 0;
  uint32_t action, a, c;
  memcpy(&action, p + 0x2f4, 4);
  memcpy(&a, b->resource + 0x4f4, 4);
  memcpy(&c, b->resource + 0x4f8, 4);
  return b->resource == e->resource.bytes && b->resource_bytes == e->resource.file_extent &&
         !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_pools &&
         !b->borrowed_resource_handle && !b->borrowed_resource_snapshot_known &&
         (action & 65535u) == 0x600 && p[0x2f6] <= 1 && !p[0x2f7] && mot == a && seq == c;
}
/*2405DC's dependency200 underflow uses the original104/10C pairs.
 * A held3B7 changes neither table; both calls are start0/blend3/release1.*/
/*214110 uses45C for the right-hand attachment, unlike213A78's
 *3B7-specific4F4 approach override. Keep these two calls distinct. */
static inline int gh_r204_3b7_chase_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!b || !gh_enemy_r204_3b7_group_model(b->model) || start || blend != 10 ||
      flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  uint32_t state, a, c;
  memcpy(&state, p + 0x2f4, 4);
  memcpy(&a, e->resource.bytes + 0x45c, 4);
  memcpy(&c, e->resource.bytes + 0x460, 4);
  return (state & 65535u) == 0x700 && p[0x2f6] <= 1 && p[0x2f7] <= 1 && b->resource == e->resource.bytes &&
         b->resource_bytes == e->resource.file_extent && !b->borrowed_resource_owner &&
         !b->borrowed_resource_entry && !b->borrowed_resource_pools && !b->borrowed_resource_handle &&
         !b->borrowed_resource_snapshot_known && mot == a && seq == c;
}
/* Original 221D28/2222A0/222738 and 23387C right-hand 3B7 calls.
 * The Heat5 opening has its own SEQ; 3B7's final call always uses4E4. */
static inline int gh_r204_3b7_armed_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                               uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!b || !gh_enemy_r204_3b7_group_model(b->model) || start || flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  if (b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known || p[0x2f7])
    return 0;
  uint16_t state;
  memcpy(&state, p + 0x2f4, 2);
  unsigned row = 0, delta = 4, expected = 0;
  const unsigned phase = p[0x2f6];
  if (state == 0x1600) {
    if (phase == 2 || phase == 3) {
      row = 0x4c0;
      expected = 5;
    } else if (phase == 4 || phase == 5) {
      row = 0x4cc;
      expected = 2;
    } else if (phase == 6 || phase == 7) {
      row = 0x4e0;
      expected = 2;
    }
  } else if (state == 0x4700 && phase <= 1) {
    uint32_t a;
    memcpy(&a, b->resource + 0x474, 4);
    row = mot == a ? 0x474 : 0x4a4;
    expected = 3;
  }
  if (!row || blend != expected)
    return 0;
  uint32_t a, c;
  memcpy(&a, b->resource + row, 4);
  memcpy(&c, b->resource + row + delta, 4);
  if (mot != a)
    return 0;
  if (seq == c)
    return 1;
  if (row != 0x4c0)
    return 0;
  memcpy(&c, b->resource + row + 8, 4);
  return seq == c;
}
static inline int gh_r204_3b7_armed_bound(const gh_actor_motion *m)
{
  if (!m || !gh_r204_3b7_armed_parameters(&m->b, m->motion.offset, m->sequence_offset,
                                          m->original_call.start_frame_bits, m->original_call.blend_frames,
                                          m->original_call.flags))
    return 0;
  const gh_actor_motion_invocation *c = &m->original_call;
  gh_motion_view clip;
  return c->complete && c->release_previous == 1 && c->model == m->b.model && c->work == m->b.work &&
         c->resource == m->b.resource && c->resource_bytes == m->b.resource_bytes &&
         c->motion_offset == m->motion.offset && c->candidate_offset == m->sequence_offset &&
         !gh_motion_open_mtb3(m->b.resource, m->b.resource_bytes, m->motion.offset, &clip) &&
         clip.frames == m->motion.frames && clip.count == m->motion.count && clip.flags == m->motion.flags;
}
static inline int gh_r204_3b7_wait_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                              uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!b || !gh_enemy_r204_3b7_group_model(b->model) || start || blend != 10 ||
      flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  uint16_t state;
  memcpy(&state, p + 0x2f4, 2);
  uint32_t a, c;
  memcpy(&a, e->resource.bytes + 0x3e4, 4);
  memcpy(&c, e->resource.bytes + 0x3e8, 4);
  return (state == 0x6b00 || state == 0x6c00) && p[0x2f6] <= 1 && !p[0x2f7] &&
         b->resource == e->resource.bytes && b->resource_bytes == e->resource.file_extent &&
         !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_pools &&
         !b->borrowed_resource_handle && !b->borrowed_resource_snapshot_known && mot == a && seq == c;
}
static inline int gh_r204_3b7_wait_bound(const gh_actor_motion *m)
{
  if (!m || !gh_r204_3b7_wait_parameters(&m->b, m->motion.offset, m->sequence_offset,
                                         m->original_call.start_frame_bits, m->original_call.blend_frames,
                                         m->original_call.flags))
    return 0;
  const gh_actor_motion_invocation *c = &m->original_call;
  gh_motion_view clip;
  return m->bound && m->complete && m->sequence_valid && c->complete && c->release_previous == 1 &&
         c->model == m->b.model && c->work == m->b.work && c->resource == m->b.resource &&
         c->resource_bytes == m->b.resource_bytes && c->motion_offset == m->motion.offset &&
         c->candidate_offset == m->sequence_offset &&
         !gh_motion_open_mtb3(m->b.resource, m->b.resource_bytes, m->motion.offset, &clip) &&
         clip.frames == m->motion.frames && clip.count == m->motion.count && clip.flags == m->motion.flags;
}
/* Original right-hand3B7 navigation calls share44C/454/45C/464/46C.
 * The approach override is4F4;0800 retains each logical dependency's pair. */
static inline int gh_r204_3b7_locomotion_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                    size_t seq, uint32_t start, uint32_t blend,
                                                    uint16_t flags)
{
  if (!b || !gh_enemy_r204_3b7_group_model(b->model) || start || flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  if (b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  uint16_t state;
  memcpy(&state, p + 0x2f4, 2);
  const unsigned phase = p[0x2f6], variant = p[0x2f7];
  unsigned row = 0, other = 0, expected = 10;
  if (!state && phase <= 3 && !variant)
    row = phase >= 2 ? 0x454 : 0x44c;
  else if (state == 0x500 && phase <= 1 && !variant)
    row = 0x454;
  else if (state == 0x600 && phase <= 1 && !variant)
    row = 0x4f4;
  else if (state == 0x700 && phase <= 1 && variant <= 1)
    row = 0x45c;
  else if (state == 0x800 && phase <= 1 && variant <= 1) {
    row = e->request.dependency_kind == 0x200 ? 0xdc : 0x67c;
    other = row + 8;
    expected = 5;
  } else if (state == 0x900 && phase <= 1 && variant <= 2) {
    row = 0x464;
    other = 0x46c;
  }
  if (!row || blend != expected)
    return 0;
  uint32_t a, c;
  memcpy(&a, b->resource + row, 4);
  memcpy(&c, b->resource + row + 4, 4);
  if (mot == a && seq == c)
    return 1;
  if (!other)
    return 0;
  memcpy(&a, b->resource + other, 4);
  memcpy(&c, b->resource + other + 4, 4);
  return mot == a && seq == c;
}
static inline int gh_r204_3b7_jump75_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                uint32_t start, uint32_t blend, uint16_t flags)
{
  if (!b || !gh_enemy_r204_3b7_movement_model(b->model) || start || blend != 3 || flags)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  if (!b->resource || b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  uint32_t state, a, c;
  memcpy(&state, p + 0x2f4, 4);
  const unsigned row = p[0x2f6] >= 2 ? 0x10c : 0x104;
  memcpy(&a, b->resource + row, 4);
  memcpy(&c, b->resource + row + 4, 4);
  return (state & 65535u) == 0x7500 && p[0x2f6] <= 3 && !p[0x2f7] && mot == a && seq == c;
}
#endif
