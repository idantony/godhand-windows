#include "../core/game_enemy_grab.h"

/* A held actor can request an escape long after the original catch.
 * Keep the lender and cancellation checks separate from a fresh reach. */
static int player_grab_escape_source(gh_game_services *s, const gh_enemy_actor *enemy, int em27,
                                     int *begin_escape)
{
  const uint8_t *p = s->title_player.view.bytes, *attacker = enemy->entry.object.view.bytes;
  const unsigned dependency = u32(attacker + 0x564);
  const int balcony = gh_enemy_entry_model_is_r103_balcony(&enemy->entry.initialize.model.model);
  const int em27_escape =
      (em27 || balcony) &&
      (s->b.work->room == 0x101 ||
       (enemy->entry.handle == s->player_grab_attacker && enemy->entry.b.work == s->b.work &&
        (balcony || gh_enemy_entry_model_is_r105_em27(&enemy->entry.initialize.model.model))));
  const int r102_em00 = r102_em00_grab_attacker(s, enemy);
  const int east_em00 = r102_east_grab_attacker(s, enemy);
  const int west_em00 = r102_area11_short_grab_attacker(s, enemy);
  const int canonical_short =
      enemy->entry.b.init == s->b.init && enemy->entry.b.work == s->b.work &&
      gh_enemy_ems_default_short_grab_model(s->enemies, &enemy->entry.object.view) ==
          &enemy->entry.initialize.model.model;
  const uint8_t *short_actor = canonical_short ? enemy->entry.object.view.bytes : NULL;
  const int owned_escape = canonical_short && s->player_grab_attacker == enemy->entry.handle &&
                           u32(short_actor + 0x2f4) == 0x01001d01u &&
                           (int16_t)(u32(short_actor + 0x568) & 0xffffu) < 1 &&
                           (u32(short_actor + 0x3ac) & 0x10u);
  const int west_stamp31 = r100_west_em00_grab_attacker(s, enemy);

  if (enemy && enemy->entry.request.object_kind == 0x202 && enemy->entry.request.dependency_kind == 0x200 &&
      enemy->entry.object.view.bytes && enemy->entry.object.view.size >= 0x568 &&
      u32(enemy->entry.object.view.bytes + 0x564) == 0x200 &&
      (enemy->entry.handle || enemy->entry.initialize.model.model.enemy_entry) && !canonical_short &&
      !r102_em00 && !east_em00 && !west_em00 && !west_stamp31) {
    return 0;
  }
 const int arena=r103_grab_attacker(s,enemy,0x200);

 *begin_escape = owned_escape || em27_escape;
 if (s->b.work->room == 0x100 && enemy->entry.request.entry_number == 31 && !west_stamp31)
   return 0;
 return (owned_escape ||
         (!canonical_short &&
          ((dependency == 0x200 &&
            (arena || attacker[0x640] == 20 ||
             (west_stamp31 && u32(attacker + 0x2f4) == 0x01001d01u &&
              (int16_t)(u32(attacker + 0x568) & 0xffffu) < 1 && (u32(attacker + 0x3ac) & 0x10u)) ||
             ((r102_em00 || east_em00 || west_em00) && attacker[0x2f7] == 1))) ||
           (em27_escape && attacker[0x2f7] == 1)))) &&
        attacker[0x2f4] == 1 && attacker[0x2f5] == 0x1d &&
        ((p[0x2f4] == 1 && p[0x2f5] == 0xa) ||
         (s->soft_player_abort.active && p[0x2f4] == 0 && p[0x2f5] == 0x39));
}

/* 129718 receives the result of a live call. It never dispatches a
 * fresh grab by placement. Extra equipment and paired lenders retain
 * their own attachment and model checks. */
static int player_grab_offer(gh_game_services *s, const gh_enemy_actor *enemy, unsigned argument)
{
  gh_enemy_ems_live live = {0};
  if (!gh_enemy_grab_active_offer(enemy, argument) ||
      gh_enemy_ems_live_at(s->enemies, enemy->entry.handle, &live) || live.devil ||
      live.enemy202 != enemy || live.actor != &enemy->entry.object ||
      live.model != &enemy->entry.initialize.model.model || live.move202 != enemy->entry.reaction_move ||
      live.move202->player != &s->title_player.view || live.move202->player_grab_context != s)
    return 0;
  const unsigned dep = u32(enemy->entry.object.view.bytes + 0x564);
  if (argument == 15)
    return gh_r203_shield_catch(enemy);
  if (dep == 0x21a)
    return r200_em1a_pair_catch(s, enemy, argument);
  if (dep == 0x225 || dep == 0x24d)
    return r702_far_grab_lender(s, enemy, argument);
  if (dep == 0x279)
    return r804_grab_lender(s, enemy, argument);
  if (argument == 4 && dep != 0x271)
    return r701_em26_pair_catch(s, enemy, argument);
  return 1;
}

