/* Original BlackJack Main E..14. Timers deliberately preserve the
 * original difference between the payout's 1->0 fallthrough and ordinary
 * wait states. No hand, RNG, button, payout or display completion is forced. */
static int room_r007_result_wait(gh_r007_native_state *r)
{
  if (r->result_timer) {
    --r->result_timer;
    return 1;
  }
  return 0;
}
static void room_r007_money_layers(gh_r007_native_state *r, int raised)
{
  for (unsigned i = 1; i <= 4; i++)
    r->entries[i]->layer = raised ? (i & 1u ? 3 : 4) : r->custom[i].base_layer;
}
static void room_r007_badges(gh_r007_native_state *r, unsigned dealer, unsigned mode)
{
  static const unsigned ids[2][7] = {{28, 29, 32, 41, 42, 43, 44}, {26, 27, 31, 37, 38, 39, 40}};
  const unsigned *p = ids[dealer];
  for (unsigned i = 0; i < 7; i++)
    room_r007_show(r, p[i], 0);
  if (mode == 1) {
    room_r007_show(r, p[0], 1);
    room_r007_show(r, p[1], 1);
  } else if (mode == 2)
    room_r007_show(r, p[2], 1);
  else if (mode == 3) {
    room_r007_show(r, p[3], 1);
    room_r007_show(r, p[4], 1);
  } else if (mode == 4) {
    room_r007_show(r, p[5], 1);
    room_r007_show(r, p[6], 1);
  }
}
static int room_r007_overlay(gh_r007_native_state *r, unsigned mode)
{
  gh_custom_id_work *w = &r->custom[30];
  if (!mode) {
    gh_custom_id_color_reset_002d6948(w);
    return room_r007_show(r, 30, 0);
  }
  const uint32_t from = mode == 1 ? 0x00808080 : w->entry->color_base;
  if (!gh_custom_id_color_lerp_002d68d8(w, from, mode == 1 ? 0x40808080 : 0x00808080, 2))
    return 0;
  return room_r007_show(r, 30, 1);
}
static int room_r007_banner(gh_r007_native_state *r, unsigned state, unsigned mode)
{
  unsigned id = state == 14   ? 20
                : state == 15 ? 21
                : state == 16 ? 22
                : state == 17 ? 23
                : state == 18 ? 24
                              : 0;
  if (!id)
    return 0;
  gh_custom_id_work *w = &r->custom[id];
  if (mode == 4) {
    if (!gh_custom_id_color_lerp_002d68d8(w, 0x00808080, 0x80808080, 8))
      return 0;
    gh_custom_id_offset_x_002d66d0(w, 0);
  } else if (mode == 3) {
    if (!gh_custom_id_lerp_x_002d6768(w, 0, 450, 20))
      return 0;
  } else
    return 0;
  return room_r007_show(r, id, 1);
}
static int room_r007_result_stats(gh_r007_native_state *r)
{
  gh_blackjack_hand p, d;
  if (!gh_blackjack_round_hand(r->round.player, r->round.player_count, &p) ||
      !gh_blackjack_round_hand(r->round.dealer, r->round.dealer_count, &d))
    return 0;
  if (r->state == 17 || r->state == 18)
    return 1;
  gh_custom_id_integer_002d6548(&r->custom[29], p.points);
  room_r007_badges(r, 0, r->state == 15 && p.points > 21 ? 2 : 1);
  if (r->state != 15 || p.points <= 21) {
    gh_custom_id_integer_002d6548(&r->custom[27], d.points);
    unsigned mode = r->state == 15 ? (d.five_card ? 4 : d.natural ? 3 : 1) : d.points < 22 ? 1 : 2;
    room_r007_badges(r, 1, mode);
  }
  return 1;
}
static int room_r007_result(gh_game_services *s, uint64_t press, uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  const unsigned state = r->state;
  const int losing = state == 15, push = state == 16;
  const int fast = (press & UINT64_C(0x30000000)) != 0;
  if (state < 14 || state > 18) {
    *pc = 0x1d1208;
    return 1;
  }
  if (!r->substate) {
    if (!losing && !push)
      r->result_award = r->round.stake * (state == 14 ? 2u : state == 17 ? 4u : 6u);
    else if (push)
      r->result_award = r->round.stake;
    r->result_timer = 20;
    r->substate = 1;
    return 0;
  }
  if (r->substate == 1) {
    if (room_r007_result_wait(r))
      return 0;
    if (!push)
      gh_custom_id_integer_002d6548(&r->custom[2], losing ? 0 : r->result_award);
    if (!losing)
      room_r007_money_layers(r, 1);
    if (!room_r007_overlay(r, 1)) {
      *pc = 0x1d6a70;
      return 1;
    }
    r->result_timer = 30;
    r->substate = 2;
    return 0;
  }
  if (r->substate == 2) {
    if (room_r007_result_wait(r))
      return 0;
    if (!push) {
      if (!s->b.bgm_requests ||
          gh_bgm_event_start_002d1610(s->b.bgm_requests, losing ? 0x28 : 0x29, 0, 0)) {
        *pc = s->b.bgm_requests ? gh_bgm_requests_frontier(s->b.bgm_requests) : 0x2d1610;
        if (!*pc)
          *pc = 0x2d1610;
        return 1;
      }
    }
    if (!room_r007_result_stats(r) || !room_r007_banner(r, state, 4)) {
      *pc = 0x1d6310;
      return 1;
    }
    r->result_timer = 30;
    r->substate = 3;
    return 0;
  }
  if (r->substate == 3) {
    if (room_r007_result_wait(r))
      return 0;
    r->result_timer = 300;
    r->substate = 4;
    return 0;
  }
  if (r->substate == 4) {
    if (!fast && r->result_timer) {
      --r->result_timer;
      return 0;
    }
    if (losing) {
      room_r007_badges(r, 0, 0);
      room_r007_badges(r, 1, 0);
      if (!room_r007_banner(r, state, 3)) {
        *pc = 0x1d6460;
        return 1;
      }
      r->result_timer = 30;
      r->substate = 5;
    } else {
      r->result_timer = r->result_award / 10;
      r->substate = 5;
    }
    return 0;
  }
  if (losing) {
    if (r->substate == 5) {
      if (room_r007_result_wait(r))
        return 0;
      if (!room_r007_overlay(r, 2)) {
        *pc = 0x1d6a70;
        return 1;
      }
      r->result_timer = 20;
      r->substate = 6;
      return 0;
    }
    if (r->substate == 6) {
      if (room_r007_result_wait(r))
        return 0;
      r->substate = 7;
      return 0;
    }
    if (r->substate == 7) {
      r->state = 19;
      r->substate = 0;
      return 0;
    }
  } else {
    if (r->substate == 5) {
      const uint32_t amount = fast || !r->result_timer ? r->result_timer * 10 : 10;
      if (!gh_core_save_add_gold_001fa750(s->b.save, s->b.work, amount, 0)) {
        *pc = 0x1fa750;
        return 1;
      }
      if (fast || !r->result_timer) {
        r->result_award = 0;
        if (push)
          r->round.stake = 0;
        gh_custom_id_integer_002d6548(&r->custom[2], 0);
        r->result_timer = 30;
        r->substate = 6;
      } else {
        if (r->result_award)
          r->result_award -= 10;
        if (push)
          r->round.stake = r->result_award;
        gh_custom_id_integer_002d6548(&r->custom[2], r->result_award);
        --r->result_timer;
      }
      return 0;
    }
    if (r->substate == 6) {
      if (push) {
        if (room_r007_result_wait(r))
          return 0;
      } else if (r->result_timer && --r->result_timer)
        return 0;
      room_r007_badges(r, 0, 0);
      room_r007_badges(r, 1, 0);
      if (!room_r007_banner(r, state, 3)) {
        *pc = 0x1d6310;
        return 1;
      }
      r->result_timer = 30;
      r->substate = 7;
      return 0;
    }
    if (r->substate == 7) {
      if (room_r007_result_wait(r))
        return 0;
      if (!room_r007_overlay(r, 2)) {
        *pc = 0x1d6a70;
        return 1;
      }
      r->result_timer = 30;
      r->substate = 8;
      return 0;
    }
    if (r->substate == 8) {
      if (room_r007_result_wait(r))
        return 0;
      r->substate = 9;
      return 0;
    }
    if (r->substate == 9) {
      r->state = 19;
      r->substate = 0;
      return 0;
    }
  }
  *pc = losing ? 0x1d3808 : 0x1d3508;
  return 1;
}
static int room_r007_round_reset(gh_game_services *s, uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  if (!r->substate) {
    room_r007_money_layers(r, 0);
    r->wager.amount = 0;
    gh_custom_id_integer_002d6548(&r->custom[2], 0);
    const unsigned id = r->round.player[0];
    if (id >= 52) {
      *pc = 0x1d4258;
      return 1;
    }
    gh_om_object *o = r->cards[id].object;
    if (!gh_om_card_resource(o) || !o->initialization) {
      *pc = 0x2cba48;
      return 1;
    }
    gh_actor_model *m = &o->initialization->model;
    uint32_t ignored = 0;
    r->sound = (gh_motion_sound_request){.model = m, .actor = &m->root, .bank = 2, .program = 0};
    const gh_motion_sound_request *previous = o->r007_card_sound;
    o->r007_card_sound = &r->sound;
    gh_actor_motion_status status = om_break_sound(s, &r->sound, &ignored, pc);
    o->r007_card_sound = previous;
    if (status) {
      if (!*pc)
        *pc = 0x2cba48;
      return 1;
    }
    r->result_timer = 20;
    r->substate = 1;
  }
  if (r->substate == 1) {
    static const uint32_t xbits[5] = {0xbe800000, 0xbdf9db22, 0x3bc49bc0, 0x3e09374c, 0x3e8624de};
    const float amount = (float)(20 - r->result_timer) / 20.0f;
    for (unsigned side = 0; side < 2; side++)
      for (unsigned i = 0; i < (side ? r->round.dealer_count : r->round.player_count); i++) {
        unsigned id = (side ? r->round.dealer : r->round.player)[i];
        if (id >= 52) {
          *pc = 0x1d4258;
          return 1;
        }
        float x;
        memcpy(&x, xbits + i, 4);
        x -= amount;
        gh_om_object *o = r->cards[id].object;
        if (!gh_om_card_resource(o) || !o->view.alias_f0) {
          *pc = 0x1d4258;
          return 1;
        }
        memcpy(o->view.alias_f0, &x, 4);
        w32(o->view.bytes + 0x5b8, u32(o->view.bytes + 0x5b8) | 0x10u);
      }
    if (r->result_timer) {
      --r->result_timer;
      return 0;
    }
    for (unsigned i = 4; i < 7; i++)
      if (!room_r007_panel(r, i, 3)) {
        *pc = 0x1d4258;
        return 1;
      }
    r->result_timer = 30;
    r->substate = 2;
    return 0;
  }
  if (r->substate == 2) {
    if (room_r007_result_wait(r))
      return 0;
    for (unsigned i = 0; i < 4; i++)
      if (!room_r007_panel(r, i, 2)) {
        *pc = 0x1d4258;
        return 1;
      }
    r->result_timer = 30;
    r->substate = 3;
    return 0;
  }
  if (r->substate == 3) {
    if (room_r007_result_wait(r))
      return 0;
    r->substate = 4;
    return 0;
  }
  if (r->substate == 4) {
    r->round = (gh_blackjack_round){0};
    r->state = 0;
    r->substate = 0;
    return 0;
  }
  *pc = 0x1d4258;
  return 1;
}
