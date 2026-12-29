#ifndef GH_R607_3B7_H
#define GH_R607_3B7_H
#include "game_actor_motion_r607_lighter.h"
#include "game_enemy_actor.h"
#include "registered_em27_room363.h"
/*REL4A0's real EM42/stampFF, ownMD0, and26AB20 registered Zippo.
 *This is neither an ordinary EMS enemy nor R204's EM05 owner.*/
static inline int gh_r607_3b7_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_r607_lighter_resource(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const gh_enemy_actor *a = gh_enemy_actor_from_entry(e);
  if (!a)
    return 0;
  if (a->stage != 13 || b->model->motion_owner != &a->motion.motion || a->timers.loose ||
      a->timers.room_weapon_factory || a->timers.room_weapon_stage || a->timers.room_weapon_handle ||
      a->timers.room_weapon_drop_stage || gh_r607_light_word(b->model->root.bytes + 0x6ec) ||
      gh_r607_light_word(b->model->root.bytes + 0x6f0) ||
      !gh_enemy_entry_model_requests_weapon(b->model, 0x3b7))
    return 0;
  const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(&a->timers);
  gh_object_view resource;
  return gh_registered_equipment_owner(e, held, 0x3b7) &&
         gh_registered_equipment_resource(held->weapon, &resource);
}
static inline unsigned gh_r607_3b7_pair(const gh_actor_motion_bindings *b, size_t mot, size_t seq)
{
  if (!gh_r607_3b7_resource(b))
    return 0;
  static const uint16_t rows[] = {0x45c, 0x474, 0x4a4, 0x4c0, 0x4cc, 0x4e0, 0x4f4, 0x3e4, 0x464, 0x46c};
  for (unsigned i = 0; i < sizeof(rows)/sizeof(*rows); i++)
    if (mot == gh_r607_light_word(b->resource + rows[i]) &&
        (seq == gh_r607_light_word(b->resource + rows[i] + 4) ||
         (rows[i] == 0x4c0 && seq == gh_r607_light_word(b->resource + rows[i] + 8))))
      return rows[i];
  return 0;
}
static inline unsigned gh_r607_3b7_row(const gh_actor_motion *m)
{
  if (!m || !m->bound || !m->complete || !m->sequence_valid || m->flags || !gh_r607_3b7_resource(&m->b) ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 0, 1, 0))
    return 0;
  unsigned row = gh_r607_3b7_pair(&m->b, m->motion.offset, m->sequence_offset);
  unsigned frames = row == 0x464 ? 103 : row == 0x46c ? 107 : row == 0x3e4 ? 91 : row == 0x45c   ? 80
                    : row == 0x474 ? 106
                    : row == 0x4a4 ? 61
                    : row == 0x4c0 ? 13
                    : row == 0x4cc ? 38
                    : row == 0x4e0 ? 65
                    : row == 0x4f4 ? 37
                                   : 0;
  unsigned blend = row == 0x464 || row == 0x46c || row == 0x3e4 || row == 0x45c || row == 0x4f4   ? 10
                   : row == 0x4c0                 ? 5
                   : row == 0x4cc || row == 0x4e0 ? 2
                                                  : 3;
  return frames && m->motion.frames == frames && m->blend_frames == blend ? row : 0;
}
static inline int gh_r607_3b7_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                         uint32_t start, unsigned blend, uint16_t flags)
{
  if (start || flags || !gh_r607_3b7_resource(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r607_light_word(p + 0x2f4) & 65535u, phase = p[0x2f6];
  if(p[0x2f7]&&!((state==0x700&&p[0x2f7]<=1)||(state==0x900&&p[0x2f7]<=2)))return 0;
  const unsigned row = gh_r607_3b7_pair(b, mot, seq);
  return (state == 0x900 && phase <= 1 && blend == 10 &&
          (p[0x2f7] == 2 ? (row == 0x464 || row == 0x46c) : row == (p[0x2f7] ? 0x46cu : 0x464u))) ||
         ((state == 0x6b00 || state == 0x6c00) && phase <= 1 && blend == 10 && row == 0x3e4) ||
         (state == 0x4700 && phase <= 1 && blend == 3 && (row == 0x474 || row == 0x4a4)) ||
         (state == 0x1600 && phase >= 2 && phase <= 7 &&
          row == (phase <= 3   ? 0x4c0
                  : phase <= 5 ? 0x4cc
                               : 0x4e0) &&
          blend == (phase <= 3 ? 5u : 2u)) ||
         (state == 0x700 && phase <= 1 && blend == 10 && row == 0x45c) ||
         (state == 0x600 && phase <= 1 && blend == 10 && row == 0x4f4);
}
#endif
