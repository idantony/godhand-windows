/* This fixture needs the sampled end of ACC/AD4. Verify its CORE B4
 * cues locally while leaving audio output to the voice tests. */
static gh_actor_motion_status r104_drop_cue(void *context, const gh_motion_sound_request *q,
                                            uint32_t *handle, uint32_t *pc)
{
  const gh_actor_motion *m = context;
  C(q->model == m->b.model && q->actor == &m->b.model->root && q->sequence_owner == m &&
    gh_actor_motion_bound_r104_square_death(m) && !q->bank && q->program == 0xb4);
  *handle = 0;
  *pc = 0;
  return GH_ACTOR_MOTION_OK;
}
/* Continue the existing genuine R104 boss/death-C1 fixture only. */
static void check_r104_retained_pity(gh_enemy_actor *enemy, const gh_title_player_view *player,
                                     const uint8_t *elf, size_t en)
{
  gh_enemy_entry *e = &enemy->entry;
  gh_actor_motion *m = &enemy->motion.motion;
  gh_game_init_state *init = e->b.init;
  uint8_t *p = e->object.view.bytes;
  const size_t n = e->object.view.size;
  uint8_t *base = malloc(n), *paused = malloc(n);
  C(base && paused);
  memcpy(base, p, n);
  const gh_actor_motion issued = *m;
  const gh_object_view resource = e->resource;
  const gh_game_mt old_random = init->random;
  const uint32_t old_pity = rd(init->enemies + 0x534);
  C(gh_actor_motion_bound_r104_square_death(m) && !r104_wall_short(p + 0x54a) && init->continue_count < 4);
  m->b.sound = r104_drop_cue;
  m->b.sound_context = m;
  int ended = 0;
  uint32_t pc = 0;
  for (unsigned tick = 0; tick < 160 && !ended; tick++)
    C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc));
  C(ended && p[0x436] && gh_actor_motion_r104_wall_call(m, 5));
  /* The original 25EBA4 end branch changes 0200 to 0202 without
  * replacing this C1. Enter its next dispatch, not a fabricated selected
  * fallback phase, item, or MT word. Start with the ordinary pity0. */
  wr(p + 0x2f4, 0x202);
  wr(p + 0x560, 0xffff);
  wr(p + 0x16d4, 0x08001000);
  wr(init->enemies + 0x534, 0);
  const unsigned difficulty = e->b.save.bytes[0x1f];
  const unsigned modulus = difficulty != 2 && (difficulty == 0 || init->continue_count >= 4) ? 40 : 50;
  gh_game_mt expected = {0};
  unsigned seed;
  for (seed = 1; seed < 100000; seed++) {
    uint32_t a, b, c;
    gh_game_mt_seed_0030f2b0(&expected, seed);
    C(!gh_game_mt_next_0030f348(&expected, &a) && !gh_game_mt_next_0030f348(&expected, &b) &&
      !gh_game_mt_next_0030f348(&expected, &c));
    /* Interior bounds avoid float threshold ties: natural pity success,
   * original 3E2 choice, then no currency replacement at 292804. */
    if (a % modulus == 0 && (double)b / 4294967296.0 > .86 && (double)b / 4294967296.0 < .89 &&
        (double)c / 4294967296.0 < .70)
      break;
  }
  C(seed < 100000);
  gh_game_mt_seed_0030f2b0(&init->random, seed);
  gh_enemy202_move drop = {.stage = 8, .player_aux_698_known = 1};
  const gh_actor_motion_status status = gh_enemy202_move_00208be0(&drop, enemy, player, elf, en);
  if (drop.frontier != 0x30fa98)
    fprintf(stderr, "R104 pity seed%u status%u pc%X phase%u state%X item%X rng%u/%u\n", seed, status,
            drop.frontier, drop.death_fade_phase, rd(p + 0x2f4), drop.death_item, init->random.index,
            expected.index);
  C(status == GH_ACTOR_MOTION_UNSUPPORTED && drop.frontier == 0x30fa98 && drop.death_fade_phase == 13 &&
    drop.death_drop_registered && drop.death_item == 0x3e2 && drop.death_drop.selected_kind == 0x3e2 &&
    rd(p + 0x2f4) == 0x50202 && (rd(p + 0x16d4) & 0x101002u) == 0x1002 && !rd(init->enemies + 0x534) &&
    !memcmp(&init->random, &expected, sizeof(expected)) &&
    gh_enemy202_move_has_selected_fallback_drop(&drop, enemy, 0x3e2));
  const gh_actor_motion genuine = *m;
  memcpy(paused, p, n);
  for (unsigned bad = 0; bad < 7; bad++) {
    if (!bad)
      m->original_call.candidate_offset++;
    if (bad == 1)
      m->original_call.release_previous = 0;
    if (bad == 2)
      e->resource.source.generation++;
    if (bad == 3)
      wr(p + 0x16d4, rd(p + 0x16d4) ^ 0x1000);
    if (bad == 4)
      wr(p + 0x16d4, rd(p + 0x16d4) | 0x100000);
    if (bad == 5)
      p[0x2f6] = 6;
    if (bad == 6)
      m->original_call.model = NULL;
    C(!gh_enemy202_move_has_selected_fallback_drop(&drop, enemy, 0x3e2) &&
      !memcmp(&init->random, &expected, sizeof(expected)));
    *m = genuine;
    e->resource = resource;
    memcpy(p, paused, n);
  }
  for (unsigned retry = 0; retry < 2; retry++) {
    C(gh_enemy202_move_00208be0(&drop, enemy, player, elf, en) == status && drop.frontier == 0x30fa98 &&
      !memcmp(paused, p, n) && !memcmp(&init->random, &expected, sizeof(expected)) &&
      gh_enemy202_move_has_selected_fallback_drop(&drop, enemy, 0x3e2));
  }
  memcpy(p, base, n);
  *m = issued;
  e->resource = resource;
  init->random = old_random;
  wr(init->enemies + 0x534, old_pity);
  free(paused);
  free(base);
  puts(
      "PASS R104 retained ACC/AD4 natural pity0 success ->3E2/factory boundary, three exact MT draws, seven owner/flags refusals and stable retry");
}
