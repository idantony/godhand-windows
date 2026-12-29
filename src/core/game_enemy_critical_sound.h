#ifndef GH_GAME_ENEMY_CRITICAL_SOUND_H
#define GH_GAME_ENEMY_CRITICAL_SOUND_H
#include "game_enemy_move.h"
#include "game_enemy_md2_take.h"

/* 271D5C and 271DF4 publish one synchronous sound request while the
 * contact is still owned by Move. Both the producer and the consumer
 * must agree on the same paid reaction, even if the clip changes later. */
static inline int gh_enemy_critical_sound_owner(const gh_enemy202_move *s, const gh_enemy_entry *entry,
                                                const gh_actor_motion *motion,
                                                const gh_motion_sound_request *request)
{
  if (!s || !entry || !motion || !request || !s->enemy || !s->player || &s->enemy->entry != entry ||
      s->runtime.entry != entry || s->runtime.motion != motion ||
      s->runtime.hitareas != &s->enemy->hitareas || s->stage != 2 || !s->damage.reacted || request->bank ||
      request->actor != &entry->object.view || request->model != motion->b.model ||
      !((request->program == 1 && s->damage.phase == 17) ||
        (request->program == 0x121 && s->damage.phase == 62)))
    return 0;
  if (s->damage.effect == 0x19)
    return gh_enemy_md0_combo19_recoil(s->enemy, s->player) ||
           (motion == &s->enemy->motion.motion &&
            gh_enemy_unarmed_skill_entry(s->enemy, s->player, s->damage.effect, 0x301));
  return !s->damage.effect && (gh_enemy_r102_md4_square_critical(s->enemy, s->player) ||
                               gh_enemy_r103_md2_forward45_square_critical(s->enemy, s->player));
}
#endif
