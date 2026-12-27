/* Original1EA398..1EA7CC: choice -> 500-gold wager -> real confirm.
 * UI and wallet mutations are committed once before the retryable SE/fade. */
static int room_r007_origin(gh_game_services *, unsigned, uint32_t *);
enum {
  GH_DOGRACE_NONE,
  GH_DOGRACE_NAV,
  GH_DOGRACE_WAGER,
  GH_DOGRACE_QUIT,
  GH_DOGRACE_PLUS,
  GH_DOGRACE_MINUS,
  GH_DOGRACE_CONFIRM,
  GH_DOGRACE_EMPTY,
  GH_DOGRACE_BACK
};
static void room_r000_dograce_page(gh_game_services *s, unsigned wager)
{
  gh_custom_id_work *c = s->r000_race.custom;
  for (unsigned i = 0; i < 45; i++)
    if (i != 8)
      gh_custom_id_display_002d6490(c + i, 0);
  for (unsigned i = 0; i < 29; i++)
    if (i != 8)
      gh_custom_id_display_002d6490(c + i, 1);
  gh_custom_id_display_002d6490(c + 36, 1);
  gh_custom_id_display_002d6490(c + 37, 1);
  if (!wager) {
    const unsigned show[7] = {29, 43, 38, 39, 40, 41, 42};
    for (unsigned i = 0; i < 7; i++)
      gh_custom_id_display_002d6490(c + show[i], 1);
    (void)gh_custom_id_sine_x_002d67b0(c + 36, 3, 16);
    gh_custom_id_offset_reset_002d6870(c + 34);
    gh_custom_id_offset_reset_002d6870(c + 35);
  } else {
    const unsigned show[10] = {30, 44, 31, 32, 33, 34, 38, 39, 40, 41};
    for (unsigned i = 0; i < 10; i++)
      gh_custom_id_display_002d6490(c + show[i], 1);
    gh_custom_id_display_002d6490(c + 42, 1);
    gh_custom_id_display_002d6490(c + 35, 0);
    gh_custom_id_offset_reset_002d6870(c + 36);
    (void)gh_custom_id_sine_y_002d6838(c + 34, -3, 16);
    (void)gh_custom_id_sine_y_002d6838(c + 35, 3, 16);
  }
}
static void room_r000_dograce_wager_ui(gh_game_services *s, int32_t amount)
{
  gh_custom_id_work *c = s->r000_race.custom;
  uint8_t *p = s->r000_work.pointer;
  int32_t maximum = (int32_t)u32(p + 0x210 + 0x162c), shown = amount < maximum ? amount : maximum;
  gh_custom_id_integer_002d6548(c + 32, (uint32_t)shown);
  gh_custom_id_display_002d6490(c + 34, shown < maximum);
  gh_custom_id_display_002d6490(c + 35, shown > 0);
  gh_custom_id_integer_002d6548(c + 37, (uint32_t)gh_core_save_get_gold_001fa710(s->b.save, s->b.work));
}
static int room_r000_dograce_selected(gh_game_services *s, unsigned selected, uint32_t *pc)
{
  gh_r000_dograce_native *r = &s->r000_race;
  const uint8_t *a = gh_elf_file_span(s->b.boot_elf, s->b.boot_elf_bytes, 0x42bd40, 20),
                *b = gh_elf_file_span(s->b.boot_elf, s->b.boot_elf_bytes, 0x42bd58, 20);
  if (selected >= 5 || !a || !b || gh_dograce_hash(a, 20) != UINT64_C(0x089541a944174a72) ||
      gh_dograce_hash(b, 20) != UINT64_C(0xba605f7877dc5a22)) {
    *pc = 0x1ecf30;
    return 1;
  }
  for (unsigned i = 0; i < 5; i++) {
    gh_om_object *o = r->dogs[i];
    if (o && (!o->initialization || gh_om371_registered_owner(&o->initialization->model, NULL) != o ||
              u32((uint8_t *)s->r000_work.pointer + 0x5c + i * 64) != o->handle)) {
      *pc = 0x1ea448;
      return 1;
    }
  }
  w32((uint8_t *)s->r000_work.pointer + 0x1b4, selected);
  for (unsigned i = 0; i < 5; i++) {
    gh_om_object *o = r->dogs[i];
    if (o) {
      uint32_t flags = u32(o->view.bytes + 0x250);
      w32(o->view.bytes + 0x250, i == selected ? flags & ~2u : flags | 2u);
    }
  }
  /*2D6658 changes absolute Y; it does not replace the X sine offset. */
  r->entries[0]->pos_y = (float)(int32_t)u32(a + selected * 4);
  r->entries[36]->pos_y = (float)(int32_t)u32(b + selected * 4);
  *pc = 0;
  return 0;
}
static int room_r000_dograce_control_fade(gh_game_services *s, uint32_t *pc)
{
  uint8_t *w = (uint8_t *)s->b.work;
  gh_screen_fade_context fade = {s->b.display->screen_width, s->b.display->gs_y_origin, u32(w + 0x564),
                                 u32(w + 0x5e0)};
  if (gh_screen_fade_start_00307208(s->b.fade, &fade, 0, 10, 0, 0, 0xff000000, 15)) {
    *pc = 0x307208;
    return 1;
  }
  return 0;
}
static int room_r000_dograce_bet_control(gh_game_services *s, unsigned sub, uint32_t *pc)
{
  gh_r000_dograce_native *r = &s->r000_race;
  uint8_t *p = s->r000_work.pointer;
  const uint8_t *code = gh_elf_file_span(s->b.boot_elf, s->b.boot_elf_bytes, 0x1ea398, 0x458);
  if (!code || gh_dograce_hash(code, 0x458) != UINT64_C(0x6a9b997369bea9d8) || !s->b.save.bytes ||
      s->b.save.size < 0x68 || !s->b.fade || !s->b.display || r->panel != 3 ||
      !s->r000_hall.id[0].initialized || s->r000_hall.id[0].entry_count != 45) {
    *pc = 0x1ea398;
    return 1;
  }
  int live = 0;
  gh_id_base *base = &s->r000_hall.id[0];
  if (!s->b.runtime || !*s->b.runtime || base->resource_number != 0x14 || base->id ||
      gh_id_runtime_base_is_live(*s->b.runtime, base, &live) || !live || u32(p + 0x1b4) >= 5) {
    *pc = 0x1ea398;
    return 1;
  }
  for (unsigned i = 0; i < 45; i++) {
    uintptr_t at = (uintptr_t)r->entries[i], first = (uintptr_t)base->entries;
    if (!r->entries[i] || r->custom[i].entry != r->entries[i] || at < first ||
        at - first >= 45 * sizeof(*base->entries) || (at - first) % sizeof(*base->entries)) {
      *pc = 0x2d5da8;
      return 1;
    }
  }
  if (!r->control_phase) {
    uint64_t press, repeat;
    memcpy(&press, (uint8_t *)s->b.work + 0x1a0, 8);
    memcpy(&repeat, (uint8_t *)s->b.work + 0x1b0, 8);
    int32_t amount = (int32_t)u32(p + 0x1b8), maximum = (int32_t)u32(p + 0x1bc);
    if ((sub != 2 && sub != 4) || amount < 0 || maximum < 0 || amount > maximum) {
      *pc = 0x1ea398;
      return 1;
    }
    if (sub == 2 && (u32((uint8_t *)s->b.work + 0x58c) & 0x200u) && (repeat & UINT64_C(0x33000000000))) {
      if (!gh_core_save_add_gold_001fa750(s->b.save, s->b.work, 1000, 0)) {
        *pc = 0x1fa750;
        return 1;
      }
      gh_custom_id_integer_002d6548(r->custom + 37,
                                    (uint32_t)gh_core_save_get_gold_001fa710(s->b.save, s->b.work));
    }
    unsigned op = GH_DOGRACE_NONE;
    if (sub == 2) {
      if (repeat & UINT64_C(0x3300003000000)) {
        int32_t selected = (int32_t)u32(p + 0x1b4);
        if (selected < 0 || selected >= 5) {
          *pc = 0x1ea3e8;
          return 1;
        }
        if (repeat & UINT64_C(0x1100001000000)) {
          if (--selected < 0)
            selected = 4;
        } else if (repeat & UINT64_C(0x2200002000000)) {
          if (++selected >= 5)
            selected = 0;
        }
        r->control_next = (uint32_t)selected;
        op = GH_DOGRACE_NAV;
      } else if (press & UINT64_C(0x10000000))
        op = GH_DOGRACE_WAGER;
      else if (press & UINT64_C(0x20000000))
        op = GH_DOGRACE_QUIT;
    } else {
      if (repeat & UINT64_C(0x1100001000000)) {
        if (amount < maximum && gh_core_save_get_gold_001fa710(s->b.save, s->b.work) >= 500)
          op = GH_DOGRACE_PLUS;
      } else if (repeat & UINT64_C(0x2200002000000)) {
        if (amount > 0)
          op = GH_DOGRACE_MINUS;
      } else if (press & UINT64_C(0x10000000))
        op = amount > 0 ? GH_DOGRACE_CONFIRM : GH_DOGRACE_EMPTY;
      else if (press & UINT64_C(0x20000000))
        op = GH_DOGRACE_BACK;
    }
    if (!op) {
      *pc = 0;
      return 0;
    }
    r->control_op = (uint8_t)op;
    r->control_phase = 1;
  }
  unsigned op = r->control_op;
  if (r->control_phase == 1) {
    int32_t amount = (int32_t)u32(p + 0x1b8);
    if (op == GH_DOGRACE_NAV) {
      if (room_r000_dograce_selected(s, r->control_next, pc))
        return 1;
    } else if (op == GH_DOGRACE_WAGER)
      room_r000_dograce_page(s, 1);
    else if (op == GH_DOGRACE_QUIT) {
      if (room_r000_dograce_control_fade(s, pc))
        return 1;
    } else if (op == GH_DOGRACE_PLUS) {
      if (!gh_core_save_sub_gold_001fa870(s->b.save, s->b.work, 500)) {
        *pc = 0x1fa870;
        return 1;
      }
      amount += 500;
      w32(p + 0x1b8, (uint32_t)amount);
      room_r000_dograce_wager_ui(s, amount);
    } else if (op == GH_DOGRACE_MINUS) {
      if (!gh_core_save_add_gold_001fa750(s->b.save, s->b.work, 500, 0)) {
        *pc = 0x1fa750;
        return 1;
      }
      amount -= 500;
      w32(p + 0x1b8, (uint32_t)amount);
      room_r000_dograce_wager_ui(s, amount);
    } else if (op == GH_DOGRACE_CONFIRM) {
      if (!s->b.bgm_requests || gh_bgm_requests_battle_pause_002d1498(s->b.bgm_requests, 20.f)) {
        *pc = s->b.bgm_requests ? gh_bgm_requests_frontier(s->b.bgm_requests) : 0x2d1498;
        if (!*pc)
          *pc = 0x2d1498;
        return 1;
      }
    } else if (op == GH_DOGRACE_BACK) {
      if (!gh_core_save_add_gold_001fa750(s->b.save, s->b.work, (uint32_t)amount, 0)) {
        *pc = 0x1fa750;
        return 1;
      }
      w32(p + 0x1b8, 0);
      room_r000_dograce_wager_ui(s, 0);
    } else if (op != GH_DOGRACE_EMPTY) {
      *pc = 0x1ea398;
      return 1;
    }
    r->control_phase = 2;
  }
  if (r->control_phase == 2) {
    unsigned cue = (op == GH_DOGRACE_NAV || op == GH_DOGRACE_PLUS || op == GH_DOGRACE_MINUS) ? 0x15f
                   : (op == GH_DOGRACE_WAGER || op == GH_DOGRACE_CONFIRM)                    ? 0x15e
                                                                                             : 0x161;
    if (room_r007_origin(s, cue, pc))
      return 1;
    r->control_phase = 3;
  }
  if (r->control_phase == 3) {
    if (op == GH_DOGRACE_WAGER)
      w32(p + 8, 4);
    else if (op == GH_DOGRACE_QUIT)
      w32(p + 8, 3);
    else if (op == GH_DOGRACE_CONFIRM) {
      if (room_r000_dograce_control_fade(s, pc))
        return 1;
      w32(p + 8, 5);
    } else if (op == GH_DOGRACE_BACK) {
      room_r000_dograce_page(s, 0);
      w32(p + 8, 2);
    }
    r->control_phase = r->control_op = 0;
  }
  *pc = 0;
  return 0;
}
