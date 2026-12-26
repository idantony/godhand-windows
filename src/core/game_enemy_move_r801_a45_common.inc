#include "game_actor_motion_r801_a45.h"
#include "game_actor_motion_r801_arm_recoil.h"
/* Original20A024..20A140 is the flag01000000 left-arm target prompt.
 *275978 selects EM6A part9 plus(0,.1,0), at player Y. It is not an
 *unconditional callback, a room flag or permission to skip this tail. */
static gh_actor_motion_status r801_a45_common_target_0020a024(gh_enemy202_move *s, uint8_t *p)
{
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned row = gh_r801_a45_row(m), state = word(p + 0x2f4);
  const int handoff = s->pending_ai_pc == 0x24a0b0 && row == 0x3d70 && state == 0xa500u && p[0x436] &&
                      !m->step_stage && !m->sequence_stage && !m->sequence_pending &&
                      m->sequence_time == (float)(m->motion.frames - 1);
  /* A hit on part9 replaces the A5 C1 with 3DC4. The arm
   * prompt still belongs to 20A024 while bit 24 stays set. */
  const int recoiling = s->pending_ai_pc == 0x25b6e8 &&
                        (state == 0x11b01u || state == 0x2a500u ||
                         (state == 0xa500u && p[0x436] == 1 && m->sequence_time == 17.0f &&
                          word(p + 0x430) == 0x41880000u)) &&
                        gh_actor_motion_bound_r801_arm_recoil(m) && !m->step_stage && !m->sequence_stage &&
                        !m->sequence_pending && !half(p + 0x3ac) &&
                        !memcmp(p + 0x41c, &m->sequence_time, 4);
  const int holding =
      s->pending_ai_pc == 0x24a518 &&
      ((row == 0x3d7c && (state == 0x1a500u || state == 0x2a500u)) || (row == 0x3d84 && state == 0x3a500u));
  if (!s->enemy || e != &s->enemy->entry || m != &s->enemy->motion.motion || e->object.view.bytes != p ||
      !positive_hp(p) || (!handoff && !holding && !recoiling) || !(word(p + 0x16d0) & 0x01000000u) ||
      s->targets.player != s->player || s->targets.pools != e->b.pools || s->targets.init != e->b.init ||
      !s->targets.enemy_joint || !s->player || !s->player->bytes || s->player->size < 0x108)
    return stop(s, 0x209fe4, GH_ACTOR_MOTION_UNSUPPORTED);
  float player[3], target[3];
  uint32_t pc = 0;
  if (!position(s->player, player))
    return stop(s, 0x2a9458, GH_ACTOR_MOTION_BOUNDS);
  if (gh_enemy_target_position_bound(&s->targets, &e->object.view, target))
    return stop(s, 0x275978, GH_ACTOR_MOTION_UNSUPPORTED);
  fenv_t env;
  if (!set_round(&env, FE_TONEAREST))
    return stop(s, 0x1f7e28, GH_ACTOR_MOTION_CALLEE);
  const float x = sub(player[0], target[0]), y = sub(player[1], target[1]), zz = sub(player[2], target[2]);
  const float square = add(add(mul(x, x), mul(y, y)), mul(zz, zz));
  if (fesetenv(&env) || !isfinite(square))
    return stop(s, 0x1f7e28, GH_ACTOR_MOTION_BOUNDS);
  if (!(square < 64.0f))
    return GH_ACTOR_MOTION_OK;
  /* The second pair of original virtual calls is retained, including
  *275978's real1680 scratch write and the canonical player's yaw. */
  if (!position(s->player, player) || gh_enemy_target_position_bound(&s->targets, &e->object.view, target))
    return stop(s, 0x275978, GH_ACTOR_MOTION_UNSUPPORTED);
  int inside = 0;
  if (gh_player_target_inside_arc_002da2d0(s->elf, s->elf_bytes, player, target,
                                           number(word(s->player->bytes + 0x104)), number(0x3fa78d36u),
                                           &inside, &pc))
    return stop(s, pc ? pc : 0x2da2d0, GH_ACTOR_MOTION_UNSUPPORTED);
  if (!inside)
    return GH_ACTOR_MOTION_OK;
  if (!s->grab_buttons || s->targets.actions != s->grab_buttons)
    return stop(s, 0x1f7858, GH_ACTOR_MOTION_UNSUPPORTED);
  /*1F7858's original a1=3,a2=1B,a3=12,t0/t1/t2=0. The18 goes
  *to+20 (unknown20), NOT to the callback pointer+10. */
  const gh_action_set_request request = {
      .priority = 3, .life = 0x1b, .unknown20 = 0x12, .callback_id = 0, .argument = NULL, .kind = 0};
  int emitted;
  unsigned index;
  if (gh_action_button_set_001f7858(s->grab_buttons, &request, &emitted, &index, &pc))
    return stop(s, pc ? pc : 0x1f7858, GH_ACTOR_MOTION_UNSUPPORTED);
  return GH_ACTOR_MOTION_OK;
}
