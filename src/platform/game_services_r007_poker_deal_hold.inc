/* Native Poker card/UI clocks. These are absent 2D67B0/2D69F0
 * fields, not alternate card identities or a substitute game outcome. */
static float room_r007_poker_x(unsigned i)
{
  static const uint32_t bits[5] = {0xbe8e5604, 0xbe0e5604, 0, 0x3e0e5604, 0x3e73b646};
  return room_r007_float(bits[i]);
}
static gh_blackjack_card_slot *room_r007_poker_slot(gh_r007_native_state *r, unsigned i)
{
  if (i >= 5 || r->poker.hand[i] >= 52)
    return NULL;
  gh_blackjack_card_slot *slot = &r->cards[r->poker.hand[i]];
  return gh_om_card_resource(slot->object) && slot->object->r007_card_initialized ? slot : NULL;
}
static int room_r007_poker_card_sound(gh_game_services *s, unsigned i, unsigned program, uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  gh_blackjack_card_slot *slot = room_r007_poker_slot(r, i);
  if (!slot) {
    *pc = 0x2cba48;
    return 1;
  }
  gh_om_object *o = slot->object;
  gh_actor_model *m = &o->initialization->model;
  uint32_t handle = 0;
  r->sound =
      (gh_motion_sound_request){.model = m, .actor = &m->root, .bank = 2, .program = (int16_t)program};
  const gh_motion_sound_request *previous = o->r007_card_sound;
  o->r007_card_sound = &r->sound;
  gh_actor_motion_status status = om_break_sound(s, &r->sound, &handle, pc);
  o->r007_card_sound = previous;
  if (status) {
    if (!*pc)
      *pc = 0x2cba48;
    return 1;
  }
  return 0;
}
static int room_r007_poker_card_tick(gh_r007_native_state *r, uint32_t *pc)
{
  uint32_t flags[5];
  float angle[5];
  gh_blackjack_card_slot *slots[5];
  for (unsigned i = 0; i < 5; ++i) {
    slots[i] = room_r007_poker_slot(r, i);
    if (!slots[i])
      continue;
    flags[i] = slots[i]->flags;
    memcpy(angle + i, slots[i]->object->view.bytes + 0x104, 4);
    if (!isfinite(angle[i])) {
      *pc = 0x1d6e20;
      return 1;
    }
  }
  fenv_t prior;
  if (feholdexcept(&prior)) {
    *pc = 0x1d6e20;
    return 1;
  }
  int failed = fesetround(FE_TONEAREST);
  float step = room_r007_float(0x3e567750), pi = room_r007_float(0x40490fdb);
  for (unsigned i = 0; !failed && i < 5; ++i)
    if (slots[i] && (flags[i] & 16u)) {
      if (!(flags[i] & 8u)) {
        volatile float sum = angle[i] + step;
        failed = gh_id_angle_reference_001f7d48(sum, &angle[i]) != GH_ID_OK;
        if (!failed && angle[i] >= 0) {
          angle[i] = 0;
          flags[i] = (flags[i] | 8u) & ~16u;
        }
      } else {
        volatile float sum = angle[i] + step;
        angle[i] = sum;
        if (angle[i] >= pi) {
          angle[i] = pi;
          flags[i] &= ~(8u | 16u);
        }
        if (gh_id_angle_reference_001f7d48(angle[i], &angle[i]))
          failed = 1;
      }
    }
  if (fesetenv(&prior) || failed) {
    *pc = 0x1f7d48;
    return 1;
  }
  for (unsigned i = 0; i < 5; ++i)
    if (slots[i]) {
      slots[i]->flags = flags[i];
      memcpy(slots[i]->object->view.bytes + 0x104, angle + i, 4);
    }
  return 0;
}
static int room_r007_poker_ui_clocks(gh_r007_poker_native *p, uint32_t *pc)
{
  if (p->anim_sampled)
    return 0;
  uint16_t phase[5];
  float scale[5] = {0}, osc = 0;
  uint16_t cursor = p->cursor_phase;
  fenv_t prior;
  if (feholdexcept(&prior)) {
    *pc = 0x2d5de0;
    return 1;
  }
  int failed = fesetround(FE_TONEAREST);
  float radians = room_r007_float(0x3c8efa35);
  for (unsigned i = 0; !failed && i < 5; ++i) {
    phase[i] = p->win_scale_phase[i];
    if (!p->win_scale_live[i])
      continue;
    phase[i] = (uint16_t)(phase[i] + 12);
    if (phase[i] >= 180)
      phase[i] -= 180;
    float sine, unused;
    volatile float a = (float)phase[i] * radians;
    if (gh_id_sincos_reference(a, &sine, &unused)) {
      failed = 1;
      break;
    }
    scale[i] = gh_custom_id_lerp(room_r007_float(0x3f19999a), 1.0f, sine);
  }
  if (!failed && p->cursor_live) {
    cursor = (uint16_t)(cursor + 8);
    if (cursor >= 180)
      cursor -= 180;
    float sine, unused;
    volatile float a = (float)cursor * radians;
    if (gh_id_sincos_reference(a, &sine, &unused))
      failed = 1;
    else
      osc = sine * 4.0f;
  }
  uint16_t help_phase = p->help_cursor_phase;
  float help_osc = 0;
  if (!failed && p->help_cursor_live) {
    help_phase = (uint16_t)(help_phase + 8);
    if (help_phase >= 180)
      help_phase -= 180;
    float sine, unused;
    volatile float a = (float)help_phase * radians;
    if (gh_id_sincos_reference(a, &sine, &unused))
      failed = 1;
    else
      help_osc = sine * 4.0f;
  }
  if (fesetenv(&prior) || failed) {
    *pc = 0x1f7ef0;
    return 1;
  }
  if (p->help_cursor_live) {
    p->help_cursor_phase = help_phase;
    p->help_entries[8]->off_x = help_osc;
  }
  for (unsigned i = 0; i < 5; ++i)
    if (p->win_scale_live[i]) {
      p->win_scale_phase[i] = phase[i];
      p->entries[72 + i]->scale_x = p->entries[72 + i]->scale_y = scale[i];
    }
  if (p->cursor_live) {
    p->cursor_phase = cursor;
    p->entries[45]->off_x = osc;
  }
  p->anim_sampled = 1;
  return 0;
}
static void room_r007_poker_winning(gh_r007_poker_native *p, unsigned i, int show)
{
  gh_custom_id_work *w = &p->custom[72 + i];
  gh_custom_id_display_002d6490(w, (unsigned)show);
  p->win_scale_live[i] = (uint8_t)show;
  p->win_scale_phase[i] = 0;
  if (show) {
    gh_custom_id_color_loop_002d6910(w, 0x80808080, 0x80ffffff, 12);
  } else {
    gh_custom_id_color_reset_002d6948(w);
    w->entry->scale_x = w->entry->scale_y = p->win_scale_base[i];
    gh_custom_id_offset_x_002d66d0(w, 0);
    gh_custom_id_offset_y_002d66f8(w, 0);
  }
}
static void room_r007_poker_hold_mark(gh_r007_poker_native *p, unsigned i, unsigned mode)
{
  gh_custom_id_display_002d6490(&p->custom[52 + 2 * i], mode == 2);
  gh_custom_id_display_002d6490(&p->custom[53 + 2 * i], mode == 1);
}
static void room_r007_poker_cursor(gh_r007_poker_native *p, unsigned i, int show)
{
  static const int32_t xy[5][2] = {{25, 283}, {121, 283}, {215, 283}, {313, 283}, {408, 283}};
  static const int32_t frame[5][2] = {{63, 195}, {159, 195}, {255, 195}, {352, 195}, {448, 195}};
  /* Original1DDF08 calls2D6680: native IDWORK+38/+3C are absolute
   * position, unlike2D66D0/+30 and2D66F8/+34 additive offsets. */
  p->entries[45]->pos_x = (float)xy[i][0];
  p->entries[45]->pos_y = (float)xy[i][1];
  p->entries[46]->pos_x = (float)frame[i][0];
  p->entries[46]->pos_y = (float)frame[i][1];
  gh_custom_id_display_002d6490(&p->custom[45], (unsigned)show);
  gh_custom_id_display_002d6490(&p->custom[46], (unsigned)show);
}
static void room_r007_poker_category(gh_r007_poker_native *p, unsigned category)
{
  for (unsigned i = 20; i < 28; ++i)
    gh_custom_id_color_reset_002d6948(&p->custom[i]);
  gh_custom_id_work *w = &p->custom[28];
  gh_custom_id_color_reset_002d6948(w);
  gh_custom_id_offset_y_002d66f8(w, 0);
  gh_custom_id_display_002d6490(w, 0);
  if (category < 8) {
    gh_custom_id_work *label = &p->custom[20 + category];
    gh_custom_id_color_lerp_002d68d8(label, label->entry->color_base, 0x801351e1, 1);
    gh_custom_id_color_loop_002d6910(w, 0x50606060, 0x80a0a0a0, 3);
    gh_custom_id_offset_y_002d66f8(w, (int32_t)(17 * category));
    gh_custom_id_display_002d6490(w, 1);
  }
}
static int room_r007_poker_evaluate(gh_r007_native_state *r, uint32_t *pc)
{
  gh_poker_card cards[5];
  uint32_t flags[5];
  gh_poker_hand result;
  for (unsigned i = 0; i < 5; ++i) {
    gh_blackjack_card_slot *slot = room_r007_poker_slot(r, i);
    if (!slot) {
      *pc = 0x1dcda8;
      return 1;
    }
    uint32_t suit = u32(slot->object->view.bytes + 0x600), rank = u32(slot->object->view.bytes + 0x604);
    if (suit > 3 || rank > 12) {
      *pc = 0x1dcda8;
      return 1;
    }
    cards[i] = (gh_poker_card){(uint8_t)suit, (uint8_t)rank};
    flags[i] = slot->flags;
  }
  if (gh_poker_evaluate_flags_001dcda8(&r->poker.rules, cards, flags, &result)) {
    *pc = 0x1dcda8;
    return 1;
  }
  for (unsigned i = 0; i < 5; ++i)
    r->cards[r->poker.hand[i]].flags = flags[i];
  r->poker.category = (uint8_t)result.category;
  return 0;
}
static int room_r007_poker_reveal(gh_game_services *s, int exchange, uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  gh_r007_poker_native *p = &r->poker;
  while (p->flip_cursor < 5) {
    unsigned i = p->flip_cursor;
    gh_blackjack_card_slot *slot = room_r007_poker_slot(r, i);
    if (!slot) {
      *pc = 0x1d6dd0;
      return 1;
    }
    if (room_r007_poker_card_sound(s, i, 1, pc))
      return 1;
    if (!exchange || !(slot->flags & 2u)) {
      if (!(slot->flags & (8u | 16u)))
        slot->flags |= 16u;
    }
    ++p->flip_cursor;
  }
  p->flip_cursor = 0;
  ++p->substate;
  return 0;
}
static int room_r007_poker_slide(gh_r007_native_state *r, unsigned i, uint32_t *pc)
{
  gh_blackjack_card_slot *slot = room_r007_poker_slot(r, i);
  if (!slot || r->poker.timer < 0 || r->poker.timer > 10) {
    *pc = 0x1d86a4;
    return 1;
  }
  fenv_t prior;
  if (feholdexcept(&prior)) {
    *pc = 0x1d86a4;
    return 1;
  }
  int failed = fesetround(FE_TONEAREST);
  volatile float t = (10.0f - (float)r->poker.timer) / 10.0f;
  float x = gh_custom_id_lerp(room_r007_float(0x3e73b646), room_r007_poker_x(i), t);
  float y = gh_custom_id_lerp(room_r007_float(0x3e3c6a7f), room_r007_float(0x3cc49ba6), t);
  if (fesetenv(&prior) || failed) {
    *pc = 0x1d86a4;
    return 1;
  }
  memcpy(slot->object->view.alias_f0, &x, 4);
  memcpy(slot->object->view.alias_f0 + 4, &y, 4);
  return 0;
}
static int room_r007_poker_deal_continue(gh_game_services *s, uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  gh_r007_poker_native *p = &r->poker;
  if (p->substate >= 2 && p->substate <= 6) {
    unsigned i = p->substate - 2;
    if (room_r007_poker_slide(r, i, pc))
      return 1;
    if (p->timer) {
      --p->timer;
      return 0;
    }
    if (i < 4) {
      gh_blackjack_card_slot *slot = room_r007_poker_slot(r, i + 1);
      if (!slot) {
        *pc = 0x1d864c;
        return 1;
      }
      w32(slot->object->view.bytes + 0x250, u32(slot->object->view.bytes + 0x250) & ~2u);
      if (room_r007_poker_card_sound(s, i + 1, 0, pc))
        return 1;
      p->timer = 10;
    }
    ++p->substate;
    return 0;
  }
  if (p->substate == 7)
    return room_r007_poker_reveal(s, 0, pc);
  if (p->substate == 8) {
    for (unsigned i = 0; i < 5; ++i) {
      gh_blackjack_card_slot *slot = room_r007_poker_slot(r, i);
      if (!slot) {
        *pc = 0x1d8ad8;
        return 1;
      }
      if (!(slot->flags & 8u))
        return 0;
    }
    ++p->substate;
    return 0;
  }
  if (p->substate == 9) {
    p->help_state = 6;
    p->state = 6;
    p->substate = 0;
    return 0;
  }
  *pc = 0x1d8480;
  return 1;
}
static void room_r007_poker_select_y(gh_r007_native_state *r, int selected)
{
  float y = room_r007_float(0x3cc49ba6);
  for (unsigned i = 0; i < 5; ++i) {
    gh_blackjack_card_slot *slot = room_r007_poker_slot(r, i);
    if (slot)
      memcpy(slot->object->view.alias_f0 + 4, &y, 4);
  }
  if (selected) {
    gh_blackjack_card_slot *slot = room_r007_poker_slot(r, r->poker.selected);
    if (slot) {
      volatile float raised = y + room_r007_float(0x3c23d70a);
      float v = raised;
      memcpy(slot->object->view.alias_f0 + 4, &v, 4);
    }
  }
}
static int room_r007_poker_queue(gh_r007_poker_native *p, unsigned cue, uint32_t *pc)
{
  if (p->queue_count >= 3) {
    *pc = 0x2cb8a0;
    return 1;
  }
  p->queue[p->queue_count++] = (uint16_t)cue;
  return 0;
}
static int room_r007_poker_hold(gh_game_services *s, uint64_t press, uint64_t repeat, uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  gh_r007_poker_native *p = &r->poker;
  if (!p->substate) {
    p->selected = 0;
    room_r007_poker_group(p, 3, 1);
    room_r007_poker_pulse(p, 3, 0);
    if (room_r007_poker_evaluate(r, pc))
      return 1;
    for (unsigned i = 0; i < 5; ++i) {
      gh_blackjack_card_slot *slot = room_r007_poker_slot(r, i);
      room_r007_poker_winning(p, i, (slot->flags & 4u) != 0);
      room_r007_poker_hold_mark(p, i, 1);
    }
    room_r007_poker_cursor(p, 0, 1);
    p->cursor_live = 1;
    p->cursor_phase = 0;
    gh_custom_id_offset_y_002d66f8(&p->custom[72], -8);
    room_r007_poker_select_y(r, 1);
    if (p->category < 8)
      room_r007_poker_category(p, p->category);
    p->substate = 1;
    return 0;
  }
  if (p->substate == 1) {
    int moved = 0;
    if (repeat & UINT64_C(0x8800004000000)) {
      p->selected = (uint8_t)((p->selected + 1) % 5);
      moved = 1;
    } else if (repeat & UINT64_C(0x4400008000000)) {
      p->selected = (uint8_t)((p->selected + 4) % 5);
      moved = 1;
    }
    if (moved) {
      for (unsigned i = 0; i < 5; ++i)
        if (r->cards[p->hand[i]].flags & 4u)
          gh_custom_id_offset_y_002d66f8(&p->custom[72 + i], 0);
      gh_custom_id_offset_y_002d66f8(&p->custom[72 + p->selected], -8);
      room_r007_poker_cursor(p, p->selected, 1);
      room_r007_poker_select_y(r, 1);
      if (room_r007_poker_queue(p, 0x15f, pc))
        return 1;
    }
    if (repeat & UINT64_C(0x2200002000000)) {
      for (unsigned i = 0; i < 5; ++i)
        if (r->cards[p->hand[i]].flags & 4u)
          gh_custom_id_offset_y_002d66f8(&p->custom[72 + i], 0);
      room_r007_poker_select_y(r, 0);
      room_r007_poker_cursor(p, p->selected, 0);
      room_r007_poker_group(p, 3, 0);
      room_r007_poker_pulse(p, 3, 1);
      ++p->substate;
      return room_r007_poker_queue(p, 0x15f, pc);
    }
    if (press & UINT64_C(0x10000000)) {
      gh_blackjack_card_slot *slot = room_r007_poker_slot(r, p->selected);
      if (!slot) {
        *pc = 0x1d9130;
        return 1;
      }
      slot->flags ^= 2u;
      room_r007_poker_hold_mark(p, p->selected, (slot->flags & 2u) ? 2 : 1);
      return room_r007_poker_queue(p, 0x15e, pc);
    }
    return 0;
  }
  if (p->substate == 2) {
    if (repeat & UINT64_C(0x1100001000000)) {
      for (unsigned i = 0; i < 5; ++i)
        if (r->cards[p->hand[i]].flags & 4u)
          gh_custom_id_offset_y_002d66f8(&p->custom[72 + i], 0);
      gh_custom_id_offset_y_002d66f8(&p->custom[72 + p->selected], -8);
      room_r007_poker_select_y(r, 1);
      room_r007_poker_cursor(p, p->selected, 1);
      room_r007_poker_group(p, 3, 1);
      room_r007_poker_pulse(p, 3, 0);
      --p->substate;
      return room_r007_poker_queue(p, 0x15f, pc);
    }
    if (press & UINT64_C(0x10000000)) {
      for (unsigned i = 0; i < 5; ++i) {
        room_r007_poker_winning(p, i, 0);
        room_r007_poker_hold_mark(p, i, 0);
      }
      room_r007_poker_select_y(r, 0);
      room_r007_poker_category(p, 255);
      room_r007_poker_pulse(p, 3, 0);
      room_r007_poker_cursor(p, 0, 0);
      p->selected = 0;
      uint32_t flags[5];
      for (unsigned i = 0; i < 5; ++i)
        flags[i] = r->cards[p->hand[i]].flags;
      uint8_t mask;
      if (gh_poker_replacement_mask_001d95e4(flags, &mask)) {
        *pc = 0x1d9404;
        return 1;
      }
      p->state = (uint8_t)gh_poker_exchange_state_001d9404(mask);
      p->substate = 0;
      p->replace_cursor = 0;
      return room_r007_poker_queue(p, 0x15e, pc);
    }
    return 0;
  }
  *pc = 0x1d8b98;
  return 1;
}
static int room_r007_poker_exchange(gh_game_services *s, uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  gh_r007_poker_native *p = &r->poker;
  if (!p->substate) {
    if (room_r007_poker_card_sound(s, 0, 0, pc))
      return 1;
    p->timer = 15;
    p->substate = 1;
    return 0;
  }
  if (p->substate == 1) {
    float amount = (15.0f - (float)p->timer) / 15.0f;
    for (unsigned i = 0; i < 5; ++i) {
      gh_blackjack_card_slot *slot = room_r007_poker_slot(r, i);
      if (!slot) {
        *pc = 0x1d955c;
        return 1;
      }
      if (!(slot->flags & 2u)) {
        volatile float x = room_r007_poker_x(i) - amount;
        float v = x;
        memcpy(slot->object->view.alias_f0, &v, 4);
      }
    }
    if (p->timer) {
      --p->timer;
      return 0;
    }
    ++p->substate;
    return 0;
  }
  if (p->substate == 2) {
    while (p->replace_cursor < 5) {
      unsigned i = p->replace_cursor;
      gh_blackjack_card_slot *slot = room_r007_poker_slot(r, i);
      if (!slot) {
        *pc = 0x1d95e4;
        return 1;
      }
      if (!(slot->flags & 2u)) {
        uint32_t flags[52], word;
        unsigned n = 0, id = 52;
        for (unsigned j = 0; j < 52; ++j) {
          flags[j] = r->cards[j].flags;
          n += (flags[j] & 1u) != 0;
        }
        if (!n) {
          *pc = 0x1dbe18;
          return 1;
        }
        if (gh_game_mt_next_0030f348(&s->b.init->random, &word)) {
          *pc = 0x31cfe0;
          return 1;
        }
        uint32_t seed = s->b.init->world_time +
                        (uint32_t)(gh_core_save_get_gold_001fa710(s->b.save, s->b.work) / 100) + word;
        if (gh_poker_take_available_001dbe18(flags, seed % n, &id) != 1) {
          *pc = 0x1dbe18;
          return 1;
        }
        r->cards[id].flags = flags[id] & ~8u;
        p->hand[i] = (uint8_t)id;
        gh_om_object *o = r->cards[id].object;
        w32(o->view.bytes + 0x104, 0x40490fdb);
        w32(o->view.bytes + 0x250, u32(o->view.bytes + 0x250) | 2u);
        const float deck[4] = {0.238f, 0.184f, 0, 1};
        if (room_r007_card_position(o, deck, pc))
          return 1;
      }
      ++p->replace_cursor;
    }
    p->help_state = 0;
    ++p->substate;
    return 0;
  }
  if (p->substate >= 3 && p->substate <= 12) {
    unsigned i = (p->substate - 3) / 2;
    gh_blackjack_card_slot *slot = room_r007_poker_slot(r, i);
    if (!slot) {
      *pc = 0x1d9680;
      return 1;
    }
    if (p->substate & 1u) {
      if (!(slot->flags & 2u)) {
        w32(slot->object->view.bytes + 0x250, u32(slot->object->view.bytes + 0x250) & ~2u);
        if (room_r007_poker_card_sound(s, i, 0, pc))
          return 1;
        p->timer = 10;
      } else if (p->substate == 3)
        p->timer = 10;
      ++p->substate;
      return 0;
    }
    if (!(slot->flags & 2u)) {
      if (room_r007_poker_slide(r, i, pc))
        return 1;
      if (p->timer) {
        --p->timer;
        return 0;
      }
    }
    if (i == 4)
      p->timer = 10;
    ++p->substate;
    return 0;
  }
  if (p->substate == 13)
    return room_r007_poker_reveal(s, 1, pc);
  if (p->substate == 14) {
    for (unsigned i = 0; i < 5; ++i) {
      gh_blackjack_card_slot *slot = room_r007_poker_slot(r, i);
      if (!slot) {
        *pc = 0x1d9bf4;
        return 1;
      }
      if (!(slot->flags & 8u))
        return 0;
    }
    p->help_state = 6;
    p->state = 8;
    p->substate = 0;
    return 0;
  }
  *pc = 0x1d94d0;
  return 1;
}
static int room_r007_poker_result_entry(gh_game_services *s, uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  gh_r007_poker_native *p = &r->poker;
  if (p->state == 8) {
    if (!p->substate) {
      if (room_r007_poker_evaluate(r, pc))
        return 1;
      if (p->category < 8)
        room_r007_poker_category(p, p->category);
      p->substate = 1;
    }
    if (p->category < 8) {
      if (!s->b.sound_control) {
        *pc = 0x2d0ab8;
        return 1;
      }
      s->b.sound_control->bgm_state_13c = 2;
      p->state = 9;
    } else {
      if (!s->b.bgm_requests) {
        *pc = 0x2d1610;
        return 1;
      }
      if (gh_bgm_event_start_002d1610(s->b.bgm_requests, 0x28, 0, 0)) {
        *pc = gh_bgm_requests_frontier(s->b.bgm_requests);
        return 1;
      }
      p->state = 10;
    }
    p->substate = 0;
    return 0;
  }
  if (p->state == 9 && !p->substate) {
    if (gh_poker_award_001d9dd0(&p->rules, p->category, r->wager.amount, &p->award) != 1) {
      *pc = 0x1d9dd0;
      return 1;
    }
    p->timer = 60;
    p->substate = 1;
    return 0;
  }
  if (p->state == 9 && p->substate == 1) {
    if (p->timer) {
      --p->timer;
      return 0;
    }
    *pc = 0x1de5f8;
    return 1; /* Native win panel precedes choice/payment; no free award. */
  }
  *pc = p->state == 10 ? 0x1da158 : 0x1d9d28;
  return 1;
}
#include "game_services_r007_poker_result_native.inc"
