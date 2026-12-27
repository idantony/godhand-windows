/* Actual CustomIDWork setters and2D5DE0 on a copy of an ISO-backed ID
 * entry. IDBase retains ownership; these checks never manufacture a job. */
#include "game_custom_id.h"
static uint32_t custom_id_color_sample(uint32_t from, uint32_t to, float sine)
{
  uint32_t result = 0;
  for (unsigned i = 0; i < 4; i++) {
    const int a = (int)((from >> (8 * i)) & 255u), b = (int)((to >> (8 * i)) & 255u);
    volatile float product = (float)(b - a) * sine;
    volatile float channel = (float)a + product;
    result |= (uint32_t)(uint8_t)(int32_t)channel << (8 * i);
  }
  return result;
}
static void custom_id_fixture(const gh_id_entry *authored)
{
  C(authored && authored->source);
  gh_id_entry entry = *authored, untouched = *authored;
  entry.pos_x = 12;
  entry.pos_y = -8;
  entry.off_x = 1;
  entry.off_y = 2;
  entry.color_base = 0x80604020u;
  entry.layer = -3;
  entry.flags = 0x84000011u;
  gh_custom_id_work work;
  memset(&work, 0xa5, sizeof work);
  gh_custom_id_construct_002d5d60(&work);
  C(!work.entry && !work.offset_flags && !work.color_flags && !work.scale_flags);
  uint32_t pc = 0xdeadbeef;
  C(gh_custom_id_move_002d5de0(&work, &pc) && !pc);
  C(!gh_custom_id_initialize_002d5da8(&work, NULL));
  C(!gh_custom_id_offset_x_002d66d0(&work, 3) && !gh_custom_id_lerp_y_002d67f0(&work, 1, 2, 3));
  C(gh_custom_id_initialize_002d5da8(&work, &entry));
  C(work.entry == &entry && work.base_x == 12 && work.base_y == -8 && work.base_color == 0x80604020u &&
    work.base_layer == -3);
  gh_custom_id_display_002d6490(&work, 0);
  C(entry.flags == 0xa4000011u);
  gh_custom_id_display_002d6490(&work, 1);
  C(entry.flags == 0x84000011u);
  gh_custom_id_display_002d6490(&work, 2);
  C(entry.flags == 0xa4000011u);
  gh_custom_id_integer_002d6548(&work, 0xfedcba98u);
  C(entry.seed == 0xfedcba98u);
  C(gh_custom_id_offset_x_002d66d0(&work, -13) && entry.off_x == -13);
  C(gh_custom_id_offset_y_002d66f8(&work, 9) && entry.off_y == 9);
  gh_custom_id_work before = work;
  C(!gh_custom_id_lerp_x_002d6768(&work, -8, 8, 0) && !memcmp(&work, &before, sizeof work));
  C(gh_custom_id_lerp_x_002d6768(&work, -8, 8, 4) && work.offset_flags == 3 && !work.offset_frame);
  C(entry.off_x == -13); /* Setter schedules; Move advances before sampling. */
  const float x[] = {-4, 0, 4, 8};
  for (unsigned i = 0; i < 4; i++) {
    C(gh_custom_id_move_002d5de0(&work, &pc) && !pc);
    C(entry.off_x == x[i] && entry.off_y == 9);
  }
  C(!work.offset_flags && work.offset_frame == 4);
  C(gh_custom_id_move_002d5de0(&work, &pc) && entry.off_x == 8);
  /* X and Y deliberately replace the same original animation clock. */
  C(gh_custom_id_lerp_x_002d6768(&work, 0, 80, 4));
  C(gh_custom_id_lerp_y_002d67f0(&work, 10, 30, 2) && work.offset_flags == 9);
  C(gh_custom_id_move_002d5de0(&work, &pc) && entry.off_y == 20 && entry.off_x == 8);
  C(gh_custom_id_move_002d5de0(&work, &pc) && entry.off_y == 30 && entry.off_x == 8 && !work.offset_flags);
  C(gh_custom_id_lerp_x_002d6768(&work, 0, 80, 4));
  C(gh_custom_id_offset_y_002d66f8(&work, 7) && !work.offset_flags);
  C(gh_custom_id_move_002d5de0(&work, &pc) && entry.off_x == 8 && entry.off_y == 7);
  /* Sine uses the real shared reference, including its exact near-zero
  * result. Do not assume a libc sine or round a channel to its endpoint. */
  const uint32_t from = 0x80604020u, to = 0x40a08060u, angle_bits = 0x3c8efa35u;
  float degrees;
  memcpy(&degrees, &angle_bits, 4);
  C(gh_custom_id_color_loop_002d6910(&work, from, to, 90));
  fenv_t prior;
  C(!fegetenv(&prior));
  const int modes[] = {FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO};
  for (unsigned i = 0; i < 3; i++) {
    C(!fesetround(modes[i]) && !feclearexcept(FE_ALL_EXCEPT) && !feraiseexcept(FE_INVALID));
    const int exceptions = fetestexcept(FE_ALL_EXCEPT);
    float sine, cosine;
    /* The first two expected phases are90 then0; the third is90 again. */
    fenv_t expected_env;
    C(!feholdexcept(&expected_env) && !fesetround(FE_TONEAREST));
    volatile float radians = (float)90 * degrees;
    C(gh_id_sincos_reference(i == 1 ? 0.0f : radians, &sine, &cosine) == GH_ID_OK);
    const uint32_t expected = custom_id_color_sample(from, to, sine);
    C(!fesetenv(&expected_env));
    C(gh_custom_id_move_002d5de0(&work, &pc) && !pc);
    C(entry.color_base == expected);
    C(work.color_flags == 5 && work.color_frame == (i == 1 ? 0 : 90));
    C(fegetround() == modes[i] && fetestexcept(FE_ALL_EXCEPT) == exceptions);
  }
  C(!fesetenv(&prior));
  gh_custom_id_color_reset_002d6948(&work);
  C(!work.color_flags && entry.color_base == 0x80604020u);
  C(gh_custom_id_color_loop_002d6910(&work, from, to, 0) && work.color_count == 1);
  C(gh_custom_id_move_002d5de0(&work, &pc) && work.color_frame == 1);
  gh_custom_id_color_reset_002d6948(&work);
  /* A rejected later channel must not consume an earlier valid X frame. */
  C(gh_custom_id_lerp_x_002d6768(&work, 0, 8, 2));
  work.color_flags = 7;
  before = work;
  gh_id_entry saved_entry = entry;
  C(!gh_custom_id_move_002d5de0(&work, &pc) && pc == 0x2d6044);
  C(!memcmp(&work, &before, sizeof work) && !memcmp(&entry, &saved_entry, sizeof entry));
  work.color_flags = 0;
  C(gh_custom_id_move_002d5de0(&work, &pc) && !pc && entry.off_x == 4 && work.offset_frame == 1);
  C(entry.pos_x == 12 && entry.pos_y == -8 && entry.layer == -3 && entry.source == authored->source);
  C(!memcmp(authored, &untouched, sizeof untouched));
  puts(
      "PASS CustomIDWork ISO entry borrow, absolute offsets, shared-axis clocks, sine color loop, FEnv and retry atomicity");
}
