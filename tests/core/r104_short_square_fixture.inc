/* Reuse check_r104_wall's genuine EntryEm and DAT; no second factory. */
static void check_r104_short_square(gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  gh_enemy_entry *e = &enemy->entry;
  gh_actor_motion *m = &enemy->motion.motion;
  gh_game_init_state *init = e->b.init;
  uint8_t *p = e->object.view.bytes;
  gh_hitarea_object *body = &enemy->hitareas.units[0];
  const size_t n = e->object.view.size;
  uint8_t *saved = malloc(n), *base = malloc(n), packet[0x64], heat[24];
  C(saved && base);
  memcpy(saved, p, n);
  memcpy(packet, body->bytes, sizeof(packet));
  memcpy(heat, init->heat, 24);
  const gh_actor_motion old = *m;
  const gh_object_view resource = e->resource;
  const gh_game_mt random = init->random;
  gh_title_player_view **source = &init->hitarea_native->last_hit_actors[body->index],
                       *old_source = *source;
  const uint32_t player_mode = rd(player->bytes + 0x2f4), skill = rd(player->bytes + 0x5e8);
  const unsigned player_kind = r104_wall_short(player->bytes + 0x2fe);
  wr(player->bytes + 0x2f4, 0x10b00);
  wr(player->bytes + 0x5e8, 0);
  r104_wall_put_half(player->bytes + 0x2fe, 0x100);
  /* Same real short C1 in s75 and s77, at sampled frames4 and13.
  * Locate the original DAT pair rather than copying a resource fixture. */
  static const unsigned pairs[][2] = {{0x1974, 0x197c}, {0x1974, 0x1980}, {0x19d0, 0x19d4},
                                      {0x19d0, 0x19dc}, {0x19e0, 0x19e4}, {0x924, 0x928}};
  unsigned found = 0;
  for (unsigned i = 0; i < sizeof(pairs) / sizeof(*pairs); ++i)
    if (rd(resource.bytes + pairs[i][0]) == 1374208 && rd(resource.bytes + pairs[i][1]) == 1380352)
      found++;
  C(found > 0);
  static const struct {
    unsigned candidate, count, head8, flags_offset, cue_offset, cue_count;
  } authored[] = {{0x197c, 3, 0x10020, 0x4c, 0x64, 1}, {0x1980, 3, 0x30020, 0x5c, 0x74, 1},
                  {0x19d4, 5, 0x10020, 0x94, 0xbc, 1}, {0x19dc, 5, 0x30020, 0xa4, 0xcc, 1},
                  {0x19e4, 4, 0x10020, 0x88, 0xa8, 1}, {0x928, 4, 0x20, 0x68, 0x88, 0},
                  {0x1a34, 0, 0x20, 0x74, 0x74, 0},    {0x1a3c, 0, 0x20, 0x44, 0x44, 0},
                  {0x1a44, 1, 0x20, 0x5c, 0x64, 0}};
  for (unsigned i = 0; i < sizeof(authored) / sizeof(*authored); i++) {
    const size_t offset = rd(resource.bytes + authored[i].candidate);
    C(offset <= resource.file_extent && resource.file_extent - offset >= 0x20);
    const uint8_t *header = resource.bytes + offset;
    C(!memcmp(header, "SEQ\0", 4) && rd(header + 8) == authored[i].head8 &&
      r104_wall_short(header + 0x10) == authored[i].flags_offset &&
      r104_wall_short(header + 0x12) == authored[i].count &&
      r104_wall_short(header + 0x14) == authored[i].cue_offset &&
      r104_wall_short(header + 0x16) == authored[i].cue_count && rd(header + 0x18) == 0x01010101u &&
      rd(header + 0x1c) == 0xefefef01u);
  }
  for (unsigned window = 0; window < 3; window++) {
    memcpy(p, saved, n);
    *m = old;
    e->resource = resource;
    init->random = random;
    memcpy(init->heat, heat, 24);
    init->heat[0x10] = 0;
    wr(p + 0x2f4, window == 2 ? 0x16b00 : 0x11500);
    r104_wall_put_half(p + 0x548, 1166);
    r104_wall_put_half(p + 0x54a, 1);
    wr(p + 0x16d0, 0x24200002);
    wr(p + 0x16d4, 0x08001400);
    wr(p + 0x770, 0);
    wr(p + 0x54c, 0);
    wr(p + 0x1740, 0);
    wr(p + 0x1734, 0);
    wr(p + 0x17cc, 0);
    wr(p + 0x17ac, 0);
    wr(p + 0x17b4, 0);
    r104_wall_put_half(p + 0x17ca, 0);
    p[0x17c3] = 0;
    p[0x17b9] = p[0x17ba] = p[0x17bc] = p[0x17bd] = 2;
    p[0x17bb] = 1;
    wr(body->bytes + 0x40, 0);
    wr(body->bytes + 0x44, 0x00070064);
    wr(body->bytes + 0x4c, 3);
    wr(body->bytes + 0x60, 3);
    *source = (gh_title_player_view *)player;
    gh_actor_motion_call c = {0};
    uint32_t pc = 0;
    int ended = 0;
    C(!gh_actor_motion_call_open_parameters_002a8578(&c, m, &m->b, window == 2 ? 3087296 : 1374208,
                                                     window == 2 ? 3096384 : 1380352, 0, 10, 0, 1) &&
      !gh_actor_motion_call_step_002a8578(&c) && c.complete);
    wr(p + 0x430, window == 2 ? 0x41a00000 : window ? 0x41500000 : 0x40800000);
    wr(p + 0x3a8, 0x3f800000);
    wr(p + 0x444, 0x3f800000);
    C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !ended &&
      r104_wall_short(p + 0x3ac) == (window == 1 ? 0x800 : 0));
    const gh_actor_motion sample = *m;
    memcpy(base, p, n);
    if (window != 1) {
      /* Alter a genuine producer witness: reject before HP/Heat/MT debit. */
      const gh_game_mt mt = init->random;
      uint8_t before_heat[24];
      memcpy(before_heat, init->heat, 24);
      m->original_call.candidate_offset++;
      gh_enemy202_hit_call wrong = {0};
      C(gh_enemy202_hit_0020a178(&wrong, enemy, player, 1, &pc) && pc == 0x20a178 && !wrong.phase &&
        !memcmp(base, p, n) && !memcmp(before_heat, init->heat, 24) &&
        !memcmp(&mt, &init->random, sizeof(mt)));
      *m = sample;
      /* Same C1/source epoch: malformed SEQ metadata cannot authenticate
       * itself. The short sample has count4, while the wait really has0. */
      uint8_t *header = (uint8_t *)resource.bytes + m->sequence_offset;
      uint8_t original_header[0x20];
      memcpy(original_header, header, sizeof(original_header));
      C(r104_wall_short(header + 0x12) == (window == 2 ? 0u : 4u));
      for (unsigned bad = 0; bad < 4; bad++) {
        if (!bad)
          r104_wall_put_half(header + 0x12, window == 2 ? 1 : 0);
        if (bad == 1)
          header[8] ^= 1;
        if (bad == 2)
          header[0x10] ^= 1;
        if (bad == 3)
          header[0x16] ^= 1;
        gh_enemy202_hit_call malformed = {0};
        C(gh_enemy202_hit_0020a178(&malformed, enemy, player, 1, &pc) && pc == 0x20a178 &&
          !malformed.phase && !memcmp(base, p, n) && !memcmp(before_heat, init->heat, 24) &&
          !memcmp(&mt, &init->random, sizeof(mt)));
        memcpy(header, original_header, sizeof(original_header));
        *m = sample;
      }
    }
    gh_enemy202_hit_call hit = {0};
    C(!gh_enemy202_hit_0020a178(&hit, enemy, player, 1, &pc) && !pc && hit.reacted && hit.phase == 5 &&
      rd(p + 0x2f4) == 2 && !r104_wall_short(p + 0x54a) && rd(p + 0x17ac) == 1 && rd(p + 0x17b4) == 3 &&
      !memcmp(&random, &init->random, sizeof(random)));
    memcpy(base, p, n);
    uint8_t after_heat[24];
    memcpy(after_heat, init->heat, 24);
    C(!gh_enemy202_hit_0020a178(&hit, enemy, player, 1, &pc) && !memcmp(base, p, n) &&
      !memcmp(after_heat, init->heat, 24) && !memcmp(&random, &init->random, sizeof(random)));
  }
  /* Real R1049D0/9D8 C1 after a paid3/6 front hit. The witnessed
   * seven/nine-HP routes are prior6 plus remaining1/3. Keep that old
   * ledger on entry:20A524, not this fixture, snapshots remaining HP
   * before28FB88 consumes the second Square3. */
  for (unsigned side = 0; side < 2; side++)
    for (unsigned mirror = 0; mirror < 2; mirror++)
      for (unsigned prior = 3; prior <= 6; prior += 3)
        for (unsigned remain = 1; remain <= 3; remain += 2) {
          memcpy(p, saved, n);
          *m = old;
          e->resource = resource;
          init->random = random;
          memcpy(init->heat, heat, 24);
          init->heat[0x10] = 0;
          wr(player->bytes + 0x2f4, 0x10b00);
          wr(player->bytes + 0x5e8, 0);
          r104_wall_put_half(player->bytes + 0x2fe, 0x100);
          wr(p + 0x2f4, 0x101);
          r104_wall_put_half(p + 0x548, 1166);
          r104_wall_put_half(p + 0x54a, remain);
          wr(p + 0x16d0, 0x24200002);
          wr(p + 0x16d4, 0x08001000);
          wr(p + 0x770, 0);
          wr(p + 0x54c, 0);
          wr(p + 0x1740, 0);
          wr(p + 0x1734, 0);
          wr(p + 0x17cc, 0);
          wr(p + 0x17ac, remain + prior);
          wr(p + 0x17b4, prior);
          r104_wall_put_half(p + 0x17ca, 0);
          p[0x17c3] = (uint8_t)mirror;
          p[0x17b9] = p[0x17ba] = p[0x17bc] = p[0x17bd] = 2;
          p[0x17bb] = 1;
          wr(body->bytes + 0x40, 0);
          wr(body->bytes + 0x44, 0x00070064);
          wr(body->bytes + 0x4c, 3);
          wr(body->bytes + 0x60, 3);
          *source = (gh_title_player_view *)player;
          const unsigned row = side ? 0x9d8 : 0x9d0;
          gh_actor_motion_call bind = {0};
          uint32_t pc = 0;
          int ended = 0;
          C(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &m->b, rd(resource.bytes + row),
                                                           rd(resource.bytes + row + 4), 0, 2, 2 * mirror,
                                                           1) &&
            !gh_actor_motion_call_step_002a8578(&bind) && bind.complete);
          p[0x2f6] = 1;
          wr(p + 0x430, 0x40800000);
          wr(p + 0x3a8, 0x3f800000);
          wr(p + 0x444, 0x3f800000);
          C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !ended &&
            !r104_wall_short(p + 0x3ac) && m->motion.frames == (side ? 91u : 101u));
          C(rd(p + 0x17ac) == remain + prior && rd(p + 0x17b4) == prior);
          const gh_actor_motion issued = *m;
          memcpy(base, p, n);
          /* Each refusal starts before the new17AC snapshot. Preserve both
     * old paid fields and HP/Heat/MT instead of testing a forged post-debit. */
          for (unsigned bad = 1; bad <= 5; bad++) {
            memcpy(p, base, n);
            *m = issued;
            init->random = random;
            if (bad == 1)
              wr(p + 0x17ac, remain + prior + 1);
            if (bad == 2)
              wr(p + 0x17b4, 5);
            if (bad == 3)
              m->original_call.release_previous = 0;
            if (bad == 4)
              m->original_call.candidate_offset += 4;
            if (bad == 5)
              r104_wall_put_half(p + 0x3ac, 4);
            uint8_t *unchanged = malloc(n);
            C(unchanged);
            memcpy(unchanged, p, n);
            uint8_t before_heat[24];
            memcpy(before_heat, init->heat, 24);
            gh_enemy202_hit_call wrong = {0};
            C(gh_enemy202_hit_0020a178(&wrong, enemy, player, 1, &pc) && pc == 0x20a178 && !wrong.phase &&
              !memcmp(unchanged, p, n) && !memcmp(before_heat, init->heat, 24) &&
              !memcmp(&random, &init->random, sizeof(random)));
            free(unchanged);
          }
          memcpy(p, base, n);
          *m = issued;
          init->random = random;
          gh_enemy202_hit_call second = {0};
          C(!gh_enemy202_hit_0020a178(&second, enemy, player, 1, &pc) && !pc && second.phase == 5 &&
            second.reacted && rd(p + 0x2f4) == 2 && !r104_wall_short(p + 0x54a) &&
            rd(p + 0x17ac) == remain && rd(p + 0x17b4) == 3 &&
            !memcmp(&random, &init->random, sizeof(random)));
          memcpy(base, p, n);
          uint8_t after_heat[24];
          memcpy(after_heat, init->heat, 24);
          C(!gh_enemy202_hit_0020a178(&second, enemy, player, 1, &pc) && !memcmp(base, p, n) &&
            !memcmp(after_heat, init->heat, 24) && !memcmp(&random, &init->random, sizeof(random)));
        }
  memcpy(p, saved, n);
  *m = old;
  e->resource = resource;
  init->random = random;
  memcpy(init->heat, heat, 24);
  memcpy(body->bytes, packet, sizeof(packet));
  *source = old_source;
  wr(player->bytes + 0x2f4, player_mode);
  wr(player->bytes + 0x5e8, skill);
  r104_wall_put_half(player->bytes + 0x2fe, player_kind);
  free(saved);
  free(base);
  puts(
      "PASS R104 real short C1 frame4/13 SEQ0/800 lethal Give07, no MT; altered producer rejected before debit and retry stable");
}
