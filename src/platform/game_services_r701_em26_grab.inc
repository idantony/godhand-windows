#include "../core/game_actor_motion_r701_em26.h"
/*439FE0[226-202] ->2359EC passes4;41CE10[4] ->129788
 *writes genuine PL00 class1/0C. Retain its registered EMS handle. */
static int r701_em26_pair_owner(gh_game_services *s, const gh_enemy_actor *enemy)
{
  if (s && enemy && s->enemies && enemy->stage == 13 && enemy->entry.b.init == s->b.init &&
      gh_r301_em71_pair_source(&enemy->entry, s->b.work)) {
    gh_enemy_ems_live live = {0};
    return !gh_enemy_ems_live_at(s->enemies, enemy->entry.handle, &live) && live.enemy202 == enemy &&
           live.model == &enemy->entry.initialize.model.model && live.actor == &enemy->entry.object &&
           live.move202 && live.move202->runtime.entry == &enemy->entry &&
           live.move202->runtime.motion == &enemy->motion.motion;
  }
  if (!s || !enemy || !s->enemies || !s->b.work ||
      (s->b.work->room != 0x101 && s->b.work->room != 0x701 && s->b.work->room != 0x605 && s->b.work->room != 0x700) ||
      enemy->stage != 13 || enemy->entry.b.work != s->b.work || enemy->entry.b.init != s->b.init ||
      !enemy->entry.published ||
      !(gh_r701_em26_resource(&enemy->motion.motion.b) ||
        gh_r700_wave_walk_binding(&enemy->motion.motion.b) ||
        gh_r101_em0f_pair_resource(&enemy->motion.motion.b) ||
        gh_r605_em11_binding(&enemy->motion.motion.b)) ||
      enemy->motion.motion.b.model != &enemy->entry.initialize.model.model ||
      enemy->entry.initialize.model.model.motion_owner != &enemy->motion.motion)
    return 0;
  gh_enemy_ems_live live = {0};
  return !gh_enemy_ems_live_at(s->enemies, enemy->entry.handle, &live) && live.enemy202 == enemy &&
         live.model == &enemy->entry.initialize.model.model;
}
static int r701_em26_pair_catch(gh_game_services *s, const gh_enemy_actor *enemy, unsigned argument)
{
  if (argument != 4 || !r701_em26_pair_owner(s, enemy))
    return 0;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *a = enemy->entry.object.view.bytes, *r = enemy->entry.resource.bytes;
  return u32(a + 0x2f4) == 0x4f00u && (int16_t)(u32(a + 0x54a) & 65535u) > 0 && !a[0x17c3] &&
         !enemy->timers.held && !enemy->timers.loose && !enemy->timers.room_weapon_handle &&
         gh_actor_motion_matches_enemy_call(&enemy->entry, m, 2, 1, 0) && m->blend_frames == 10 &&
         !m->flags && m->motion.offset == u32(r + 0xfec) && m->sequence_offset == u32(r + 0xff0);
}
static int r701_em26_player_pair(gh_game_services *s, const gh_title_player_view *attacker)
{
  gh_enemy_ems_live live = {0};
  return s && attacker && s->player_grab_attacker &&
         !gh_enemy_ems_live_at(s->enemies, s->player_grab_attacker, &live) && live.enemy202 &&
         &live.enemy202->entry.object.view == attacker &&
         (r701_em26_pair_owner(s, live.enemy202) ||
          (live.model == &live.enemy202->entry.initialize.model.model &&
           gh_r301_em71_escape_tail_lender(&live.enemy202->entry, s->b.work)));
}
