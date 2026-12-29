#ifndef GH_GAME_ACTOR_MOTION_EM16_ATTACK_H
#define GH_GAME_ACTOR_MOTION_EM16_ATTACK_H
#include "game_actor_motion_r500_em0e_attack.h"
#include "game_actor_motion_r701_melee.h"
#include "game_actor_motion_r701_walk.h"

/* 21B470 is selected by the runtime actor. Keep its registered pack and
 * generation after an interruption. Do not require the old facing or C1
 * when checking a previously issued child. */
static inline int gh_em16_strike_resource(const gh_actor_motion_bindings *b)
{
  return b && b->model && b->model->root.bytes && b->model->root.size >= 0x568 &&
         gh_r701_word(b->model->root.bytes + 0x564) == 0x216 &&
         (gh_r701_melee_resource(b, 0x216) || gh_r500_em0e_attack_resource(b) || gh_r501_em17_resource(b));
}

static inline int gh_em16_long_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                          uint32_t start, unsigned blend, uint16_t flags)
{
  if (start || blend != 10 || !gh_em16_strike_resource(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r701_word(p + 0x2f4) & 0xffff) != 0x1500 || p[0x2f6] > 1 || p[0x2f7] || p[0x17c3] > 1 ||
      flags != 2u * p[0x17c3] || (p[0x17c3] && gh_r501_em17_resource(b)))
    return 0;
  const gh_md1_attack_row *t =
      gh_md1_issued_attack(b->resource, b->resource_bytes, mot, seq, GH_MD1_EXTENDED, NULL);
  return t && t->row == 0x6d0;
}

static inline int gh_em16_long_call(const gh_actor_motion *m)
{
  if (!m || !m->bound || !m->complete || !m->sequence_valid ||
      !gh_em16_long_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                               m->blend_frames, m->flags) ||
      m->b.model->motion_owner != m ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0) ||
      m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes ||
      m->motion.frames != gh_md1_attack_at(0x6d0, GH_MD1_EXTENDED)->frames)
    return 0;
  return 1;
}

/* Both columns carry one CORE58 record. Read it from the actual SEQ,
 * never from the actor's current Heat or from a different pack. */
static inline const uint8_t *gh_em16_long_trail(const gh_actor_motion *m)
{
  if (!gh_em16_long_call(m))
    return NULL;
  const size_t at = m->sequence_offset, n = m->b.resource_bytes;
  if (at > n || n - at < 0x20)
    return NULL;
  const uint8_t *s = m->b.resource + at;
  const size_t offset = gh_r500_half(s + 0x14);
  if (memcmp(s, "SEQ\0", 4) || s[0x1c] != 1 || gh_r500_half(s + 0x16) != 1 || offset < 0x20 ||
      offset > n - at || n - at - offset < 12)
    return NULL;
  const uint8_t *r = s + offset;
  const unsigned hot = at == gh_r701_word(m->b.resource + 0x6d8);
  if (gh_r701_word(r) || gh_r500_half(r + 4) != hot || r[6] || r[7] != 0x58 ||
      r[8] != (hot ? 0xbb : 0xba) || r[9] != 0xff || r[10] != 7 || r[11])
    return NULL;
  return r;
}
#endif
