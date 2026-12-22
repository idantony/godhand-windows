/* Original437150[21F-202] ->21C7B8. Shared cEm00 invocation,
 * with real 61/77 lifetime and exact own MD0. No room/vtable-only bypass. */
static int r703_em1f_attack_pair(const gh_enemy202_move *s, const uint8_t *p)
{
  static const uint16_t rows[] = {0x3514, 0x3520, 0x352c, 0x3564, 0x35ac};
  return completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
         bound_attack_pair(s, rows, sizeof(rows) / sizeof(*rows));
}
static int r703_em1f_attack_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  const gh_enemy_entry *e = s ? s->runtime.entry : NULL;
  if (!e || !e->b.work || e->b.work->room != 0x703 || e->request.object_kind != 0x21f ||
      word(p + 0x564) != 0x21f || !gh_enemy_entry_is_em1f_combatant(e) ||
      !registered_stage6_owner(s, p) || s->pending_ai_pc != 0x21a538 || p[0x17c3] > 1 || word(p + 0x6ec) ||
      word(p + 0x6f0) || word(p + 0x704) || s->runtime.timers->held || s->runtime.timers->loose ||
      e->initialize.model.occurrence || !e->initialize.effect_bank.bytes ||
      !e->initialize.second_effect_bank.bytes)
    return 0;
  const int pair = r703_em1f_attack_pair(s, p);
  if (post)
    return pair;
  if (half(p + 0x2f4) != 0x1500 || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  if (p[0x2f6] || s->substate67_stage == 168)
    return pair;
  if (s->substate67_stage == 161 && s->substate67_motion.active) {
    const unsigned row = s->reaction_resource_offset, delta = s->substate67_phase;
    if ((row != 0x3514 && row != 0x3520 && row != 0x352c && row != 0x3564 && row != 0x35ac) ||
        (delta != 4 && delta != 8))
      return 0;
    return gh_actor_motion_matches_pending_enemy_call(e, &s->substate67_motion, s->runtime.motion, row,
                                                      row + delta, 0, 10, 2u * p[0x17c3], 1);
  }
  if (pair)
    return (half(p + 0x3ac) & 0x10u) != 0;
  return (!s->substate67_stage || s->substate67_stage == 160) &&
         completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
         /*2147D0 can choose15/16 before its sidestep MOT ends. The
          * original343C/3444 C1 remains the caller until this bind. */
         (bound_recovery_row(s, 0x3418) || bound_recovery_row(s, 0x3420) || bound_recovery_row(s, 0x3430) ||
          bound_recovery_row(s, 0x343c) || bound_recovery_row(s, 0x3444));
}
static void r703_em1f_hand(uint8_t *p, unsigned off, unsigned power, unsigned shape, int special,
                           unsigned timer)
{
  put(p + off, shape);
  put(p + off + 4, power);
  put(p + off + 8, 0x37);
  put(p + off + 12, (uint32_t)special);
  put_half(p + off + 16, (uint16_t)timer);
}
static gh_actor_motion_status r703_em1f_select_attack(gh_enemy202_move *s, uint8_t *p)
{
  const unsigned heat = heat_category(s);
  uint32_t draw = 0;
  unsigned row, ticks;
  if (!heat || heat > 5 || !r703_em1f_attack_owner(s, p, 0))
    return stop(s, 0x21c7b8, GH_ACTOR_MOTION_UNSUPPORTED);
  /* GiveAll20/0/37 is the actual21A604 default, followed by original
  * per-hand overrides. The action arm draws no random number. */
  stamp19_attack_parameters(p, 20, 0, 0x37);
  if (word(p + 0x16d4) & 0x100000u) {
    r703_em1f_hand(p, 0x1870, 20, 0x1a, 0, 0xf0);
    r703_em1f_hand(p, 0x1884, 20, 0x1a, 0, 0xf0);
    row = 0x35ac;
    ticks = 20;
  } else {
    if (gh_game_mt_next_0030f348(&s->runtime.entry->b.init->random, &draw))
      return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
    switch (draw & 3u) {
    case 0:
    case 1:
      r703_em1f_hand(p, 0x1870, 50, 0x16, 0, 0xf0);
      r703_em1f_hand(p, 0x1884, 50, 0x16, 0, 0xf0);
      row = (draw & 3u) ? 0x3520 : 0x3514;
      ticks = 20;
      break;
    case 2:
      r703_em1f_hand(p, 0x1870, 35, 0x16, 0, 0xf0);
      r703_em1f_hand(p, 0x1884, 35, 0x1a, 0, 0xf0);
      row = 0x352c;
      ticks = 40;
      break;
    default:
      r703_em1f_hand(p, 0x1870, 20, 0, -1, 0);
      r703_em1f_hand(p, 0x1884, 40, 0x1a, 0, 0xf0);
      row = 0x3564;
      ticks = 40;
      break;
    }
  }
  static const float factors[] = {0, .75f, .8f, .9f, .9f, 1};
  fenv_t env;
  if (!set_round(&env, FE_TOWARDZERO))
    return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
  const uint32_t tracking = (uint32_t)mul((float)ticks, factors[heat]);
  if (fesetenv(&env))
    return stop(s, 0x21f648, GH_ACTOR_MOTION_CALLEE);
  put(p + 0x5f0, tracking);
  put(p + 0x5f4, 0);
  put(p + 0x5fc, 0);
  put(p + 0x604, 0);
  put(p + 0x608, 0x3f800000u);
  put(p + 0x60c, 0);
  p[0x1864] = 0;
  s->reaction_resource_offset = (uint16_t)row;
  s->substate67_phase = heat == 5 ? 8 : 4;
  return GH_ACTOR_MOTION_OK;
}

