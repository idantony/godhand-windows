#ifndef GH_GAME_ACTOR_MOTION_R801_ARM_RECOIL_H
#define GH_GAME_ACTOR_MOTION_R801_ARM_RECOIL_H
#include "game_actor_motion_r801_wait.h"
static inline int gh_r801_arm_recoil_paid(const gh_actor_motion_bindings *b)
{
  if (!gh_r801_wait_binding(b) || b->resource_bytes < 0x3dcc)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned hp = gh_r801_wait_word(p + 0x548) >> 16, power = gh_r801_wait_word(p + 0x17b4);
  return hp && hp < 0x8000 && (power == 3 || power == 4 || power == 6) && p[0x17c3] <= 1 &&
         gh_r801_wait_word(p + 0x17ac) == hp + power &&
         hp + power <= (gh_r801_wait_word(p + 0x548) & 65535u);
}
/*4439A0[0] ->25B838 selects3DC4/3DC8, not variant1's3DBC.
 * The issued18-frame C1 remains valid after2705D8 changes the action. */
static inline int gh_actor_motion_bound_r801_arm_recoil(const gh_actor_motion *m)
{
  if (!m || !gh_r801_arm_recoil_paid(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model->motion_owner != m || m->motion.bytes != m->b.resource ||
      m->motion.size != m->b.resource_bytes || m->motion.frames != 18 || m->start_frame_bits ||
      m->blend_frames != 2 || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      m->motion.offset != gh_r801_wait_word(m->b.resource + 0x3dc4) ||
      m->sequence_offset != gh_r801_wait_word(m->b.resource + 0x3dc8))
    return 0;
  const gh_actor_motion_invocation *c = &m->original_call;
  return c->complete && c->release_previous && c->model == m->b.model && c->work == m->b.work &&
         c->resource == m->b.resource && c->resource_bytes == m->b.resource_bytes &&
         c->motion_offset == m->motion.offset && c->candidate_offset == m->sequence_offset &&
         !c->start_frame_bits && c->blend_frames == 2 && c->flags == m->flags;
}
static inline int gh_r801_arm_recoil_parameters(const gh_actor_motion_bindings *b, size_t mo, size_t se,
                                                uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r801_arm_recoil_paid(b) || start || blend != 2)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return gh_r801_wait_word(p + 0x2f4) == 0x1b01u && flags == 2u * p[0x17c3] &&
         mo == gh_r801_wait_word(b->resource + 0x3dc4) && se == gh_r801_wait_word(b->resource + 0x3dc8);
}
#endif
