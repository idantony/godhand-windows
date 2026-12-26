#ifndef GH_GAME_PLAYER_R700_SINK_EFFECT_H
#define GH_GAME_PLAYER_R700_SINK_EFFECT_H
#include "game_actor_motion.h"
#include <math.h>
#include <string.h>
static inline uint32_t gh_sink_word(const void *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline unsigned gh_sink_half(const uint8_t *p)
{
  return p[0] | (unsigned)p[1] << 8;
}
/* Actual PL00 own frame-zero SEQ effect, retained through its typed C1. */
static inline int gh_r700_sink_effect(const gh_actor_model *m, const gh_title_player_view *a,
                                      unsigned index, unsigned flags)
{
  if (!m || m->native_identity != m || !m->ready || !m->parts_ready || m->enemy_entry || !m->work ||
      m->work->room != 0x700 || !a || a->bytes != m->root.bytes || a->size != m->root.size ||
      a->original_vtable214 != 0x41d220 || a->size < 0x1688 || gh_sink_half(a->bytes + 0x2fe) != 0x100)
    return 0;
  const gh_actor_motion *t = m->motion_owner;
  const uint8_t *p = a->bytes;
  const unsigned row = index == 13   ? 0x8e8
                       : index == 14 ? 0x8f0
                       : index == 15 ? 0x8f8
                                     : 0,
                 phase = index == 13   ? 3
                         : index == 14 ? 7
                                       : 5;
  if (!row || gh_sink_word(p + 0x2f4) != (0x3700u | (phase << 16)) || flags != (index == 13 ? 1u : 5u) ||
      !t || t->b.model != m || t->b.work != m->work || t->b.borrowed_resource_owner ||
      t->b.borrowed_resource_entry || t->b.borrowed_resource_pools || t->b.borrowed_resource_handle ||
      !t->b.resource || t->b.resource_bytes != 1990496u || !t->bound || !t->complete ||
      !t->sequence_valid || t->motion.bytes != t->b.resource || t->motion.size != t->b.resource_bytes ||
      t->motion.offset != gh_sink_word(t->b.resource + row) ||
      t->sequence_offset != gh_sink_word(t->b.resource + row + 4) || t->start_frame_bits ||
      t->blend_frames || t->flags)
    return 0;
  const gh_actor_motion_invocation *c = &t->original_call;
  if (!c->complete || c->model != m || c->work != m->work || c->resource != t->b.resource ||
      c->resource_bytes != t->b.resource_bytes || c->motion_offset != t->motion.offset ||
      c->candidate_offset != t->sequence_offset || c->start_frame_bits || c->blend_frames || c->flags ||
      c->release_previous != 1)
    return 0;
  size_t seq = t->sequence_offset, n = t->b.resource_bytes;
  if (seq > n || n - seq < 32 || memcmp(t->b.resource + seq, "SEQ", 4) ||
      gh_sink_half(t->b.resource + seq + 22) != 1)
    return 0;
  unsigned off = gh_sink_half(t->b.resource + seq + 20);
  if (off < 32 || off > n - seq || n - seq - off < 12)
    return 0;
  const uint8_t *r = t->b.resource + seq + off;
  return !gh_sink_word(r) && !gh_sink_half(r + 4) && !r[6] && r[7] == 1 && r[8] == index && r[9] == 255 &&
         r[10] == flags && !r[11] && !t->sequence_stage && t->sequence_effect_gate && (p[0x410] & 0x80u) &&
         gh_sink_half(p + 0x3ae) == 1 && p[0x3b0] == 1 && p[0x3b1] == index && !gh_sink_word(p + 0x3b4) &&
         p[0x3b8] == 255 && p[0x3b9] == flags && !memcmp(p + 0x41c, &t->sequence_time, 4) &&
         isfinite(t->sequence_time) && isfinite(t->sequence_window) && t->sequence_window > 0 &&
         t->sequence_time >= 0 && t->sequence_time < t->sequence_window;
}
#endif
