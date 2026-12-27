#include "game_actor_motion_r201_wave_death.h"
#include "game_actor_motion_r201_grab.h"
#include "game_actor_motion_r204_unarmed.h"
int gh_enemy_r201_wave_retirement_owner(const gh_enemy202_move *s, const gh_enemy_actor *a)
{
  if (!s || !a || s->enemy != a || s->runtime.entry != &a->entry ||
      s->runtime.motion != &a->motion.motion || s->runtime.timers != &a->timers || s->stage != 8 ||
      s->dispatch_pc != 0x25e600 || s->pending_ai_pc != 0x25f1f0 || s->death_phase != 1 ||
      s->death_fade_phase != 10 || !gh_r201_wave_death_row(&a->motion.motion))
    return 0;
  const uint8_t *p = a->entry.object.view.bytes;
  const gh_actor_motion *m = &a->motion.motion;
  return word(p + 0x2f4) == 0x30202u && (word(p + 0x16d4) & 2u) && p[0x436] &&
         (word(p + 0x16d0) & 0x30000u) == 0x30000u && p[0x617] == 1 && isfinite(number(word(p + 0x600))) &&
         number(word(p + 0x600)) <= 0 && isfinite(number(word(p + 0x24c))) &&
         number(word(p + 0x24c)) == 0 && !m->original_call.complete && !a->timers.held &&
         !a->timers.loose && !a->timers.room_weapon_factory && !a->timers.room_weapon_handle &&
         !a->timers.room_weapon_stage && !a->timers.room_weapon_drop_stage;
}

static int r201_wave_death_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      p != s->runtime.entry->object.view.bytes || !registered_motion(&s->runtime) ||
      invalid_registered_motion_witness(s) || !gh_r201_wave_death_resource(&s->runtime.motion->b))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (gh_r201_wave_death_row(m))
    return 1;
  if (p[0x2f5] || p[0x2f6] || s->death_phase > 1)
    return 0;
  const unsigned dep = word(p + 0x564);
  /* 234D30 catch interrupted by a paid lethal Square retains its complete
   * original C1 until 25E8A0 installs the authored death clip. */
  if ((dep == 0x200 || dep == 0x202) && gh_r201_wave_grab_row(m) &&
      completed_registered_motion_call(s, 0, 10, 0) && !m->step_stage && !m->sequence_stage &&
      !m->sequence_pending)
    return 1;
  if(dep==0x200&&gh_stage2_md0_attack_bound(m)&&completed_registered_motion_call(s,0,10,0)&&
     !m->step_stage&&!m->sequence_stage&&!m->sequence_pending)return 1;
  if (dep == 0x202)
    return (bound_recovery_row(s, 0x650) && completed_registered_motion_call(s, 0, 10, 0)) ||
           (bound_recovery_row(s, 0x98) && completed_registered_motion_call(s, 0, 0, 0));
  if (completed_registered_motion_call(s, 0, 10, 0)) {
    static const unsigned wait_rows[] = {0x3c4, 0x3cc, 0x3d4, 0x3dc, 0x3ec};
    for (unsigned i = 0; i < sizeof(wait_rows) / sizeof(wait_rows[0]); i++)
      if (bound_recovery_row(s, wait_rows[i]))
        return 1;
  }
  return (bound_recovery_row(s, 0x98) && completed_registered_motion_call(s, 0, 10, 0)) ||
         ((bound_recovery_row(s, 0xdc) || bound_recovery_row(s, 0xe4)) &&
          completed_registered_motion_call(s, 0, 5, 0));
}
