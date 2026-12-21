/* Real R203 EMS2/EM06/attached366. Isolate211C08's already-issued
 * idle C1 at its262AA8 caller seam, then execute its actual chosen4B.
 * This tests the selector and grab entry, not a staged4B decision. */
static void verify_r203_shield_idle_grab(gh_enemy_ems_live live[2], const gh_enemy_actor_bindings *b,
                                         const gh_bundle *room, gh_scene_nearcheck *nav,
                                         gh_scene_at_manager *areas,
                                         const gh_object_opacity_environment *opacity,
                                         gh_title_player_view *player, const void *elf, size_t elf_size,
                                         const gh_cloth_step_bindings *cloth,
                                         gh_player_shared_vector *pivot)
{
  gh_enemy_actor *a = live[1].enemy202;
  gh_actor_motion *m = &a->motion.motion;
  uint8_t *p = a->entry.object.view.bytes;
  gh_game_init_state *init = b->entry.init;
  const gh_enemy_weapon_init *left = gh_enemy_timers_held_weapon(&a->timers);
  C(left && left->weapon && gh_registered_equipment_owner(&a->entry, left, 0x366));
  gh_enemy_actor *old_actor = malloc(sizeof(*a));
  gh_game_init_state *old_init = malloc(sizeof(*init));
  uint8_t *old_raw = malloc(a->entry.object.view.size), *old_player = malloc(player->size),
          *old_weapon = malloc(left->weapon->object.view.size);
  uint8_t *old_save = malloc(b->entry.save.size);
  C(old_actor && old_init && old_raw && old_player && old_weapon && old_save);
  *old_actor = *a;
  *old_init = *init;
  memcpy(old_raw, p, a->entry.object.view.size);
  memcpy(old_player, player->bytes, player->size);
  memcpy(old_weapon, left->weapon->object.view.bytes, left->weapon->object.view.size);
  memcpy(old_save, b->entry.save.bytes, b->entry.save.size);
  for (unsigned alternate = 0; alternate < 2; alternate++) {
    *a = *old_actor;
    *init = *old_init;
    memcpy(p, old_raw, a->entry.object.view.size);
    memcpy(player->bytes, old_player, player->size);
    memcpy(left->weapon->object.view.bytes, old_weapon, left->weapon->object.view.size);
    b->entry.save.bytes[0x1c] = b->entry.save.bytes[0x1d] = 0;
    put(p + 0x2f4, 0);
    p[0x17c3] = 0;
    put(p + 0x104, 0);
    float target[4];
    memcpy(target, a->entry.object.view.alias_f0, 16);
    target[2] += 1;
    memcpy(player->alias_f0, target, 16);
    memcpy(player->bytes + 0x630, target, 12);
    memcpy(p + 0x1690, target, 12);
    put(player->bytes + 0x548, 0x00330064);
    put(player->bytes + 0x698, 0);
    put(p + 0x618, 0x40000000);
    put(p + 0x760, 0);
    put(p + 0x16c0, 0);
    put(p + 0x1734, 0);
    put(p + 0x770, 0);
    put(p + 0x17cc, 0);
    put(p + 0x16dc, 0);
    put(p + 0x16ec, 0); /* manager510 is clear; no pressure-effect timer. */
    p[0x1864] = 0;
    put(p + 0x16d0, word(p + 0x16d0) | 0x200000u);
    put(init->enemies + 0x530, 0);
    put(init->enemies + 0x514, 0);
    put(init->enemies + 0x510, 0);
    init->enemies[0x53b] = init->enemies[0x53c] = init->enemies[0x53d] = init->enemies[0x5b5] = 0;
    const size_t row = alternate ? 0x10b0 : 0x10a8;
    gh_actor_motion_call idle_call = {0};
    C(!gh_actor_motion_call_open_parameters_002a8578(&idle_call, m, &m->b, word(m->b.resource + row),
                                                     word(m->b.resource + row + 4), 0, 10, 0, 1) &&
      !gh_actor_motion_call_step_002a8578(&idle_call));
    uint32_t sampled_pc = 0;
    int sampled_end = 0;
    C(a->b.canonical_rate &&
      !gh_actor_motion_step_00157c18(m, *a->b.canonical_rate, GH_STATIC_BINARY32_REFERENCE, &sampled_end,
                                     &sampled_pc) &&
      !sampled_end && m->sequence_time == 0.0f && m->sequence_window > 0 &&
      !memcmp(p + 0x41c, &m->sequence_time, 4) && !(word(p + 0x3ac) & 0xffffu) && !m->step_stage &&
      !m->sequence_stage && !m->sequence_pending);
    put(p + 0x2f4, alternate ? 0x30000 : 0x10000);
    unsigned seed = 0;
    gh_game_mt expected = {0};
    uint32_t first = 0, second = 0, spring = 0;
    for (; seed < 10000; seed++) {
      gh_game_mt_seed_0030f2b0(&expected, seed);
      C(!gh_game_mt_next_0030f348(&expected, &first) && !gh_game_mt_next_0030f348(&expected, &second));
      if ((first & 3u) && !(second % 3u))
        break;
    }
    C(seed < 10000);
    gh_game_mt_seed_0030f2b0(&init->random, seed);
    C(!gh_game_mt_next_0030f348(&expected, &spring));
    gh_enemy202_move idle = {.pending_ai_pc = 0x211c08, .substate67_stage = 46};
    C(!gh_enemy202_move_bind_navigation(&idle, nav) &&
      !gh_enemy202_move_bind_scene_jump(&idle, areas, room) &&
      !gh_enemy202_move_bind_opacity(&idle, opacity) &&
      !gh_enemy204_move_bind_springs(&idle, cloth, pivot) &&
      !gh_enemy202_move_bind_player_aux_698(&idle, NULL));
    idle.stage = 10; /* Bind player_aux at the required unstarted stage. */
    gh_actor_motion_status status = gh_enemy202_move_00208be0(&idle, a, player, elf, elf_size);
    if (status)
      fprintf(stderr, "R203 idle->4B row%zX pc%X sub%u state%X\n", row, idle.frontier,
              idle.substate67_stage, word(p + 0x2f4));
    C(!status && idle.original_returned && word(p + 0x2f4) == 0x4b00 &&
      m->motion.offset == word(m->b.resource + row) &&
      m->sequence_offset == word(m->b.resource + row + 4) &&
      !memcmp(&expected, &init->random, sizeof(expected)));
    /* A real idle pair alone cannot waive the original release receipt. */
    m->original_call.release_previous = 0;
    const gh_game_mt denied_mt = init->random;
    uint8_t *same = malloc(a->entry.object.view.size);
    C(same);
    memcpy(same, p, a->entry.object.view.size);
    gh_enemy202_move denied = {.stage = 10, .pending_ai_pc = 0x234d30};
    C(gh_enemy202_move_00208be0(&denied, a, player, elf, elf_size) == GH_ACTOR_MOTION_UNSUPPORTED &&
      denied.frontier == 0x234d30 && !memcmp(same, p, a->entry.object.view.size) &&
      !memcmp(&denied_mt, &init->random, sizeof(denied_mt)));
    free(same);
    m->original_call.release_previous = 1;
    gh_enemy202_move grab = {0};
    C(!gh_enemy202_move_bind_navigation(&grab, nav) &&
      !gh_enemy202_move_bind_scene_jump(&grab, areas, room) &&
      !gh_enemy202_move_bind_opacity(&grab, opacity) &&
      !gh_enemy204_move_bind_springs(&grab, cloth, pivot));
    C(!gh_game_mt_next_0030f348(&expected, &spring));
    status = gh_enemy202_move_00208be0(&grab, a, player, elf, elf_size);
    if (status)
      fprintf(stderr, "R203 actual idle4B row%zX pc%X sub%u state%X\n", row, grab.frontier,
              grab.substate67_stage, word(p + 0x2f4));
    C(!status && grab.original_returned && word(p + 0x2f4) == 0x14b00 &&
      m->motion.offset == word(m->b.resource + 0x1544) &&
      m->sequence_offset == word(m->b.resource + 0x1548) && word(p + 0x5f0) == 14 &&
      word(left->weapon->object.view.bytes + 0x2f4) == 0x80600 &&
      !memcmp(&expected, &init->random, sizeof(expected)));
  }
  *a = *old_actor;
  *init = *old_init;
  memcpy(p, old_raw, a->entry.object.view.size);
  memcpy(player->bytes, old_player, player->size);
  memcpy(left->weapon->object.view.bytes, old_weapon, left->weapon->object.view.size);
  memcpy(b->entry.save.bytes, old_save, b->entry.save.size);
  free(old_actor);
  free(old_init);
  free(old_raw);
  free(old_player);
  free(old_weapon);
  free(old_save);
  puts(
      "PASS real R203 shield idle10A8/10B0 nativeC1->211C08/262AA8 two-draw4B selection->actual1544+366 phase8; release-receipt negative and exact SPR draws");
}
