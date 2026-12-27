#include "../../src/core/game_slot_reel.h"
#include "slot_reel_move_fixture.inc"
#include "slot_reel_stop_fixture.inc"
static void slot_reel_fixture(const char *iso)
{
  gh_disc *disc = NULL;
  size_t resource;
  gh_disc_entry file;
  uint8_t rows[3][84];
  C(!gh_disc_open(iso, &disc));
  C(!gh_disc_find(disc, "dll/debugoptimize/r006.rel", &resource));
  C(!gh_disc_entry_at(disc, resource, &file) && file.size > 0x16a4);
  for (unsigned i = 0; i < 3; i++)
    C(!gh_disc_read(disc, resource, 0x15a0 + i * 0x58, rows[i], 84));
  gh_disc_close(disc);
  gh_slot_reel reel = {0};
  unsigned scroll = 1, index = 99;
  float angle = 99;
  gh_slot_reel_reset_001e8e88(&reel);
  for (unsigned i = 0; i < 21; i++)
    C(reel.pattern[i] == 9);
  C(!gh_slot_reel_sample_001e8eb8(&reel, 0, &index) && index == 99);
  for (unsigned table = 0; table < 3; table++) {
    C(gh_slot_reel_initialize_001e8df0(&reel, &scroll, rows[table], 84, 21));
    /* Each original authored position is checked at its middle, avoiding a
   * synthesized table or any dependence on a guessed winning combination. */
    for (unsigned i = 0; i < 21; i++) {
      float rad = (float)(((double)i + .5) * 6.2831853071795864769 / 21.);
      C(gh_slot_reel_sample_001e8eb8(&reel, rad, &index) && index == i);
      C(reel.visible[1] == reel.pattern[i]);
      C(reel.visible[0] == reel.pattern[(i + 1) % 21]);
      C(reel.visible[2] == reel.pattern[(i + 20) % 21]);
    }
  }
  C(gh_slot_reel_sample_001e8eb8(&reel, 0, &index) && index == 0);
  C(gh_slot_reel_sample_001e8eb8(&reel, gh_slot_reel_float(0x40c90fdb), &index) && index == 0);
  C(gh_slot_reel_sample_001e8eb8(&reel, -gh_slot_reel_float(0x40c90fdb), &index) && index == 0);
  C(gh_slot_reel_sample_001e8eb8(&reel, -.1f, &index) && index == 20);
  C(gh_slot_reel_degrees_001e9078(0, &angle) && u(angle) == 0x3c23d70a);
  gh_slot_reel before = reel;
  index = 99;
  C(!gh_slot_reel_initialize_001e8df0(&reel, &scroll, rows[0], 83, 21) &&
    !memcmp(&before, &reel, sizeof(reel)));
  C(!gh_slot_reel_initialize_001e8df0(&reel, &scroll, rows[0], 84, 22) &&
    !memcmp(&before, &reel, sizeof(reel)));
  C(!gh_slot_reel_initialize_001e8df0(&reel, NULL, rows[0], 84, 21) &&
    !memcmp(&before, &reel, sizeof(reel)));
  C(!gh_slot_reel_sample_001e8eb8(&reel, 100.f, &index) && index == 99 &&
    !memcmp(&before, &reel, sizeof(reel)));
  C(!gh_slot_reel_sample_001e8eb8(&reel, NAN, &index) && !memcmp(&before, &reel, sizeof(reel)));
  C(gh_slot_reel_initialize_001e8df0(&reel, &scroll, rows[0], 84, 0));
  before = reel;
  C(!gh_slot_reel_sample_001e8eb8(&reel, 0, &index) && !memcmp(&before, &reel, sizeof(reel)));
  C(gh_slot_reel_initialize_001e8df0(&reel, &scroll, rows[0], 84, 21));
  reel.speed = .1f;
  C(gh_slot_reel_speed_001e9028(&reel, .2f, .25f) && reel.speed == .25f);
  reel.speed = -.1f;
  C(gh_slot_reel_speed_001e9028(&reel, -.2f, -.25f) && reel.speed == -.25f);
  reel.speed = .1f;
  C(gh_slot_reel_speed_001e9028(&reel, .2f, 0) && reel.speed > .29f);
  reel.speed = -.1f;
  C(gh_slot_reel_speed_001e9028(&reel, -.2f, 0) && reel.speed == 0);
  before = reel;
  C(!gh_slot_reel_speed_001e9028(&reel, INFINITY, 0) && !memcmp(&before, &reel, sizeof(reel)));
  fenv_t original;
  C(!fegetenv(&original));
  const int modes[] = {FE_TOWARDZERO, FE_UPWARD, FE_DOWNWARD};
  for (unsigned i = 0; i < 3; i++) {
    C(!fesetround(modes[i]));
    C(!feclearexcept(FE_ALL_EXCEPT));
    C(!feraiseexcept(FE_INVALID | FE_DIVBYZERO));
    int flags = fetestexcept(FE_ALL_EXCEPT);
    C(gh_slot_reel_sample_001e8eb8(&reel, 0, &index) && index == 0);
    reel.speed = 0;
    C(gh_slot_reel_speed_001e9028(&reel, .1f, .2f));
    C(fegetround() == modes[i] && fetestexcept(FE_ALL_EXCEPT) == flags);
  }
  C(!fesetenv(&original));
  slot_reel_move_fixture(rows[0]);
  slot_reel_stop_fixture(rows);
  puts(
      "PASS R005/R006 original shared slot reel: real REL rows, adjacent-symbol wrap, native angle bias, signed speed clamp, invalid atomicity/FEnv; no payout/UI simulated");
}
