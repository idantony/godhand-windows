#include "game_actor_motion_r801_a8.h"
/* 24ABC0 is a committed own animation, not an idle or a timer-only pose.
 * Keep each native callee resumable and retain the issued clip after A1/6C
 * is selected, because this frame still runs root delta and both hit flags. */
static gh_actor_motion_status advance_r801_a8_0024abc0(gh_enemy202_move *s, uint8_t *p)
{
  enum {
    BIND = 200,
    CHILDREN,
    SETUP,
    STEP,
    END,
    CHOOSE,
    ROTATE,
    TRANSLATE,
    TIMER,
    OFFER,
    LEFT,
    RIGHT,
    DONE
  };
  gh_enemy_entry *e = s->runtime.entry;
  gh_actor_motion *m = s->runtime.motion;
  uint32_t pc = 0;
  if (!r801_a29_owner(s, p))
    return stop(s, 0x24abc0, GH_ACTOR_MOTION_UNSUPPORTED);
  put(p + 0x16d0, word(p + 0x16d0) | 0x30400u);
  if (!s->substate67_stage) {
    if ((word(p + 0x2f4) & 0xff00ffffu) != 0xa800u || p[0x2f6] > 1 || p[0x2f7])
      return stop(s, 0x24abc0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = p[0x2f6] ? STEP : BIND;
  }
  if (s->substate67_stage == BIND) {
    p[0x1864] = 0;
    gh_actor_motion_status x = r801_a29_bind(s, 0x3d9c);
    if (x)
      return x;
    s->substate67_stage = CHILDREN;
  }
  if (s->substate67_stage == CHILDREN) {
    if (word(p + 0x748))
      return stop(s, 0x281350, GH_ACTOR_MOTION_UNSUPPORTED);
    if (word(p + 0x74c) || word(p + 0x750))
      return stop(s, 0x283258, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = SETUP;
  }
  if (s->substate67_stage == SETUP) {
    const unsigned rank = heat_category(s);
    if (!rank || rank > 5)
      return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
    /* 43D810: rank1=0,rank2=5,ranks3/4=10,rank5=15. */
    put(p + 0x600, bits(rank == 5 ? 15.f : rank >= 3 ? 10.f : rank == 2 ? 5.f : 0.f));
    ++p[0x2f6];
    s->substate67_stage = STEP;
  }
  if (s->substate67_stage == STEP) {
    if (!gh_r801_a8_row(m))
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    put(p + 0x16d0, word(p + 0x16d0) | 0x800000u);
    int ended = 0;
    gh_actor_motion_status x = gh_actor_motion_step_00157c18(m, *s->enemy->b.canonical_rate,
                                                             GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
    if (x)
      return stop(s, pc ? pc : 0x157c18, x);
    s->substate67_stage = ended ? END : ROTATE;
  }
  if (s->substate67_stage == END) {
    const unsigned rank = heat_category(s);
    if (!rank || rank > 5)
      return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
    if (rank < 3)
      s->substate67_stage = CHOOSE;
    else {
      enemy_decision(p, 0, 0xa1, 0);
      s->substate67_stage = ROTATE;
    }
  }
  if (s->substate67_stage == CHOOSE) {
    if (!s->r801_a6_choice_drawn) {
      uint32_t draw;
      if (gh_game_mt_next_0030f348(&e->b.init->random, &draw))
        return stop(s, 0x31cfe0, GH_ACTOR_MOTION_CALLEE);
      s->r801_a6_choice_bit = (uint8_t)(draw & 1u);
      s->r801_a6_choice_drawn = 1;
    }
    const float distance = number(word(p + 0x618));
    if (!isfinite(distance))
      return stop(s, 0x24ad54, GH_ACTOR_MOTION_UNSUPPORTED);
    if (s->r801_a6_choice_bit && distance > 64) {
      enemy_decision(p, 0, 0x6c, 0);
      s->substate67_stage = LEFT;
    } else {
      enemy_decision(p, 0, 0xa1, 0);
      s->substate67_stage = ROTATE;
    }
  }
  if (s->substate67_stage == ROTATE) {
    gh_actor_motion_status x = r801_a29_root(s, p, 0);
    if (x)
      return x;
    s->substate67_stage = TRANSLATE;
  }
  if (s->substate67_stage == TRANSLATE) {
    gh_actor_motion_status x = r801_a29_root(s, p, 1);
    if (x)
      return x;
    s->substate67_stage = TIMER;
  }
  if (s->substate67_stage == TIMER) {
    if (!(half(p + 0x3ac) & 0x10u))
      s->substate67_stage = LEFT;
    else {
      const float timer = number(word(p + 0x600)), rate = number(word(p + 0x5a8));
      if (!isfinite(timer) || !isfinite(rate))
        return stop(s, 0x24adcc, GH_ACTOR_MOTION_UNSUPPORTED);
      if (timer > 0) {
        fenv_t env;
        if (!set_round(&env, FE_TOWARDZERO))
          return stop(s, 0x24adec, GH_ACTOR_MOTION_CALLEE);
        const float next = sub(timer, rate);
        if (fesetenv(&env) || !isfinite(next))
          return stop(s, 0x24adec, GH_ACTOR_MOTION_CALLEE);
        put(p + 0x600, bits(next));
        s->substate67_stage = LEFT;
      } else
        s->substate67_stage = OFFER;
    }
  }
  if (s->substate67_stage == OFFER) {
    /* Original2DC4B8 checks the actual player and manager before enqueueing.
   * No distance shortcut or automatic prompt activation. */
    const gh_title_player_view *player = s->player;
    if (!player || !player->bytes || player->size < 0x15f8)
      return stop(s, 0x2db6b0, GH_ACTOR_MOTION_UNSUPPORTED);
    if (positive_hp(player->bytes) && !(word(player->bytes + 0x15f4) & 0x400000u) &&
        (int32_t)word(e->b.init->enemies + 0x514) <= 0 && !e->b.init->enemies[0x53c]) {
      if (!s->grab_buttons)
        return stop(s, 0x1f7858, GH_ACTOR_MOTION_UNSUPPORTED);
      const gh_action_set_request offer = {
          .priority = 11, .life = 12, .callback_id = 0x2dc548, .argument = p};
      int emitted;
      unsigned index;
      if (gh_action_button_set_001f7858(s->grab_buttons, &offer, &emitted, &index, &pc))
        return stop(s, pc ? pc : 0x1f7858, GH_ACTOR_MOTION_UNSUPPORTED);
    }
    s->substate67_stage = LEFT;
  }
  /* These are separate original26DB00(selector1,side) calls, not A6's
  * selector5 type39 area projectile. Unknown consumers remain frontiers. */
  if (s->substate67_stage == LEFT) {
    if (half(p + 0x3ac) & 1u)
      return stop(s, 0x26db00, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = RIGHT;
  }
  if (s->substate67_stage == RIGHT) {
    if (half(p + 0x3ac) & 2u)
      return stop(s, 0x26db00, GH_ACTOR_MOTION_UNSUPPORTED);
    s->substate67_stage = DONE;
  }
  if (s->substate67_stage == DONE)
    s->substate67_stage = 5;
  return advance_state0_tail(s, p);
}
