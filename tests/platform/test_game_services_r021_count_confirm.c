#include "../../src/platform/game_services.c"
#define T(x)                                                                                               \
  do {                                                                                                     \
    if (!(x)) {                                                                                            \
      fprintf(stderr, "R021confirm line%d %s\n", __LINE__, #x);                                            \
      exit(1);                                                                                             \
    }                                                                                                      \
  } while (0)
typedef struct {
  unsigned calls, confirm, prefix, tally, fail_confirm;
} count_probe;
static gh_r020_status count_sound(void *context, uint32_t bank, uint32_t program, uint32_t *pc)
{
  count_probe *p = context;
  T(!bank && (program == 0x15e || program == 0x161 || program == 0x165));
  ++p->calls;
  if (program == 0x161)
    ++p->prefix;
  if (program == 0x165)
    ++p->tally;
  if (program == 0x15e) {
    ++p->confirm;
    if (p->fail_confirm) {
      --p->fail_confirm;
      *pc = 0x2cb8a0;
      return GH_R020_UNSUPPORTED;
    }
  }
  return GH_R020_OK;
}
static uint8_t *count_load(gh_disc *d, const char *path, size_t *n)
{
  size_t i;
  gh_disc_entry e;
  T(!gh_disc_find(d, path, &i) && !gh_disc_entry_at(d, i, &e));
  *n = (size_t)e.size;
  uint8_t *b = malloc(*n);
  T(b && !gh_disc_read(d, i, 0, b, *n));
  return b;
}
static unsigned count_half(const uint8_t *p)
{
  return p[0] | (unsigned)p[1] << 8;
}
static void count_put_half(uint8_t *p, unsigned n)
{
  p[0] = (uint8_t)n;
  p[1] = (uint8_t)(n >> 8);
}
static uint32_t authored_award(const uint8_t *rel, unsigned stage, unsigned count, int npc)
{
  const uint8_t *r = rel + 0x2cf8 + stage * 0x54;
  if (npc)
    return count * (uint32_t)(int16_t)count_half(r + 0x50);
  for (unsigned i = 0; i < 5; i++)
    if (i == 4 || count <= (unsigned)(int16_t)count_half(r + 0x20 + 8 * i))
      return u32(r + 0x24 + 8 * i);
  T(0);
  return 0;
}
/* Oracle reads the actual REL records, independently of the native payout. */
static uint32_t authored_time_award(const uint8_t *rel, unsigned stage, uint32_t ticks, unsigned variant)
{
  const uint8_t *r = rel + 0x2cf8 + stage * 0x54;
  const uint32_t minutes = ticks / 30 / 60;
  for (unsigned i = 0; i < 4; ++i)
    if (i == 3 || (int32_t)minutes < (int16_t)count_half(r + 8 * i))
      return u32(r + 4 + 8 * i) * variant;
  T(0);
  return 0;
}
static gh_r020_status time_draw(void *context, const gh_id_base *base, const gh_id_draw_job *job,
                                uint32_t *pc)
{
  (void)context;
  (void)base;
  (void)job;
  (void)pc;
  return GH_R020_OK;
}
static void time_confirm_case(gh_game_services *s, count_probe *p, const uint8_t *rel, unsigned stage,
                              uint32_t ticks, unsigned phase, int pause)
{
  uint8_t *w = (uint8_t *)s->b.work, *save = s->b.save.bytes;
  s->results_state = 1;
  s->results_phase = (uint16_t)phase;
  s->results_count_skip_pending = 0;
  s->results_clear_variant = 2;
  s->results_time_bonus = 0;
  s->prepare.global_0061a994 = ticks;
  w[0x5b7] = (uint8_t)stage;
  w32(w + 0x1a0, 0x10000000u);
  w32(save + 0xbbc, 0x12345678u);
  for (unsigned i = 7; i <= 15; ++i)
    s->results_entries[i]->seed = 0xfeed0000u + i;
  float origin;
  memcpy(&origin, s->results_entries[1]->source + 8, 4);
  s->results_entries[1]->pos_x = origin + 532.0f;
  *p = (count_probe){.fail_confirm = (unsigned)pause};
  const gh_game_mt before = s->b.init->random;
  const uint32_t money = u32(save + 0x20);
  uint32_t pc = 0;
  gh_scene_status status = room_results_confirm_time(s, &pc);
  if (pause) {
    T(status == GH_SCENE_UNSUPPORTED && pc == 0x2cb8a0 && s->results_state == 1 &&
      s->results_phase == phase && s->results_count_skip_pending == 2);
    T(!s->results_time_bonus && s->results_entries[8]->seed == 0xfeed0008u &&
      s->results_entries[15]->seed == 0xfeed000fu && u32(save + 0xbbc) == 0x12345678u);
    w32(w + 0x1a0, 0);
    status = room_results_confirm_time(s, &pc);
  }
  T(!status && s->results_state == 2 && !s->results_phase && !s->results_count_skip_pending);
  T(p->confirm == (pause ? 2u : 1u) && !p->prefix && !p->tally);
  T(s->results_entries[8]->seed == ticks / 30 % 60 && s->results_entries[9]->seed == ticks / 30 / 60 % 60 &&
    s->results_entries[10]->seed == ticks / 30 / 3600);
  T(s->results_time_bonus == authored_time_award(rel, stage, ticks, 2) &&
    s->results_entries[15]->seed == s->results_time_bonus);
  /* REL04D8 stores entry i at +60+4*i; REL0E9C loads +9C: entry15, not7. */
  T(s->results_entries[7]->seed == 0xfeed0007u);
  for (unsigned i = 11; i <= 14; ++i)
    T(s->results_entries[i]->seed == 0xfeed0000u + i);
  T(s->results_entries[1]->pos_x == origin && u32(save + 0xbbc) == 0x12345678u &&
    u32(save + 0x20) == money && !memcmp(&before, &s->b.init->random, sizeof(before)));
}
static void time_cases(gh_game_services *s, count_probe *p, const uint8_t *rel)
{
  /* All nine original records, immediately below/at/above each strict boundary. */
  const unsigned minutes[] = {0, 29, 30, 31, 59, 60, 61, 89, 90, 91};
  for (unsigned stage = 0; stage < 9; ++stage)
    for (unsigned i = 0; i < sizeof(minutes) / sizeof(*minutes); ++i)
      time_confirm_case(s, p, rel, stage, (minutes[i] * 60 + 59) * 30 + 29, 1, i == 2);
  time_confirm_case(s, p, rel, 8, UINT32_MAX, 2, 1);
  time_confirm_case(s, p, rel, 7, 0, 3, 1);
  /* Exercise actual phase0 -> heading/phase1 -> paused cue dispatch, then retry
   * without Cross. The pending branch must not replay prefix or slide again. */
  uint16_t screen = 15;
  s->b.screen_state_5cae40 = &screen;
  s->b.title_callbacks.draw_entry = time_draw;
  s->results_state = 1;
  s->results_phase = s->results_count_skip_pending = 0;
  s->prepare.global_0061a994 = 123456;
  ((uint8_t *)s->b.work)[0x5b7] = 7;
  w32((uint8_t *)s->b.work + 0x1a0, 0x10000000u);
  w32(s->b.save.bytes + 0xbbc, 55);
  float origin;
  memcpy(&origin, s->results_entries[1]->source + 8, 4);
  s->results_entries[1]->pos_x = origin + 532.0f;
  *p = (count_probe){.fail_confirm = 1};
  uint32_t pc = 0;
  T(room_results_move(s, &pc) == GH_SCENE_UNSUPPORTED && pc == 0x2cb8a0 && s->results_phase == 1 &&
    s->results_count_skip_pending == 2 && p->prefix == 1 &&
    s->results_entries[1]->pos_x == origin + 452.0f);
  w32((uint8_t *)s->b.work + 0x1a0, 0);
  T(!room_results_move(s, &pc) && s->results_state == 2 && !s->results_phase &&
    !s->results_count_skip_pending && p->prefix == 1 && p->confirm == 2 &&
    u32(s->b.save.bytes + 0xbbc) == 55);
  /* Natural completion alone adds raw ticks once; a later confirm in phase3
   * may finalize the display but must not add them again. */
  s->results_state = 1;
  s->results_phase = 2;
  s->prepare.global_0061a994 = 30 * 5 + 17;
  s->results_entries[8]->seed = 0;
  s->results_entries[9]->seed = 0;
  s->results_entries[10]->seed = 0;
  room_results_count_time(s);
  T(s->results_phase == 2 && s->results_entries[8]->seed == 5 && u32(s->b.save.bytes + 0xbbc) == 55);
  room_results_count_time(s);
  T(s->results_phase == 3 && u32(s->b.save.bytes + 0xbbc) == 55 + 30 * 5 + 17);
  w32((uint8_t *)s->b.work + 0x1a0, 0x10000000u);
  *p = (count_probe){0};
  T(!room_results_confirm_time(s, &pc) && s->results_state == 2 &&
    u32(s->b.save.bytes + 0xbbc) == 55 + 30 * 5 + 17 && p->confirm == 1);
  /* Phase4 has finished naturally and ignores Cross. */
  s->results_state = 1;
  s->results_phase = 4;
  *p = (count_probe){0};
  T(!room_results_confirm_time(s, &pc) && s->results_state == 1 && s->results_phase == 4 && !p->calls &&
    !s->results_count_skip_pending);
  s->b.screen_state_5cae40 = NULL;
}
static void confirm_case(gh_game_services *s, count_probe *p, const uint8_t *rel, int npc, unsigned count,
                         unsigned phase, int pause)
{
  uint8_t *w = (uint8_t *)s->b.work, *save = s->b.save.bytes;
  const unsigned state = npc ? 3 : 2, number = npc ? 14 : 12, award = number - 1;
  s->results_state = (uint16_t)state;
  s->results_phase = (uint16_t)phase;
  s->results_count_skip_pending = 0;
  s->results_continue_bonus = s->results_npc_fine = 0;
  count_put_half(save + (npc ? 0x96 : 0x12), count);
  w[0x5b7] = 7;
  w32(w + 0x1a0, 0x10000000u);
  const uint32_t expected = authored_award(rel, 7, count, npc);
  if (phase == 3) {
    if (npc)
      s->results_npc_fine = expected;
    else
      s->results_continue_bonus = expected;
  }
  float origin;
  memcpy(&origin, s->results_entries[state]->source + 8, 4);
  s->results_entries[state]->pos_x = origin + 532.0f;
  s->results_entries[number]->seed = 0;
  s->results_entries[award]->seed = 0;
  *p = (count_probe){.fail_confirm = (unsigned)pause};
  const gh_game_mt before = s->b.init->random;
  const uint32_t money = u32(save + 0x20);
  uint32_t pc = 0;
  gh_scene_status status = room_results_count_continue_or_npc(s, &pc);
  if (pause) {
    T(status == GH_SCENE_UNSUPPORTED && pc == 0x2cb8a0 && s->results_state == state &&
      s->results_count_skip_pending == state + 1);
    const unsigned tally = p->tally, prefix = p->prefix;
    const uint32_t seed = s->results_entries[number]->seed;
    const float x = s->results_entries[state]->pos_x;
    if (phase == 2)
      T(seed == 5);
    if (phase == 1)
      T(x == origin + 452.0f);
    w32(w + 0x1a0, 0);
    status = room_results_count_continue_or_npc(s, &pc);
    T(p->tally == tally && p->prefix == prefix && p->confirm == 2);
  }
  T(!status && s->results_state == state + 1 && !s->results_phase && !s->results_count_skip_pending);
  T(s->results_entries[number]->seed == count &&
    s->results_entries[award]->seed == (npc ? 0u - expected : expected));
  T((npc ? s->results_npc_fine : s->results_continue_bonus) == expected &&
    s->results_entries[state]->pos_x == origin);
  T(!memcmp(&before, &s->b.init->random, sizeof(before)) && u32(save + 0x20) == money);
}
static void kill_confirm_case(gh_game_services *s, count_probe *p, unsigned phase, int pause,
                              unsigned variant)
{
  uint8_t *w = (uint8_t *)s->b.work, *save = s->b.save.bytes;
  const unsigned values[5] = {17, 13, 9, 777, 6};
  for (unsigned i = 0; i < 5; i++)
    count_put_half(save + 0x8c + 2 * i, values[i]);
  s->results_state = 4;
  s->results_phase = (uint16_t)phase;
  s->results_kills_skip_pending = 0;
  s->results_clear_variant = (uint16_t)variant;
  s->results_kill_bonus = phase == 3 ? 7250u * variant : 0;
  for (unsigned i = 16; i <= 20; i++)
    s->results_entries[i]->seed = 0;
  float origin;
  memcpy(&origin, s->results_entries[4]->source + 8, 4);
  s->results_entries[4]->pos_x = origin + 532.0f;
  w32(w + 0x1a0, 0x10000000u);
  *p = (count_probe){.fail_confirm = (unsigned)pause};
  const gh_game_mt before = s->b.init->random;
  const uint32_t money = u32(save + 0x20);
  uint32_t pc = 0;
  gh_scene_status status = room_results_tally_kills(s, &pc);
  if (pause) {
    T(status == GH_SCENE_UNSUPPORTED && pc == 0x2cb8a0 && s->results_state == 4 &&
      s->results_kills_skip_pending);
    if (phase == 2)
      for (unsigned i = 0; i < 4; i++)
        T(s->results_entries[16 + i]->seed == 5);
    const unsigned prefix = p->prefix, tally = p->tally;
    w32(w + 0x1a0, 0);
    status = room_results_tally_kills(s, &pc);
    T(p->confirm == 2 && p->prefix == prefix && p->tally == tally);
  }
  T(!status && s->results_state == 5 && !s->results_phase && !s->results_kills_skip_pending);
  T(s->results_entries[16]->seed == 17 && s->results_entries[17]->seed == 13 &&
    s->results_entries[18]->seed == 9 && s->results_entries[19]->seed == 6);
  /* Rank4's777 is deliberately excluded by original getKillEmNum(1,2,3,5). */
  T(s->results_kill_bonus == 7250u * variant && s->results_entries[20]->seed == 7250u * variant);
  T(s->results_entries[4]->pos_x == origin && !memcmp(&before, &s->b.init->random, sizeof(before)) &&
    u32(save + 0x20) == money);
}
int main(int argc, char **argv)
{
  T(argc == 2);
  gh_disc *d;
  T(!gh_disc_open(argv[1], &d));
  size_t ln, n, rn;
  uint8_t *language = count_load(d, "etc/core_usa.bin", &ln),
          *raw = count_load(d, "id/local/US/idgameclear_US.idd", &n),
          *rel = count_load(d, "dll/debugoptimize/r021.rel", &rn);
  T(rn > 0x2cf8 + 9 * 0x54);
  gh_bundle pack;
  gh_bundle_entry lang;
  gh_id_state *manager = calloc(1, sizeof(*manager));
  gh_id_runtime *runtime = NULL;
  T(manager && !gh_bundle_open(language, ln, &pack) && !gh_id_find_language_data(&pack, &lang) &&
    !gh_id_system_init_002acc70(manager, &lang));
  const gh_bundle_entry idd = {.bytes = raw, .size = n};
  T(!gh_id_set_data_002accf8(manager, 0x10, &idd) && !gh_id_runtime_create(manager, 1, &runtime));
  gh_game_services *s = calloc(1, sizeof(*s));
  gh_game_init_state *init = malloc(sizeof(*init));
  uint8_t *save = calloc(1, GH_CORE_SAVE_BYTES);
  gh_boot_work work = {0};
  count_probe probe = {0};
  T(s && init && save);
  gh_game_init_state_initialize(init);
  gh_game_mt_seed_0030f2b0(&init->random, 123);
  work.room = 0x21;
  s->b.work = &work;
  s->b.init = init;
  s->b.save = (gh_core_save_view){save, GH_CORE_SAVE_BYTES};
  s->b.id = manager;
  s->b.runtime = &runtime;
  s->b.title_callbacks.context = &probe;
  s->b.title_callbacks.program_se = count_sound;
  int original, freed;
  T(!gh_id_base_initialize_002a9ea0(runtime, &s->results_base, 0x10, 0, room_results_random, &init->random,
                                    &original) &&
    original && s->results_base.entry_count >= 34);
  for (unsigned i = 0; i < 34; i++)
    T(!gh_id_base_get_work_002aa410(runtime, &s->results_base, i, s->results_entries + i, &original) &&
      !original);
  time_cases(s, &probe, rel);
  const unsigned thresholds[] = {0, 1, 3, 4, 9, 10, 15, 16, 65535};
  for (unsigned i = 0; i < sizeof(thresholds) / sizeof(*thresholds); i++)
    confirm_case(s, &probe, rel, 0, thresholds[i], 1, 0);
  confirm_case(s, &probe, rel, 1, 0, 1, 0);
  confirm_case(s, &probe, rel, 1, 32767, 1, 0);
  /* Stop the actual confirmation cue after the natural prefix. The retry
  * receives no button and must complete the same committed operation. */
  confirm_case(s, &probe, rel, 0, 17, 0, 1);
  confirm_case(s, &probe, rel, 0, 17, 2, 1);
  confirm_case(s, &probe, rel, 0, 4, 3, 1);
  confirm_case(s, &probe, rel, 1, 20, 2, 1);
  confirm_case(s, &probe, rel, 1, 1, 3, 1);
  kill_confirm_case(s, &probe, 0, 1, 1);
  kill_confirm_case(s, &probe, 1, 0, 2);
  kill_confirm_case(s, &probe, 2, 1, 1);
  kill_confirm_case(s, &probe, 3, 1, 2);
  s->results_state = 4;
  s->results_phase = 4;
  probe = (count_probe){0};
  w32((uint8_t *)&work + 0x1a0, 0x10000000u);
  uint32_t kills_pc = 0;
  T(!room_results_tally_kills(s, &kills_pc) && s->results_state == 5 && !s->results_phase && !probe.calls);
  s->results_state = 4;
  s->results_phase = 2;
  count_put_half(save + 0x8c, 0xffff);
  T(room_results_tally_kills(s, &kills_pc) == GH_SCENE_ARGUMENT && !probe.calls &&
    !s->results_kills_skip_pending);
  count_put_half(save + 0x8c, 17);
  s->results_kills_skip_pending = 1;
  s->results_state = 5;
  T(room_results_tally_kills(s, &kills_pc) == GH_SCENE_ARGUMENT && !probe.calls);
  s->results_kills_skip_pending = 0;
  /* Natural phase4 is already complete: Cross must not cue or skip twice. */
  s->results_state = 2;
  s->results_phase = 4;
  s->results_count_skip_pending = 0;
  probe = (count_probe){0};
  w32((uint8_t *)&work + 0x1a0, 0x10000000u);
  uint32_t pc = 0;
  T(!room_results_count_continue_or_npc(s, &pc) && s->results_state == 3 && !s->results_phase &&
    !probe.calls);
  ((uint8_t *)&work)[0x5b7] = 0xff;
  s->results_state = 2;
  s->results_phase = 1;
  T(room_results_count_continue_or_npc(s, &pc) == GH_SCENE_UNSUPPORTED && pc == 0x16b4 && !probe.calls &&
    !s->results_count_skip_pending);
  ((uint8_t *)&work)[0x5b7] = 7;
  s->results_state = 3;
  s->results_phase = 2;
  count_put_half(save + 0x96, 0xffff);
  w32((uint8_t *)&work + 0x1a0, 0);
  T(room_results_count_continue_or_npc(s, &pc) == GH_SCENE_ARGUMENT && !probe.calls);
  count_put_half(save + 0x96, 20);
  s->results_count_skip_pending = 3;
  T(room_results_count_continue_or_npc(s, &pc) == GH_SCENE_ARGUMENT && !probe.calls);
  T(!gh_id_base_release_002aa078(runtime, &s->results_base, &original, &freed) && freed &&
    !gh_id_runtime_destroy(runtime));
  free(save);
  free(init);
  free(s);
  free(manager);
  free(rel);
  free(raw);
  free(language);
  gh_disc_close(d);
  puts(
      "PASS actual R021 ID/REL continue thresholds and NPC confirm, prefix/cue retry, phase4 and strict negative domains");
  return 0;
}