/* Original s5 EST member is determined by the issued pair, not current Heat. */
static unsigned r703_em1f_effect_group(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r703_em1f_attack_pair(s, p))
    return 0;
  const unsigned row = s->reaction_resource_offset, delta = s->substate67_phase;
  const gh_actor_motion *m = s->runtime.motion;
  const gh_object_view *r = &s->runtime.entry->resource;
  if ((delta != 4 && delta != 8) || row + 12 > r->file_extent || m->motion.offset != word(r->bytes + row) ||
      m->sequence_offset != word(r->bytes + row + delta))
    return 0;
  unsigned group = row == 0x3514   ? 2
                   : row == 0x3520 ? 4
                   : row == 0x352c ? 6
                   : row == 0x3564 ? 15
                   : row == 0x35ac ? 25
                                   : 0;
  return group ? group + (delta == 8) : 0;
}
int gh_enemy_r703_attack_effect_request(const gh_actor_model *model, const gh_effect_create_call *c)
{
  if(r703_phase4_effect_request(model,c))return 1;
  if(r703_em1f_split_effect_request(model,c))return 1;
  if (!model || !gh_enemy_entry_model_has_registered_resource(model) || !model->enemy_entry)
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_enemy202_move *s = e->reaction_move;
  const uint8_t *p = e->object.view.bytes;
  if (!s || s->runtime.entry != e || s->runtime.motion != model->motion_owner ||
      !((s->substate67_stage == 168 && r703_em1f_attack_owner(s,p,0)) ||
        (s->substate67_stage == 219 && r703_em1f_combo_owner(s,p))) || &s->death_effect_create != c ||
      !c->active || c->identity != c)
    return 0;
  const unsigned group = s->substate67_stage==219?r703_em1f_combo_group(s,p):r703_em1f_effect_group(s, p);
  return group && c->request.bank == 0x77 && c->request.index == group &&
         c->request.actor == &e->object.view && !c->request.mode && c->request.selector == -1 &&
         c->configuration_model == model &&
         c->configuration_nested_scale == ((half(p + 0x434) & 2u) ? word(p + 0x114) : 0x3f800000u) &&
         c->configuration_nested_flags == ((half(p + 0x434) & 2u) ? 0x80u : 0u) &&
         !c->configuration_nested_group && !c->attachment_selector && word(p + 0x574) == 2 &&
         !half(p + 0x570);
}

/* 260B30's 16/1A profiles are 261994/261B68 boxes, not the
 * default Give box. Authenticate both authored hand records on birth. */
