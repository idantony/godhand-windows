/* Reuse check_r104_wall's genuine EntryEm and DAT; no second factory. */
/* The grab windup also issues its own bank-one cue at this sample.
 * Check the real SEQ entry independently of the wall-impact consumer. */
static gh_actor_motion_status r104_grab_sample_sound(void *context, const gh_motion_sound_request *request,
                                                     uint32_t *handle, uint32_t *frontier)
{
  unsigned *count = context;
  const gh_actor_motion *m = request->sequence_owner;
  C(m && m->b.model == request->model && m == m->b.model->motion_owner &&
    request->actor == &m->b.model->root && m->sequence_offset == 0x2f9740 && request->bank == 1 &&
    request->program == 17 && request->sequence_record_index == 2 &&
    !memcmp(request->sequence_record, m->b.resource + m->sequence_offset + 0x20 + 2 * 12, 12));
  ++*count;
  *handle = 0;
  *frontier = 0;
  return GH_ACTOR_MOTION_OK;
}

/* Both SEQ records are due on the 19E8 sweep's frame 21. Account
 * for the real cues while keeping the fixture independent of output. */
static gh_actor_motion_status r104_sweep_sample_sound(void *context, const gh_motion_sound_request *request,
                                                      uint32_t *handle, uint32_t *frontier)
{
  unsigned *count = context;
  const gh_actor_motion *m = request->sequence_owner;
  const unsigned index = *count == 0 ? 1 : 4;
  C(*count < 2 && m && m->b.model == request->model && m == m->b.model->motion_owner &&
    request->actor == &m->b.model->root && m->sequence_offset == 0x2e7fc0 &&
    request->sequence_record_index == index && request->bank == (*count == 0 ? 1 : 0) &&
    request->program == (*count == 0 ? 45 : 284) &&
    !memcmp(request->sequence_record, m->b.resource + m->sequence_offset + 0x28 + index * 12, 12));
  ++*count;
  *handle = 0;
  *frontier = 0;
  return GH_ACTOR_MOTION_OK;
}

/* def260slow's real frame20 cue, independent of incoming Take. */
static gh_actor_motion_status r104_critical_sample_sound(void *context,
                                                         const gh_motion_sound_request *request,
                                                         uint32_t *handle, uint32_t *frontier)
{
  const gh_actor_motion *m = request->sequence_owner;
  C(m && m->b.model == request->model && m == m->b.model->motion_owner &&
    request->actor == &m->b.model->root && m->sequence_offset == 0x2e4440 && request->bank == 1 &&
    request->program == 35 && request->sequence_record_index == 5 &&
    !memcmp(request->sequence_record, m->b.resource + 0x2e4440 + 0x38 + 5 * 12, 12));
  ++*(unsigned *)context;
  *handle = 0;
  *frontier = 0;
  return GH_ACTOR_MOTION_OK;
}

/* Published contacts on a registered actor with the original motion data.
 * The samples cover the ranged attack before and after the brace, recovery
 * and the grab windup. Each row also checks a resumed Take. */
