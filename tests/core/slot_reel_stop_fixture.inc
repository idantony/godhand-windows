/* Included after the first Move fixture; all source patterns come from ISO. */
typedef struct {
  float rotation, speed;
  unsigned writes, positions, reads, fail_position;
} slot_stop_scroll;
static int slot_stop_read(void *context, const void *owner, float *value)
{
  slot_stop_scroll *s = context;
  C(owner == s);
  s->reads++;
  *value = s->rotation;
  return 1;
}
static int slot_stop_speed(void *context, const void *owner, float value, uint32_t *pc)
{
  slot_stop_scroll *s = context;
  (void)pc;
  C(owner == s);
  s->writes++;
  s->speed = value;
  return 1;
}
static int slot_stop_position(void *context, const void *owner, float value, uint32_t *pc)
{
  slot_stop_scroll *s = context;
  C(owner == s);
  s->positions++;
  if (s->fail_position) {
    s->fail_position--;
    *pc = 0x149eb8;
    return 0;
  }
  s->rotation = value;
  return 1;
}
static void slot_stop_setup(gh_slot_reel_move *w, slot_stop_scroll *s, const uint8_t row[84])
{
  memset(w, 0, sizeof(*w));
  memset(s, 0, sizeof(*s));
  C(gh_slot_reel_initialize_001e8df0(&w->reel, s, row, 84, 21));
  for (unsigned i = 0; i < 5; i++)
    for (unsigned j = 0; j < 3; j++)
      w->requests[i][j] = 9;
  w->phase = 4;
  w->flags = 3;
  w->speed_limit = gh_slot_reel_float(0x3e097a6e);
  w->reel.speed = w->speed_limit;
}
static unsigned slot_stop_oracle(const gh_slot_reel_move *w, unsigned start, int lane, uint32_t wanted)
{
  for (unsigned i = 0; i < 21; i++) {
    unsigned at = (start + i) % 21;
    unsigned pos = (at + 21 + (unsigned)(lane + 21)) % 21;
    if (w->reel.pattern[pos] == wanted)
      return at;
  }
  return 99;
}
static void slot_reel_stop_fixture(const uint8_t rows[3][84])
{
  uint32_t pc;
  gh_slot_reel_move w;
  slot_stop_scroll s;
  for (unsigned table = 0; table < 3; table++) {
    /* Slot1 priorities are center, previous, next, each with inclusive slip. */
    for (unsigned lane = 0; lane < 3; lane++) {
      slot_stop_setup(&w, &s, rows[table]);
      w.stop_slip = 20;
      w.requests[0][lane] = w.reel.pattern[8];
      int offset = lane == 0 ? 1 : lane == 2 ? -1 : 0;
      unsigned expected = slot_stop_oracle(&w, 1, offset, w.requests[0][lane]);
      C(gh_slot_reel_stop_target(&w, 0, 1, &pc) && w.target_index == expected && w.phase == 5 &&
        !(w.flags & 2));
      C(w.requests[4][0] == w.reel.pattern[(expected + 1) % 21] &&
        w.requests[4][1] == w.reel.pattern[expected] &&
        w.requests[4][2] == w.reel.pattern[(expected + 20) % 21]);
    }
    slot_stop_setup(&w, &s, rows[table]);
    w.stop_slip = 0;
    w.requests[0][1] = 10;
    C(gh_slot_reel_stop_target(&w, 0, 1, &pc) &&
      w.target_index == 1); /* authored miss falls back, not invent match */
    slot_stop_setup(&w, &s, rows[table]);
    w.requests[0][1] = w.reel.pattern[8];
    w.flags |= 8;
    C(gh_slot_reel_stop_target(&w, 0, 1, &pc) && w.target_index == 1); /* bit8 bypasses forced lane */
    for (unsigned lane = 0; lane < 3; lane++) {
      slot_stop_setup(&w, &s, rows[table]);
      w.extra_c8 = (uint8_t)lane;
      w.requests[0][0] = w.reel.pattern[8];
      int offset = lane == 0 ? 1 : lane == 2 ? -1 : 0;
      unsigned expected = slot_stop_oracle(&w, 1, offset, w.requests[0][0]);
      C(gh_slot_reel_stop_target(&w, 0, 2, &pc) && w.target_index == expected && w.phase == 4 &&
        !(w.flags & 2));
      C(w.requests[1][2] == w.reel.pattern[(expected + 1) % 21] &&
        w.requests[2][0] == w.reel.pattern[expected] && w.extra_e0 == w.reel.pattern[(expected + 20) % 21]);
    }
    /* Conversion is EE ChopZero:1.75positions starts at2, not nearest+1=3. */
    slot_stop_setup(&w, &s, rows[table]);
    float rad = gh_slot_reel_float(0x3c8efa35) * (1.75f * gh_slot_reel_float(0x41892492));
    C(gh_slot_reel_stop_target(&w, rad, 1, &pc) && w.target_index == 2);
  }
  for (unsigned family = 1; family <= 2; family++) {
    slot_stop_setup(&w, &s, rows[0]);
    gh_slot_reel_move_bindings b = {&s, slot_stop_read, slot_stop_speed, slot_stop_position};
    /* In-range real turn then stop: the simulated scroll owns integration,
   * while Move only writes speed and eventually the exact snapped angle. */
    w.phase = 0;
    w.flags = 0;
    C(gh_slot_reel_move_native(&w, &b, 0, family, &pc) && w.phase == 1);
    w.phase = 2;
    for (uint64_t frame = 1; frame <= 31; frame++) {
      s.rotation += s.speed;
      C(gh_slot_reel_move_native(&w, &b, frame, family, &pc));
    }
    C(w.phase == 3 && w.reel.speed == w.speed_limit);
    w.phase = 4;
    unsigned finished = 0;
    for (uint64_t frame = 32; frame < 60; frame++) {
      s.rotation += s.speed;
      C(gh_slot_reel_move_native(&w, &b, frame, family, &pc));
      if (w.phase == 6) {
        finished = 1;
        break;
      }
    }
    C(finished && w.reel.speed == 0 && s.speed == 0 && (w.flags & 4) && !(w.flags & 2) && s.positions == 1);
    C(w.reel.visible[1] == w.reel.pattern[w.target_index]);
    /* A stop farther than this frame's speed must preserve rotation/speed,
   * then converge as the same scroll advances. Slot2 re-selects in phase4;
   * Slot1 fixes its target once and stays in phase5. */
    slot_stop_setup(&w, &s, rows[0]);
    C(gh_slot_reel_move_native(&w, &b, 70, family, &pc) && w.phase == (family == 1 ? 5u : 4u));
    C(!s.writes && !s.positions && w.reel.speed == w.speed_limit && w.target_index == 1);
    for (uint64_t frame = 71; frame < 80 && w.phase != 6; frame++) {
      s.rotation += w.reel.speed;
      C(gh_slot_reel_move_native(&w, &b, frame, family, &pc));
    }
    C(w.phase == 6 && s.positions == 1 && s.writes == 1 && w.target_index == 1);
    /* Native speed-zero and pose submission are separate resumable operations. */
    slot_stop_setup(&w, &s, rows[0]);
    w.reel.speed = 1;
    s.fail_position = 1;
    C(!gh_slot_reel_move_native(&w, &b, 100, family, &pc) && pc == 0x149eb8);
    C(w.stage == 11 && !w.reel.speed && !s.speed && s.writes == 1 && s.positions == 1);
    C(gh_slot_reel_move_native(&w, &b, 100, family, &pc) && w.phase == 6 && s.writes == 1 &&
      s.positions == 2);
    unsigned reads = s.reads;
    C(gh_slot_reel_move_native(&w, &b, 100, family, &pc) && s.reads == reads);
  }
  slot_stop_setup(&w, &s, rows[0]);
  w.requests[0][0] = 10;
  w.extra_c8 = 1;
  gh_slot_reel_move before = w;
  C(!gh_slot_reel_stop_target(&w, 0, 2, &pc) && pc == 0x1e8a40 && !memcmp(&w, &before, sizeof(w)));
  /* A deny set covering every symbol would loop forever in original data;
  * bounded host refusal preserves the scan PC, never chooses a forbidden row. */
  slot_stop_setup(&w, &s, rows[0]);
  for (unsigned i = 0; i < 21; i++)
    w.reel.pattern[i] = 1;
  w.requests[2][0] = 1;
  before = w;
  C(!gh_slot_reel_stop_target(&w, 0, 1, &pc) && pc == 0x1e83a0 && !memcmp(&w, &before, sizeof(w)));
  slot_stop_setup(&w, &s, rows[0]);
  for (unsigned i = 0; i < 21; i++)
    w.reel.pattern[i] = 1;
  w.requests[0][2] = 1;
  before = w;
  C(!gh_slot_reel_stop_target(&w, 0, 2, &pc) && pc == 0x1e8b10 && !memcmp(&w, &before, sizeof(w)));
  slot_stop_setup(&w, &s, rows[0]);
  w.requests[0][0] = 10;
  w.extra_c8 = 3;
  C(gh_slot_reel_stop_target(&w, 0, 2, &pc) &&
    w.target_index == 1); /* original default selector falls through */
  fenv_t env;
  C(!fegetenv(&env));
  C(!fesetround(FE_UPWARD));
  C(!feclearexcept(FE_ALL_EXCEPT) && !feraiseexcept(FE_INVALID | FE_DIVBYZERO));
  int flags = fetestexcept(FE_ALL_EXCEPT);
  slot_stop_setup(&w, &s, rows[0]);
  C(gh_slot_reel_stop_target(&w, 0, 1, &pc));
  C(fegetround() == FE_UPWARD && fetestexcept(FE_ALL_EXCEPT) == flags);
  C(!fesetenv(&env));
  puts(
      "PASS Slot1/Slot2 actual phase4/5 distinct forced/denied stop, EE truncation, complete real-row spin-to-snap, callback resume and impossible-table refusal");
}
