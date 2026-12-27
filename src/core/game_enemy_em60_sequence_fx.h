#ifndef GH_GAME_ENEMY_EM60_SEQUENCE_FX_H
#define GH_GAME_ENEMY_EM60_SEQUENCE_FX_H
#include "game_actor_motion_em08_em60_melee.h"
#include "game_actor_motion_em60_heavy22.h"
#include <string.h>
#include "game_enemy_late_boss.h"
#include "game_actor_motion_r401_wait.h"
static inline uint32_t gh_em60_fx_word(const uint8_t *p)
{
  uint32_t v;
  memcpy(&v, p, 4);
  return v;
}
static inline unsigned gh_em60_fx_half(const uint8_t *p)
{
  return (unsigned)p[0] | (unsigned)p[1] << 8;
}
/*Original EM60 five21DFB4 choices, normal/high SEQ: frame0 B8:6..15
 *owns one attached record. Keep the live native model/C1 and exact bytes
 *shared by the Move consumer and factory configuration producer. */
static inline const uint8_t *gh_em60_melee_sequence_attach_record(const gh_actor_model *model,
                                                                  const gh_title_player_view *actor)
{
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || actor != &e->object.view || gh_em08_em60_melee_family(&m->b) != 0x260 ||
      m->b.model != model || !gh_enemy_entry_model_has_registered_resource(model) ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || m->blend_frames != 10)
    return NULL;
  const uint8_t *p = model->root.bytes, *r = m->b.resource;
  if (gh_em60_heavy22_bound(m) && gh_em60_fx_word(p + 0x2f4) == 0x12200u) {
    const uint8_t *seq = r + m->sequence_offset;
    static const uint8_t fx[12] = {0, 0, 0, 0, 0, 0, 0, 0xb8, 2, 255, 7, 0};
    return m->sequence_offset <= m->b.resource_bytes && m->b.resource_bytes - m->sequence_offset >= 0x78 &&
                   gh_em60_fx_half(seq + 0x14) == 0x6c && gh_em60_fx_half(seq + 0x16) == 1 &&
                   seq[0x1c] == 1 && !memcmp(seq + 0x6c, fx, 12)
               ? seq + 0x6c
               : NULL;
  }
  if (!p || gh_em60_fx_word(p + 0x2f4) != 0x11500u || p[0x17c3] > 1 || m->flags != 2u * p[0x17c3] ||
      gh_em60_fx_word(p + 0x6ec) || gh_em60_fx_word(p + 0x6f0) || gh_em60_fx_word(p + 0x700))
    return NULL;
  static const unsigned rows[5] = {0x3080, 0x308c, 0x30a4, 0x30b0, 0x30cc};
  unsigned member = 0;
  for (unsigned i = 0; i < 5; i++)
    if (m->motion.offset == gh_em60_fx_word(r + rows[i])) {
      if (m->sequence_offset == gh_em60_fx_word(r + rows[i] + 4))
        member = 6 + 2 * i;
      else if (m->sequence_offset == gh_em60_fx_word(r + rows[i] + 8))
        member = 7 + 2 * i;
    }
  if (!member || m->sequence_offset > m->b.resource_bytes ||
      m->b.resource_bytes - m->sequence_offset < 0x20)
    return NULL;
  const uint8_t *seq = r + m->sequence_offset;
  const unsigned pos = gh_em60_fx_half(seq + 0x14);
  if (seq[0x1c] != 1 || gh_em60_fx_half(seq + 0x16) != 1 ||
      pos > m->b.resource_bytes - m->sequence_offset || m->b.resource_bytes - m->sequence_offset - pos < 12)
    return NULL;
  const uint8_t *fx = seq + pos;
  return !gh_em60_fx_word(fx) && !gh_em60_fx_half(fx + 4) && !fx[6] && fx[7] == 0xb8 && fx[8] == member &&
                 fx[9] == 0xff && fx[10] == 7 && !fx[11]
             ? fx
             : NULL;
}
/* EM76's own MD0 publishes a single CD attachment on frame zero.
 * Retain the authored index through the player hit and both charge clips. */
