#include "game_actor_motion_r602_em64_attack.h"
#include "game_enemy_r602_hold.h"
/* Real authored BC queue; no phase-only proof and no fabricated particle. */
static const uint8_t *r602_em64_attack_fx_record(const gh_actor_model *model,
                                                 const gh_title_player_view *actor)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (m && e && actor == &e->object.view && m->b.model == model) {
    const uint8_t *held=gh_r602_em64_hold_effect_record(m);
    if(held&&held[7]==0xbc&&held[8]==0x1b&&held[9]==255&&held[10]==7&&!w(held))
      return held;
    const uint8_t *reverse = gh_r602_em64_reverse_effect_record(m);
    if (reverse)
      return reverse;
  }
  const unsigned row = m ? gh_r602_em64_attack_row(m) : 0;
  if (!row || !e || actor != &e->object.view || m->b.model != model || !m->sequence_effect_gate)
    return NULL;
  const uint8_t *p = actor->bytes, *r = m->b.resource;
  const size_t at = m->sequence_offset, n = m->b.resource_bytes;
  if (!(p[0x410] & 0x80u) || h(p + 0x3ae) != 1 || at > n || n - at < 32)
    return NULL;
  const uint8_t *seq = r + at;
  const unsigned hot = at == w(r + row + 8), count = row == 0x328c ? 1 : 2,
                 index = (row == 0x328c ? 8u : 10u) + hot;
  const unsigned off = h(seq + 0x14);
  if (memcmp(seq, "SEQ\0", 4) || seq[0x1c] != 1 || h(seq + 0x16) != count || off < 32 || off > n - at ||
      12u * count > n - at - off)
    return NULL;
  const uint8_t *first = seq + off, *last = first + 12;
  static const uint8_t first_template[12] = {0, 0, 0, 0, 0, 0, 0, 0xbc, 0, 255, 7, 0};
  uint8_t expected[12];
  memcpy(expected, first_template, 12);
  expected[8] = (uint8_t)index;
  if (memcmp(first, expected, 12))
    return NULL;
  if (count == 2) {
    static const uint8_t tail[12] = {255, 255, 255, 255, 23, 0, 0, 0xbc, 0x21, 255, 5, 0};
    if (memcmp(last, tail, 12))
      return NULL;
  }
  for (unsigned i = 0; i < count; i++) {
    const uint8_t *fx = first + 12 * i;
    if (w(p + 0x3b0) == (0xbcu | ((unsigned)fx[8] << 8)) && w(p + 0x3b4) == w(fx) &&
        w(p + 0x3b8) == ((unsigned)fx[9] | ((unsigned)fx[10] << 8)))
      return fx;
  }
  return NULL;
}
