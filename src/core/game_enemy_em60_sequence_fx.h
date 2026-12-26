#ifndef GH_GAME_ENEMY_EM60_SEQUENCE_FX_H
#define GH_GAME_ENEMY_EM60_SEQUENCE_FX_H
#include "game_actor_motion_em08_em60_melee.h"
#include "game_actor_motion_em60_heavy22.h"
#include <string.h>
#include "game_enemy_late_boss.h"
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
  if (!b || b->dependency != 0x276 || !m || actor != &e->object.view || model->work->room != 0x700 ||
      m->b.model != model || !gh_enemy_entry_model_has_registered_resource(model) ||
      m->b.resource_bytes != 5777856u ||
      actor->size < 0x1978 || gh_em60_fx_word(actor->bytes + 0x564) != 0x276 ||
      e->initialize.model.occurrence)
    return NULL;
  const unsigned state = gh_em60_fx_word(actor->bytes + 0x2f4);
  /* 21508C starts the rear step at frame zero. Its single CD:15
   * entry attaches ten emitters through the same 2270 bank. */
  const int rear = state == 0x01010a00u;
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
