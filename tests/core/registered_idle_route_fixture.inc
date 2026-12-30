#include "elf_file_span.h"
#include "frame_state.h"
#include "game_enemy_unarmed_motion.h"

static uint32_t rt_bits(float v)
{
  uint32_t b;
  memcpy(&b, &v, 4);
  return b;
}
static float rt_value(uint32_t b)
{
  float v;
  memcpy(&v, &b, 4);
  return v;
}
static float rt_jitter(float base, uint32_t draw)
{
  fenv_t env;
  C(!feholdexcept(&env) && !fesetround(FE_TOWARDZERO));
  volatile float offset = rt_value(gh_frame_jitter_bits_0031d020_word(draw)) * 6.0f;
  volatile float result = base + offset;
  float out = result;
  C(!fesetenv(&env));
  return out;
}
static void rt_no_change(gh_enemy202_move *s, uint8_t *p, gh_frame_random *frame, int success)
{
  uint8_t before[GH_EM202_BYTES];
  memcpy(before, p, sizeof(before));
  const gh_game_mt mt = s->enemy->entry.b.init->random;
  const gh_frame_random other = *frame;
  int selected = 99;
  const gh_actor_motion_status rc = gh_enemy_idle_route_0026e7d8(s, &selected);
  C((success ? rc == GH_ACTOR_MOTION_OK : rc != GH_ACTOR_MOTION_OK) && selected == 0 &&
    !memcmp(before, p, sizeof(before)) && !memcmp(&mt, &s->enemy->entry.b.init->random, sizeof(mt)) &&
    !memcmp(&other, frame, sizeof(other)));
}
static void check_idle_retreat(gh_enemy_actor *actor, const uint8_t *elf, size_t elf_bytes)
{
  gh_actor_model *model = &actor->entry.initialize.model.model;
  gh_game_init_state *init = actor->entry.b.init;
  uint8_t *p = model->root.bytes;
  C(p && model->root.size >= GH_EM202_BYTES && init && gh_enemy_entry_model_has_registered_resource(model));
  uint8_t saved[GH_EM202_BYTES];
  memcpy(saved, p, sizeof(saved));
  const gh_game_mt saved_random = init->random;
  const uint8_t *code = gh_elf_file_span(elf, elf_bytes, 0x26e7d8, 0x1b0);
  C(code);
  /* OLT compares f0=16 with f1=range; true returns zero (>16).
  * Both jitter calls use 31D020, then mode 14 / immediate 1 at 26E950/958. */
  C(word(code + 0x40) == 0x46010034u && word(code + 0x48) == 0x45010052u &&
    word(code + 0x144) == 0x0c0c7408u && word(code + 0x158) == 0x0c0c7408u &&
    word(code + 0x178) == 0x2406000eu && word(code + 0x180) == 0x24070001u);
  put(p + 0x16d4, 0);
  put(p + 0x738, 0);
  put(p + 0x618, rt_bits(16.0f));
  C(gh_enemy_actor_active(&actor->entry) && gh_own_motion_actor(&actor->motion.motion.b) == actor);
  uint8_t player_bytes[0x700] = {0};
  gh_title_player_view player = {
      .bytes = player_bytes, .size = sizeof(player_bytes), .alias_f0 = player_bytes + 0xf0};
  gh_frame_random frame = {.auxiliary_word = 0x1234, .lcg = {0x5678}, .policy = GH_FRAME_CHOP_REFERENCE};
  gh_enemy202_move move = {
      .enemy = actor,
      .player = &player,
      .grab_frame_random = &frame,
      .runtime = {.entry = &actor->entry, .motion = &actor->motion.motion, .timers = &actor->timers}};
  gh_game_mt_seed_0030f2b0(&init->random, 123);
  put(p + 0x564, 0x210);
  rt_no_change(&move, p, &frame, 1);
  put(p + 0x564, 0x211);
  put(p + 0x16d4, 0x20);
  rt_no_change(&move, p, &frame, 1);
  put(p + 0x16d4, 0);
  put(p + 0x618, rt_bits(nextafterf(16.0f, INFINITY)));
  rt_no_change(&move, p, &frame, 1);
  put(p + 0x618, rt_bits(16.0f));
  move.player = NULL;
  rt_no_change(&move, p, &frame, 0);
  move.player = &player;
  put(p + 0x738, 1);
  rt_no_change(&move, p, &frame, 0);
  put(p + 0x738, 0);
  model->native_identity = NULL;
  rt_no_change(&move, p, &frame, 0);
  model->native_identity = model;
  const size_t extent = actor->motion.motion.b.resource_bytes;
  actor->motion.motion.b.resource_bytes--;
  rt_no_change(&move, p, &frame, 0);
  actor->motion.motion.b.resource_bytes = extent;
  init->random.index = 626;
  rt_no_change(&move, p, &frame, 0);
  /* First/second candidates, equal-distance later candidate, and same XZ
  * with extreme altitude. The last case must ignore Y in 1F7EB0. */
  const float players[4][3] = {
      {-0.5f, 0, -11}, {-1.8f, 0, -32}, {-1.15f, 0, -21.5f}, {-0.5f, 1.0e20f, -11}};
  const unsigned far_index[4] = {1, 0, 1, 1};
  const float points[2][3] = {{-0.5f, 0, -11}, {-1.8f, 0, -32}};
  for (unsigned i = 0; i < 4; i++) {
    memcpy(player.alias_f0, players[i], 12);
    put(p + 0x618, rt_bits(i == 1 ? 0.0f : 16.0f));
    gh_game_mt_seed_0030f2b0(&init->random, 123 + i % 3);
    gh_game_mt expected = init->random;
    uint32_t x, z;
    C(!gh_game_mt_next_0030f348(&expected, &x) && !gh_game_mt_next_0030f348(&expected, &z));
    const gh_frame_random other = frame;
    int selected = 99;
    const int rounding = fegetround();
    C(!gh_enemy_idle_route_0026e7d8(&move, &selected) && selected == 1 && fegetround() == rounding);
    const float *point = points[far_index[i]];
    C(word(p + 0x16b0) == rt_bits(rt_jitter(point[0], x)) && word(p + 0x16b4) == 0 &&
      word(p + 0x16b8) == rt_bits(rt_jitter(point[2], z)) && word(p + 0x16c0) == 0x42f00000 &&
      word(p + 0x16c4) == 14 && word(p + 0x2f4) == 0x1300 &&
      !memcmp(&expected, &init->random, sizeof(expected)) && !memcmp(&frame, &other, sizeof(other)));
  }
  memcpy(p, saved, sizeof(saved));
  init->random = saved_random;
}
