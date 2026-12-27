#include "game_casino_hall.h"
static uint32_t casino_ctor_word(const uint8_t *p)
{
  uint32_t n;
  memcpy(&n, p, 4);
  return n;
}
static void check_casino_hall_constructors(void)
{
  uint8_t guarded[0x62a0], before[0x6280];
  memset(guarded, 0xa5, sizeof(guarded));
  uint8_t *p = guarded + 16;
  gh_casino_hall hall = {0};
  C(gh_casino_hall_construct(&hall, p, 0x627f) && !hall.constructed);
  for (unsigned i = 0; i < sizeof(guarded); i++)
    C(guarded[i] == 0xa5);
  C(!gh_casino_hall_construct(&hall, p, 0x6280) && hall.constructed && hall.bytes == p &&
    hall.size == 0x6280);
  for (unsigned i = 0; i < 16; i++)
    C(guarded[i] == 0xa5 && guarded[0x6290 + i] == 0xa5);
  C(casino_ctor_word(p + 0x54) == 0 && casino_ctor_word(p + 0x200) == 0 && p[0x58] == 0xa5 &&
    p[0x1b0] == 0xff && p[0x1b1] == 0xff && p[0x1b2] == 0xa5 && p[0x1b3] == 0xa5);
  for (unsigned i = 0; i < 5; i++)
    C(!casino_ctor_word(p + 0x5c + i * 0x40) && !casino_ctor_word(p + 0x8c + i * 0x40) &&
      casino_ctor_word(p + 0x60 + i * 0x40) == 0xa5a5a5a5u);
  const unsigned id_offsets[5] = {0x220, 0x1850, 0x1ba0, 0x2a80, 0x6220};
  for (unsigned i = 0; i < 5; i++) {
    const uint8_t *b = p + id_offsets[i];
    C(!casino_ctor_word(b) && !casino_ctor_word(b + 0xc) && casino_ctor_word(b + 0x10) == 0xa5a5a5a5u &&
      casino_ctor_word(b + 0x14) == 0xa5a5a5a5u && !b[0x18] && !b[0x1e] && b[0x1f] == 0xa5 &&
      casino_ctor_word(b + 0x2c) == 0x3f800000u && casino_ctor_word(b + 0x3c) == 0x3f800000u &&
      casino_ctor_word(b + 0x40) == 0x3c23d70au && b[0x44] == 0x80 && !b[0x45] && b[0x46] == 6 &&
      b[0x47] == 0xa5);
    C(!hall.id[i].initialized && !hall.id[i].owns_run && !hall.id[i].entries &&
      hall.id[i].vector_a[3] == 1 && hall.id[i].vector_b[3] == 1 && hall.id[i].h44 == 0x80 &&
      hall.id[i].mode == 6);
  }
  const unsigned panels[4] = {0x210, 0x1840, 0x1b90, 0x2a70}, counts[4] = {45, 6, 29, 111};
  for (unsigned group = 0; group < 4; group++) {
    C(!casino_ctor_word(p + panels[group]));
    for (unsigned i = 0; i < counts[group]; i++) {
      const uint8_t *b = p + panels[group] + 0x60 + i * 0x7c;
      C(!casino_ctor_word(b) && !casino_ctor_word(b + 4) && !casino_ctor_word(b + 8) &&
        !casino_ctor_word(b + 0x28) && !casino_ctor_word(b + 0x48) && !casino_ctor_word(b + 0x5c) &&
        casino_ctor_word(b + 0xc) == 0xa5a5a5a5u);
    }
  }
  C(casino_ctor_word(p + 0x61f0) == 0xa5a5a5a5u && !p[0x61f4] && p[0x61f5] == 0xa5 &&
    !casino_ctor_word(p + 0x6270));
  memcpy(before, p, sizeof(before));
  C(!gh_casino_hall_construct(&hall, p, 0x6280) && !memcmp(before, p, sizeof(before)));
  C(gh_casino_hall_construct(&hall, p + 1, 0x6280) && !memcmp(before, p, sizeof(before)));
  hall.id[2].initialized = 1;
  C(gh_casino_hall_abort_constructed(&hall) && hall.constructed && !memcmp(before, p, sizeof(before)));
  hall.id[2].initialized = 0;
  C(!gh_casino_hall_abort_constructed(&hall) && !hall.constructed && !hall.bytes &&
    !memcmp(before, p, sizeof(before)));
  puts(
      "PASS actual R000 DogRace/Coliseum/JukeBox constructors: five Base defaults, all191 widget leaves, padding/guards, ownership and cleanup refusals");
}