static void check_r104_live_square_table(gh_enemy_actor *enemy, const gh_title_player_view *player)
{
  static const struct {
    const char *name;
    uint32_t state, behavior, status;
    unsigned row, motion, sequence, frames;
    float sample, next;
    unsigned flags, flag_offset, flag_count, cue_offset, cue_count, sound_count;
    unsigned hp, parity, prior, brace;
  } cases[] = {{"20 brace12", 0x01012000, 0x24a00002, 0x08001400, 0x1990, 0x2cef40, 0x2d1480, 79, 12, 13, 0,
                0x70,         5,          0x98,       1,          6,      982,      0,        1,  1},
               {"20 brace30", 0x01012000, 0x24a00002, 0x08001400, 0x1990, 0x2cef40, 0x2d1480, 79, 30, 31,
                0x800,        0x70,       5,          0x98,       1,      6,        979,      1,  1,  1},
               {"9D0 front17", 0x10101, 0x24200002, 0x08001000, 0x9d0, 0x1678c0, 0x16a180, 101, 17, 18, 0,
                0x68,          0,       0x68,       0,          6,     969,      0,        1,   0},
               {"23 brace58", 0x12300, 0x24a00002, 0x08001000, 0x19c8, 0x2df180, 0x2e2340, 114, 58, 59, 0,
                0x5c,         1,       0x64,       1,          5,      1000,     0,        0,   1},
               {"23 brace50", 0x12300, 0x24a00002, 0x08001400, 0x19c8, 0x2df180, 0x2e2340, 114, 50, 51, 0,
                0x5c,         1,       0x64,       1,          5,      777,      1,        1,   1},
               {"23 plain91", 0x12300, 0x24200002, 0x08001000, 0x19c8, 0x2df180, 0x2e2340, 114, 91, 92, 0,
                0x5c,         1,       0x64,       1,          5,      997,      0,        1,   0},
               {"23 alt91", 0x12300, 0x24200002, 0x08001000, 0x19c8, 0x2df180, 0x2e2340, 114, 91, 92,
                0,          0x5c,    1,          0x64,       1,      5,        777,      1,   1,  0},
               {"6C wait50", 0x16c00, 0x24200402, 0x08001000, 0x1a38, 0x2f1bc0, 0x2f3f40, 76, 50, 51,
                0,           0x44,    0,          0x44,       0,      3,        997,      0,  1,  0},
               {"4B grab29", 0x14b00, 0x24a00002, 0x08001400, 0x1a58, 0x2f7540, 0x2f9740, 73, 29, 30,
                0x800,       0x80,    4,          0xa0,       0,      8,        982,      1,  1,  1},
               {"4B missed reach",
                0x14b00,
                0x24200002,
                0x08001000,
                0x1a58,
                0x2f7540,
                0x2f9740,
                73,
                42,
                43,
                0,
                0x80,
                4,
                0xa0,
                0,
                8,
                1000,
                0,
                0,
                0},
               {"4B followup", 0x14b00, 0x24200002, 0x08001000, 0x1a58, 0x2f7540, 0x2f9740, 73, 66, 67,
                0x10,          0x80,    4,          0xa0,       0,      8,        997,      1,  1,  0},
               {"light9B0 sample15",
                0x01000a00,
                0x24200002,
                0x08001000,
                0x9b0,
                0x1631c0,
                0x163f80,
                21,
                15,
                16,
                0,
                0x20,
                0,
                0x20,
                0,
                0,
                997,
                0,
                1,
                0},
               {"light9B8 sample15",
                0x1500,
                0x24200002,
                0x08001000,
                0x9b8,
                0x163fc0,
                0x164dc0,
                21,
                15,
                16,
                0,
                0x20,
                0,
                0x20,
                0,
                0,
                997,
                0,
                1,
                0},
               {"light9C0 sample15",
                0x1600,
                0x24200002,
                0x08001000,
                0x9c0,
                0x164e00,
                0x165f00,
                24,
                15,
                16,
                0,
                0x20,
                1,
                0x28,
                0,
                0,
                997,
                1,
                1,
                0},
               {"19BC chain early",
                0x11600,
                0x24200002,
                0x08001400,
                0x19bc,
                0x2dbc40,
                0x2df040,
                126,
                0x1.7fffecp+0f,
                0x1.7fffecp+1f,
                0x800,
                0xe8,
                8,
                0x128,
                1,
                16,
                982,
                0,
                1,
                0}};
  gh_enemy_entry *e = &enemy->entry;
  gh_actor_motion *m = &enemy->motion.motion;
  gh_game_init_state *init = e->b.init;
  uint8_t *p = e->object.view.bytes;
  gh_hitarea_object *body = &enemy->hitareas.units[0];
  const size_t n = e->object.view.size;
  C(player && player->bytes && player->size > 0x1684 && body->bytes && body->size >= 0x64);
  uint8_t *saved = malloc(n), *before = malloc(n), packet[0x64], heat[24];
  C(saved && before);
  memcpy(saved, p, n);
  memcpy(packet, body->bytes, 0x64);
  memcpy(heat, init->heat, 24);
  const gh_actor_motion old = *m;
  const gh_object_view resource = e->resource;
  const gh_game_mt random = init->random;
  gh_title_player_view **source = &init->hitarea_native->last_hit_actors[body->index],
                       *old_source = *source;
  const uint32_t player_mode = rd(player->bytes + 0x2f4), skill = rd(player->bytes + 0x5e8),
                 boost = rd(player->bytes + 0x5fc), action = rd(player->bytes + 0x15f4);
  const unsigned player_kind = r104_wall_short(player->bytes + 0x2fe);
  C(resource.file_extent == 3368832);
  /* Authentic own 4B call, including both mirrors and both Heat columns.
   * The adjacent ranged motion belongs to a different caller. */
  {
    const uint32_t mot = rd(resource.bytes + 0x1a58);
    wr(p + 0x2f4, 0x4b00);
    for (unsigned mirror = 0; mirror < 2; mirror++) {
      p[0x17c3] = (uint8_t)mirror;
      const unsigned flip = 2u * mirror;
      for (unsigned col = 4; col <= 8; col += 4) {
        const uint32_t seq = rd(resource.bytes + 0x1a58 + col);
        C(gh_actor_motion_parameters_supported(&m->b, mot, seq, 0, 10, flip));
        C(!gh_actor_motion_parameters_supported(&m->b, rd(resource.bytes + 0x19c8), seq, 0, 10, flip));
        C(!gh_actor_motion_parameters_supported(&m->b, mot, rd(resource.bytes + 0x19cc), 0, 10, flip));
        C(!gh_actor_motion_parameters_supported(&m->b, mot, seq, 1, 10, flip));
        C(!gh_actor_motion_parameters_supported(&m->b, mot, seq, 0, 9, flip));
        C(!gh_actor_motion_parameters_supported(&m->b, mot, seq, 0, 10, flip ^ 2u));
        gh_actor_motion_bindings stale = m->b;
        stale.borrowed_resource_handle = 1;
        C(!gh_actor_motion_parameters_supported(&stale, mot, seq, 0, 10, flip));
        e->resource.source.generation++;
        C(!gh_actor_motion_parameters_supported(&m->b, mot, seq, 0, 10, flip));
        e->resource = resource;
        wr(p + 0x564, 0x200);
        C(!gh_actor_motion_parameters_supported(&m->b, mot, seq, 0, 10, flip));
        wr(p + 0x564, rd(saved + 0x564));
      }
    }
    C(!memcmp(m, &old, sizeof(old)) && !memcmp(&init->random, &random, sizeof(random)));
    memcpy(p, saved, n);
  }
  wr(player->bytes + 0x2f4, 0x10b00);
  wr(player->bytes + 0x5e8, 0);
  wr(player->bytes + 0x5fc, 0);
  wr(player->bytes + 0x15f4, 0x520);
  r104_wall_put_half(player->bytes + 0x2fe, 0x100);
  static const struct {
    unsigned skill, power, program;
  } punches[] = {{0, 3, 100}, {4, 4, 100}, {10, 4, 100}, {13, 6, 10}};
  /* Each action receives all four equipped punches at normal HP,
   * one HP, one below the debit, and exactly the debit. */
  const unsigned punch_count = sizeof(punches) / sizeof(*punches);
  const unsigned num_cases = sizeof(cases) / sizeof(*cases);
  /* 2261C8 keeps one 79-frame MOT and selects one of three SEQs.
   * The first native sample publishes the opening effect for either mirror. */
  const uint32_t candidates[] = {0x2d1480, 0x2d1540, 0x2d1600};
  for (unsigned i = 0; i < 6; i++) {
    const unsigned mirror = i & 1u, seq = candidates[i / 2];
    memcpy(p, saved, n);
    *m = old;
    wr(p + 0x2f4, 0x01002000u);
    r104_wall_put_half(p + 0x548, 1000);
    r104_wall_put_half(p + 0x54a, 982);
    r104_wall_put_half(p + 0x3ae, 0);
    p[0x17c3] = (uint8_t)mirror;
    C(rd(resource.bytes + 0x1990) == 0x2cef40 && rd(resource.bytes + 0x1994 + 4 * (i / 2)) == seq);
    gh_actor_motion_call attack = {0};
    C(!gh_actor_motion_call_open_parameters_002a8578(&attack, m, &m->b, 0x2cef40, seq, 0, 10, mirror * 2,
                                                     1) &&
      !gh_actor_motion_call_step_002a8578(&attack) && attack.complete);
    p[0x2f6] = 1;
    int ended = 0;
    uint32_t pc = 0;
    C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !ended);
    const unsigned effect[] = {0x11a8, 0x17a8, 0x18a8};
    C(gh_r104_attack20_bound(m) && r104_wall_short(p + 0x3ae) == 1 && rd(p + 0x3b0) == effect[i / 2] &&
      !rd(p + 0x3b4) && rd(p + 0x3b8) == 0x7ff);
    m->original_call.release_previous = 0;
    C(!gh_r104_attack20_bound(m));
    m->original_call.release_previous = 1;
    ++m->original_call.candidate_offset;
    C(!gh_r104_attack20_bound(m));
    --m->original_call.candidate_offset;
    p[0x17c3] ^= 1;
    C(!gh_r104_attack20_bound(m));
  }
  memcpy(p, saved, n);
  *m = old;
  puts("PASS R104 deflection counter, three sequences, two mirrors and rejected stale calls");
  /* The same issued wait or recoil is reachable both before and
   * after attack selection is enabled. Reuse the original pairs, MT,
   * HP and invalid-contact probes for the opening state as well. */
  for (unsigned opening = 0; opening < 2; opening++)
    for (unsigned test = 0; test < num_cases * punch_count * 4; ++test) {
      const unsigned trial = test / (punch_count * 4), punch = (test / 4) % punch_count;
      const unsigned power = punches[punch].power, program = punches[punch].program;
      const unsigned row = cases[trial].row, prior = cases[trial].prior, parity = cases[trial].parity;
      const int wait = cases[trial].state == 0x16c00u;
      if (opening && !wait && row != 0x9d0 && row != 0x9b0 && row != 0x9b8 && row != 0x9c0)
        continue;
      const unsigned prior_power = prior ? ((punch == 3 && row == 0x9c0) ? 4u : 3u) : 0u;
      const unsigned health[] = {cases[trial].hp - (prior_power == 4), 1, power - 1, power};
      const unsigned hp = health[test % 4];
      const int lethal_hp = hp <= power;
      wr(player->bytes + 0x5e8, 0); /* No skill leaks into the next predecessor bind. */
      memcpy(p, saved, n);
      *m = old;
      e->resource = resource;
      init->random = random;
      memcpy(init->heat, heat, 24);
      init->heat[0x10] = 0;
      wr(init->heat, 0x42c80000); /* 100, a nonzero cap for the real Heat gain. */
      wr(init->heat + 4, 0);
      wr(init->heat + 8, 0);
      /* 19BC has two candidates:19C0=2DEF00 and19C4=2DF040.
     * win264sq issued the latter; other table pairs are adjacent. */
      const unsigned candidate = row == 0x19bc ? 0x19c4u : row + 4;
      C(rd(resource.bytes + row) == cases[trial].motion &&
        rd(resource.bytes + candidate) == cases[trial].sequence);
      const uint8_t *header = resource.bytes + cases[trial].sequence;
      const int has_pair = row == 0x19bc || row == 0x1990;
      C(!memcmp(header, "SEQ\0", 4) && rd(header + 8) == (has_pair ? 0x10020u : 0x20u) &&
        r104_wall_short(header + 0xc) == (has_pair ? 0x28u : 0x20u) &&
        r104_wall_short(header + 0xe) == cases[trial].sound_count &&
        r104_wall_short(header + 0x10) == cases[trial].flag_offset &&
        r104_wall_short(header + 0x12) == cases[trial].flag_count &&
        r104_wall_short(header + 0x14) == cases[trial].cue_offset &&
        r104_wall_short(header + 0x16) == cases[trial].cue_count && rd(header + 0x18) == 0x01010101u &&
        rd(header + 0x1c) == ((row == 0x9b0 || row == 0x9b8) ? 1u : 0xefefef01u));
      /* 9C0's real mask10 interval starts at20, so sample15 must be0. */
      wr(p + 0x2f4, opening && wait ? 0x16b00u : cases[trial].state);
      r104_wall_put_half(p + 0x548, 1000);
      r104_wall_put_half(p + 0x54a, hp);
      wr(p + 0x16d0, opening ? (wait ? 0x24008400u : 0x24000002u) : cases[trial].behavior);
      wr(p + 0x16d4, opening ? 0x1000u : cases[trial].status);
      wr(p + 0x770, 0);
      wr(p + 0x54c, 0);
      wr(p + 0x1740, 0);
      wr(p + 0x1734, 0);
      wr(p + 0x17cc, 0);
      wr(p + 0x17ac, prior ? hp + prior_power : 0);
      wr(p + 0x17a4, prior_power);
      wr(p + 0x17a8, prior_power);
      wr(p + 0x17b4, prior_power);
      r104_wall_put_half(p + 0x17ca, 0);
      p[0x17c3] = 0;
      p[0x1700] = (uint8_t)parity;
      p[0x17bf] = 0;
      wr(p + 0x760, 1073979688u);
      wr(p + 0x5a8, 0x3f800000);
      p[0x17b9] = p[0x17ba] = p[0x17bc] = p[0x17bd] = 2;
      p[0x17bb] = 1;
      wr(body->bytes + 0x40, 0);
      wr(body->bytes + 0x44, 0x00070064);
      wr(body->bytes + 0x4c, 3);
      wr(body->bytes + 0x60, 3);
      *source = (gh_title_player_view *)player;
      const int light = row == 0x9b0 || row == 0x9b8 || row == 0x9c0;
      const int front = row == 0x9d0;
      const unsigned blend = (light || front) ? 2u : 10u;
      if (front)
        wr(p + 0x2f4, 0x101);
      /* The preceding Take issues this C1 while state is0001. Sample it
     * before publishing the next action, still without rebinding. */
      if (light) {
        C(prior && rd(p + 0x17ac) == hp + prior_power && rd(p + 0x17b4) == prior_power);
        /* The predecessor can be a paid four-point default punch too. */
        wr(player->bytes + 0x5e8, prior_power == 4 ? 4 : 0);
        wr(body->bytes + 0x4c, prior_power);
        wr(p + 0x2f4, 1);
      }
      gh_actor_motion_call bind = {0};
      uint32_t pc = 0;
      int ended = 0;
      C(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &m->b, cases[trial].motion,
                                                       cases[trial].sequence, 0, blend, 0, 1) &&
        !gh_actor_motion_call_step_002a8578(&bind) && bind.complete);
      if (front)
        p[0x2f6] = 1;
      unsigned cues = 0;
      if (row == 0x1a58) {
        wr(p + 0x5fc, !(cases[trial].status & 0x400u));
        p[0x53c] = 0;
        m->b.sound = r104_grab_sample_sound;
        m->b.sound_context = &cues;
      }
      /* The 19BC motion advances by 0x1.7fffecp+0 per native tick. */
      float sample = cases[trial].sample;
      memcpy(p + 0x430, &sample, 4);
      wr(p + 0x3a8, 0x3f800000);
      wr(p + 0x444, 0x3f800000);
      C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !ended);
      C(cues == (unsigned)(row == 0x1a58 && sample == 29));
      if (light) {
        C(rd(p + 0x2f4) == 1);
        wr(p + 0x2f4, cases[trial].state);
      }
      float presented, next;
      memcpy(&presented, p + 0x41c, 4);
      memcpy(&next, p + 0x430, 4);
      C(presented == (float)cases[trial].sample && next == (float)cases[trial].next &&
        m->sequence_time == presented && m->motion.frames == cases[trial].frames &&
        r104_wall_short(p + 0x3ac) == cases[trial].flags);
      /* Publish this incoming Give only after sampling the preceding C1. */
      wr(player->bytes + 0x5e8, punches[punch].skill);
      wr(body->bytes + 0x44, (7u << 16) | program);
      wr(body->bytes + 0x4c, power);
      const gh_actor_motion issued = *m;
      gh_game_mt expected = init->random;
      if (!lethal_hp && !cases[trial].brace) {
        /* Original CD00 rank1 draw; chosen low5!=3 declines, then D140 draws
    * threshold. At fixed face<=2.3561945,17BF0->1 cannot reach it. */
        uint32_t first, threshold;
        for (unsigned seed = 1;; seed++) {
          C(seed < 1000);
          gh_game_mt_seed_0030f2b0(&init->random, seed);
          expected = init->random;
          C(!gh_game_mt_next_0030f348(&expected, &first) &&
            !gh_game_mt_next_0030f348(&expected, &threshold));
          if ((first & 31u) != 3)
            break;
        }
      }
      const gh_game_mt mt = init->random;
      memcpy(before, p, n);
      uint8_t preheat[24];
      memcpy(preheat, init->heat, 24);
      for (unsigned bad = 0; bad < (row == 0x1a58 ? 8u : 5u); bad++) {
        if (!bad)
          m->original_call.candidate_offset++;
        else if (bad == 1)
          *source = NULL;
        else if (bad == 2)
          wr(body->bytes + 0x4c, power + 1);
        else if (bad == 3)
          wr(player->bytes + 0x5e8, 0xffff);
        else if (bad == 4)
          r104_wall_put_half(body->bytes + 0x44, program ^ 1u);
        else if (bad == 5)
          p[0x53c] = 1;
        else if (bad == 6)
          p[0x5fc] ^= 1;
        else
          p[0x3ad] ^= 8;
        memcpy(before, p, n);
        gh_enemy202_hit_call denied = {0};
        C(gh_enemy202_hit_0020a178(&denied, enemy, player, 1, &pc) && pc == 0x20a178 && !denied.phase &&
          !memcmp(before, p, n) && !memcmp(preheat, init->heat, 24) &&
          !memcmp(&mt, &init->random, sizeof(mt)));
        if (bad == 5)
          p[0x53c] = 0;
        if (bad == 6)
          p[0x5fc] ^= 1;
        if (bad == 7)
          p[0x3ad] ^= 8;
        *m = issued;
        *source = (gh_title_player_view *)player;
        wr(body->bytes + 0x4c, power);
        wr(player->bytes + 0x5e8, punches[punch].skill);
        r104_wall_put_half(body->bytes + 0x44, program);
      }
      /* 20B3A8 skips brace after the clamp. No sample here contains
     * SEQ bit 8, so death precedes all live counter rolls. */
      gh_enemy202_hit_call hit = {0};
      gh_actor_motion_status result = gh_enemy202_hit_0020a178(&hit, enemy, player, 1, &pc);
      const int easy = !(rd(e->b.save.bytes + 0x14) & 0x4000000u) && !e->b.save.bytes[0x1f];
      const unsigned gain = easy ? 0x3f800000 : 0x3f4ccccd;
      if (result)
        fprintf(stderr, "R104 %s skill%u power%u program%u hp%u status%u phase%u pc%X\n", cases[trial].name,
                punches[punch].skill, power, program, hp, result, hit.phase, pc);
      C(!result && !pc && hit.reacted && hit.phase == 5 &&
        r104_wall_short(p + 0x54a) == (hp > power ? hp - power : 0) && rd(p + 0x17ac) == hp &&
        rd(p + 0x17b4) == power && rd(p + 0x17a4) == prior_power + power &&
        rd(p + 0x17a8) == prior_power + power && r104_wall_short(p + 0x17ca) == 10 &&
        rd(p + 0x54c) == 0x40400000 && rd(init->heat + 4) == gain && rd(init->heat + 8) == gain &&
        !memcmp(&expected, &init->random, sizeof(expected)));
      if (lethal_hp)
        C(rd(p + 0x2f4) == 2 && rd(p + 0x16fc) == rd(before + 0x16fc) && p[0x1700] == parity &&
          !p[0x17bf] && !memcmp(&mt, &init->random, sizeof(mt)));
      else if (cases[trial].brace)
        C(rd(p + 0x2f4) == cases[trial].state && rd(p + 0x16fc) == (parity ? 0x3e860a92u : 0xbe860a92u) &&
          p[0x1700] == parity + 1 && !p[0x17bf]);
      else
        C(rd(p + 0x2f4) == 1 && p[0x17bf] == 1);
      if (light)
        C(m->motion.offset == cases[trial].motion && m->sequence_offset == cases[trial].sequence &&
          m->original_call.motion_offset == issued.original_call.motion_offset &&
          m->original_call.candidate_offset == issued.original_call.candidate_offset &&
          m->blend_frames == 2 && m->original_call.release_previous);
      memcpy(before, p, n);
      uint8_t afterheat[24];
      memcpy(afterheat, init->heat, 24);
      C(!gh_enemy202_hit_0020a178(&hit, enemy, player, 1, &pc) && !memcmp(before, p, n) &&
        !memcmp(afterheat, init->heat, 24) && !memcmp(&expected, &init->random, sizeof(expected)));
    }
  /* def260slow and delay284: a real sampled SEQ100 doubles skill10's
   * raw Give07/4 to a paid8. Keep the preceding paid4 ledger on entry;
   * only the native Take may snapshot HP and compute the new debit. */
  for (unsigned critical = 0; critical < 2; critical++)
    for (unsigned health = 0; health < 4; health++) {
      const unsigned hp = health == 0 ? (critical ? 970u : 963u) : health == 1 ? 8u : health == 2 ? 1u : 7u;
      memcpy(p, saved, n);
      *m = old;
      e->resource = resource;
      init->random = random;
      memcpy(init->heat, heat, 24);
      init->heat[0x10] = 0;
      wr(init->heat, 0x42c80000);
      wr(init->heat + 4, 0);
      wr(init->heat + 8, 0);
      wr(player->bytes + 0x2f4, 0x10b00);
      wr(player->bytes + 0x5e8, 10);
      wr(player->bytes + 0x5fc, 0);
      wr(player->bytes + 0x15f4, 0x520);
      r104_wall_put_half(player->bytes + 0x2fe, 0x100);
      wr(p + 0x2f4, critical ? 0x11600u : 0x11500u);
      r104_wall_put_half(p + 0x548, 1000);
      r104_wall_put_half(p + 0x54a, hp);
      wr(p + 0x16d0, critical ? 0x24200002u : 0x24300002u);
      wr(p + 0x16d4, critical ? 0x08001000u : 0x08001400u);
      wr(p + 0x770, 0);
      wr(p + 0x54c, 0);
      wr(p + 0x1740, 0);
      wr(p + 0x1734, 0);
      wr(p + 0x17cc, 0);
      wr(p + 0x17ac, hp + 4);
      wr(p + 0x17a4, 4);
      wr(p + 0x17a8, 4);
      wr(p + 0x17b4, 4);
      r104_wall_put_half(p + 0x17ca, 0);
      p[0x17c3] = 0;
      p[0x17bf] = 0;
      p[0x17b9] = p[0x17ba] = p[0x17bc] = p[0x17bd] = 2;
      p[0x17bb] = 1;
      wr(p + 0x760, 1073979688u);
      wr(p + 0x5a8, 0x3f800000);
      wr(body->bytes + 0x40, 0);
      wr(body->bytes + 0x44, 0x00070064);
      wr(body->bytes + 0x4c, 4);
      wr(body->bytes + 0x60, 3);
      *source = (gh_title_player_view *)player;
      const unsigned row = critical ? 0x19bc : 0x19d0, candidate = critical ? 0x19c4 : 0x19dc;
      const unsigned mot = critical ? 0x2dbc40 : 0x2e23c0, seq = critical ? 0x2df040 : 0x2e4440;
      C(rd(resource.bytes + row) == mot && rd(resource.bytes + candidate) == seq);
      gh_actor_motion_call bind = {0};
      uint32_t pc = 0;
      int ended = 0;
      unsigned cues = 0;
      C(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &m->b, mot, seq, 0, 10, 0, 1) &&
        !gh_actor_motion_call_step_002a8578(&bind) && bind.complete);
      if (!critical) {
        m->b.sound = r104_critical_sample_sound;
        m->b.sound_context = &cues;
      }
      /* Use the recorded binary32 cursor, including chain's accumulated
     * sub-ulp drift, and the original slow punch's .15 animation speed. */
      wr(p + 0x430, critical ? 0x4209fff8u : 0x41a00000u);
      wr(p + 0x3a8, 0x3f800000u);
      wr(p + 0x444, 0x3f800000u);
      C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !ended);
      C(cues == (critical ? 0u : 1u) && rd(p + 0x41c) == (critical ? 0x4209fff8u : 0x41a00000u) &&
        rd(p + 0x430) == (critical ? 0x420ffff8u : 0x41a13333u) &&
        r104_wall_short(p + 0x3ac) == (critical ? 0x900u : 0x902u) &&
        m->motion.frames == (critical ? 126u : 62u) && m->sequence_valid &&
        m->original_call.release_previous);
      const gh_actor_motion issued = *m;
      const gh_game_mt mt = init->random;
      uint8_t preheat[24];
      memcpy(preheat, init->heat, 24);
      memcpy(before, p, n);
      /* A real contact with a stale candidate or release receipt must fail
     * before debit; the valid sample itself remains entirely unchanged. */
      for (unsigned bad = 0; bad < 2; bad++) {
        if (!bad)
          ++m->original_call.candidate_offset;
        else
          m->original_call.release_previous = 0;
        gh_enemy202_hit_call denied = {0};
        C(gh_enemy202_hit_0020a178(&denied, enemy, player, 1, &pc) && pc == 0x20a178 && !denied.phase &&
          !memcmp(before, p, n) && !memcmp(preheat, init->heat, 24) &&
          !memcmp(&mt, &init->random, sizeof(mt)));
        *m = issued;
      }
      gh_enemy202_hit_call hit = {0};
      C(!gh_enemy202_hit_0020a178(&hit, enemy, player, 1, &pc) && !pc && hit.reacted && hit.phase == 5 &&
        r104_wall_short(p + 0x54a) == (hp > 8 ? hp - 8 : 0) && rd(p + 0x17ac) == hp &&
        rd(p + 0x17b4) == 8 && rd(p + 0x17a4) == 12 && rd(p + 0x17a8) == 12 &&
        rd(p + 0x2f4) == (hp > 8 ? 0x101u : 2u) && !memcmp(&mt, &init->random, sizeof(mt)));
      C(gh_enemy_r104_fatal_critical(enemy, player) == (hp <= 8));
      if (hp <= 8) {
        C(gh_r104_fatal_contact(p));
        wr(p + 0x17b4, 7);
        C(!gh_r104_fatal_contact(p) && !gh_enemy_r104_fatal_critical(enemy, player));
        wr(p + 0x17b4, 8);
        wr(body->bytes + 0x4c, 3);
        C(!gh_enemy_r104_fatal_critical(enemy, player));
        wr(body->bytes + 0x4c, 4);
        ++m->original_call.candidate_offset;
        C(!gh_enemy_r104_fatal_critical(enemy, player));
        --m->original_call.candidate_offset;
        C(gh_enemy_r104_fatal_critical(enemy, player));
      }
      memcpy(before, p, n);
      uint8_t afterheat[24];
      memcpy(afterheat, init->heat, 24);
      C(!gh_enemy202_hit_0020a178(&hit, enemy, player, 1, &pc) && !pc && !memcmp(before, p, n) &&
        !memcmp(afterheat, init->heat, 24) && !memcmp(&mt, &init->random, sizeof(mt)));
    }
  /* The B04/B08 getup uses the first two samples of the original clip.
   *Live24A brace precedes SEQ8, so Give12 keeps C1 without counter MT. */
  {
    memcpy(p, saved, n);
    *m = old;
    e->resource = resource;
    init->random = random;
    memcpy(init->heat, heat, 24);
    init->heat[0x10] = 0;
    wr(init->heat, 0x42c80000);
    wr(init->heat + 4, 0);
    wr(init->heat + 8, 0);
    wr(player->bytes + 0x2f4, 0x10b00);
    wr(player->bytes + 0x5e8, 29);
    wr(player->bytes + 0x5fc, 0);
    wr(player->bytes + 0x15f4, 0x520);
    r104_wall_put_half(player->bytes + 0x2fe, 0x100);
    wr(p + 0x2f4, 0xd01);
    r104_wall_put_half(p + 0x548, 1000);
    r104_wall_put_half(p + 0x54a, 592);
    wr(p + 0x16d0, 0x24a00002);
    wr(p + 0x16d4, 0x08001000);
    wr(p + 0x770, 0);
    wr(p + 0x54c, 0);
    wr(p + 0x1734, 0);
    wr(p + 0x1740, 0);
    wr(p + 0x17cc, 0);
    wr(p + 0x17ac, 604);
    wr(p + 0x17b4, 12);
    wr(p + 0x17a4, 12);
    wr(p + 0x17a8, 12);
    r104_wall_put_half(p + 0x17ca, 0);
    p[0x17c3] = 0;
    p[0x1700] = 0;
    p[0x17bf] = 5;
    p[0x17b9] = p[0x17ba] = p[0x17bc] = p[0x17bd] = 2;
    p[0x17bb] = 1;
    wr(p + 0x760, 0x3f800000);
    wr(p + 0x5a8, 0x3f800000);
    wr(body->bytes + 0x40, 0);
    wr(body->bytes + 0x44, 0x0012000a);
    wr(body->bytes + 0x4c, 12);
    wr(body->bytes + 0x60, 3);
    *source = (gh_title_player_view *)player;
    C(rd(resource.bytes + 0xb04) == 0x19b980 && rd(resource.bytes + 0xb08) == 0x19df40);
    const uint8_t *seq = resource.bytes + 0x19df40;
    C(r104_wall_short(seq + 0x12) == 2 && rd(seq + 0x50) == 0x00250000 && rd(seq + 0x54) == 0x208 &&
      rd(seq + 0x58) == 0x00590041 && rd(seq + 0x5c) == 0x10);
    gh_actor_motion_call bind = {0};
    uint32_t pc = 0;
    int ended = 0;
    C(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &m->b, 0x19b980, 0x19df40, 0, 10, 0, 0) &&
      !gh_actor_motion_call_step_002a8578(&bind) && bind.complete);
    p[0x2f6] = 1;
    wr(p + 0x430, 0);
    wr(p + 0x3a8, 0x3f800000);
    wr(p + 0x444, 0x3f800000);
    C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !ended &&
      m->motion.frames == 89 && rd(p + 0x41c) == 0 && rd(p + 0x430) == 0x3f800000 &&
      r104_wall_short(p + 0x3ac) == 0x208 && !m->original_call.release_previous);
    /* Both offsets must fit in the registered DAT span, even if its
     * underlying allocation happens to hold more bytes. */
    C(gh_actor_motion_r104_wall_row(m, 0xb04));
    const size_t extent = m->b.resource_bytes;
    m->b.resource_bytes = 0xb0b;
    C(!gh_actor_motion_r104_wall_row(m, 0xb04));
    m->b.resource_bytes = 0xb0c;
    C(gh_actor_motion_r104_wall_row(m, 0xb04) && !gh_actor_motion_r104_wall_row(m, SIZE_MAX));
    m->b.resource_bytes = extent;
    const gh_actor_motion issued = *m;
    const gh_game_mt mt = init->random;
    uint8_t preheat[24];
    memcpy(preheat, init->heat, 24);
    memcpy(before, p, n);
    for (unsigned bad = 0; bad < 4; bad++) {
      if (bad == 0)
        wr(body->bytes + 0x4c, 13);
      else if (bad == 1)
        r104_wall_put_half(body->bytes + 0x44, 11);
      else if (bad == 2)
        m->original_call.release_previous = 1;
      else
        ++m->original_call.candidate_offset;
      gh_enemy202_hit_call denied = {0};
      C(gh_enemy202_hit_0020a178(&denied, enemy, player, 1, &pc) && pc == 0x20a178 && !denied.phase &&
        !memcmp(before, p, n) && !memcmp(preheat, init->heat, 24) &&
        !memcmp(&mt, &init->random, sizeof(mt)));
      *m = issued;
      wr(body->bytes + 0x4c, 12);
      r104_wall_put_half(body->bytes + 0x44, 10);
    }
    gh_enemy202_hit_call hit = {0};
    C(!gh_enemy202_hit_0020a178(&hit, enemy, player, 1, &pc) && !pc && hit.reacted && hit.phase == 5 &&
      r104_wall_short(p + 0x54a) == 580 && rd(p + 0x17ac) == 592 && rd(p + 0x17b4) == 12 &&
      rd(p + 0x17a4) == 24 && rd(p + 0x17a8) == 24 && rd(p + 0x2f4) == 0x10d01 &&
      rd(p + 0x16fc) == 0xbe860a92 && p[0x1700] == 1 && p[0x17bf] == 5 &&
      r104_wall_short(p + 0x17ca) == 10 && !memcmp(&mt, &init->random, sizeof(mt)) &&
      m->motion.offset == issued.motion.offset && m->sequence_offset == issued.sequence_offset &&
      !m->original_call.release_previous && rd(p + 0x41c) == 0 && rd(p + 0x430) == 0x3f800000);
    puts(
        "PASS R104 B04 real getup sample0->1 Give12 brace: paid12, unchanged C1, zero counter MT, four preflight rejects");
  }
  /* Real registered R104 B44 sample19, after repeated kicks raised rank.
   * Force a successful low-bit counter roll: zero saved HP must still win. */
  const unsigned promoted[] = {2, 3, 5};
  for (unsigned ri = 0; ri < sizeof(promoted) / sizeof(promoted[0]); ++ri) {
    const unsigned rank = promoted[ri];
    memcpy(p, saved, n);
    *m = old;
    e->resource = resource;
    memcpy(init->heat, heat, 24);
    init->heat[0x10] = 0;
    wr(player->bytes + 0x2f4, 0x10b00);
    wr(player->bytes + 0x5e8, 29);
    wr(player->bytes + 0x5fc, 0);
    wr(player->bytes + 0x15f4, 0x520);
    r104_wall_put_half(player->bytes + 0x2fe, 0x100);
    wr(p + 0x2f4, 0x10102);
    r104_wall_put_half(p + 0x548, 1000);
    r104_wall_put_half(p + 0x54a, 0);
    wr(p + 0x16d0, 0x24200002);
    wr(p + 0x16d4, 0x08001000);
    wr(p + 0x770, 0);
    wr(p + 0x54c, 0);
    wr(p + 0x1734, 0);
    wr(p + 0x1740, 0);
    wr(p + 0x17cc, 0);
    wr(p + 0x17ac, 0);
    wr(p + 0x17b4, 12);
    r104_wall_put_half(p + 0x17ca, 0);
    p[0x17c3] = 0;
    p[0x17b9] = p[0x17ba] = p[0x17bc] = p[0x17bd] = 2;
    p[0x17bb] = p[0x17bf] = 1;
    wr(body->bytes + 0x40, 0);
    wr(body->bytes + 0x44, 0x0012000a);
    wr(body->bytes + 0x4c, 12);
    wr(body->bytes + 0x60, 3);
    *source = (gh_title_player_view *)player;
    C(rd(p + 0x564) == 0x250 && rd(resource.bytes + 0xb44) == 0x1aa840 &&
      rd(resource.bytes + 0xb48) == 0x1ac600);
    gh_actor_motion_call bind = {0};
    uint32_t pc = 0, draw = 0;
    int ended = 0;
    C(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &m->b, rd(resource.bytes + 0xb44),
                                                     rd(resource.bytes + 0xb48), 0, 5, 0, 0) &&
      !gh_actor_motion_call_step_002a8578(&bind) && bind.complete);
    wr(p + 0x430, 0x41980000);
    wr(p + 0x3a8, 0x3f800000);
    wr(p + 0x444, 0x3f800000);
    C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !ended &&
      m->motion.frames == 61 && m->sequence_time == 19 && r104_wall_short(p + 0x3ac) == 0x208);
    gh_game_mt_seed_0030f2b0(&init->random, 2);
    gh_game_mt expected = init->random;
    C(!gh_game_mt_next_0030f348(&expected, &draw) && draw == 0x6f9d5ca8u);
    if (rank >= 3)
      C(!gh_game_mt_next_0030f348(&expected, &draw));
    const gh_game_mt before_rng = init->random;
    const gh_actor_motion issued = *m;
    uint8_t before_heat[24];
    memcpy(before_heat, init->heat, 24);
    for (unsigned bad = 0; bad < 4; bad++) {
      if (bad == 0)
        wr(p + 0x17ac, 1);
      if (bad == 1)
        wr(body->bytes + 0x4c, 13);
      if (bad == 2)
        ++m->original_call.candidate_offset;
      memcpy(before, p, n);
      gh_enemy202_hit_call denied = {0};
      C(gh_enemy202_hit_0020a178(&denied, enemy, player, bad == 3 ? 4 : rank, &pc) && pc == 0x20a178 &&
        !denied.phase && !memcmp(before, p, n) && !memcmp(before_heat, init->heat, 24) &&
        !memcmp(&before_rng, &init->random, sizeof(before_rng)));
      wr(p + 0x17ac, 0);
      wr(body->bytes + 0x4c, 12);
      *m = issued;
    }
    gh_enemy202_hit_call hit = {0};
    C(!gh_enemy202_hit_0020a178(&hit, enemy, player, rank, &pc) && !pc && hit.phase == 5 && hit.reacted &&
      rd(p + 0x2f4) == 0x701 && !r104_wall_short(p + 0x54a) && !rd(p + 0x17ac) && rd(p + 0x17b4) == 12 &&
      r104_wall_short(p + 0x17ca) == 10 && !memcmp(&expected, &init->random, sizeof(expected)) &&
      m->motion.offset == issued.motion.offset && m->sequence_offset == issued.sequence_offset);
    memcpy(before, p, n);
    C(!gh_enemy202_hit_0020a178(&hit, enemy, player, rank, &pc) && !memcmp(before, p, n) &&
      !memcmp(&expected, &init->random, sizeof(expected)));
  }
  puts("PASS R104 B44 sample 19 ranks 2/3/5, one or two MT draws, no revival, 0701, rejects and retry");
  /* Skill37 publishes Give19 against each retained own-DAT clip. */
  static const struct skill37_case {
    const char *description;
    unsigned row, frames, blend, sample, seq;
    unsigned state, behavior, status, hp, prior, power, result, remaining;
  } skill37_cases[] = {
      {"PASS R104 skill37 Give19 released19C8 debit10 to0101, stun/impact and rejects", 0x19c8, 114, 10,
       0x42b60000, 0, 0x12300, 0x24200002, 0x08001000, 980, 990, 10, 0x101, 970},
      {"PASS R104 skill37 Give19 expired1A18 debit/refund to6F, stun/impact and rejects", 0x1a18, 31, 3,
       0x41c80000, 0, 0x1500, 0x24202402, 0x08001000, 980, 990, 10, 0x6f00, 980},
      {"PASS R104 skill37 Give19 critical19BC/19C4 before frame21, paid20 to0301, stun/impact and raw-power reject",
       0x19bc, 126, 10, 0x41a7fff7, 0x900, 0x11600, 0x24200002, 0x08001400, 880, 890, 10, 0x301, 860},
      {"PASS R104 skill37 on completed 1A38 at action zero", 0x1a38, 76, 10, 0x42960000, 0, 0, 0x24008400,
       0x1000, 1000, 0, 0, 0x101, 990},
      {"PASS R104 skill37 on opening 9D8 recoil", 0x9d8, 91, 2, 0x40000000, 0, 0x10101, 0x24000002, 0x1000,
       990, 1000, 10, 0x101, 980},
      {"PASS R104 skill37 on braced 19E8 sweep with retained C1", 0x19e8, 43, 10, 0x41a80000, 0, 0x14500,
       0x24a00002, 0x08001400, 890, 900, 10, 0x14500, 880},
      {"PASS R104 skill37 on released B0C rise after armor expires", 0xb0c, 76, 10, 0x42480000, 0, 0x10d01,
       0x24200002, 0x08001000, 930, 940, 10, 0x101, 920},
      {"PASS R104 skill37 on braced B0C rise after wall damage", 0xb0c, 76, 10, 0, 8, 0x10d01, 0x24a00002,
       0x08001000, 950, 980, 20, 0x10d01, 940},
      {"PASS R104 skill37 during stunned 9D8 pays ten and selects heavy recoil", 0x9d8, 91, 2, 0x40000000,
       0, 0x10101, 0x24200082, 0x08001000, 850, 860, 10, 0x301, 840},
      {"PASS R104 skill37 on braced B0C with live stun and prior wall damage", 0xb0c, 76, 10, 0x3f800000, 8,
       0x10d01, 0x24a00082, 0x08001000, 830, 850, 10, 0x10d01, 820},
      {"PASS R104 skill37 after B0C brace expires with stun still active", 0xb0c, 76, 10, 0x42480000, 0,
       0x10d01, 0x24200082, 0x08001000, 810, 820, 10, 0x301, 800},
      {"PASS R104 skill37 on the last 1A58 grab interval", 0x1a58, 73, 10, 0x428e0000, 0x10, 0x14b00,
       0x24200002, 0x08001000, 720, 730, 10, 0x101, 710},
  };
  for (unsigned scenario = 0; scenario < sizeof(skill37_cases) / sizeof(skill37_cases[0]); scenario++) {
    const struct skill37_case *c = &skill37_cases[scenario];
    const unsigned guard = c->row == 0x1a18, critical = c->row == 0x19bc, rise = c->row == 0xb0c;
    memcpy(p, saved, n);
    *m = old;
    e->resource = resource;
    init->random = random;
    memcpy(init->heat, heat, 24);
    init->heat[0x10] = 0;
    wr(init->heat, 0x42c80000);
    wr(init->heat + 4, 0);
    wr(init->heat + 8, 0);
    wr(player->bytes + 0x2f4, 0x10b00);
    wr(player->bytes + 0x5e8, 37);
    wr(player->bytes + 0x5fc, 0);
    wr(player->bytes + 0x15f4, 0x520);
    r104_wall_put_half(player->bytes + 0x2fe, 0x100);
    wr(p + 0x2f4, c->state);
    r104_wall_put_half(p + 0x548, 1000);
    r104_wall_put_half(p + 0x54a, c->hp);
    wr(p + 0x16d0, c->behavior);
    wr(p + 0x16d4, c->status);
    wr(p + 0x770, 0);
    wr(p + 0x54c, 0);
    wr(p + 0x1734, 0);
    wr(p + 0x1740, 0);
    wr(p + 0x173c, 0xbeb91480);
    wr(p + 0x17cc, (c->behavior & 0x80u) ? 0x43140000u : 0u);
    wr(p + 0x17ac, c->prior);
    wr(p + 0x17b4, c->power);
    wr(p + 0x17a4, 20);
    wr(p + 0x17a8, 20);
    r104_wall_put_half(p + 0x17ca, 0);
    p[0x17c3] = p[0x1700] = p[0x17bf] = 0;
    p[0x17c3] = rise;
    p[0x17b9] = p[0x17ba] = p[0x17bc] = p[0x17bd] = 2;
    p[0x17bb] = 1;
    wr(p + 0x760, 0);
    wr(p + 0x104, 0);
    wr(p + 0x5a8, 0x3f800000);
    wr(body->bytes + 0x40, 0);
    wr(body->bytes + 0x44, 0x0019000a);
    wr(body->bytes + 0x4c, 10);
    wr(body->bytes + 0x60, 3);
    *source = (gh_title_player_view *)player;
    C(e->object.view.alias_f0 && player->alias_f0);
    float player_position[3];
    memcpy(player_position, player->alias_f0, sizeof(player_position));
    float frontal_position[3];
    memcpy(frontal_position, e->object.view.alias_f0, sizeof(frontal_position));
    frontal_position[2] += 1.0f;
    memcpy(player->alias_f0, frontal_position, sizeof(frontal_position));
    const unsigned row = c->row;
    gh_actor_motion_call bind = {0};
    uint32_t pc = 0;
    int ended = 0;
    C(!gh_actor_motion_call_open_parameters_002a8578(&bind, m, &m->b, rd(resource.bytes + row),
                                                     rd(resource.bytes + row + (critical ? 8 : 4)), 0,
                                                     c->blend, rise ? 2 : 0, !rise && c->row != 0x19e8) &&
      !gh_actor_motion_call_step_002a8578(&bind) && bind.complete);
    /* The actual 19C4 cursor is just below 21. Rounding here would emit a cue early. */
    const uint32_t sample = c->sample;
    unsigned sweep_cues = 0;
    if (c->row == 0x19e8) {
      m->b.sound = r104_sweep_sample_sound;
      m->b.sound_context = &sweep_cues;
    }
    wr(p + 0x430, sample);
    wr(p + 0x3a8, 0x3f800000);
    wr(p + 0x444, 0x3f800000);
    C(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) &&
      !!ended == (c->row == 0x1a38) && r104_wall_short(p + 0x3ac) == c->seq && rd(p + 0x41c) == sample &&
      (!critical || rd(p + 0x430) == 0x41b3fff6u) && m->motion.frames == c->frames &&
      sweep_cues == (c->row == 0x19e8 ? 2u : 0u));
    const gh_actor_motion issued = *m;
    memcpy(before, p, n);
    const gh_game_mt mt = init->random;
    for (unsigned bad = 0; bad < 3; bad++) {
      if (!bad)
        wr(player->bytes + 0x5e8, 36);
      else if (bad == 1)
        wr(body->bytes + 0x4c, 11);
      else
        ++m->original_call.candidate_offset;
      gh_enemy202_hit_call denied = {0};
      C(gh_enemy202_hit_0020a178(&denied, enemy, player, 1, &pc) && !denied.phase &&
        !memcmp(before, p, n) && !memcmp(&mt, &init->random, sizeof(mt)));
      wr(player->bytes + 0x5e8, 37);
      wr(body->bytes + 0x4c, 10);
      *m = issued;
    }
    C(body->index >= 160 && body->index < 416 && body->serial);
    gh_player_give_record *record = &init->hitarea_native->player_give[body->index - 160];
    const gh_player_give_record original_record = *record;
    if (critical) {
      /* Use the packet copied by collision. A simultaneous hit
       * has already changed PL00 by the time Receive reads this Take. */
      *record = (gh_player_give_record){body->serial, 0x10b00u, 36, 0, 0x0019000a, 10};
      gh_enemy202_hit_call denied = {0};
      C(gh_enemy202_hit_0020a178(&denied, enemy, player, 1, &pc) && !denied.phase &&
        !memcmp(before, p, n) && !memcmp(&mt, &init->random, sizeof(mt)));
      record->skill = 37;
      wr(player->bytes + 0x2f4, 0x10001u);
      wr(player->bytes + 0x5e8, 36);
    }
    gh_enemy202_hit_call hit = {0};
    C(!gh_enemy202_hit_0020a178(&hit, enemy, player, 1, &pc) && !pc && hit.phase == 5 && hit.reacted &&
      hit.effect == 0x19 &&
      rd(p + 0x2f4) == c->result && r104_wall_short(p + 0x54a) == c->remaining &&
      rd(p + 0x17ac) == c->hp && rd(p + 0x17b4) == (critical ? 20u : 10u) &&
      m->motion.offset == issued.motion.offset && m->sequence_offset == issued.sequence_offset);
    if (guard)
      C(!memcmp(&mt, &init->random, sizeof(mt)));
    /* The retained result must survive both native post consumers. */
    C(!gh_enemy202_hit_stun_0028ed28(enemy, &pc));
    hit.phase = 9;
    C(!gh_enemy202_impact_00271810(&hit, enemy, player, &pc) && !pc && hit.phase == 10 &&
      (!critical || (hit.impact.bank == 0x58 && hit.impact.index == (init->enemies[0x538] ? 0 : 0x12))));
    *record = original_record;
    wr(player->bytes + 0x2f4, 0x10b00u);
    wr(player->bytes + 0x5e8, 37);
    memcpy(player->alias_f0, player_position, sizeof(player_position));
    puts(c->description);
  }
  puts("PASS R104 real critical skill10/4 -> paid8, slow/chain samples, saturation, retry and wrong C1");
  memcpy(p, saved, n);
  *m = old;
  e->resource = resource;
  init->random = random;
  memcpy(init->heat, heat, 24);
  memcpy(body->bytes, packet, 0x64);
  *source = old_source;
  wr(player->bytes + 0x2f4, player_mode);
  wr(player->bytes + 0x5e8, skill);
  wr(player->bytes + 0x5fc, boost);
  wr(player->bytes + 0x15f4, action);
  r104_wall_put_half(player->bytes + 0x2fe, player_kind);
  free(saved);
  free(before);
  puts(
      "PASS R104 default Give07 chain, light recovery, native MT, death, retry and invalid contacts");
}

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
