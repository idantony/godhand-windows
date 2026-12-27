#include "../../src/core/game_slot2_stop.h"
static int slot2_test_loop_stop(void *data, uint32_t handle)
{
  unsigned *calls = data;
  ++*calls;
  return *calls == 2 && handle == 77;
}
static void slot2_stop_fixture(void)
{
  uint8_t raw[0xa90] = {0}, row[84] = {0};
  gh_slot2_native slot = {0};
  unsigned root[4] = {0}, calls = 0;
  const void *scroll[] = {root, root + 1, root + 2};
  const uint8_t *rows[] = {row, row, row};
  const size_t bytes[] = {84, 84, 84};
  C(gh_slot2_construct_001e4730(&slot, raw, sizeof(raw)) &&
    gh_slot2_bind_001e47c0(&slot, 0, scroll, rows, bytes, 21, root + 3));
  uint32_t pc = 0;
  gh_game_mt mt = {0};
  for (unsigned i = 0; i < 4; i++)
    gh_casino_hall_word(raw + 0x384 + 4 * i, 60);
  gh_casino_hall_word(raw + 4, 2);
  gh_casino_hall_word(raw + 0x3ec, 77);
  /* Force each branch with an isolated test MT. The fourth choice consumes
  * two more draws, one for the symbol and one for the diagonal. */
  const unsigned symbols[4] = {0, 8, 1, 3};
  for (unsigned i = 0; i < 4; i++) {
    memset(&mt, 0, sizeof mt);
    for (unsigned j = 0; j < i; j++)
      mt.words[j] = 0x80000000u;
    mt.words[i + 1] = 1;
    if (i == 3)
      mt.words[5] = 1;
    C(gh_slot2_draw_001e5490(&slot, &mt));
    C(mt.index == (i == 3 ? 6 : i + 2) && gh_slot2_word(raw + 0x3d4) == symbols[i] && raw[0x3d8] == 4);
  }
  for (unsigned i = 0; i < 3; i++) {
    gh_slot2_request_stop(&slot, i);
    C(slot.reels[i].requests[0][0] == 3 && slot.reels[i].extra_c8 == 2 - i);
  }
  /* No match. The first countdown consumes one tick in the draw call. */
  mt.index = 0;
  for (unsigned i = 0; i < 4; i++)
    mt.words[i] = 0x80000000u;
  for (unsigned i = 0; i < 3; i++) {
    slot.reels[i].flags = 3;
    slot.reels[i].phase = 3;
    slot.reels[i].requests[0][0] = 9;
  }
  slot.reels[1].requests[1][2] = 3;
  slot.reels[1].requests[2][0] = 5;
  slot.reels[1].extra_e0 = 8;
  for (unsigned i = 0; i < 3; i++) {
    for (unsigned j = 0; j < 60; j++) {
      C(gh_slot2_stop_001e5448(&slot, &mt, slot2_test_loop_stop, &calls, &pc) && !pc);
      C(mt.index == 4 && gh_slot2_word(raw + 0x3d4) == 9 && raw[0x3d8] == 4);
      C(slot.reels[i].phase == 3 && gh_slot2_word(raw + 0x10) == 59 - j);
    }
    C(gh_slot2_stop_001e5448(&slot, &mt, slot2_test_loop_stop, &calls, &pc));
    C(slot.reels[i].phase == 4 && gh_slot2_word(raw + 8) == i + 2);
  }
  C(slot.reels[2].requests[0][2] == 3 && slot.reels[2].requests[1][0] == 5 &&
    slot.reels[2].requests[1][1] == 8);
  C(gh_slot2_stop_001e5448(&slot, &mt, slot2_test_loop_stop, &calls, &pc) && !calls);
  for (unsigned i = 0; i < 3; i++)
    slot.reels[i].flags = 5;
  C(!gh_slot2_stop_001e5448(&slot, &mt, slot2_test_loop_stop, &calls, &pc) && pc == 0x2cbba0 && calls == 1);
  C(gh_slot2_word(raw + 8) == 4 && mt.index == 4);
  C(gh_slot2_stop_001e5448(&slot, &mt, slot2_test_loop_stop, &calls, &pc) && gh_slot2_word(raw + 8) == 5);
  C(gh_slot2_stop_001e5448(&slot, &mt, slot2_test_loop_stop, &calls, &pc) && gh_slot2_word(raw + 4) == 3 &&
    calls == 2);
  C(!gh_slot2_stop_001e5448(&slot, &mt, slot2_test_loop_stop, &calls, &pc) && mt.index == 4);
}
