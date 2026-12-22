#ifndef GH_GAME_ACTOR_MOTION_LATE19_RECOIL_H
#define GH_GAME_ACTOR_MOTION_LATE19_RECOIL_H
#include "game_actor_motion_r703_recoil.h"
#include "game_actor_motion_r804_recoil.h"
/*25002C explicitly sets434 bit8 on the nonloop native recoil. This
 * flag is independent of the mirror bit and remains set for landing. */
static inline int gh_late19_bound_recoil(const gh_actor_motion *s)
{
  if (!s || !s->b.model || s->b.model->motion_owner != s || !s->bound || !s->complete ||
      !s->sequence_valid || s->motion.bytes != s->b.resource || s->motion.size != s->b.resource_bytes ||
      (!gh_em1f_recoil_binding(&s->b) && !gh_r804_lethal_recoil_binding(&s->b)))
    return 0;
  const uint8_t *p = s->b.model->root.bytes;
  const gh_actor_motion_invocation *c = &s->original_call;
  if (!c->complete || !c->release_previous || c->model != s->b.model || c->work != s->b.work ||
      c->resource != s->b.resource || c->resource_bytes != s->b.resource_bytes ||
      c->motion_offset != s->motion.offset || c->candidate_offset != s->sequence_offset ||
      c->start_frame_bits || s->start_frame_bits || c->blend_frames != s->blend_frames ||
      c->flags != s->flags || s->flags != 2u * p[0x17c3] || s->motion.flags)
    return 0;
  const int em1f = gh_em1f_recoil_word(p + 0x564) == 0x21f;
  unsigned base = 0, count = 0;
  if ((p[0x2f6] == 1 || p[0x2f6] == 2) && s->blend_frames == 2) {
    base = em1f ? 0x16b0 : 0x9f8;
    count = em1f ? 2 : 3;
  }
  if (p[0x2f6] == 3 && s->blend_frames == 5) {
    base = em1f ? 0x16c0 : 0xa10;
    count = em1f ? 2 : 3;
  }
  for (unsigned i = 0; i < count; i++)
    if (s->motion.offset == gh_em1f_recoil_word(s->b.resource + base + 8 * i) &&
        s->sequence_offset == gh_em1f_recoil_word(s->b.resource + base + 8 * i + 4))
      return 1;
  return 0;
}
#endif
