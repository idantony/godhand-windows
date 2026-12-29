#ifndef GH_GAME_ACTOR_MOTION_R201_WAVE_DEATH_H
#define GH_GAME_ACTOR_MOTION_R201_WAVE_DEATH_H
#include "game_actor_motion_r201_wave456.h"
#include <math.h>
#include <string.h>
/* Original25E8A0: native200/202 consume one MT low bit for338/340.
 * The EM08 physical constructor does not change that original leaf. */
static inline int gh_r201_wave_death_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_r201_wave456_resource(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned paid = gh_r202_entry_word(p + 0x17b4), saved = gh_r202_entry_word(p + 0x17ac);
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(b->model->enemy_entry);
  if (!a)
    return 0;
  return (gh_r202_entry_word(p + 0x564) == 0x200 || gh_r202_entry_word(p + 0x564) == 0x202) &&
         !(gh_r202_entry_word(p + 0x548) >> 16) && saved && saved <= paid && (paid == 3 || paid == 4) &&
         !p[0x17c3] && !p[0x2f7] && !gh_r202_entry_word(p + 0x424) && !a->timers.held && !a->timers.loose &&
         !a->timers.room_weapon_factory && !a->timers.room_weapon_handle &&
         !gh_r202_entry_word(p + 0x6ec) && !gh_r202_entry_word(p + 0x6f0) &&
         !gh_r202_entry_word(p + 0x708) && p[0x2f4] == 2 && (p[0x2f5] == 0 || p[0x2f5] == 2);
}
static inline unsigned gh_r201_wave_death_row(const gh_actor_motion *m)
{
  if (!m || !gh_r201_wave_death_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->motion.bytes != m->b.resource || m->motion.size != m->b.resource_bytes || m->start_frame_bits ||
      m->blend_frames != 5 || m->flags)
    return 0;
  for (unsigned r = 0x338; r <= 0x340; r += 8)
    if (m->motion.offset == gh_r202_entry_word(m->b.resource + r) &&
        m->sequence_offset == gh_r202_entry_word(m->b.resource + r + 4) &&
        m->motion.frames == (r == 0x338 ? 41u : 39u))
      return r;
  return 0;
}
static inline int gh_r201_wave_death_bound(const gh_actor_motion *m)
{
  return gh_r201_wave_death_row(m) &&
         gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0);
}
static inline int gh_r201_wave_death_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r201_wave_death_resource(b) || start || blend != 5 || flags || b->model->root.bytes[0x2f6] > 1)
    return 0;
  return (mot == gh_r202_entry_word(b->resource + 0x338) &&
          seq == gh_r202_entry_word(b->resource + 0x33c)) ||
         (mot == gh_r202_entry_word(b->resource + 0x340) && seq == gh_r202_entry_word(b->resource + 0x344));
}
static inline int gh_r201_wave_death_root(const gh_actor_model *model, const gh_title_player_view *actor)
{
  if (!model || !model->enemy_entry || actor != &model->enemy_entry->object.view)
    return 0;
  const gh_actor_motion *m = model->motion_owner;
  const uint8_t *p = actor->bytes;
  if (!gh_r201_wave_death_bound(m) || gh_r202_entry_word(p + 0x2f4) != 0x10002u ||
      !gh_actor_motion_matches_enemy_call(model->enemy_entry, m, 0, 1, 0) || m->sequence_stage ||
      !m->sequence_effect_gate || !(p[0x410] & 0x80) || (gh_r202_entry_word(p + 0x3ac) >> 16) != 1 ||
      gh_r202_entry_word(p + 0x3b0) != 0x258 || gh_r202_entry_word(p + 0x3b4) != UINT32_MAX ||
      gh_r202_entry_word(p + 0x3b8) != 0x100)
    return 0;
  const unsigned first = m->sequence_offset == gh_r202_entry_word(m->b.resource + 0x33c) ? 27u : 17u;
  if (m->sequence_offset > m->b.resource_bytes || m->b.resource_bytes - m->sequence_offset < 0x20)
    return 0;
  const uint8_t *seq = m->b.resource + m->sequence_offset;
  if (memcmp(seq, "SEQ\0", 4) || seq[0x1c] != 1)
    return 0;
  uint16_t off, count;
  memcpy(&off, seq + 0x14, 2);
  memcpy(&count, seq + 0x16, 2);
  if (count != 1 || off < 0x20 || off > m->b.resource_bytes - m->sequence_offset ||
      m->b.resource_bytes - m->sequence_offset - off < 12)
    return 0;
  const uint8_t record[] = {255, 255, 255, 255, (uint8_t)first, 0, (uint8_t)(first == 27 ? 0x80 : 0), 0x58,
                            2,   0,   1,   0};
  return !memcmp(seq + off, record, 12) && !memcmp(p + 0x41c, &m->sequence_time, 4) &&
         isfinite(m->sequence_time) && isfinite(m->sequence_window) && m->sequence_window > 0 &&
         m->sequence_time >= (float)first && m->sequence_time < (float)first + m->sequence_window;
}
#endif