static int r703_em1f_give_is_bound(const gh_enemy202_move *s, const uint8_t *p, unsigned params)
{
  /*245E24 binds3544 without rewriting1870/1884;246024 consumes
   * those retained records through the same original260B30 dispatch.
   * Admit only complete pairs actually authored by21C7B8/22116C.
   * In particular do not substitute a new profile or normalize its damage. */
  if ((params == 0x1870 || params == 0x1884) && s->substate67_stage == 247 && word(p + 0x2f4) == 0x58b00u &&
      !p[0x1864] && r703_phase4_pair(s, p)) {
    static const struct {
      uint8_t profile[2], power[2], give[2];
      uint32_t target[2];
      uint16_t cue[2];
    } retained[] = {{{0x16, 0x16}, {50, 50}, {0x37, 0x37}, {0, 0}, {0xf0, 0xf0}},
                    {{0x16, 0x1a}, {35, 35}, {0x37, 0x37}, {0, 0}, {0xf0, 0xf0}},
                    {{0, 0x1a}, {20, 40}, {0x37, 0x37}, {UINT32_MAX, 0}, {0, 0xf0}},
                    {{0x1a, 0x1a}, {20, 20}, {0x37, 0x37}, {0, 0}, {0xf0, 0xf0}},
                    {{0x18, 0x18}, {20, 30}, {0x37, 0x3e}, {0, 0}, {0xf0, 0xf0}},
                    {{0x16, 0x17}, {20, 30}, {0x37, 0x3e}, {0, 0}, {0xf0, 0xf0}}};
    for (unsigned row = 0; row < sizeof(retained) / sizeof(*retained); row++) {
      unsigned matched = 0;
      for (unsigned hand = 0; hand < 2; hand++) {
        const unsigned off = 0x1870 + 20 * hand;
        matched += word(p + off) == retained[row].profile[hand] &&
                   word(p + off + 4) == retained[row].power[hand] &&
                   word(p + off + 8) == retained[row].give[hand] &&
                   word(p + off + 12) == retained[row].target[hand] &&
                   half(p + off + 16) == retained[row].cue[hand];
      }
      if (matched == 2)
        return 1;
    }
    return 0;
  }

  if ((params == 0x1870 || params == 0x1884) && word(p + 0x2f4) == 0x11600u &&
      r703_em1f_combo_owner(s, p)) {
    const gh_object_view *r = &s->runtime.entry->resource;
    const gh_actor_motion *m = s->runtime.motion;
    const int first = m->motion.offset == word(r->bytes + 0x3550);
    for (unsigned hand = 0; hand < 2; hand++) {
      const unsigned off = 0x1870 + 20 * hand, profile = first ? 0x18 : (hand ? 0x17 : 0x16);
      if (word(p + off) != profile || word(p + off + 4) != (hand ? 30u : 20u) ||
          word(p + off + 8) != (hand ? 0x3eu : 0x37u) || word(p + off + 12) || half(p + off + 16) != 0xf0)
        return 0;
    }
    return 1;
  }
  if ((params != 0x1870 && params != 0x1884) || !r703_em1f_attack_owner(s, p, 1) ||
      word(p + 0x2f4) != 0x11500u)
    return 0;
  const gh_object_view *r = &s->runtime.entry->resource;
  const gh_actor_motion *m = s->runtime.motion;
  static const uint16_t rows[] = {0x3514, 0x3520, 0x352c, 0x3564, 0x35ac};
  unsigned row = 99;
  for (unsigned i = 0; i < 5; i++)
    if (m->motion.offset == word(r->bytes + rows[i]) &&
        (m->sequence_offset == word(r->bytes + rows[i] + 4) ||
         m->sequence_offset == word(r->bytes + rows[i] + 8))) {
      row = i;
      break;
    }
  if (row == 99)
    return 0;
  for (unsigned hand = 0; hand < 2; hand++) {
    const unsigned off = 0x1870 + 20 * hand;
    const unsigned power = row < 2 ? 50 : row == 2 ? 35 : row == 3 ? (hand ? 40 : 20) : 20;
    const unsigned profile = row < 2    ? 0x16
                             : row == 2 ? (hand ? 0x1a : 0x16)
                             : row == 3 ? (hand ? 0x1a : 0)
                                        : 0x1a;
    const uint32_t special = row == 3 && !hand ? UINT32_MAX : 0;
    const unsigned timer = row == 3 && !hand ? 0 : 0xf0;
    if (word(p + off) != profile || word(p + off + 4) != power || word(p + off + 8) != 0x37 ||
        word(p + off + 12) != special || half(p + off + 16) != timer)
      return 0;
  }
  return 1;
}
