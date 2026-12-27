static int room_r007_poker_ui(gh_game_services *, uint32_t *);
#include "../core/game_casino_table_route.h"
/* 1D9D28 pays only after the real collect choice and its animation. */
static int room_r007_poker_wait(gh_r007_poker_native *p)
{
  if (p->timer) {
    --p->timer;
    return 0;
  }
  return 1;
}
static int room_r007_poker_win_panel(gh_r007_poker_native *p, unsigned mode, uint32_t *pc)
{
  if (p->category >= 8) {
    *pc = 0x1de5f8;
    return 1;
  }
  for (unsigned i = 63; i <= 70; ++i)
    gh_custom_id_display_002d6490(&p->custom[i], 0);
  gh_custom_id_display_002d6490(&p->custom[62], 0);
  gh_custom_id_display_002d6490(&p->custom[71], 0);
  gh_custom_id_work *w = &p->custom[62];
  if (mode == 0)
    return !gh_custom_id_offset_x_002d66d0(w, -450);
  if (mode == 1) {
    if (!gh_custom_id_offset_x_002d66d0(w, 0))
      return 1;
  } else if (mode == 2) {
    if (!gh_custom_id_lerp_x_002d6768(w, -450, 0, 10))
      return 1;
  } else if (mode == 3) {
    if (!gh_custom_id_lerp_x_002d6768(w, 0, 450, 10))
      return 1;
  } else {
    *pc = 0x1de5f8;
    return 1;
  }
  gh_custom_id_display_002d6490(&p->custom[63 + p->category], 1);
  gh_custom_id_display_002d6490(&p->custom[62], 1);
  gh_custom_id_display_002d6490(&p->custom[71], 1);
  return 0;
}
static void room_r007_poker_choice(gh_game_services *s)
{
  gh_r007_poker_native *p = &s->r007.poker;
  uint32_t field = u32((const uint8_t *)s->b.work + 0x56c);
  int compact = field > 0 && field < 7;
  /* Original1DF7D0 uses2D6630 (absolute+38), while2D67B0
   * independently animates the additive+30 offset. */
  p->help_entries[8]->pos_x = (float)(p->collect_choice ? (compact ? 25 : 18) : (compact ? -79 : -97));
}
static void room_r007_poker_choice_show(gh_r007_poker_native *p, int show)
{
  for (unsigned i = 6; i <= 10; ++i)
    gh_custom_id_display_002d6490(&p->help_custom[i], (unsigned)show);
  p->help_cursor_live = (uint8_t)show;
  p->help_cursor_phase = 0;
  if (!show) {
    /* Original2D6870 clears additive+30/+34, retaining the chosen position. */
    p->help_entries[8]->off_x = 0;
    p->help_entries[8]->off_y = 0;
  }
}
static int room_r007_poker_lose_panel(gh_r007_poker_native *p, unsigned mode, uint32_t *pc)
{
  for (unsigned i = 11; i <= 13; ++i)
    gh_custom_id_display_002d6490(&p->help_custom[i], 0);
  gh_custom_id_work *w = &p->help_custom[12];
  if (mode == 4) {
    if (!gh_custom_id_color_lerp_002d68d8(w, 0x00808080, 0x80808080, 8) ||
        !gh_custom_id_offset_x_002d66d0(w, 0)) {
      *pc = 0x1df528;
      return 1;
    }
  } else if (mode == 3) {
    if (!gh_custom_id_lerp_x_002d6768(w, 0, 450, 10)) {
      *pc = 0x1df528;
      return 1;
    }
  } else {
    *pc = 0x1df528;
    return 1;
  }
  gh_custom_id_display_002d6490(w, 1);
  return 0;
}
static int room_r007_poker_collect(gh_game_services *s, uint64_t press, uint64_t repeat, uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  gh_r007_poker_native *p = &r->poker;
  if (!p->substate) {
    if (gh_poker_award_001d9dd0(&p->rules, p->category, r->wager.amount, &p->award) != 1) {
      *pc = 0x1d9dd0;
      return 1;
    }
    p->timer = 60;
    p->substate = 1;
    return 0;
  }
  if (p->substate == 1) {
    if (!room_r007_poker_wait(p))
      return 0;
    gh_custom_id_integer_002d6548(&p->custom[71], (uint32_t)p->award);
    int shift = p->award < 1000 ? -41 : p->award < 10000 ? -28 : p->award <= 99999 ? -13 : 0;
    gh_custom_id_offset_x_002d66d0(&p->custom[71], shift);
    if (room_r007_poker_win_panel(p, 2, pc))
      return 1;
    p->timer = 20;
    p->substate = 2;
    return 0;
  }
  if (p->substate == 2) {
    if (room_r007_poker_wait(p))
      ++p->substate;
    return 0;
  }
  if (p->substate == 3) {
    p->timer = 30;
    p->substate = 4;
  }
  if (p->substate == 4) {
    if (!room_r007_poker_wait(p))
      return 0;
    p->collect_choice = 0;
    room_r007_poker_choice_show(p, 1);
    room_r007_poker_choice(s);
    p->substate = 5;
    return 0;
  }
  if (p->substate == 5) {
    if (repeat & UINT64_C(0xcc0000c000000)) {
      p->collect_choice ^= 1u;
      room_r007_poker_choice(s);
      return room_r007_poker_queue(p, 0x15f, pc);
    }
    if (press & UINT64_C(0x20000000)) {
      p->collect_choice = 1;
      room_r007_poker_choice(s);
      return room_r007_poker_queue(p, 0x161, pc);
    }
    if (press & UINT64_C(0x10000000)) {
      room_r007_poker_group(p, 3, 1);
      room_r007_poker_choice_show(p, 0);
      room_r007_poker_choice(s);
      if (room_r007_poker_win_panel(p, 3, pc))
        return 1;
      p->timer = 20;
      p->substate = 6;
      return room_r007_poker_queue(p, 0x15e, pc);
    }
    return 0;
  }
  if (p->substate == 6) {
    if (room_r007_poker_wait(p))
      p->substate = (uint8_t)(p->collect_choice ? 8 : 7);
    return 0;
  }
  if (p->substate == 7) {
    p->flags |= 4u;
    p->state = 11;
    p->substate = 0;
    return 0;
  }
  if (p->substate == 8) {
    p->flags &= ~4u;
    p->timer = p->award / 10;
    p->substate = 9;
  }
  if (p->substate == 9) {
    if (!s->b.sound_control) {
      *pc = 0x2d0ab8;
      return 1;
    }
    if ((press & UINT64_C(0x30000000)) || !p->timer) {
      if (!gh_core_save_add_gold_001fa750(s->b.save, s->b.work, (uint32_t)p->timer * 10u, 0)) {
        *pc = 0x1fa750;
        return 1;
      }
      r->wager.amount = 0;
      gh_custom_id_integer_002d6548(&p->custom[18], 0);
      s->b.sound_control->bgm_state_13c = 0;
      p->state = 11;
      p->substate = 0;
      return 0;
    }
    if (!gh_core_save_add_gold_001fa750(s->b.save, s->b.work, 10, 0)) {
      *pc = 0x1fa750;
      return 1;
    }
    --p->timer;
    return 0;
  }
  *pc = 0x1d9d28;
  return 1;
}
static int room_r007_poker_lost(gh_game_services *s, uint64_t press, uint32_t *pc)
{
  gh_r007_poker_native *p = &s->r007.poker;
  if (!p->substate) {
    p->timer = 60;
    p->substate = 1;
    return 0;
  }
  if (p->substate == 1) {
    if (!room_r007_poker_wait(p))
      return 0;
    if (room_r007_poker_lose_panel(p, 4, pc))
      return 1;
    p->timer = 120;
    p->substate = 2;
    return 0;
  }
  if (p->substate == 2) {
    if (!(press & UINT64_C(0x30000000)) && !room_r007_poker_wait(p))
      return 0;
    if (room_r007_poker_lose_panel(p, 3, pc))
      return 1;
    p->timer = 30;
    p->substate = 3;
    return 0;
  }
  if (p->substate == 3) {
    if (!room_r007_poker_wait(p))
      return 0;
    if (!s->b.sound_control) {
      *pc = 0x2d0ab8;
      return 1;
    }
    s->b.sound_control->bgm_state_13c = 0;
    p->state = 11;
    p->substate = 0;
    return 0;
  }
  *pc = 0x1da158;
  return 1;
}
static int room_r007_poker_reset(gh_game_services *s, uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  gh_r007_poker_native *p = &r->poker;
  if (!p->substate) {
    room_r007_poker_category(p, 255);
    p->timer = 1;
    p->substate = 1;
    return 0;
  }
  if (p->substate == 1) {
    if (!p->reset_sound_cursor && !room_r007_poker_wait(p))
      return 0;
    while (p->reset_sound_cursor < 5) {
      if (room_r007_poker_card_sound(s, p->reset_sound_cursor, 1, pc))
        return 1;
      ++p->reset_sound_cursor;
    }
    p->reset_sound_cursor = 0;
    p->timer = 15;
    p->substate = 2;
    return 0;
  }
  if (p->substate == 2) {
    float t = (15.0f - (float)p->timer) / 15.0f;
    for (unsigned i = 0; i < 5; ++i) {
      gh_blackjack_card_slot *slot = room_r007_poker_slot(r, i);
      if (!slot) {
        *pc = 0x1da37c;
        return 1;
      }
      volatile float x = room_r007_poker_x(i) - t;
      float v = x;
      memcpy(slot->object->view.alias_f0, &v, 4);
    }
    if (p->timer) {
      --p->timer;
      return 0;
    }
    ++p->substate;
    return 0;
  }
  if (p->substate == 3) {
    for (unsigned i = 0; i < 5; ++i) {
      gh_blackjack_card_slot *slot = room_r007_poker_slot(r, i);
      if (!slot) {
        *pc = 0x1da3f8;
        return 1;
      }
      w32(slot->object->view.bytes + 0x250, u32(slot->object->view.bytes + 0x250) | 2u);
    }
    if (p->flags & 4u) {
      p->flags &= ~4u;
      p->state = 12;
      p->substate = 0;
      return 0;
    }
    for (unsigned i = 1; i <= 4; ++i)
      room_r007_poker_group(p, i, 2);
    p->timer = 30;
    p->substate = 4;
    return 0;
  }
  if (p->substate == 4) {
    if (room_r007_poker_wait(p)) {
      p->state = p->substate = 0;
      p->deal_cursor = 0;
    }
    return 0;
  }
  *pc = 0x1da2a8;
  return 1;
}
#include "game_services_r007_poker_double_native.inc"
static int room_r007_poker_result_dispatch(gh_game_services *s, uint64_t press, uint64_t repeat,
                                           uint32_t *pc)
{
  gh_r007_poker_native *p = &s->r007.poker;
  if (p->state == 8)
    return room_r007_poker_result_entry(s, pc);
  if (p->state == 9)
    return room_r007_poker_collect(s, press, repeat, pc);
  if (p->state == 10)
    return room_r007_poker_lost(s, press, pc);
  if (p->state == 11)
    return room_r007_poker_reset(s, pc);
  if (p->state >= 12 && p->state <= 20)
    return room_r007_poker_double(s, press, repeat, pc);
  if (p->state == 21) {
    if (!p->substate) {
      if (gh_game_cockpit_refresh_money_00143a90(s->cockpit, s->b.save, s->b.work)) {
        *pc = 0x143a90;
        return 1;
      }
      p->flags |= 1u;
      p->substate = 1;
    }
    return 0;
  }
  *pc = p->state == 12 ? 0x1da4e8 : 0x1d7378;
  return 1;
}
static int room_r007_poker_finish(gh_game_services *s, uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  if (r->task_stage == 3) {
    if (!(gh_screen_fade_status_00307718(s->b.fade) & 4u))
      return room_r007_poker_ui(s, pc);
    r->task_stage = 4;
  }
  if (r->task_stage == 4) {
    if (gh_game_camera_restore_00138d40(s->b.init)) {
      *pc = 0x138d40;
      return 1;
    }
    r->task_stage = 5;
  }
  if (r->task_stage == 5) {
    if (r->poker.help.owns_run) {
      int original = 0, reclaimed = 0;
      if (!s->b.runtime || !*s->b.runtime ||
          gh_id_base_release_002aa078(*s->b.runtime, &r->poker.help, &original, &reclaimed) || !reclaimed) {
        *pc = 0x2aa078;
        return 1;
      }
    }
    if (r->base.owns_run) {
      int original = 0, reclaimed = 0;
      if (!s->b.runtime || !*s->b.runtime ||
          gh_id_base_release_002aa078(*s->b.runtime, &r->base, &original, &reclaimed) || !reclaimed) {
        *pc = 0x2aa078;
        return 1;
      }
    }
    gh_id_pair *pair = &s->b.id->pair[0x12];
    if (pair->data.bytes != r->pair.data.bytes || pair->data.size != r->pair.data.size ||
        pair->texture_data.bytes != r->pair.texture_data.bytes ||
        pair->texture_data.size != r->pair.texture_data.size) {
      *pc = 0x2accf8;
      return 1;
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
    uint16_t room;
    float position[3], yaw;
    if (!gh_r007_table_return_pose(s->scenario_scalar, sizeof(s->scenario_scalar), &room, position, &yaw) ||
        !s->b.begin_event_room_jump) {
      *pc = 0x2c4548;
      return 1;
    }
    if (s->b.begin_event_room_jump(s->b.event_room_context, room, position, yaw, 0, 0, 1, pc)) {
      if (!*pc)
        *pc = 0x2c4548;
      return 1;
    }
    r->task_stage = 8;
  }
  return 0;
}