static inline const uint8_t *gh_em76_sequence_attach_record(const gh_actor_model *model,
                                                            const gh_title_player_view *actor)
{
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_late_boss *b = e && model->work ? gh_late_boss_placement(&e->request, model->work->room) : NULL;
  /* R401 EM75 shares the native 21EBFC attack and charge sequence tables.
   * Its own MD0 and live SetEm0 are distinct from the spectator. */
  const int charge75 = b && b->dependency == 0x275 && m && gh_r401_em75_binding(&m->b) &&
                       actor == &e->object.view &&
                       (gh_em60_fx_word(actor->bytes + 0x2f4) == 0x18a00u ||
                        gh_em60_fx_word(actor->bytes + 0x2f4) == 0x38a00u ||
                        gh_em60_fx_word(actor->bytes + 0x2f4) == 0x10a00u ||
                        gh_em60_fx_word(actor->bytes + 0x2f4) == 0x1010a00u ||
                        gh_em60_fx_word(actor->bytes + 0x2f4) == 0x33900u ||
                        gh_em60_fx_word(actor->bytes + 0x2f4) == 0x1033900u ||
                        gh_em60_fx_word(actor->bytes + 0x2f4) == 0x11500u ||
                        gh_em60_fx_word(actor->bytes + 0x2f4) == 0x11700u ||
                        gh_em60_fx_word(actor->bytes + 0x2f4) == 0x11901u);
  if (!charge75 &&
      (!b || b->dependency != 0x276 || !m || actor != &e->object.view || model->work->room != 0x700 ||
       m->b.model != model || !gh_enemy_entry_model_has_registered_resource(model) ||
       m->b.resource_bytes != 5777856u || actor->size < 0x1978 ||
       gh_em60_fx_word(actor->bytes + 0x564) != 0x276 || e->initialize.model.occurrence))
    return NULL;
  if (m->b.model != model) return NULL;
  const unsigned state = gh_em60_fx_word(actor->bytes + 0x2f4);
  /* 22BF3C selects the middle throw. Only this clip of the three
   * publishes a frame-zero effect. The heat variant uses the next SEQ. */
  const int single = state == 0x13a00u || state == 0x1013a00u;
  if (single || state == 0x00033900u || state == 0x01033900u) {
    const unsigned row = single ? 0x22e0u : 0x233cu;
    const uint8_t *r = m->b.resource;
    if (actor->bytes[0x17c3] > 1 || m->flags != 2u * actor->bytes[0x17c3] || m->blend_frames != 3 ||
        !gh_actor_motion_matches_enemy_call(e, m, m->flags, 1, 0) ||
        m->motion.offset != gh_em60_fx_word(r + row) || m->sequence_offset > m->b.resource_bytes - 32)
      return NULL;
    unsigned hot = m->sequence_offset == gh_em60_fx_word(r + row + 8);
    if (!hot && m->sequence_offset != gh_em60_fx_word(r + row + 4))
      return NULL;
    const uint8_t *seq = r + m->sequence_offset;
    const unsigned off = gh_em60_fx_half(seq + 20);
    if (memcmp(seq, "SEQ", 4) || seq[28] != 1 || gh_em60_fx_half(seq + 22) != 1 || off < 32 ||
        off > m->b.resource_bytes - m->sequence_offset - 12)
      return NULL;
    const uint8_t expected[12] = {0, 0, 0, 0, 0, 0, 0, 0xcd, (uint8_t)((single ? 7 : 11) + hot), 255, 7, 0};
    return !memcmp(seq + off, expected, sizeof(expected)) ? seq + off : NULL;
  }
  /*21EBFC: the genuine boss's seven own15 choices, each with one
   *frame-zero attachment. Normal and Heat directories are distinct. */
  if (state == 0x11500u || state == 0x11600u || state == 0x11700u) {
    const uint8_t *p = actor->bytes, *r = m->b.resource;
    if (p[0x17c3] || p[0x2f7] || m->blend_frames != (state == 0x11700u ? 3u : 10u) || m->flags ||
        !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0))
      return NULL;
    static const unsigned rows[] = {0x22bc, 0x22c8, 0x22d4, 0x2310, 0x2318, 0x22ec, 0x2324};
    static const uint8_t ids[7][2] = {{1, 1}, {3, 3}, {5, 5}, {15, 15}, {27, 28}, {9, 9}, {16, 17}};
    unsigned member = 0;
    if (state == 0x11600u) {
      /* 221278 uses both 22EC sequences for CD09. The other arm
       * always issues 2308 and the 27-part CD0D group. */
      if (gh_em60_fx_word(p + 0x5f8) == 1 && m->motion.offset == gh_em60_fx_word(r + 0x2304) &&
          m->sequence_offset == gh_em60_fx_word(r + 0x2308))
        member = 13;
      if (!gh_em60_fx_word(p + 0x5f8) && m->motion.offset == gh_em60_fx_word(r + 0x22ec) &&
          (m->sequence_offset == gh_em60_fx_word(r + 0x22f0) ||
           m->sequence_offset == gh_em60_fx_word(r + 0x22f4)))
        member = 9;
    } else {
      for (unsigned i = state == 0x11700u ? 5u : 0u; i < 7; i++)
        if (m->motion.offset == gh_em60_fx_word(r + rows[i]))
          for (unsigned hot = 0; hot < (i == 3 ? 1u : 2u); hot++)
            if (m->sequence_offset == gh_em60_fx_word(r + rows[i] + 4 + hot * 4))
              member = ids[i][hot];
    }
    if (!member || m->sequence_offset > m->b.resource_bytes - 32)
      return NULL;
    const uint8_t *seq = r + m->sequence_offset;
    const unsigned off = gh_em60_fx_half(seq + 20);
    if (memcmp(seq, "SEQ", 4) || seq[28] != 1 || gh_em60_fx_half(seq + 22) != 1 || off < 32 ||
        off > m->b.resource_bytes - m->sequence_offset - 12)
      return NULL;
    const uint8_t expected[12] = {0, 0, 0, 0, 0, 0, 0, 0xcd, (uint8_t)member, 255, 7, 0};
    return !memcmp(seq + off, expected, 12) ? seq + off : NULL;
  }
  /* 21508C starts the rear step at frame zero. Its single CD:15
   * entry attaches ten emitters through the same 2270 bank. */
  /* 21508C leaves the seek time at zero for both 2151E8 variants.
   * The same CD:15 row is live in step 1 of both 0A paths. */
  const int rear = state == 0x00010a00u || state == 0x01010a00u;
  if (rear &&
      (actor->bytes[0x17c3] > 1 || m->start_frame_bits || m->flags != (0x40u | 2u * actor->bytes[0x17c3])))
    return NULL;
  if (!gh_actor_motion_matches_enemy_call(e, m, rear ? 0x42 : 0, 1, 0))
    return NULL;
  const unsigned row = rear               ? 0x22b4
                       : state == 0x11901 ? 0x2374
                       : state == 0x18a00 ? 0x23d8
                       : state == 0x38a00 ? 0x23e0
                                          : 0;
  const uint8_t *r = m->b.resource;
  if (!row || m->blend_frames != (rear || row == 0x23d8 ? 3 : 0) || m->motion.offset != gh_em60_fx_word(r + row) ||
      m->sequence_offset != gh_em60_fx_word(r + row + 4) || m->sequence_offset > m->b.resource_bytes - 32)
    return NULL;
  const uint8_t *seq = r + m->sequence_offset;
  const unsigned pos = gh_em60_fx_half(seq + 0x14);
  if (seq[0x1c] != 1 || gh_em60_fx_half(seq + 0x16) != 1 || pos < 32 ||
      pos > m->b.resource_bytes - m->sequence_offset - 12)
    return NULL;
  const uint8_t *fx = seq + pos;
  return !gh_em60_fx_word(fx) && !gh_em60_fx_half(fx + 4) && !fx[6] && fx[7] == 0xcd &&
                 fx[8] == (rear ? 0x15 : row == 0x2374   ? 0x12
                           : row == 0x23d8 ? 0x17
                                           : 0x18) &&
                 fx[9] == 255 && fx[10] == 7 && !fx[11]
             ? fx
             : NULL;
}
#endif
