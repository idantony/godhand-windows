/* Full native death/release reaches an isolated item-factory consumer.
 * This verifies drop ownership and retries; it does not claim a native OM spawn. */
static int r400_drop_seeded, r400_drop_allow;
static unsigned r400_drop_tries, r400_drop_spawns;
static gh_game_mt r400_drop_expected;
static gh_enemy202_move *r400_drop_active;
static gh_actor_motion_status r400_drop_release(void *context, const gh_title_player_view *actor,
                                                int32_t kind, uint32_t mode, uint32_t *pc)
{
  gh_actor_motion_status z = stage2_release_weapon_effect(context, actor, kind, mode, pc);
  if (!z && !r400_drop_seeded && kind == -1 && mode == 2 && word(actor->bytes + 0x2f4) == 0x202 &&
      actor->bytes[0x436]) {
    gh_game_init_state *init = r400_life_enemy->entry.b.init;
    const gh_core_save_view save = r400_life_enemy->entry.b.save;
    const unsigned modulus =
        save.bytes[0x1f] != 2 && (save.bytes[0x1f] == 0 || init->continue_count >= 4) ? 40 : 50;
    unsigned seed;
    for (seed = 1; seed < 100000; seed++) {
      uint32_t a, b, c;
      gh_game_mt_seed_0030f2b0(&r400_drop_expected, seed);
      C(!gh_game_mt_next_0030f348(&r400_drop_expected, &a) &&
        !gh_game_mt_next_0030f348(&r400_drop_expected, &b) &&
        !gh_game_mt_next_0030f348(&r400_drop_expected, &c));
      if (a % modulus == 0 && (double)b / 4294967296.0 > .86 && (double)b / 4294967296.0 < .89 &&
          (double)c / 4294967296.0 < .70)
        break;
    }
    C(seed < 100000);
    gh_game_mt_seed_0030f2b0(&init->random, seed);
    put(init->enemies + 0x534, 0);
    r400_drop_seeded = 1;
  }
  return z;
}
static gh_actor_motion_status r400_drop_factory(void *context, gh_om_box_item_drop *item,
                                                const gh_enemy_actor *actor, uint16_t kind, uint32_t *pc)
{
  (void)context;
  C(actor == r400_life_enemy && item == &r400_drop_active->death_drop && kind == 0x3e2 &&
    gh_enemy202_move_has_selected_fallback_drop(r400_drop_active, actor, kind));
  r400_drop_tries++;
  if (!r400_drop_allow) {
    *pc = 0x30fa98;
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  r400_drop_spawns++;
  *pc = 0;
  return GH_ACTOR_MOTION_OK;
}
static void r400_drop_validate_pause(gh_enemy202_move *move, gh_enemy_actor *a,
                                     const gh_title_player_view *player, const void *elf, size_t elf_bytes)
{
  uint8_t *p = a->entry.object.view.bytes;
  const size_t bytes = a->entry.object.view.size;
  uint8_t *before = malloc(bytes);
  C(before);
  memcpy(before, p, bytes);
  gh_game_init_state *init = a->entry.b.init;
  const gh_actor_motion motion = a->motion.motion;
  const gh_object_view resource = a->entry.resource;
  const unsigned md = a->entry.initialize.model.occurrence;
  C(r400_drop_seeded && move->death_phase == 1 && move->death_fade_phase == 13 &&
    move->death_drop_registered && move->death_item == 0x3e2 && move->death_drop.selected_kind == 0x3e2 &&
    !word(init->enemies + 0x534) && !memcmp(&init->random, &r400_drop_expected, sizeof(init->random)) &&
    gh_r400_dead_drop_owner(a) && !gh_r400_dead_retirement_owner(a) &&
    !a->motion.motion.original_call.complete && word(p + 0x2f4) == 0x202);
  for (unsigned bad = 0; bad < 7; bad++) {
    if (!bad)
      a->entry.resource.source.generation++;
    if (bad == 1)
      a->entry.initialize.model.occurrence ^= 1;
    if (bad == 2)
      put(p + 0x430, 0);
    if (bad == 3)
      put(p + 0x17b4, 4);
    if (bad == 4)
      put(p + 0x17ac, 0);
    if (bad == 5)
      a->motion.motion.original_call.complete = 1;
    if (bad == 6)
      put(p + 0x2f4, 0x30202);
    C(!gh_enemy202_move_has_selected_fallback_drop(move, a, 0x3e2) &&
      !memcmp(&init->random, &r400_drop_expected, sizeof(init->random)));
    a->entry.resource = resource;
    a->entry.initialize.model.occurrence = md;
    a->motion.motion = motion;
    memcpy(p, before, bytes);
  }
  for (unsigned retry = 0; retry < 2; retry++)
    C(gh_enemy202_move_00208be0(move, a, player, elf, elf_bytes) == GH_ACTOR_MOTION_UNSUPPORTED &&
      move->frontier == 0x30fa98 && !memcmp(p, before, bytes) &&
      !memcmp(&init->random, &r400_drop_expected, sizeof(init->random)));
  r400_drop_allow = 1;
  C(!gh_enemy202_move_00208be0(move, a, player, elf, elf_bytes) && move->original_returned &&
    r400_drop_spawns == 1 && r400_drop_tries == 4);
  free(before);
  puts(
      "PASS R400 released1338/1340 naturalpity0->3E2/threeMT,exactphase1 owner,7denials,pausedfactoryretry/no reroll; isolated factory ack");
}
