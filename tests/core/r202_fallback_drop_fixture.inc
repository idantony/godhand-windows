/* Existing genuine ACC/AD4 terminal C1, same native retained boss owner.
 * Control only the pre-drop phase/consumed-bit, pity input and MT seed. */
static void check_r202_fallback_drop(gh_enemy_actor *a, const gh_title_player_view *player, const void *elf,
                                     size_t elf_size)
{
  gh_enemy_entry *e = &a->entry;
  gh_actor_motion *m = &a->motion.motion;
  uint8_t *p = e->object.view.bytes;
  gh_game_init_state *init = e->b.init;
  const size_t bytes = e->object.view.size;
  uint8_t *original = malloc(bytes), *frozen = malloc(bytes);
  C(original && frozen);
  memcpy(original, p, bytes);
  const gh_actor_motion motion = *m;
  const gh_object_view resource = e->resource;
  const gh_game_mt prior = init->random;
  const uint32_t pity = word(init->enemies + 0x534);
  C(word(p + 0x2f4) == 0x60202u && !r202_opening_half(p + 0x54a) && p[0x436] && m->original_call.complete &&
    m->blend_frames == 5 &&
    (m->motion.offset == word(m->b.resource + 0xacc) || m->motion.offset == word(m->b.resource + 0xad4)) &&
    word(p + 0x560) == 0xffff);
  put(p + 0x2f4, 0x202);
  put(p + 0x16d4, word(p + 0x16d4) & ~2u);
  put(init->enemies + 0x534, 0);
  unsigned seed;
  gh_game_mt expected;
  const unsigned modulus =
      e->b.save.bytes[0x1f] != 2 && (e->b.save.bytes[0x1f] == 0 || init->continue_count >= 4) ? 40 : 50;
  for (seed = 1; seed < 100000; seed++) {
    uint32_t x, y, z;
    gh_game_mt_seed_0030f2b0(&expected, seed);
    C(!gh_game_mt_next_0030f348(&expected, &x) && !gh_game_mt_next_0030f348(&expected, &y) &&
      !gh_game_mt_next_0030f348(&expected, &z));
    if (x % modulus == 0 && (double)y / 4294967296.0 > .86 && (double)y / 4294967296.0 < .89 &&
        (double)z / 4294967296.0 < .70)
      break;
  }
  C(seed < 100000);
  gh_game_mt_seed_0030f2b0(&init->random, seed);
  gh_enemy202_move move = {.stage = 8, .player_aux_698_known = 1};
  C(!gh_enemy202_move_bind_room_state(&move, r202_death_room));
  gh_actor_motion_status z = gh_enemy202_move_00208be0(&move, a, player, elf, elf_size);
  if (z != GH_ACTOR_MOTION_UNSUPPORTED || move.frontier != 0x30fa98)
    fprintf(stderr, "R202 fallback_drop status%d pc%X death%u fade%u state%X item%X\n", z, move.frontier,
            move.death_phase, move.death_fade_phase, word(p + 0x2f4), move.death_item);
  C(z == GH_ACTOR_MOTION_UNSUPPORTED && move.frontier == 0x30fa98 && move.death_fade_phase == 13 &&
    move.death_drop_registered && move.death_item == 0x3e2 && move.death_drop.selected_kind == 0x3e2 &&
    word(p + 0x2f4) == 0x50202 && (word(p + 0x16d4) & 0x101002u) == 0x1002 &&
    !word(init->enemies + 0x534) && !memcmp(&expected, &init->random, sizeof(expected)) &&
    gh_enemy202_move_has_selected_fallback_drop(&move, a, 0x3e2));
  memcpy(frozen, p, bytes);
  for (unsigned bad = 0; bad < 6; bad++) {
    if (!bad)
      e->resource.source.generation++;
    if (bad == 1)
      m->original_call.candidate_offset++;
    if (bad == 2)
      put(p + 0x16d4, word(p + 0x16d4) & ~0x1000u);
    if (bad == 3)
      p[0x2f6] = 6;
    if (bad == 4)
      put(p + 0x17b4, 4);
    if (bad == 5)
      put(p + 0x54a, 1);
    C(!gh_enemy202_move_has_selected_fallback_drop(&move, a, 0x3e2) &&
      !memcmp(&expected, &init->random, sizeof(expected)));
    e->resource = resource;
    *m = motion;
    memcpy(p, frozen, bytes);
  }
  for (unsigned retry = 0; retry < 2; retry++)
    C(gh_enemy202_move_00208be0(&move, a, player, elf, elf_size) == GH_ACTOR_MOTION_UNSUPPORTED &&
      move.frontier == 0x30fa98 && !memcmp(frozen, p, bytes) &&
      !memcmp(&expected, &init->random, sizeof(expected)) &&
      gh_enemy202_move_has_selected_fallback_drop(&move, a, 0x3e2));
  memcpy(p, original, bytes);
  *m = motion;
  e->resource = resource;
  init->random = prior;
  put(init->enemies + 0x534, pity);
  free(original);
  free(frozen);
  puts(
      "PASS R202 fallback_drop realretainedACC/AD4 naturalpity0->3E2/threeMT,factoryboundary/6denials/stableretry; no owner expansion");
}