static gh_actor_motion_status player_grab_00129718(void *context, const gh_enemy_actor *enemy,
                                                   unsigned argument, uint32_t *frontier)
{
  gh_game_services *s = context;
  if (!s || !frontier)
    return GH_ACTOR_MOTION_ARGUMENT;
  *frontier = 0x129718;
  uint8_t *p = s->title_player.view.bytes;
  if (!p || s->title_player.view.size < 0x1660 || !s->b.init || !s->b.work || !enemy ||
      enemy->entry.b.work != s->b.work || enemy->entry.b.init != s->b.init || !enemy->entry.published ||
      !enemy->entry.handle || !enemy->entry.object.view.bytes || enemy->entry.object.view.size < 0x642)
    return GH_ACTOR_MOTION_UNSUPPORTED;
  const uint8_t *attacker = enemy->entry.object.view.bytes;
  if (attacker[0x641])
    return GH_ACTOR_MOTION_UNSUPPORTED;
  const int em27 = original_em27_grab_attacker(s, enemy);
#ifdef GH_NATIVE_STARTUP_QA
  qa_r100_normal_grab_owner(s, enemy, argument,
                            argument == 3 ? registered_default_long_grab_attacker(s, enemy)
                                          : r100_west_em00_grab_attacker(s, enemy));
#endif
  const unsigned state = gh_player_grab_state_00129718(s->b.boot_elf, s->b.boot_elf_bytes, argument);
  int begin_escape = 0;
  if (!state)
    return GH_ACTOR_MOTION_UNSUPPORTED;
  /* Independent callers enter from throw, charge and held release. */
  const int valid = argument == 9      ? r700_em0f64_catch(s, enemy, argument)
                    : argument == 10   ? r203_charge_grab(s, enemy)
                    : argument == 0x1d ? player_grab_escape_source(s, enemy, em27, &begin_escape)
                                       : player_grab_offer(s, enemy, argument);
  if (!valid)
    return GH_ACTOR_MOTION_UNSUPPORTED;
  *frontier = 0;
  if (em27 && s->b.voices) {
    const gh_voice_status voice = gh_se_voice_bind_external_adx(
        s->b.voices, s->b.assets->dvd->disc, s->b.sound_control, s->b.boot_elf, s->b.boot_elf_bytes);
    if (voice) {
      *frontier = gh_se_voice_frontier(s->b.voices);
      if (!*frontier)
        *frontier = 0x2ca34c;
      return voice == GH_VOICE_UNSUPPORTED ? GH_ACTOR_MOTION_UNSUPPORTED : GH_ACTOR_MOTION_CALLEE;
    }
  }
  if (begin_escape && !gh_enemy_ems_begin_em27_escape(s->enemies, enemy->entry.handle,
                                                      &enemy->entry.object.view, &s->title_player.view)) {
    *frontier = 0x129718;
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  const gh_actor_motion_status committed =
      gh_player_grab_commit_00129718(p, s->b.init->enemies, state, room_soft_player_abort, s, frontier);
  if (committed)
    return committed;
  s->player_grab_attacker = enemy->entry.handle;
  s->player_grab_escape_stamp = state == 0x3900u ? attacker[0x640] : 0xff;
  return GH_ACTOR_MOTION_OK;
}

gh_action_step_status gh_game_services_enemy_prompt(gh_game_services *s, uint32_t callback, void *argument,
                                                    uint32_t *pc)
{
  if (!s || !pc || !argument || !s->enemies)
    return GH_ACTION_STEP_ARGUMENT;
  *pc = callback;
  gh_action_button_frame *f = &s->step.action_frame;
  if (!f->bindings || f->bindings->buttons != &s->action_buttons ||
      f->bindings->current_player != &s->title_player.view || f->bindings->work != s->b.work ||
      f->bindings->init != s->b.init || f->callback_entry != callback || f->callback_argument != argument)
    return GH_ACTION_STEP_ARGUMENT;
  gh_enemy_ems_live live = {0};
  if (!f->actor_ref.handle || gh_enemy_ems_live_at(s->enemies, f->actor_ref.handle, &live))
    return GH_ACTION_STEP_UNSUPPORTED;
  gh_enemy_entry *e = live.enemy202 ? &live.enemy202->entry : live.devil_entry;
  if (!e || live.actor != &e->object || live.model != &e->initialize.model.model ||
      e->b.boot_elf != s->b.boot_elf || e->b.boot_elf_bytes != s->b.boot_elf_bytes)
    return GH_ACTION_STEP_UNSUPPORTED;
  uint32_t captor = 0;
  const gh_action_step_status status = gh_enemy_prompt_press(f, e, room_soft_player_abort, s, &captor, pc);
  if (!status && captor) {
    s->player_grab_attacker = captor;
    s->player_grab_escape_stamp = 0xff;
  }
  return status;
}
