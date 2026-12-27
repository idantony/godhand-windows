/* Original bounded R007 UI helpers and real card view. */
static gh_actor_motion_status om_break_sound(void *, const gh_motion_sound_request *, uint32_t *,
                                             uint32_t *);
static int room_r007_show(gh_r007_native_state *r, unsigned index, unsigned show)
{
  if (index > 45 || show > 1)
    return 0;
  if (index == 45) {
    for (unsigned i = 1; i < 45; i++)
      gh_custom_id_display_002d6490(&r->custom[i], show);
  } else if (index)
    gh_custom_id_display_002d6490(&r->custom[index], show);
  return 1;
}
static void room_r007_default_display(gh_r007_native_state *r)
{
  static const unsigned visible[] = {1, 2, 3, 4, 10, 12, 15, 34, 25};
  room_r007_show(r, 45, 0);
  for (unsigned i = 0; i < sizeof visible / sizeof *visible; i++)
    room_r007_show(r, visible[i], 1);
}
static void room_r007_group(gh_r007_native_state *r, unsigned state, unsigned mode)
{
  static const unsigned indices[3][3] = {{11, 12, 35}, {9, 10, 36}, {13, 14, 15}};
  if (state >= 1 && state <= 3) {
    const unsigned *p = indices[state - 1];
    room_r007_show(r, p[0], mode == 0);
    room_r007_show(r, p[1], mode != 2);
    room_r007_show(r, p[2], 1);
  } else if (state == 4) {
    room_r007_show(r, 33, mode);
    room_r007_show(r, 34, 1);
  } else if (state == 6) {
    room_r007_show(r, 7, mode);
    room_r007_show(r, 8, 1);
  } else if (state == 7) {
    room_r007_show(r, 5, mode);
    room_r007_show(r, 6, 1);
  } else if (state == 8) {
    room_r007_show(r, 16, mode == 0);
    room_r007_show(r, 17, mode != 2);
    room_r007_show(r, 18, 1);
  }
}
static int room_r007_pulse(gh_r007_native_state *r, unsigned state, int on)
{
  unsigned index = state == 1   ? 11
                   : state == 2 ? 9
                   : state == 3 ? 13
                   : state == 4 ? 33
                   : state == 6 ? 7
                   : state == 7 ? 5
                                : 16;
  if (!on) {
    gh_custom_id_color_reset_002d6948(&r->custom[index]);
    return 1;
  }
  return gh_custom_id_color_loop_002d6910(&r->custom[index], 0x50606060, 0x80a0a0a0, 3);
}
static int room_r007_panel(gh_r007_native_state *r, unsigned which, unsigned mode)
{
  const unsigned index = which == 0   ? 11
                         : which == 1 ? 9
                         : which == 2 ? 13
                         : which == 3 ? 33
                         : which == 4 ? 7
                         : which == 5 ? 5
                                      : 16;
  int ok = 1;
  if (which == 3 || which == 6) {
    if (mode == 0)
      ok = gh_custom_id_offset_y_002d66f8(&r->custom[index], 70);
    else if (mode == 1)
      ok = gh_custom_id_offset_y_002d66f8(&r->custom[index], 0);
    else if (mode == 2 || mode == 4)
      ok = gh_custom_id_lerp_y_002d67f0(&r->custom[index], 70, 0, 10);
    else if (mode == 3)
      ok = gh_custom_id_lerp_y_002d67f0(&r->custom[index], 0, 70, 10);
  } else {
    if (mode == 0)
      ok = gh_custom_id_offset_x_002d66d0(&r->custom[index], -320);
    else if (mode == 1)
      ok = gh_custom_id_offset_x_002d66d0(&r->custom[index], 0);
    else if (mode == 2)
      ok = gh_custom_id_lerp_x_002d6768(&r->custom[index], -320, 0, 10);
    else if (mode == 3)
      ok = gh_custom_id_lerp_x_002d6768(&r->custom[index], 0, -320, 10);
  }
  if (!ok)
    return 0;
  if (which <= 1) {
    if (mode != 3) {
      room_r007_show(r, which ? 9 : 11, 0);
      room_r007_show(r, which ? 10 : 12, mode != 0);
      room_r007_show(r, which ? 36 : 35, 0);
    }
  } else if (which == 2) {
    room_r007_show(r, 13, 0);
    room_r007_show(r, 14, mode == 1 || mode == 3);
    room_r007_show(r, 15, mode >= 2);
  } else if (which == 3) {
    if (mode != 3) {
      room_r007_show(r, 33, 0);
      room_r007_show(r, 34, mode != 0);
    }
  } else if (which <= 5) {
    room_r007_show(r, which == 4 ? 7 : 5, 0);
    room_r007_show(r, which == 4 ? 8 : 6, mode != 0);
  } else if (mode == 0 || mode == 2 || mode == 4) {
    room_r007_show(r, 16, 0);
    room_r007_show(r, 17, mode == 2);
    room_r007_show(r, 18, mode == 2 || mode == 4);
  }
  return 1;
}
static int room_r007_origin(gh_game_services *s, unsigned cue, uint32_t *pc)
{
  *pc = 0;
  if (!s->b.voices) {
    *pc = 0x2cb8a0;
    return 1;
  }
  uint32_t handle = 0;
  if (gh_se_voice_request_origin(s->b.voices, 0, (int16_t)cue, -1, -1, 0, 0, &handle)) {
    *pc = gh_se_voice_frontier(s->b.voices);
    if (!*pc)
      *pc = 0x2cb8a0;
    return 1;
  }
  return 0;
}
static float room_r007_float(uint32_t bits)
{
  float f;
  memcpy(&f, &bits, 4);
  return f;
}
static int room_r007_view(void *context, const gh_blackjack_view_call *q, int *face_up)
{
  gh_game_services *s = context;
  gh_r007_native_state *r = &s->r007;
  if (!q || !face_up || r->count != 52 || r->id_stage != 5 || q->side > 1 || q->index >= 5)
    return -1;
  if (q->op == GH_BJ_VIEW_PREPARE_TEN) {
    for (unsigned side = 0; side < 2; side++)
      for (unsigned i = 0; i < 5; i++) {
        unsigned id = (side ? q->dealer : q->player)[i];
        if (id >= 52)
          return -1;
        gh_blackjack_card_slot *slot = &r->cards[id];
        if (!gh_om_card_resource(slot->object))
          return -1;
        slot->flags = (slot->flags & ~1u) | (r->round.deck.flags[id] & 1u);
        if (gh_blackjack_card_face_001d0c98(slot, !side || !i, 0))
          return -1;
        float position[4] = {1, room_r007_float(side ? 0x3df5c28f : 0xbd4ccccd), 0, 1};
        volatile float depth = (float)i * room_r007_float(0x3a83126f);
        position[2] = depth;
        if (room_r007_card_position(slot->object, position, &r->frontier))
          return -1;
        w32(slot->object->view.bytes + 0x250, u32(slot->object->view.bytes + 0x250) | 2u);
      }
    return 1;
  }
  if (q->op == GH_BJ_VIEW_CONTROLS) {
    for (unsigned i = 0; i < 4; i++)
      if (!room_r007_panel(r, i, 3))
        return -1;
    for (unsigned i = 4; i < 7; i++)
      if (!room_r007_panel(r, i, 0))
        return -1;
    return 1;
  }
  if (q->op == GH_BJ_VIEW_DOUBLE) {
    return room_r007_panel(r, 4, 2) && room_r007_panel(r, 5, 2) && room_r007_panel(r, 6, q->value ? 2 : 4)
               ? 1
               : -1;
  }
  if (q->op == GH_BJ_VIEW_CHOICE) {
    if (q->state < 6 || q->state > 8)
      return -1;
    if (q->value == q->state) {
      room_r007_group(r, q->state, q->state == 8 ? 0 : 1);
      return room_r007_pulse(r, q->state, 1) ? 1 : -1;
    }
    if (q->value < 9)
      room_r007_group(r, q->state, q->state == 8 ? 1 : 0);
    if (!room_r007_pulse(r, q->state, 0))
      return -1;
    if (q->state == 6 && q->value == 9)
      room_r007_group(r, 8, 2);
    if (q->state == 8 && q->value == 11)
      gh_custom_id_integer_002d6548(&r->custom[2], r->round.stake);
    if (room_r007_origin(s, q->value < 9 ? 0x15f : 0x15e, &r->frontier))
      return 0;
    return 1;
  }
  unsigned id = (q->side ? q->dealer : q->player)[q->index];
  if (id >= 52)
    return -1;
  gh_blackjack_card_slot *slot = &r->cards[id];
  gh_om_object *o = slot->object;
  if (!gh_om_card_resource(o) || !o->initialization)
    return -1;
  if (q->op == GH_BJ_VIEW_SHOW) {
    w32(o->view.bytes + 0x250, u32(o->view.bytes + 0x250) & ~2u);
    /* 1D2FD8 turns each dealer hit face up immediately. Only the
   * second card of the initial deal waits for the timed reveal. */
    if (q->side && q->index >= 2 && gh_blackjack_card_face_001d0c98(slot, 1, 0)) {
      r->frontier = 0x1d0c98;
      return -1;
    }
    r->sound = (gh_motion_sound_request){.model = &o->initialization->model,
                                         .actor = &o->initialization->model.root,
                                         .bank = 2,
                                         .program = 0};
    const gh_motion_sound_request *prior = o->r007_card_sound;
    o->r007_card_sound = &r->sound;
    uint32_t handle = 0;
    gh_actor_motion_status e = om_break_sound(s, &r->sound, &handle, &r->frontier);
    o->r007_card_sound = prior;
    return e ? 0 : 1;
  }
  if (q->op == GH_BJ_VIEW_SLIDE) {
    static const uint32_t xs[] = {0xbe800000, 0xbdf9db22, 0x3bc49bc0, 0x3e09374c, 0x3e8624de};
    if (q->timer > 20)
      return -1;
    const float x = room_r007_float(xs[q->index]);
    volatile float start = x + 1.0f, delta = x - start;
    volatile float ratio = (20.0f - (float)q->timer) / 20.0f, part = ratio * delta, result = start + part;
    float value = result;
    memcpy(o->view.alias_f0, &value, 4);
    return 1;
  }
  if (q->op == GH_BJ_VIEW_FLIP_START)
    return gh_blackjack_card_face_001d0c98(slot, 1, 1) ? -1 : 1;
  if (q->op == GH_BJ_VIEW_FLIP_POLL) {
    *face_up = (slot->flags >> 1) & 1u;
    return 1;
  }
  return -1;
}
static int room_r007_ui_frame(gh_game_services *s, uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  if (!r->ui_phase) {
    for (unsigned i = 0; i < 45; i++)
      if (!gh_custom_id_move_002d5de0(&r->custom[i], pc))
        return 1;
    r->ui_phase = 1;
  }
  if (r->ui_phase == 1) {
    gh_id_frontier f = {0};
    if (gh_id_jobs_move(&r->base, NULL, NULL, &f)) {
      *pc = f.address ? f.address : 0x2aaa40;
      return 1;
    }
    r->ui_phase = 2;
  }
  if (r->ui_phase == 2) {
    if (!s->b.r007_background) {
      *pc = 0x15bcf0;
      return 1;
    }
    if (!s->b.r007_background(s->b.r007_background_context, &r->base, &r->pair.texture_data, pc)) {
      if (!*pc)
        *pc = 0x15bcf0;
      return 1;
    }
    r->ui_phase = 3;
  }
  if (r->ui_phase == 3) {
    r->base.room_messages =
        (gh_id_view){s->scene_ui.room_data.bytes, s->scene_ui.room_data.size, s->scene_ui.room_data.offset};
    gh_id_frontier f = {0};
    if (gh_id_jobs_collect_visible(&r->base, r->draws, 45, &r->draw_count, &f)) {
      *pc = f.address ? f.address : 0x2aac28;
      return 1;
    }
    r->draw_cursor = 0;
    r->ui_phase = 4;
  }
  while (r->draw_cursor < r->draw_count) {
    const gh_id_draw_job *job = &r->draws[r->draw_cursor];
    const gh_r020_move_callbacks *c = &s->b.title_callbacks;
    if (!c->draw_entry || c->draw_entry(c->context, &r->base, job, pc)) {
      if (!*pc)
        *pc = job->consumer_address;
      return 1;
    }
    ++r->draw_cursor;
  }
  r->ui_phase = 0;
  return 0;
}
#include "../core/game_casino_table_route.h"
#include "game_services_r007_blackjack_result.inc"
static int room_r007_main(gh_game_services *s, uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  uint64_t press, repeat;
  memcpy(&press, (const uint8_t *)s->b.work + 0x1a0, 8);
  memcpy(&repeat, (const uint8_t *)s->b.work + 0x1b0, 8);
  if (!r->main_phase) {
    if (!r->state) {
      if (r->count != 52) {
        *pc = 0x1d4670;
        return 1;
      }
      for (unsigned i = 0; i < 52; i++) {
        gh_om_object *o = r->cards[i].object;
        if (!gh_om_card_resource(o)) {
          *pc = 0x1d4670;
          return 1;
        }
        r->cards[i].flags = 3;
        memset(o->view.alias_f0, 0, 12);
        w32(o->view.bytes + 0x104, 0);
        w32(o->view.bytes + 0x250, u32(o->view.bytes + 0x250) | 2u);
      }
      r->wager.amount = 0;
      room_r007_default_display(r);
      gh_custom_id_integer_002d6548(&r->custom[2], 0);
      r->state = (r->flags & 8u) ? 2 : 1;
      r->flags = 0;
      r->substate = 0;
    } else if (r->state >= 1 && r->state <= 4) {
      unsigned old = r->state, next = old, cue = 0;
      int navigated = 0;
      if (old == 1) {
        if ((u32((const uint8_t *)s->b.work + 0x58c) & 0x200u) && (press & UINT64_C(0x80000000000)))
          r->flags ^= 2u;
        if (r->flags & 2u)
          press = repeat = 0;
      }
      if (!r->substate) {
        room_r007_group(r, old, old == 4 ? 1 : 0);
        if (!room_r007_pulse(r, old, 1)) {
          *pc = 0x2d6910;
          return 1;
        }
        r->substate = 1;
      }
      if (old != 4 && (repeat & UINT64_C(0x08800004000000))) {
        navigated = 1;
        next = old == 1   ? 2
               : old == 2 ? (r->wager.amount ? 3 : 1)
               : old == 3
                   ? (r->wager.amount < gh_card_table_limit(GH_CARD_BLACKJACK, r->entry.type) ? 1 : 3)
                   : 4;
      } else if (old != 4 && (repeat & UINT64_C(0x04400008000000))) {
        navigated = 1;
        next = old == 1   ? (r->wager.amount ? 3 : 2)
               : old == 2 ? 1
               : old == 3
                   ? (r->wager.amount < gh_card_table_limit(GH_CARD_BLACKJACK, r->entry.type) ? 2 : 3)
                   : 4;
      } else if (repeat & UINT64_C(0x03300003000000)) {
        navigated = 1;
        next = old == 4 ? (r->wager.amount ? 3 : 1) : 4;
      }
      if (navigated) {
        cue = 0x15f;
        if (next != old) {
          room_r007_group(r, old, old == 4 ? 0 : 1);
          if (!room_r007_pulse(r, old, 0)) {
            *pc = 0x2d6948;
            return 1;
          }
          r->state = (uint8_t)next;
          r->substate = 0;
        }
      } else if (press & UINT64_C(0x10000000)) {
        if (old == 3) {
          if (r->wager.amount <= 0) {
            *pc = 0x1d1c30;
            return 1;
          }
          if (!gh_blackjack_round_begin(&r->round, r->entry.type, (uint32_t)r->wager.amount, s->b.save,
                                        s->b.work, &s->b.init->random, NULL, NULL)) {
            *pc = 0x1d1f30;
            return 1;
          }
          r->state = 5;
          r->substate = 0;
          room_r007_pulse(r, 3, 0);
          cue = 0x15e;
        } else if (old == 4) {
          if (gh_card_table_wager_cancel(&r->wager, s->b.save, s->b.work) == GH_CARD_WAGER_ERROR) {
            *pc = 0x1fa750;
            return 1;
          }
          gh_custom_id_integer_002d6548(&r->custom[2], 0);
          r->state = 20;
          r->substate = 0;
          cue = 0x15e;
        } else {
          const int limit = gh_card_table_limit(GH_CARD_BLACKJACK, r->entry.type), before = r->wager.amount;
          do {
            if (r->wager.amount >= limit || gh_core_save_get_gold_001fa710(s->b.save, s->b.work) < 100)
              break;
            if (!gh_core_save_sub_gold_001fa870(s->b.save, s->b.work, 100)) {
              *pc = 0x1fa870;
              return 1;
            }
            r->wager.amount += 100;
          } while (old == 2);
          gh_custom_id_integer_002d6548(&r->custom[2], (uint32_t)r->wager.amount);
          if (r->wager.amount != before) {
            if (old == 2)
              r->flags |= 8u;
            else
              r->flags &= ~8u;
          }
          if (r->wager.amount) {
            room_r007_group(r, 3, 1);
            if (old == 2 || r->wager.amount >= limit) {
              room_r007_group(r, 1, 2);
              room_r007_group(r, 2, 2);
              room_r007_pulse(r, old, 0);
              r->state = 3;
              r->substate = 0;
            }
          }
          cue = 0x15e;
        }
      } else if (press & UINT64_C(0x20000000)) {
        if (r->wager.amount > 0) {
          if (!gh_core_save_add_gold_001fa750(s->b.save, s->b.work, 100, 0)) {
            *pc = 0x1fa750;
            return 1;
          }
          r->wager.amount -= 100;
          gh_custom_id_integer_002d6548(&r->custom[2], (uint32_t)r->wager.amount);
          if (!r->wager.amount) {
            room_r007_group(r, 3, 2);
            if (old == 3) {
              room_r007_pulse(r, 3, 0);
              r->state = 1;
              r->substate = 0;
            }
          }
        } else {
          room_r007_group(r, old, 1);
          room_r007_pulse(r, old, 0);
          r->state = old == 4 ? 20 : 4;
          r->substate = 0;
        }
        cue = 0x161;
      }
      if (cue) {
        r->cue = (uint16_t)cue;
        r->pending_cue = 1;
      }
    } else if (r->state == 5) {
      gh_blackjack_round_status status =
          gh_blackjack_round_step(&r->round, press, repeat, room_r007_view, s);
      if (status == GH_BJ_ROUND_ERROR || status == GH_BJ_ROUND_PENDING) {
        *pc = r->frontier ? r->frontier : r->round.frontier;
        return 1;
      }
      if (status == GH_BJ_ROUND_RESULT) {
        r->state = (uint8_t)r->round.result;
        r->substate = 0;
        r->round.frontier = 0;
      }
    } else if (r->state >= 14 && r->state <= 18) {
      if (room_r007_result(s, press, pc))
        return 1;
    } else if (r->state == 19) {
      if (room_r007_round_reset(s, pc))
        return 1;
    } else if (r->state == 20) {
      if (!r->substate) {
        if (gh_game_cockpit_refresh_money_00143a90(s->cockpit, s->b.save, s->b.work)) {
          *pc = 0x143a90;
          return 1;
        }
        r->flags |= 1u;
        r->substate = 1;
      }
    } else {
      *pc = 0x1d1208;
      return 1;
    }
    r->main_phase = 1;
  }
  if (r->main_phase == 1) {
    if (r->pending_cue) {
      if (room_r007_origin(s, r->cue, pc))
        return 1;
      r->pending_cue = 0;
    }
    r->main_phase = 2;
  }
  if (r->main_phase == 2) {
    if (r->round.active) {
      for (unsigned side = 0; side < 2; side++)
        for (unsigned i = 0; i < 5; i++) {
          unsigned id = (side ? r->round.dealer : r->round.player)[i];
          if (id < 52 && gh_blackjack_card_move_001d0ce8(&r->cards[id])) {
            *pc = 0x1d0ce8;
            return 1;
          }
        }
    }
    gh_custom_id_integer_002d6548(&r->custom[4],
                                  (uint32_t)gh_core_save_get_gold_001fa710(s->b.save, s->b.work));
    r->main_phase = 3;
  }
  if (room_r007_ui_frame(s, pc))
    return 1;
  r->main_phase = 0;
  return 0;
}
static void room_r007_task(void *context, int32_t argument)
{
  (void)argument;
  gh_game_services *s = context;
  gh_r007_native_state *r = &s->r007;
  uint32_t pc = 0;
  if (!s->b.fade || !s->b.display || !s->b.init) {
    r->frontier = 0x770;
    return;
  }
  if (!r->task_stage) {
    uint8_t *w = (uint8_t *)s->b.work;
    w32(w + 0x5e0, u32(w + 0x5e0) | 0xde200000u);
    w32(w + 0x5d8, u32(w + 0x5d8) | 0x80000000u);
    room_r007_default_display(r);
    /* R007 +578/+884 copy SP+0 (Z=1) to the eye, SP+10 (Z=0) to the target. */
    const float eye[3] = {0, 0, 1}, target[3] = {0, 0, 0};
    if (gh_game_camera_bind_fixed_00138eb8(&s->fixed_camera, s->b.init, eye, target, &pc)) {
      r->frontier = pc ? pc : 0x1d44d8;
      return;
    }
    w[0x569] = 1;
    gh_screen_fade_context fade = {s->b.display->screen_width, s->b.display->gs_y_origin, u32(w + 0x564),
                                   u32(w + 0x5e0)};
    if (gh_screen_fade_start_00307208(s->b.fade, &fade, 0, 10, 0, 0xff000000, 0, 15)) {
      r->frontier = 0x307208;
      return;
    }
    r->task_stage = 1;
  }
  while (r->task_stage == 1) {
    if (gh_screen_fade_status_00307718(s->b.fade) & 4u) {
      r->task_stage = 2;
      break;
    }
    if (room_r007_ui_frame(s, &pc)) {
      r->frontier = pc;
      return;
    }
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
      return;
  }
  while (r->task_stage == 2) {
    if (r->flags & 1u) {
      uint8_t *w = (uint8_t *)s->b.work;
      gh_screen_fade_context fade = {s->b.display->screen_width, s->b.display->gs_y_origin, u32(w + 0x564),
                                     u32(w + 0x5e0)};
      if (gh_screen_fade_start_00307208(s->b.fade, &fade, 0, 10, 0, 0, 0xff000000, 15)) {
        r->frontier = 0x307208;
        return;
      }
      r->task_stage = 3;
      break;
    }
    if (room_r007_main(s, &pc)) {
      r->frontier = pc;
      return;
    }
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
      return;
  }
  while (r->task_stage == 3) {
    if (gh_screen_fade_status_00307718(s->b.fade) & 4u) {
      r->task_stage = 4;
      break;
    }
    if (room_r007_ui_frame(s, &pc)) {
      r->frontier = pc;
      return;
    }
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
      return;
  }
  if (r->task_stage == 4) {
    if (gh_game_camera_restore_00138d40(s->b.init)) {
      r->frontier = 0x138d40;
      return;
    }
    r->task_stage = 5;
  }
  if (r->task_stage == 5) {
    if (r->base.owns_run) {
      int original = 0, reclaimed = 0;
      if (!s->b.runtime || !*s->b.runtime ||
          gh_id_base_release_002aa078(*s->b.runtime, &r->base, &original, &reclaimed) || !reclaimed) {
        r->frontier = 0x2aa078;
        return;
      }
    }
    gh_id_pair *pair = &s->b.id->pair[0x13];
    if (pair->data.bytes != r->pair.data.bytes || pair->data.size != r->pair.data.size ||
        pair->texture_data.bytes != r->pair.texture_data.bytes ||
        pair->texture_data.size != r->pair.texture_data.size) {
      r->frontier = 0x2accf8;
      return;
    }
    *pair = (gh_id_pair){0};
    r->id_stage = 0;
    r->task_stage = 6;
  }
  if (r->task_stage == 6) {
    uint8_t *w = (uint8_t *)s->b.work;
    w32(w + 0x5e0, u32(w + 0x5e0) & ~UINT32_C(0xfe200000));
    w32(w + 0x5d8, u32(w + 0x5d8) & ~UINT32_C(0x80000000));
    w[0x569] = 2;
    r->task_stage = 7;
  }
  if (r->task_stage == 7) {
    uint16_t room = 0;
    float position[3], yaw;
    if (!gh_r007_table_return_pose(s->scenario_scalar, sizeof(s->scenario_scalar), &room, position, &yaw) ||
        !s->b.begin_event_room_jump) {
      r->frontier = 0x2c4548;
      return;
    }
    if (s->b.begin_event_room_jump(s->b.event_room_context, room, position, yaw, 0, 0, 1, &pc)) {
      r->frontier = pc ? pc : 0x2c4548;
      return;
    }
    r->task_stage = 8;
  }
}
