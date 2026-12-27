/* Shared production double-up payout and its original numeric UI helpers. */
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
static void room_r007_poker_double_amount(gh_game_services *s)
{
  gh_custom_id_integer_002d6548(&s->r007.poker.help_custom[15], (uint32_t)s->r007.wager.amount);
}
static int room_r007_poker_double_pay(gh_game_services *s, uint64_t press, unsigned panel, unsigned next,
                                      uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  gh_r007_poker_native *p = &r->poker;
  /* -1 is a retained successful ledger commit awaiting only the UI call.
   * The original gold operation is synchronous; do not repeat either its
   * balance mutation or HUD queue insertion when the UI dependency recovers. */
  if (p->payout_ticks >= 0) {
    uint32_t amount = 10;
    int complete = (press & UINT64_C(0x30000000)) || !p->payout_ticks;
    if (complete)
      amount = (uint32_t)p->payout_ticks * 10u;
    if (!gh_core_save_add_gold_001fa750(s->b.save, s->b.work, amount, 0)) {
      *pc = 0x1fa750;
      return 1;
    }
    if (!complete) {
      --p->payout_ticks;
      r->wager.amount -= 10;
      room_r007_poker_double_amount(s);
      return 0;
    }
    p->payout_ticks = -1;
    r->wager.amount = 0;
    room_r007_poker_double_amount(s);
  }
  if (room_r007_poker_double_panel(p, panel, 3, pc))
    return 1;
  p->payout_ticks = 0;
  p->timer = 30;
  p->substate = (uint8_t)next;
  return 0;
}
