/* Original Poker12..20 (1DA4E8..1DBCF0), numeric UI calls from the
 * same slot12 IDD. Ace=13 for comparison; suit never breaks a tie. */
static int room_r007_poker_double_panel(gh_r007_poker_native *p, unsigned which, unsigned mode,
                                        uint32_t *pc)
{
  if (which > 2) {
    *pc = 0x1df528;
    return 1;
  }
  for (unsigned i = 11; i < 14; ++i)
    gh_custom_id_display_002d6490(&p->help_custom[i], 0);
  gh_custom_id_work *w = &p->help_custom[11 + which];
  int ok = 0;
  if (mode == 0)
    ok = gh_custom_id_offset_x_002d66d0(w, -450);
  else if (mode == 1)
    ok = gh_custom_id_offset_x_002d66d0(w, 0);
  else if (mode == 2)
    ok = gh_custom_id_lerp_x_002d6768(w, -450, 0, 10);
  else if (mode == 3)
    ok = gh_custom_id_lerp_x_002d6768(w, 0, 450, 10);
  else if (mode == 4)
    ok = gh_custom_id_color_lerp_002d68d8(w, 0x00808080, 0x80808080, 8) &&
         gh_custom_id_offset_x_002d66d0(w, 0);
  if (!ok) {
    *pc = 0x1df528;
    return 1;
  }
  if (mode)
    gh_custom_id_display_002d6490(w, 1);
  return 0;
}
static int room_r007_poker_double_layout(gh_r007_poker_native *p, unsigned mode, uint32_t *pc)
{
  /* 1DE088/170/258/340/428/4F8/7C8 and 1DF198/278/358/428.
  * Actual parent work indices; IDBase retains their authored hierarchy. */
  int enter = mode == 1;
  if (mode != 2) {
    static const uint8_t main_index[7] = {3, 6, 9, 12, 1, 17, 19};
    static const int16_t main_amount[7] = {250, 250, 250, 250, -70, 70, -220};
    for (unsigned i = 0; i < 7; ++i) {
      gh_custom_id_work *w = &p->custom[main_index[i]];
      int from = enter ? main_amount[i] : 0, to = enter ? 0 : main_amount[i];
      int ok = (i == 4 || i == 5) ? gh_custom_id_lerp_y_002d67f0(w, from, to, 10)
                                  : gh_custom_id_lerp_x_002d6768(w, from, to, 10);
      if (!ok) {
        *pc = 0x1de088;
        return 1;
      }
      if (enter && i < 4) {
        unsigned n = main_index[i];
        gh_custom_id_display_002d6490(&p->custom[n], 0);
        gh_custom_id_display_002d6490(&p->custom[n + 1], 1);
        gh_custom_id_display_002d6490(&p->custom[n + 2], 0);
      }
    }
    if (enter) {
      gh_custom_id_display_002d6490(&p->custom[1], 1);
      gh_custom_id_display_002d6490(&p->custom[17], 1);
      gh_custom_id_display_002d6490(&p->custom[18], 1);
    }
  }
  if (mode == 0)
    return 0;
  static const uint8_t help_index[4] = {1, 2, 4, 14};
  static const int16_t help_amount[4] = {-70, -300, 300, 200};
  for (unsigned i = 0; i < 4; ++i) {
    gh_custom_id_work *w = &p->help_custom[help_index[i]];
    int from = enter ? 0 : help_amount[i], to = enter ? help_amount[i] : 0;
    int ok =
        i ? gh_custom_id_lerp_x_002d6768(w, from, to, 10) : gh_custom_id_lerp_y_002d67f0(w, from, to, 10);
    if (!ok) {
      *pc = 0x1df198;
      return 1;
    }
    if (!enter) {
      gh_custom_id_display_002d6490(w, i >= 3 || i == 0);
      if (i)
        gh_custom_id_display_002d6490(&p->help_custom[help_index[i] + 1], 1);
    }
  }
  return 0;
}
static void room_r007_poker_double_amount(gh_game_services *s)
{
  gh_custom_id_integer_002d6548(&s->r007.poker.help_custom[15], (uint32_t)s->r007.wager.amount);
}
static void room_r007_poker_guess_ui(gh_r007_poker_native *p, int active)
{
  gh_custom_id_display_002d6490(&p->help_custom[2], active && p->guess_high);
  gh_custom_id_display_002d6490(&p->help_custom[3], 1);
  gh_custom_id_display_002d6490(&p->help_custom[4], active && !p->guess_high);
  gh_custom_id_display_002d6490(&p->help_custom[5], 1);
  gh_custom_id_color_reset_002d6948(&p->help_custom[2]);
  gh_custom_id_color_reset_002d6948(&p->help_custom[4]);
  if (active)
    gh_custom_id_color_loop_002d6910(&p->help_custom[p->guess_high ? 2 : 4], 0x50606060, 0x80a0a0a0, 3);
}
static int room_r007_poker_double_draw(gh_game_services *s, unsigned hand_index, uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  gh_r007_poker_native *p = &r->poker;
  unsigned count = 0, id = 52;
  uint32_t flags[52], word;
  for (unsigned i = 0; i < 52; ++i) {
    flags[i] = r->cards[i].flags;
    count += (flags[i] & 1u) != 0;
  }
  if (!count) {
    *pc = 0x1dbe18;
    return 1;
  }
  if (hand_index == 1 && (p->flags & 16u)) {
    gh_blackjack_card_slot *base = room_r007_poker_slot(r, 0);
    if (!base) {
      *pc = 0x1dab7c;
      return 1;
    }
    unsigned rank = u32(base->object->view.bytes + 0x604);
    unsigned low = p->guess_high ? 1 : rank + 1, high = p->guess_high ? rank - 1 : 12;
    if (rank > 12 || low > high || high > 12) {
      *pc = 0x1dce68;
      return 1;
    }
    gh_game_mt random = s->b.init->random;
    uint32_t a, b;
    if (gh_game_mt_next_0030f348(&random, &a) || gh_game_mt_next_0030f348(&random, &b)) {
      *pc = 0x31cfe0;
      return 1;
    }
    uint32_t seed =
        s->b.init->world_time + (uint32_t)(gh_core_save_get_gold_001fa710(s->b.save, s->b.work) / 100);
    id = ((seed + a) % 4u) * 13u + low + (seed + b) % (high - low + 1u);
    flags[id] &= ~1u;
    s->b.init->random = random;
  } else {
    if (gh_game_mt_next_0030f348(&s->b.init->random, &word)) {
      *pc = 0x31cfe0;
      return 1;
    }
    uint32_t seed = s->b.init->world_time +
                    (uint32_t)(gh_core_save_get_gold_001fa710(s->b.save, s->b.work) / 100) + word;
    if (gh_poker_take_available_001dbe18(flags, seed % count, &id) != 1) {
      *pc = 0x1dbe18;
      return 1;
    }
  }
  gh_om_object *o = r->cards[id].object;
  if (!gh_om_card_resource(o)) {
    *pc = 0x1c8ff0;
    return 1;
  }
  r->cards[id].flags = flags[id] & ~8u;
  p->hand[hand_index] = (uint8_t)id;
  w32(o->view.bytes + 0x104, 0x40490fdb);
  w32(o->view.bytes + 0x250, u32(o->view.bytes + 0x250) | 2u);
  const float deck[4] = {0.238f, 0.184f, 0, 1};
  return room_r007_card_position(o, deck, pc);
}
static int room_r007_poker_double_slide(gh_r007_native_state *r, unsigned hand_index, int leaving,
                                        uint32_t *pc)
{
  gh_blackjack_card_slot *slot = room_r007_poker_slot(r, hand_index);
  if (!slot) {
    *pc = 0x1da7bc;
    return 1;
  }
  float target = room_r007_float(hand_index ? 0x3de3bcd3 : 0xbde3bcd3), x, y;
  if (leaving) {
    volatile float t = (15.0f - (float)r->poker.timer) / 15.0f;
    volatile float v = target - t;
    x = v;
    memcpy(slot->object->view.alias_f0, &x, 4);
    return 0;
  }
  volatile float t = (10.0f - (float)r->poker.timer) / 10.0f;
  x = gh_custom_id_lerp(room_r007_float(0x3e73b646), target, t);
  y = gh_custom_id_lerp(room_r007_float(0x3e3c6a7f), room_r007_float(0x3cc49ba6), t);
  memcpy(slot->object->view.alias_f0, &x, 4);
  memcpy(slot->object->view.alias_f0 + 4, &y, 4);
  return 0;
}
static int room_r007_poker_double_sound_pair(gh_game_services *s, uint32_t *pc)
{
  gh_r007_poker_native *p = &s->r007.poker;
  while (p->double_sound_cursor < 2) {
    if (room_r007_poker_card_sound(s, p->double_sound_cursor, 0, pc))
      return 1;
    ++p->double_sound_cursor;
  }
  p->double_sound_cursor = 0;
  return 0;
}
static int room_r007_poker_double_card(gh_game_services *s, int opponent, uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  gh_r007_poker_native *p = &r->poker;
  unsigned index = (unsigned)opponent;
  if (!opponent && !p->substate) {
    uint32_t bits = (uint32_t)p->award * 2u;
    memcpy(&p->award, &bits, 4);
    for (unsigned i = 0; i < 52; ++i) {
      gh_om_object *o = r->cards[i].object;
      if (!gh_om_card_resource(o)) {
        *pc = 0x1dbeb0;
        return 1;
      }
      r->cards[i].flags = 9;
      w32(o->view.bytes + 0x104, 0);
      w32(o->view.bytes + 0x250, u32(o->view.bytes + 0x250) | 2u);
    }
    memset(p->hand, 0xff, 5);
    p->timer = 30;
    p->substate = 1;
    return 0;
  }
  if (opponent && !p->substate) {
    p->timer = 30;
    p->substate = 1;
    return 0;
  }
  if (p->substate == 1) {
    if (!room_r007_poker_wait(p))
      return 0;
    if (!opponent)
      p->flags &= ~16u;
    if (room_r007_poker_double_draw(s, index, pc))
      return 1;
    ++p->substate;
    return 0;
  }
  if (p->substate == 2) {
    gh_blackjack_card_slot *slot = room_r007_poker_slot(r, index);
    if (!slot) {
      *pc = 0x1da758;
      return 1;
    }
    w32(slot->object->view.bytes + 0x250, u32(slot->object->view.bytes + 0x250) & ~2u);
    if (room_r007_poker_card_sound(s, index, 0, pc))
      return 1;
    p->help_state = 0;
    p->timer = 10;
    ++p->substate;
    return 0;
  }
  if (p->substate == 3) {
    if (room_r007_poker_double_slide(r, index, 0, pc))
      return 1;
    if (p->timer) {
      --p->timer;
      return 0;
    }
    p->timer = 30;
    ++p->substate;
    return 0;
  }
  if (p->substate == 4) {
    if (!room_r007_poker_wait(p))
      return 0;
    gh_blackjack_card_slot *slot = room_r007_poker_slot(r, index);
    if (!slot) {
      *pc = 0x1d6dd0;
      return 1;
    }
    if (room_r007_poker_card_sound(s, index, 1, pc))
      return 1;
    if (!(slot->flags & (8u | 16u)))
      slot->flags |= 16u;
    ++p->substate;
    return 0;
  }
  if (p->substate == 5) {
    gh_blackjack_card_slot *slot = room_r007_poker_slot(r, index);
    if (!slot) {
      *pc = 0x1d6e20;
      return 1;
    }
    if (slot->flags & 8u) {
      if (opponent) {
        p->help_state = 6;
        p->state = 16;
        p->substate = 0;
      } else
        ++p->substate;
    }
    return 0;
  }
  if (!opponent && p->substate == 6) {
    p->state = 14;
    p->substate = 0;
    return 0;
  }
  *pc = opponent ? 0x1dab00 : 0x1da670;
  return 1;
}
static int room_r007_poker_double_choice(gh_game_services *s, uint64_t press, uint64_t repeat,
                                         unsigned retry_stage, unsigned collect_stage, unsigned panel,
                                         uint32_t *pc)
{
  gh_r007_poker_native *p = &s->r007.poker;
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
  if (!(press & UINT64_C(0x10000000)))
    return 0;
  if (p->collect_choice) {
    p->award = s->r007.wager.amount;
    p->payout_ticks = p->award / 10;
    p->substate = (uint8_t)collect_stage;
  } else {
    if (room_r007_poker_double_panel(p, panel, 3, pc))
      return 1;
    p->timer = 30;
    p->substate = (uint8_t)retry_stage;
  }
  room_r007_poker_choice_show(p, 0);
  return room_r007_poker_queue(p, 0x15e, pc);
}
static int room_r007_poker_double_pay(gh_game_services *s, uint64_t press, unsigned panel, unsigned next,
                                      uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  gh_r007_poker_native *p = &r->poker;
  uint32_t amount = 10;
  int complete = (press & UINT64_C(0x30000000)) || !p->payout_ticks;
  if (complete)
    amount = (uint32_t)p->payout_ticks * 10u;
  if (!gh_core_save_add_gold_001fa750(s->b.save, s->b.work, amount, 0)) {
    *pc = 0x1fa750;
    return 1;
  }
  if (complete) {
    r->wager.amount = 0;
    room_r007_poker_double_amount(s);
    if (room_r007_poker_double_panel(p, panel, 3, pc))
      return 1;
    p->timer = 30;
    p->substate = (uint8_t)next;
  } else {
    --p->payout_ticks;
    r->wager.amount -= 10;
    room_r007_poker_double_amount(s);
  }
  return 0;
}
static int room_r007_poker_double_outcome(gh_game_services *s, uint64_t press, uint64_t repeat,
                                          uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  gh_r007_poker_native *p = &r->poker;
  unsigned state = p->state;
  if (state == 17) {
    if (!p->substate) {
      ++p->double_wins;
      p->timer = 30;
      p->substate = 1;
      return 0;
    }
    if (p->substate == 1) {
      if (!room_r007_poker_wait(p))
        return 0;
      if (!s->b.sound_control) {
        *pc = 0x2d0ab8;
        return 1;
      }
      s->b.sound_control->bgm_state_13c = 2;
      if (room_r007_poker_double_panel(p, 0, 4, pc))
        return 1;
      p->payout_ticks = r->wager.amount / 10;
      p->timer = 30;
      p->substate = 2;
      return 0;
    }
    if (p->substate == 2) {
      if (!room_r007_poker_wait(p))
        return 0;
      if ((press & UINT64_C(0x30000000)) || !p->payout_ticks) {
        r->wager.amount += p->payout_ticks * 10;
        room_r007_poker_double_amount(s);
        if (p->double_wins >= 2) {
          p->award = r->wager.amount;
          p->payout_ticks = p->award / 10;
          p->substate = 8;
        } else {
          p->timer = 30;
          p->substate = 3;
        }
      } else {
        --p->payout_ticks;
        r->wager.amount += 10;
        room_r007_poker_double_amount(s);
      }
      return 0;
    }
    if (p->substate == 3) {
      if (!room_r007_poker_wait(p))
        return 0;
      p->collect_choice = 0;
      room_r007_poker_choice_show(p, 1);
      room_r007_poker_choice(s);
      p->timer = 5;
      p->substate = 4;
      return 0;
    }
    if (p->substate == 4) {
      if (room_r007_poker_wait(p))
        ++p->substate;
      return 0;
    }
    if (p->substate == 5)
      return room_r007_poker_double_choice(s, press, repeat, 6, 8, 0, pc);
    if (p->substate == 6) {
      if (!room_r007_poker_wait(p))
        return 0;
      if (room_r007_poker_double_sound_pair(s, pc))
        return 1;
      p->timer = 15;
      ++p->substate;
      return 0;
    }
    if (p->substate == 7) {
      for (unsigned i = 0; i < 2; ++i)
        if (room_r007_poker_double_slide(r, i, 1, pc))
          return 1;
      if (p->timer)
        --p->timer;
      else {
        p->state = 13;
        p->substate = 0;
      }
      return 0;
    }
    if (p->substate == 8)
      return room_r007_poker_double_pay(s, press, 0, 9, pc);
    if (p->substate == 9) {
      if (room_r007_poker_wait(p)) {
        p->state = 20;
        p->substate = 0;
      }
      return 0;
    }
  }
  if (state == 18) {
    if (!p->substate) {
      p->timer = 30;
      p->substate = 1;
      return 0;
    }
    if (p->substate == 1) {
      if (!room_r007_poker_wait(p))
        return 0;
      if (!s->b.bgm_requests || gh_bgm_event_start_002d1610(s->b.bgm_requests, 0x28, 0, 0)) {
        *pc = 0x2d1610;
        return 1;
      }
      if (room_r007_poker_double_panel(p, 1, 4, pc))
        return 1;
      p->timer = 30;
      p->substate = 2;
      return 0;
    }
    if (p->substate == 2) {
      if (!room_r007_poker_wait(p))
        return 0;
      r->wager.amount = 0;
      room_r007_poker_double_amount(s);
      if (room_r007_poker_double_panel(p, 1, 3, pc))
        return 1;
      p->state = 20;
      p->substate = 0;
      return 0;
    }
  }
  if (state == 19) {
    if (!p->substate) {
      p->timer = 30;
      p->substate = 1;
      return 0;
    }
    if (p->substate == 1) {
      if (!room_r007_poker_wait(p))
        return 0;
      if (room_r007_poker_double_panel(p, 2, 4, pc))
        return 1;
      p->timer = 20;
      p->substate = 2;
      return 0;
    }
    if (p->substate == 2) {
      if (!room_r007_poker_wait(p))
        return 0;
      p->collect_choice = 0;
      room_r007_poker_choice_show(p, 1);
      room_r007_poker_choice(s);
      p->timer = 20;
      p->substate = 3;
      return 0;
    }
    if (p->substate == 3) {
      if (room_r007_poker_wait(p))
        ++p->substate;
      return 0;
    }
    if (p->substate == 4)
      return room_r007_poker_double_choice(s, press, repeat, 5, 7, 2, pc);
    if (p->substate == 5) {
      if (!room_r007_poker_wait(p))
        return 0;
      if (room_r007_poker_double_sound_pair(s, pc))
        return 1;
      p->timer = 15;
      ++p->substate;
      return 0;
    }
    if (p->substate == 6) {
      for (unsigned i = 0; i < 2; ++i)
        if (room_r007_poker_double_slide(r, i, 1, pc))
          return 1;
      if (p->timer)
        --p->timer;
      else {
        p->state = 13;
        p->substate = 0;
      }
      return 0;
    }
    if (p->substate == 7)
      return room_r007_poker_double_pay(s, press, 2, 8, pc);
    if (p->substate == 8) {
      if (room_r007_poker_wait(p)) {
        p->state = 20;
        p->substate = 0;
      }
      return 0;
    }
  }
  *pc = state == 17 ? 0x1daec0 : state == 18 ? 0x1db440 : 0x1db558;
  return 1;
}
static int room_r007_poker_double(gh_game_services *s, uint64_t press, uint64_t repeat, uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  gh_r007_poker_native *p = &r->poker;
  if (p->state == 12) {
    if (!p->substate) {
      p->double_wins = 0;
      p->timer = 30;
      p->substate = 1;
      return 0;
    }
    if (p->substate == 1) {
      if (!room_r007_poker_wait(p))
        return 0;
      if (room_r007_poker_double_layout(p, 0, pc))
        return 1;
      p->timer = 30;
      ++p->substate;
      return 0;
    }
    if (p->substate == 2) {
      if (!room_r007_poker_wait(p))
        return 0;
      if (room_r007_poker_double_layout(p, 2, pc))
        return 1;
      r->wager.amount = p->award;
      room_r007_poker_double_amount(s);
      p->state = 13;
      p->substate = 0;
      return 0;
    }
  }
  if (p->state == 13)
    return room_r007_poker_double_card(s, 0, pc);
  if (p->state == 14) {
    if (!p->substate) {
      if (!s->b.sound_control) {
        *pc = 0x2d0ab8;
        return 1;
      }
      s->b.sound_control->bgm_state_13c = 3;
      p->guess_high = 1;
      p->collect_choice = 0;
      room_r007_poker_guess_ui(p, 1);
      p->substate = 1;
      return 0;
    }
    if (p->substate == 1) {
      if (repeat & UINT64_C(0xcc0000c000000)) {
        p->collect_choice ^= 1u;
        p->guess_high = (uint8_t)!p->collect_choice;
        room_r007_poker_guess_ui(p, 1);
        return room_r007_poker_queue(p, 0x15f, pc);
      }
      if (press & UINT64_C(0x10000000)) {
        gh_custom_id_color_reset_002d6948(&p->help_custom[2]);
        gh_custom_id_color_reset_002d6948(&p->help_custom[4]);
        ++p->substate;
        return room_r007_poker_queue(p, 0x15e, pc);
      }
      return 0;
    }
    if (p->substate == 2) {
      p->state = 15;
      p->substate = 0;
      return 0;
    }
  }
  if (p->state == 15)
    return room_r007_poker_double_card(s, 1, pc);
  if (p->state == 16) {
    gh_blackjack_card_slot *a = room_r007_poker_slot(r, 0), *b = room_r007_poker_slot(r, 1);
    if (!a || !b) {
      *pc = 0x1dae18;
      return 1;
    }
    unsigned x = u32(a->object->view.bytes + 0x604), y = u32(b->object->view.bytes + 0x604);
    if (x > 12 || y > 12) {
      *pc = 0x1dae18;
      return 1;
    }
    if (!x)
      x = 13;
    if (!y)
      y = 13;
    room_r007_poker_guess_ui(p, 0);
    p->state = (uint8_t)(x == y ? 19 : ((y > x) == (p->guess_high != 0) ? 17 : 18));
    p->substate = 0;
    return 0;
  }
  if (p->state >= 17 && p->state <= 19)
    return room_r007_poker_double_outcome(s, press, repeat, pc);
  if (p->state == 20) {
    if (!p->substate) {
      if (!s->b.sound_control) {
        *pc = 0x2d0ab8;
        return 1;
      }
      s->b.sound_control->bgm_state_13c = 0;
      p->timer = 30;
      p->substate = 1;
      return 0;
    }
    if (p->substate == 1) {
      if (!room_r007_poker_wait(p))
        return 0;
      if (room_r007_poker_double_sound_pair(s, pc))
        return 1;
      p->timer = 15;
      p->substate = 2;
      return 0;
    }
    if (p->substate == 2) {
      for (unsigned i = 0; i < 2; ++i)
        if (room_r007_poker_double_slide(r, i, 1, pc))
          return 1;
      if (p->timer) {
        --p->timer;
        return 0;
      }
      if (room_r007_poker_double_layout(p, 1, pc))
        return 1;
      p->timer = 20;
      p->substate = 3;
      return 0;
    }
    if (p->substate == 3) {
      if (!room_r007_poker_wait(p))
        return 0;
      r->wager.amount = 0;
      room_r007_poker_numbers(s);
      for (unsigned i = 37; i <= 44; ++i)
        gh_custom_id_display_002d6490(&p->custom[i], 1);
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
  }
  *pc = 0x1da4e8;
  return 1;
}
