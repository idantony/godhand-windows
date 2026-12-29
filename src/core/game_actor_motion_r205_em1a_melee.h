#ifndef GH_GAME_ACTOR_MOTION_R205_EM1A_MELEE_H
#define GH_GAME_ACTOR_MOTION_R205_EM1A_MELEE_H
#include "game_actor_motion_r205_em1a.h"
#include "game_actor_motion_r205_em1a_shield_square.h"
#include "game_enemy_actor.h"
/* R205 stamp4 has no left shield. Do not alias the two real item8 owners. */
static inline __attribute__((unused)) int gh_r205_em1a_melee_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_r205_em1a_resource(b) || b->model->enemy_entry->request.entry_number != 4)
    return 0;
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(b->model->enemy_entry);
  if (!a)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return a->stage == 13 && b->model->motion_owner == &a->motion.motion && !a->timers.held &&
         !a->timers.loose && !a->timers.room_weapon_handle && !a->timers.room_weapon_factory &&
         !a->timers.room_weapon_stage && !a->timers.room_weapon_drop_stage && !gh_r200_1a_word(p + 0x6e4) &&
         !gh_r200_1a_word(p + 0x6e8) && !gh_r200_1a_word(p + 0x708);
}
static inline __attribute__((unused)) unsigned gh_r205_em1a_melee_row(const gh_actor_motion *m)
{
 if(!m||(!gh_r205_em1a_melee_resource(&m->b) && !gh_r205_em1a_shield_square_resource(&m->b))||!m->bound||!m->complete||!m->sequence_valid||
 m->motion.bytes!=m->b.resource||m->motion.size!=m->b.resource_bytes||m->start_frame_bits||
      m->blend_frames != 10 || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  static const uint16_t rows[] = {0x1134, 0x114c, 0x1158, 0x1164};
  static const uint8_t frames[] = {44, 51, 56, 56};
  for (unsigned i = 0; i < 4; i++)
    if (m->motion.frames == frames[i] && m->motion.offset == gh_r200_1a_word(m->b.resource + rows[i]) &&
        (m->sequence_offset == gh_r200_1a_word(m->b.resource + rows[i] + 4) ||
         m->sequence_offset == gh_r200_1a_word(m->b.resource + rows[i] + 8)))
      return rows[i];
  return 0;
}
static inline __attribute__((unused)) const uint8_t *
gh_r205_em1a_melee_effect_record(const gh_actor_motion *m)
{
  if (gh_r205_em1a_melee_row(m) != 0x114c)
    return NULL;
  const uint8_t *p = m->b.model->root.bytes;
  if (gh_r200_1a_word(p + 0x2f4) != 0x11500u)
    return NULL;
  const size_t seq = m->sequence_offset, n = m->b.resource_bytes;
  if (seq > n || n - seq < 32)
    return NULL;
  const uint8_t *s = m->b.resource + seq;
  const unsigned off = gh_r200_1a_half(s + 20);
  static const uint8_t literal[12] = {0, 0, 0, 0, 0, 0, 0, 0x58, 0x66, 0xff, 7, 0};
  return !memcmp(s, "SEQ\0", 4) && s[28] == 1 && gh_r200_1a_half(s + 22) == 1 && off >= 32 &&
                 off <= n - seq && n - seq - off >= 12 && !memcmp(s + off, literal, 12)
             ? s + off
             : NULL;
}
#endif
